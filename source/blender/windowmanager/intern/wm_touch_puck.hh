/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup wm
 *
 * Touch UI Puck: circular control with Shift/Ctrl/Alt/Quick Menu keys,
 * center handle, and on-screen stick with L1/L2.
 * Ported from SHARiT SKPuck/SKPuckControls. Uses Blender's own UI drawing;
 * no UIKit, Metal, or Objective-C++.
 */

#pragma once

namespace blender {
struct bContext;
struct wmWindow;
}  // namespace blender

namespace blender::wm::touch {

/** Draw the Puck over the main 3D Viewport. */
void touch_puck_draw(bContext *C, wmWindow *win);

/** Handle Puck input (click/drag).
 * Returns true if the Puck consumed the event. */
bool touch_puck_event(bContext *C, wmWindow *win, const int xy[2], bool down);

/** Toggle Puck visibility. */
void touch_puck_toggle(bContext *C, wmWindow *win);

/** Whether the Puck is currently visible. */
bool touch_puck_is_visible();

}  // namespace blender::wm::touch