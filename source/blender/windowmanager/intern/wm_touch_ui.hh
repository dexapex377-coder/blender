/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup wm
 *
 * Touch UI: top bar and floating header groups over the main 3D Viewport,
 * ported from SHARiT Classic Touch. Uses Blender's own UI drawing and
 * operator system; no UIKit, Metal, or Objective-C++.
 */

#pragma once

namespace blender {
struct bContext;
struct wmWindow;
struct ARegion;
struct ScrArea;
}  // namespace blender

namespace blender::wm::touch {

/** True when the Touch interface style is active. */
bool is_active();

/** Draw the top bar (New, Open, Save, Import/Export, workspace, Scene,
 * Render, Help, Preferences) and floating header groups over the main 3D
 * Viewport. Called from wm_draw_window_onscreen. */
void touch_ui_draw(bContext *C, wmWindow *win);

/** Handle a click on the touch UI (top bar or floating groups).
 * Returns true if a button was hit and handled. */
bool touch_ui_click(bContext *C, const int xy[2]);

/** Invoke a Blender operator by idname in the given context. */
void touch_invoke_operator(bContext *C, const char *opname);

/** Draw the Puck (Shift/Ctrl/Alt + Quick Menu + stick + L1/L2). */
void touch_puck_draw(bContext *C, wmWindow *win);

/** Handle Puck input. Returns true if the Puck consumed the event. */
bool touch_puck_event(bContext *C, wmWindow *win, const int xy[2], bool down);

/** Draw the dock (Outliner + Properties) glass container. */
void touch_dock_draw(bContext *C, wmWindow *win);

/** Draw the drawer (Timeline or other editor) at the bottom. */
void touch_drawer_draw(bContext *C, wmWindow *win);

}  // namespace blender::wm::touch