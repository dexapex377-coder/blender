/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup wm
 *
 * Touch UI drawing: top bar and floating header groups over the main 3D view,
 * ported from SHARiT Classic Touch. Uses Blender's own GPU immediate-mode
 * drawing and icon system; no custom widget toolkit.
 */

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
#include "BLI_string.hh"
#include "BLI_utildefines.hh"
#include "BLI_vector.hh"

#include "GPU_immediate.hh"
#include "GPU_immediate_util.hh"
#include "GPU_platform.hh"
#include "GPU_state.hh"

#include "BLF_api.hh"

#include "DNA_userdef_types.h"
#include "DNA_view3d_types.h"
#include "DNA_windowmanager_types.h"

#include "UI_interface.hh"
#include "UI_interface_icons.hh"
#include "UI_resources.hh"

#include "WM_api.hh"
#include "WM_types.hh"
#include "wm_draw.hh"
#include "wm_event_system.hh"
#include "wm_window.hh"

namespace blender::wm::touch {

/* -------------------------------------------------------------------- */
/** \name Top Bar and Floating Groups Geometry
 *
 * All coordinates are window pixels, origin top-left.
 * \{ */

/** Top bar height (48 px typical). */
static constexpr int top_bar_height = 48;

/** Button size within the top bar. */
static constexpr int top_button_size = 36;

/** Gap between top bar groups. */
static constexpr int top_button_gap = 6;

/** A top-bar or floating-group button. */
struct TouchButton {
  rcti rect;           /* Window pixels. */
  int icon = 0;        /* Blender icon ID. */
  const char *opname = nullptr; /* Operator idname to invoke on click. */
  bool active = false;  /* Whether the button is currently active/pressed. */
};

/** All buttons currently laid out. Rebuilt every frame. */
static Vector<TouchButton> g_buttons;

/** \} */

/* -------------------------------------------------------------------- */
/** \name Drawing Helpers
 * \{ */

/** Draw a glass pill/button: translucent fill with a bright rim. */
static void touch_draw_glass_button(const rcti &rect, const bool active)
{
  rctf frect;
  BLI_rctf_rcti_copy(&frect, &rect);

  const float radius = float(BLI_rcti_size_x(&rect)) * 0.5f;

  const float fill[4] = {0.15f, 0.15f, 0.17f, active ? 0.85f : 0.55f};
  const float rim[4] = {1.0f, 1.0f, 1.0f, active ? 0.65f : 0.35f};

  ui::draw_roundbox_corner_set(ui::CNR_ALL);
  ui::draw_roundbox_4fv_ex(&frect, fill, nullptr, 0.0f, rim, UI_SCALE_FAC, radius);
}

/** Draw a single icon inside a button rect. */
static void touch_draw_icon_button(const TouchButton &btn)
{
  const float cx = float(BLI_rcti_cent_x(&btn.rect));
  const float cy = float(BLI_rcti_cent_y(&btn.rect));
  const float icon_px = float(BLI_rcti_size_x(&btn.rect)) * 0.55f;

  const uchar color[4] = {255, 255, 255, 230};
  ui::icon_draw_ex(cx - icon_px * 0.5f,
                   cy - icon_px * 0.5f,
                   btn.icon,
                   ICON_DEFAULT_HEIGHT / icon_px,
                   1.0f,
                   0.0f,
                   color,
                   true,
                   UI_NO_ICON_OVERLAY_TEXT,
                   btn.active);
}

/** Draw the top bar background (glass, full width). */
static void touch_draw_top_bar(wmWindow *win)
{
  rcti win_rect;
  WM_window_rect_calc(win, &win_rect);
  const int win_w = BLI_rcti_size_x(&win_rect);
  const int win_h = BLI_rcti_size_y(&win_rect);

  rctf bar_rect;
  BLI_rctf_init(&bar_rect, 0, float(win_w), float(top_bar_height), 0.0f);

  const float fill[4] = {0.08f, 0.08f, 0.09f, 0.75f};
  const float rim[4] = {1.0f, 1.0f, 1.0f, 0.30f};

  ui::draw_roundbox_corner_set(ui::CNR_ALL);
  ui::draw_roundbox_4fv_ex(&bar_rect, fill, nullptr, 0.0f, rim, UI_SCALE_FAC,
                           float(top_bar_height) * 0.5f);

  /* Bottom hairline. */
  rctf line = bar_rect;
  line.ymin = line.ymax - UI_SCALE_FAC;
  const float line_col[4] = {1.0f, 1.0f, 1.0f, 0.15f};
  ui::draw_roundbox_4fv(&line, true, UI_SCALE_FAC, line_col);
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Layout
 * \{ */

/** Recompute all button rectangles for the current window size. */
static void touch_ui_layout(wmWindow *win)
{
  g_buttons.clear();

  int win_w, win_h;
  {
    rcti win_rect;
    WM_window_rect_calc(win, &win_rect);
    win_w = BLI_rcti_size_x(&win_rect);
    win_h = BLI_rcti_size_y(&win_rect);
  }

  const int btn_sz = top_button_size;
  const int gap = top_button_gap;

  /* Left group: S menu, New, Open, Save, Import, Export. */
  int x = 8;
  static const int left_icons[] = {ICON_BLENDER, ICON_FILE_NEW, ICON_FILE, ICON_FILE_BLEND,
                                   ICON_IMPORT, ICON_EXPORT};
  static const char *left_ops[] = {
      "WM_MT_button_context_menu",   /* S menu */
      "WM_OT_new_mainfile",          /* New */
      "WM_OT_open_mainfile",         /* Open */
      "WM_OT_save_mainfile",         /* Save */
      "WM_OT_import_mainfile",       /* Import */
      "WM_OT_export_mainfile",       /* Export */
  };
  for (int i = 0; i < ARRAY_SIZE(left_icons); i++) {
    TouchButton btn;
    BLI_rcti_init(&btn.rect, x, x + btn_sz, top_bar_height, top_bar_height - btn_sz);
    btn.icon = left_icons[i];
    btn.opname = left_ops[i];
    g_buttons.append(btn);
    x += btn_sz + gap;
  }

  /* Center: workspace selector (placeholder). */
  int cx = win_w / 2;
  TouchButton btn;
  BLI_rcti_init(&btn.rect, cx - btn_sz, cx + btn_sz,
                top_bar_height, top_bar_height - btn_sz);
  btn.icon = ICON_WORKSPACE;
  btn.opname = "SCREEN_OT_workspace_set";
  g_buttons.append(btn);

  /* Right group: Scene, Render, Help, Preferences. */
  x = win_w - 8;
  static const int right_icons[] = {ICON_SCENE, ICON_RENDER_STILL, ICON_HELP, ICON_PREFERENCES};
  static const char *right_ops[] = {
      "SCENE_OT_context_set",  /* Scene */
      "WM_OT_render_render",   /* Render */
      "WM_MT_button_context_menu",  /* Help */
      "WM_OT_userpref_show",   /* Preferences */
  };
  for (int i = 0; i < ARRAY_SIZE(right_icons); i++) {
    TouchButton btn;
    BLI_rcti_init(&btn.rect, x - btn_sz, x, top_bar_height, top_bar_height - btn_sz);
    btn.icon = right_icons[i];
    btn.opname = right_ops[i];
    g_buttons.append(btn);
    x -= btn_sz + gap;
  }
}

/** Hit-test: find the button under `xy` (window pixels). Returns index or -1. */
static int touch_ui_hit_test(const int xy[2])
{
  for (int i = 0; i < g_buttons.size(); i++) {
    const rcti &r = g_buttons[i].rect;
    if (xy[0] >= r.xmin && xy[0] < r.xmax && xy[1] >= r.ymin && xy[1] < r.ymax) {
      return i;
    }
  }
  return -1;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Public API
 * \{ */

/** Draw top bar over the main window's on-screen buffer.
 * Called from `wm_draw_window_onscreen` after the modifier wheel. */
void touch_ui_draw(bContext *C, wmWindow *win)
{
  if (!ed::touch::frame_active()) {
    return;
  }

  /* Only draw on the main window. */
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  if (!wm || win != wm->windows.first()) {
    return;
  }

  touch_ui_layout(win);

  GPU_blend(GPU_BLEND_ALPHA);
  touch_draw_top_bar(win);
  GPU_blend(GPU_BLEND_NONE);
}

/** Handle a click on the touch UI. Returns true if a button was hit.
 *
 * Operator invocation is wired up in the next step; for now this only
 * reports which button was hit so the visual feedback works. */
bool touch_ui_click(bContext * /*C*/, const int xy[2])
{
  if (!ed::touch::frame_active()) {
    return false;
  }

  int idx = touch_ui_hit_test(xy);
  if (idx < 0) {
    return false;
  }

  const TouchButton &btn = g_buttons[idx];
  if (btn.opname) {
    /* TODO: invoke operator via WM_operator_call once the event integration
     * is wired in wm_event_system.cc. For now, just acknowledge the hit. */
  }
  return true;
}

}  // namespace blender::wm::touch