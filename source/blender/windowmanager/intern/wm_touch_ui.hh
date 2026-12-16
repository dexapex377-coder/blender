/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup wm
 *
 * Touch UI drawing: top bar and floating header groups.
 */

#pragma once

namespace blender {
struct bContext;
struct wmWindow;
}  // namespace blender

namespace blender::wm::touch {

/** Draw top bar + floating header groups over the main window's on-screen buffer. */
void touch_ui_draw(bContext *C, wmWindow *win);

/** Handle a click on the touch UI. Returns true if a button was hit. */
bool touch_ui_click(bContext *C, const int xy[2]);

}  // namespace blender::wm::touch