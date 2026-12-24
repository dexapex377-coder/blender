/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup editors
 *
 * Classic Touch's chrome host (Android port of -=S-=-): the draw and event entry points of the
 * Touch chrome over the viewport, drawn with Blender's own GPU immediate mode and served by
 * Blender's own WindowManager event dispatch — no UIKit, no parallel UI engine. The General Mode
 * sectors (top row, floating groups, dock, drawer, puck) plug into these two entry points as they
 * are ported; the circuit they all run on — draw, hit-test, queue, run, redraw — was validated by
 * the 2.3.A1 prototype, whose single test control has since been removed.
 */

#pragma once

namespace blender {
struct wmWindow;
struct wmEvent;
}  // namespace blender

namespace blender::ed::sharit {

/** Draws the Touch chrome over the window's editors. From `ED_screen_draw_edges`' hook, after
 * the frame's gap fill; nothing is drawn unless the Touch style is on (Classic keeps Blender's
 * own interface untouched). */
void chrome_draw(wmWindow *win);

/** Offers `event` to the chrome's controls, from `wm_event_do_handlers` after the modal handlers
 * ran (so popups, menus and modal operators keep their priority) and before the region, area and
 * window handlers (so a tap on a control reaches the control, not the viewport's navigation).
 * Returns true when the chrome consumed the event — WM then keeps the later stages from it.
 * Events outside the chrome's controls are returned untouched, and no gesture algorithm is
 * altered. */
bool chrome_handle_event(wmWindow *win, wmEvent *event);

}  // namespace blender::ed::sharit