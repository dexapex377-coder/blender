/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Classic Touch's chrome, first control (Paso 2.3.A1 of the Android port of -=S-=-): one test
 * control over the viewport demonstrating the whole circuit the later subphases' chrome runs on —
 * Blender's GPU immediate mode draws it, WindowManager's own event dispatch offers its events
 * (after the modal handlers, before the viewport's regions), its action goes through the door's
 * queue and runs as a Blender operator in the frame's context, and the redraw follows Blender's
 * own notification path.
 *
 * The control runs Blender's own "Frame All" (`VIEW3D_OT_view_all`): no operator of its own is
 * invented. UIKit, Metal and the kit's views are not ported; this is drawn and served with
 * Blender's technologies only (see the 2.3 audit).
 */

#include <cstring>

#include "BLF_api.hh"
#include "BLT_translation.hh"
#include "BLI_rect.hh"
#include "BKE_context.hh"
#include "BKE_screen.hh"
#include "DNA_screen_types.h"
#include "DNA_windowmanager_types.h"
#include "ED_screen.hh"
#include "GPU_immediate.hh"
#include "GPU_shader.hh"
#include "WM_api.hh"
#include "WM_types.hh"
#include "wm_event_types.hh"
#include "ED_sharit_chrome.hh"
#include "ED_sharit_frame.hh"
#include "sharit_door.hh"
#include "sharit_internal.hh"

namespace blender::ed::sharit {

/* The frame's own pixel scale: nothing native sets it on Android, so sharit_screen_frame.cc's
 * 2.0 default is what the frame's geometry runs on. The control's geometry, in the frame's
 * points — a card at the bottom right, away from the navigation gizmo (bottom left) and the 3D
 * view's header (top), sized as a touch target. */
static constexpr float kPixelsPerPoint = 2.0f;
static constexpr float kMarginPt = 16.0f;
static constexpr float kWidthPt = 72.0f;
static constexpr float kHeightPt = 44.0f;
static constexpr float kBorderPx = 2.0f;
static constexpr float kTextPt = 15.0f;

/* The kit theme's surfaces and accent (SKTheme.m of -=S-=-): the card, the border, and the lit
 * yellow of a selected menu row — read from Blender's own tool-icon data (255, 176, 43), "the
 * one place to change it". */
static constexpr float kCardColor[4] = {0x1c / 255.0f, 0x1c / 255.0f, 0x1e / 255.0f, 1.0f};
static constexpr float kBorderColor[4] = {0x2c / 255.0f, 0x2c / 255.0f, 0x2c / 255.0f, 1.0f};
static constexpr float kAccentColor[4] = {255 / 255.0f, 176 / 255.0f, 43 / 255.0f, 1.0f};
static constexpr float kTextColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
static constexpr float kAccentTextColor[4] = {0x1c / 255.0f, 0x1c / 255.0f, 0x1e / 255.0f, 1.0f};

/** Whether the control is held down now: set by the events below, drawn here. */
static bool g_pressed = false;

/** The control's rectangle, in the window's pixels (bottom right). */
static rcti chrome_control_rect(const wmWindow *win)
{
  const int margin = int(kMarginPt * kPixelsPerPoint);
  const int width = int(kWidthPt * kPixelsPerPoint);
  const int height = int(kHeightPt * kPixelsPerPoint);
  const int win_w = WM_window_native_pixel_x(win);
  const int win_h = WM_window_native_pixel_y(win);
  return rcti{win_w - margin - width, win_w - margin, win_h - margin - height, win_h - margin};
}

void chrome_draw(wmWindow *win)
{
  /* Classic keeps Blender's own interface: nothing of the chrome is drawn. */
  if (!frame_active() || win == nullptr) {
    return;
  }
  bScreen *screen = WM_window_get_active_screen(win);
  if (screen == nullptr) {
    return;
  }
  const rcti rect = chrome_control_rect(win);

  /* The border first, then the card inside it — the lit yellow while held. The same immediate
   * mode the frame's gap fill runs with (frame_draw_gaps). */
  GPUVertFormat *format = immVertexFormat();
  const uint pos = GPU_vertformat_attr_add(
      format, "pos", blender::gpu::VertAttrType::SFLOAT_32_32);
  immBindBuiltinProgram(GPU_SHADER_3D_UNIFORM_COLOR);
  immUniformColor4fv(kBorderColor);
  immRectf(pos, float(rect.xmin), float(rect.ymin), float(rect.xmax + 1), float(rect.ymax + 1));
  immUniformColor4fv(g_pressed ? kAccentColor : kCardColor);
  immRectf(pos,
           float(rect.xmin + kBorderPx),
           float(rect.ymin + kBorderPx),
           float(rect.xmax + 1 - kBorderPx),
           float(rect.ymax + 1 - kBorderPx));
  immUnbindProgram();

  /* The label: Blender's own font, as the 3D view's own readouts are drawn (view3d_draw.cc). */
  const char *label = IFACE_("Frame All");
  const size_t label_len = strlen(label);
  const int fontid = BLF_default();
  const float text_size = kTextPt * kPixelsPerPoint;
  BLF_size(fontid, text_size);
  BLF_color4fv(fontid, g_pressed ? kAccentTextColor : kTextColor);
  const float text_w = BLF_width(fontid, label, label_len);
  BLF_draw_default(rect.xmin + (BLI_rcti_size_x(&rect) - text_w) * 0.5f,
                   rect.ymin + (BLI_rcti_size_y(&rect) - text_size) * 0.5f,
                   0.0f,
                   label,
                   label_len);
}

/** Redraws the frame's main area — the editor the control floats over — so the pressed state
 * shows at once, whatever the context happened to hold. */
static void chrome_tag_redraw(wmWindow *win)
{
  bScreen *screen = WM_window_get_active_screen(win);
  ScrArea *area = screen != nullptr ? frame_main_area(screen) : nullptr;
  if (area != nullptr) {
    ED_area_tag_redraw(area);
  }
}

/** The control's action, through the door's queue: the tap never touches Blender directly —
 * `drain` runs it with the frame's main editor in context, as the origin's controls do. */
static void chrome_request_action(wmWindow *win)
{
  bScreen *screen = WM_window_get_active_screen(win);
  ScrArea *area = screen != nullptr ? frame_main_area(screen) : nullptr;
  ARegion *region = area != nullptr ? BKE_area_find_region_type(area, RGN_TYPE_WINDOW) : nullptr;
  const door::Where where = door::Where::given(win, area, region);
  trace("chrome: Frame All requested");
  door::run(where, [](bContext *C) {
    WM_operator_name_call(
        C, "VIEW3D_OT_view_all", wm::OpCallContext::ExecDefault, nullptr, nullptr);
  }, nullptr);
}

bool chrome_handle_event(wmWindow *win, wmEvent *event)
{
  if (!frame_active()) {
    /* Touch turned off mid-interaction (a style switch, a file load): drop any held state at
     * once, so the control is not drawn pressed and moves are not swallowed when Touch comes
     * back. Events keep their normal route in Classic. */
    g_pressed = false;
    return false;
  }
  if (win == nullptr || event == nullptr) {
    return false;
  }
  const rcti rect = chrome_control_rect(win);
  const bool inside = BLI_rcti_isect_pt_v(&rect, event->xy);

  switch (event->type) {
    case LEFTMOUSE:
      if (event->val == KM_PRESS) {
        if (g_pressed) {
          /* A press arrived while one was held: the earlier release never came (a file load,
           * a window close). Start over with this one. */
          g_pressed = false;
        }
        if (!inside) {
          return false;
        }
        g_pressed = true;
        chrome_tag_redraw(win);
        return true;
      }
      if (event->val == KM_RELEASE) {
        if (!g_pressed) {
          return false; /* Not this control's press: the viewport's own click. */
        }
        g_pressed = false;
        chrome_tag_redraw(win);
        if (inside) {
          chrome_request_action(win);
        }
        return true;
      }
      return false;
    case MOUSEMOVE:
      /* While the control is held, the drag stays on it: the viewport does not orbit under it. */
      return g_pressed;
    default:
      /* Keys, the other buttons and the touch gestures (long-press RMB, two-finger taps,
       * navigation) are not the chrome's: they keep their normal route untouched. */
      return false;
  }
}

}  // namespace blender::ed::sharit