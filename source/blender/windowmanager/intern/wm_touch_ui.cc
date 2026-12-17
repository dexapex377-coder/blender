/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup wm
 *
 * Touch UI: top bar, floating header groups, Puck, dock, and drawer.
 * Ported from SHARiT Classic Touch. Uses Blender's own GPU immediate-mode
 * drawing, icon system, and operator invocation; no UIKit, Metal, or
 * Objective-C++.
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
#include "BLI_string_utf8.hh"
#include "BLI_utildefines.hh"
#include "BLI_vector.hh"
#include <cstdio>
#include <time.h>
#include <string>

#include <pthread.h>

#include "GPU_immediate.hh"
#include "GPU_immediate_util.hh"
#include "GPU_platform.hh"
#include "GPU_state.hh"

#include "BLF_api.hh"

#include "DNA_userdef_types.h"
#include "DNA_view3d_types.h"
#include "DNA_windowmanager_types.h"

#include "RNA_access.hh"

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
/** \name Button Definition
 * \{ */

/** A touch UI button with an icon, optional label, and an operator to invoke. */
struct TouchButton {
  rcti rect;              /* Window pixels, origin top-left. */
  int icon = 0;           /* Blender icon ID. */
  const char *label = nullptr;  /* Short label drawn under the icon. */
  const char *opname = nullptr; /* Operator idname to invoke on click. */
  bool active = false;    /* Whether the button is active/pressed. */
  bool toggle = false;    /* Whether the button is a toggle (state from RNA). */
};

/** All buttons currently laid out. Rebuilt every frame. */
static Vector<TouchButton> g_buttons;

/** \} */

/* -------------------------------------------------------------------- */
/** \name Layout Constants
 * \{ */

/** Top bar height in window pixels (48 px typical). */
static constexpr int top_bar_height = 48;

/** Button size in window pixels. */
static constexpr int btn_size = 36;

