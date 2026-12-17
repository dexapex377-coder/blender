/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup wm
 *
 * Touch UI Puck implementation.
 * Ported from SHARiT SKPuck/SKPuckControls.
 */

#include "wm_touch_puck.hh"

#include "ED_sharit_frame.hh"
#include "ED_screen.hh"
#include "ED_view3d.hh"

#include "wm_touch_ui.hh"

#include "BKE_context.hh"
#include "BKE_global.hh"
#include "BKE_main.hh"
#include "BKE_screen.hh"
#include "BKE_wm_runtime.hh"

#include "BLI_math_color_c.hh"
#include "BLI_rect.hh"
#include "BLI_math_vector.hh"
#include "BLI_string.hh"
#include "BLI_utildefines.hh"
#include "BLI_vector.hh"
#include <cstdio>
#include <time.h>

#include <pthread.h>

#include "GPU_immediate.hh"
#include "GPU_immediate_util.hh"
#include "GPU_platform.hh"
#include "GPU_state.hh"

#include "BLF_api.hh"

#include "DNA_userdef_types.h"
#include "DNA_view3d_types.h"
#include "DNA_windowmanager_types.h"

#include "UI_interface.hh"
#include "UI_interface_c.hh"
#include "UI_interface_icons.hh"
#include "UI_resources.hh"

#include "WM_api.hh"
#include "WM_types.hh"
#include "wm_draw.hh"
#include "wm_event_system.hh"
#include "wm_window.hh"

/* -------------------------------------------------------------------- */
/** \name Startup Diagnostics
 * \{ */

/* Temporary diagnostic instrumentation for startup crash investigation.
 * Prefix: BLENDER_STARTUP_DIAG. Logs timestamp, thread ID, phase, entry/exit,
 * and result to stderr. */
#if !defined(BLENDER_DIAG)
#  define BLENDER_DIAG(phase, msg) \
  do { \
    struct timespec __diag_ts = {0, 0}; \
    if (clock_gettime(CLOCK_MONOTONIC, &__diag_ts) != 0) { \
      __diag_ts.tv_sec = 0; \
      __diag_ts.tv_nsec = 0; \
    } \
    fprintf(stderr, "BLENDER_STARTUP_DIAG [%ld.%09ld] [%lu] %s %s\n", \
            (long)__diag_ts.tv_sec, (long)__diag_ts.tv_nsec, \
            (unsigned long)pthread_self(), phase, msg); \
  } while (0)
#endif

/** \} */