/** Gap between buttons in window pixels. */
static constexpr int btn_gap = 6;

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

  rcti rect;
  WM_window_rect_calc(win, &rect);
  const int win_w = BLI_rcti_size_x(&rect);

  const int bs = btn_size;
  const int gap = btn_gap;
  int x = 8;

  /* Left group: S menu, New, Open, Save, Import, Export. */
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
    BLI_rcti_init(&btn.rect, x, x + bs, top_bar_height, top_bar_height - bs);
    btn.icon = left_icons[i];
    btn.opname = left_ops[i];
    g_buttons.append(btn);
    x += bs + gap;
  }

  /* Center: workspace selector (placeholder icon). */
  int cx = win_w / 2;
  TouchButton btn;
  BLI_rcti_init(&btn.rect, cx - bs, cx + bs, top_bar_height, top_bar_height - bs);
  btn.icon = ICON_WORKSPACE;
  btn.opname = "SCREEN_OT_workspace_set";
  g_buttons.append(btn);

  /* Right group: Scene, Render, Help, Preferences, Dock, Drawer. */
  x = win_w - 8;
  static const int right_icons[] = {ICON_SCENE, ICON_RENDER_STILL, ICON_HELP, ICON_PREFERENCES,
                                    ICON_OUTLINER, ICON_PROPERTIES, ICON_TIME};
  static const char *right_ops[] = {
      "SCENE_OT_context_set",  /* Scene */
      "WM_OT_render_render",   /* Render */
      "WM_MT_button_context_menu",  /* Help */
      "WM_OT_userpref_show",   /* Preferences */
      nullptr,                 /* Dock Outliner toggle */
      nullptr,                 /* Dock Properties toggle */
      nullptr,                 /* Drawer toggle */
  };
  for (int i = 0; i < ARRAY_SIZE(right_icons); i++) {
    TouchButton btn;
    BLI_rcti_init(&btn.rect, x - bs, x, top_bar_height, top_bar_height - bs);
    btn.icon = right_icons[i];
    btn.opname = right_ops[i];
    /* Mark dock/drawer toggle buttons. */
    if (i == 4) btn.label = "Dock Outliner";
    if (i == 5) btn.label = "Dock Properties";
    if (i == 6) btn.label = "Drawer";
    g_buttons.append(btn);
    x -= bs + gap;
  }

  /* Floating header groups under the top bar (mode, transform, view). */
  const int group_y = top_bar_height + gap;
  const int group_h = bs;

  /* Group 1: Mode - mode selector + View/Select/Add/Object menus. */
  int gx = 8;
  TouchButton mode_btn;
  BLI_rcti_init(&mode_btn.rect, gx, gx + bs, group_y, group_y + group_h);
  mode_btn.icon = ICON_OBJECT_ORIGIN;
  mode_btn.opname = "WM_MT_button_context_menu";
  g_buttons.append(mode_btn);
  gx += bs + gap;

  static const int mode_icons[] = {ICON_VIEW3D, ICON_ADD, ICON_OBJECT_ORIGIN};
  static const char *mode_ops[] = {
      "VIEW3D_OT_view_select",
      "VIEW3D_OT_add",
      "WM_MT_button_context_menu",
  };
  for (int i = 0; i < ARRAY_SIZE(mode_icons); i++) {
    TouchButton btn;
    BLI_rcti_init(&btn.rect, gx, gx + bs, group_y, group_y + group_h);
    btn.icon = mode_icons[i];
    btn.opname = mode_ops[i];
    g_buttons.append(btn);
    gx += bs + gap;
  }

  /* Group 2: Transform - Orientation, Pivot, Snap, Proportional Editing. */
  gx += gap;
  static const int xf_icons[] = {ICON_ORIENTATION_PARENT, ICON_PIVOT_MEDIAN, ICON_SNAP_ON,
                                 ICON_PROP_ON};
  static const char *xf_ops[] = {
      "VIEW3D_OT_snap",
      "VIEW3D_OT_snap",
      "VIEW3D_OT_snap",
      "VIEW3D_OT_proportional_edit",
  };
  for (int i = 0; i < ARRAY_SIZE(xf_icons); i++) {
    TouchButton btn;
    BLI_rcti_init(&btn.rect, gx, gx + bs, group_y, group_y + group_h);
    btn.icon = xf_icons[i];
    btn.opname = xf_ops[i];
    g_buttons.append(btn);
    gx += bs + gap;
  }

  /* Group 3: View - Visibility, Gizmos, Overlays, X-Ray, Shading. */
  gx += gap;
  static const int view_icons[] = {ICON_HIDE_OFF, ICON_GIZMO, ICON_OVERLAY, ICON_XRAY,
                                   ICON_RENDER_STILL};
  static const char *view_ops[] = {
      "WM_MT_button_context_menu",
      "VIEW3D_OT_view_show_gizmo",
      "WM_MT_button_context_menu",
      "VIEW3D_OT_view_xray",
      "VIEW3D_OT_view_shading",
  };
  for (int i = 0; i < ARRAY_SIZE(view_icons); i++) {
    TouchButton btn;
    BLI_rcti_init(&btn.rect, gx, gx + bs, group_y, group_y + group_h);
    btn.icon = view_icons[i];
    btn.opname = view_ops[i];
    g_buttons.append(btn);
    gx += bs + gap;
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
/** \name Operator Invocation
 * \{ */

/** Invoke a Blender operator by idname in the given context. */
void touch_invoke_operator(bContext *C, const char *opname)
{
  if (opname == nullptr || opname[0] == '\0') {
    return;
  }
  wmOperatorType *ot = WM_operatortype_find(opname, true);
  if (ot == nullptr) {
    return;
  }
  wmOperator *op = MEM_new<wmOperator>(ot->idname);
  op->type = ot;
  STRNCPY_UTF8(op->idname, ot->idname);
  op->ptr = MEM_new<PointerRNA>("wmOperatorPtrRNA");
  op->properties = bke::idprop::create_group("wmOperatorProperties").release();
  wmWindowManager *wm = G_MAIN->wm.first();
  *op->ptr = RNA_pointer_create_discrete(&wm->id, ot->srna, op->properties);
  WM_operator_call(C, op);
  WM_operator_free(op);
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Public API: Top Bar
 * \{ */

void touch_ui_draw(bContext *C, wmWindow *win)
{
  static bool first_call = true;

  if (first_call) {
    BLENDER_DIAG("touch_ui_draw", "entry");
  }

  if (!ed::touch::frame_active()) {
    if (first_call) {
      BLENDER_DIAG("touch_ui_draw", "exit: frame_active=false");
    }
    first_call = false;
    return;
  }

  /* Only draw on the main window. */
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  if (!wm || win != wm->windows.first()) {
    if (first_call) {
      BLENDER_DIAG("touch_ui_draw", "exit: not main window");
    }
    first_call = false;
    return;
  }

  touch_ui_layout(win);

  GPU_blend(GPU_BLEND_ALPHA);
  touch_draw_top_bar(win);

  /* Draw each button as a glass pill with icon. */
  for (int i = 0; i < g_buttons.size(); i++) {
    const TouchButton &btn = g_buttons[i];
    touch_draw_glass_button(btn.rect, btn.active);
    touch_draw_icon_button(btn);
  }

  GPU_blend(GPU_BLEND_NONE);

  if (first_call) {
    BLENDER_DIAG("touch_ui_draw", "exit");
  }
  first_call = false;
}

bool touch_ui_click(bContext *C, const int xy[2])
{
  if (!ed::touch::frame_active()) {
    return false;
  }

  int idx = touch_ui_hit_test(xy);
  if (idx < 0) {
    return false;
  }

  const TouchButton &btn = g_buttons[idx];

  /* Dock/drawer toggle buttons (no operator). */
  if (btn.opname == nullptr) {
    if (btn.label && std::string(btn.label) == "Dock Outliner") {
      ed::touch::frame_dock_part_set(SPACE_OUTLINER, !ed::touch::frame_dock_part_open(SPACE_OUTLINER));
    }
    else if (btn.label && std::string(btn.label) == "Dock Properties") {
      ed::touch::frame_dock_part_set(SPACE_PROPERTIES, !ed::touch::frame_dock_part_open(SPACE_PROPERTIES));
    }
    else if (btn.label && std::string(btn.label) == "Drawer") {
      ed::touch::frame_drawer_set(!ed::touch::frame_drawer_open());
    }
    return true;
  }

  touch_invoke_operator(C, btn.opname);
  return true;
}

}  // namespace blender::wm::touch