namespace blender::wm::touch {

/* -------------------------------------------------------------------- */
/** \name Puck State
 * \{ */

/** Puck position (window pixels). */
static int puck_center[2] = {80, 80};
static int puck_radius = 80;

/** Puck key states. */
static bool puck_shift = false;
static bool puck_ctrl = false;
static bool puck_alt = false;
static bool puck_quick_menu = false;

/** Whether the puck is being dragged. */
static bool puck_dragging = false;

/** Whether the puck is visible. */
static bool puck_visible = true;

/** Puck key positions relative to center. */
static constexpr int key_offsets[4][2] = {
    {0, -50},   /* Shift - top */
    {50, 0},    /* Ctrl - right */
    {0, 50},    /* Alt - bottom */
    {-50, 0},   /* Quick Menu - left */
};

/** Puck key icons. */
static constexpr int key_icons[4] = {
    ICON_EVENT_SHIFT,     /* Shift */
    ICON_EVENT_CTRL,      /* Ctrl */
    ICON_EVENT_ALT,       /* Alt */
    ICON_PLAY,            /* Quick Menu */
};

/** Puck key operator names. */
static constexpr const char *key_ops[4] = {
    nullptr,            /* Shift - handled as modifier toggle */
    nullptr,            /* Ctrl - handled as modifier toggle */
    nullptr,            /* Alt - handled as modifier toggle */
    "WM_MT_button_context_menu",  /* Quick Menu */
};

/** Key names for display. */
static constexpr const char *key_names[4] = {
    "Shift",
    "Ctrl",
    "Alt",
    "Quick Menu",
};

/** \} */

/* -------------------------------------------------------------------- */
/** \name Drawing Helpers
 * \{ */

/** Draw the puck base (glass circle). */
static void touch_puck_draw_base(wmWindow *win)
{
  rctf frect;
  BLI_rctf_init(&frect, float(puck_center[0] - puck_radius), float(puck_center[0] + puck_radius),
                float(puck_center[1] + puck_radius), float(puck_center[1] - puck_radius));

  const float radius = float(puck_radius);
  const float fill[4] = {0.15f, 0.15f, 0.17f, 0.75f};
  const float rim[4] = {1.0f, 1.0f, 1.0f, 0.50f};

  ui::draw_roundbox_corner_set(ui::CNR_ALL);
  ui::draw_roundbox_4fv_ex(&frect, fill, nullptr, 0.0f, rim, UI_SCALE_FAC, radius);
}

/** Draw a puck key (circle with icon). */
static void touch_puck_draw_key(int key_idx, bool active)
{
  const int kx = puck_center[0] + key_offsets[key_idx][0];
  const int ky = puck_center[1] + key_offsets[key_idx][1];
  const int kr = puck_radius / 3;

  rctf frect;
  BLI_rctf_init(&frect, float(kx - kr), float(kx + kr), float(ky + kr), float(ky - kr));

  const float radius = float(kr);
  const float fill[4] = {active ? 0.45f : 0.25f, active ? 0.65f : 0.25f,
                         active ? 0.85f : 0.25f, active ? 0.90f : 0.55f};
  const float rim[4] = {1.0f, 1.0f, 1.0f, active ? 0.80f : 0.40f};

  ui::draw_roundbox_corner_set(ui::CNR_ALL);
  ui::draw_roundbox_4fv_ex(&frect, fill, nullptr, 0.0f, rim, UI_SCALE_FAC, radius);

  const float icon_px = float(kr) * 0.6f;
  const uchar color[4] = {255, 255, 255, 255};
  ui::icon_draw_ex(kx - icon_px * 0.5f, ky - icon_px * 0.5f, key_icons[key_idx],
                   ICON_DEFAULT_HEIGHT / icon_px, 1.0f, 0.0f, color, true,
                   UI_NO_ICON_OVERLAY_TEXT, active);
}

/** Draw the center handle (draggable dot). */
static void touch_puck_draw_handle()
{
  const int hr = puck_radius / 4;
  rctf frect;
  BLI_rctf_init(&frect, float(puck_center[0] - hr), float(puck_center[0] + hr),
                float(puck_center[1] + hr), float(puck_center[1] - hr));

  const float radius = float(hr);
  const float fill[4] = {1.0f, 1.0f, 1.0f, 0.85f};
  const float rim[4] = {1.0f, 1.0f, 1.0f, 1.0f};

  ui::draw_roundbox_corner_set(ui::CNR_ALL);
  ui::draw_roundbox_4fv_ex(&frect, fill, nullptr, 0.0f, rim, UI_SCALE_FAC, radius);
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Hit Testing
 * \{ */

/** Check if `xy` is within the puck base. */
static bool touch_puck_hit_base(const int xy[2])
{
  const int dx = xy[0] - puck_center[0];
  const int dy = xy[1] - puck_center[1];
  return dx * dx + dy * dy <= puck_radius * puck_radius;
}

/** Check if `xy` is within a puck key. Returns key index or -1. */
static int touch_puck_hit_key(const int xy[2])
{
  for (int i = 0; i < 4; i++) {
    const int kx = puck_center[0] + key_offsets[i][0];
    const int ky = puck_center[1] + key_offsets[i][1];
    const int kr = puck_radius / 3;
    const int dx = xy[0] - kx;
    const int dy = xy[1] - ky;
    if (dx * dx + dy * dy <= kr * kr) {
      return i;
    }
  }
  return -1;
}

/** Check if `xy` is within the center handle. */
static bool touch_puck_hit_handle(const int xy[2])
{
  const int hr = puck_radius / 4;
  const int dx = xy[0] - puck_center[0];
  const int dy = xy[1] - puck_center[1];
  return dx * dx + dy * dy <= hr * hr;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Public API
 * \{ */

void touch_puck_draw(bContext *C, wmWindow *win)
{
  static bool first_call = true;

  if (first_call) {
    BLENDER_DIAG("touch_puck_draw", "entry");
  }

  if (!ed::touch::frame_active()) {
    if (first_call) {
      BLENDER_DIAG("touch_puck_draw", "exit: frame_active=false");
    }
    first_call = false;
    return;
  }

  /* Only draw on the main window. */
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  if (!wm || win != wm->windows.first()) {
    if (first_call) {
      BLENDER_DIAG("touch_puck_draw", "exit: not main window");
    }
    first_call = false;
    return;
  }

  if (!puck_visible) {
    if (first_call) {
      BLENDER_DIAG("touch_puck_draw", "exit: puck not visible");
    }
    first_call = false;
    return;
  }

  GPU_blend(GPU_BLEND_ALPHA);

  /* Draw puck base. */
  touch_puck_draw_base(win);

  /* Draw keys. */
  touch_puck_draw_key(0, puck_shift);     /* Shift - top */
  touch_puck_draw_key(1, puck_ctrl);      /* Ctrl - right */
  touch_puck_draw_key(2, puck_alt);       /* Alt - bottom */
  touch_puck_draw_key(3, puck_quick_menu); /* Quick Menu - left */

  /* Draw center handle. */
  touch_puck_draw_handle();

  GPU_blend(GPU_BLEND_NONE);

  if (first_call) {
    BLENDER_DIAG("touch_puck_draw", "exit");
  }
  first_call = false;
}

bool touch_puck_event(bContext *C, wmWindow *win, const int xy[2], bool down)
{
  if (!ed::touch::frame_active() || !puck_visible) {
    return false;
  }

  if (down) {
    /* Check if click is on the puck. */
    if (!touch_puck_hit_base(xy)) {
      return false;
    }

    /* Check if click is on a key. */
    int key_idx = touch_puck_hit_key(xy);
    if (key_idx >= 0) {
      if (key_idx == 3) {
        /* Quick Menu - invoke context menu. */
        touch_invoke_operator(C, key_ops[3]);
      } else {
        /* Toggle modifier key. */
        switch (key_idx) {
          case 0: puck_shift = !puck_shift; break;
          case 1: puck_ctrl = !puck_ctrl; break;
          case 2: puck_alt = !puck_alt; break;
        }
      }
      return true;
    }

    /* Click on center handle or base - start dragging. */
    puck_dragging = true;
    return true;
  }
  else {
    puck_dragging = false;
    return false;
  }
}

void touch_puck_toggle(bContext *C, wmWindow *win)
{
  (void)C;
  (void)win;
  puck_visible = !puck_visible;
}

bool touch_puck_is_visible()
{
  return puck_visible;
}

}  // namespace blender::wm::touch