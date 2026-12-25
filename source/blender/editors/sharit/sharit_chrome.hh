/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Classic Touch chrome's shared machinery (Android port of -=S-=-, where it lives in
 * `sharit_touch_layout.mm` and `sharit_touch_layout_private.hh`): the main 3D view's place and
 * context, operators and property edits queued through the door, and Blender's own menus and
 * popovers opened from native controls. The chrome's sectors — the top row and the floating groups
 * of `sharit_touch_layout.mm` first, then the dock, the drawer and the puck — build every control
 * on these. The origin's UIKit views, its responder chain and its popup anchoring have no Android
 * counterpart: Blender's own popovers open at the pointer, and a tap has just put the pointer on
 * the control.
 */

#pragma once

#include <functional>
#include <string>
#include <vector>

#include "sharit_door.hh"

namespace blender {
struct ARegion;
struct bContext;
struct bScreen;
struct Scene;
struct ScrArea;
struct View3D;
struct wmEvent;
struct wmWindow;
}  // namespace blender

namespace blender::ed::sharit {

/** A property of the 3D view's data, by RNA path from one of its roots. `ObjectData`: the
 * active object's data (a mesh's `use_mirror_x`). */
enum class Root { Scene, ToolSettings, View3D, ObjectData };

/** The main 3D view's place: the first window, its screen, the frame's main area, and — while
 * that is a 3D view — its main region and its data, plus the window's active scene. */
struct MainView {
  wmWindow *win = nullptr;
  bScreen *screen = nullptr;
  ScrArea *area = nullptr;
  ARegion *region = nullptr;
  View3D *v3d = nullptr;
  Scene *scene = nullptr;
};

/** The main view now: the frame's main area (`ED_sharit_frame.hh`), and its window's screen,
 * scene and — while the area is a 3D view — its main region and data. */
MainView main_view(bContext *C);

/** Runs `fn` with Blender's context in the main 3D view (as its header's buttons have). */
void in_main_view(bContext *C, const std::function<void(const MainView &)> &fn);

/** A string in quotes, as an operator's settings take it (`door::OpSettings`). */
std::string quoted(const std::string &text);

/** Queues an operator in the main 3D view, with its settings (`door::OpSettings`: a string or
 * an enum's identifier in quotes, see #quoted). `invoke`: as a button starts it, else run at
 * once. Runs in the next main-loop tick, through the door. */
void queue_operator(const char *idname, const door::OpSettings &props, const bool invoke = false);

/** Sets an enum or boolean of the 3D view's data, as its header button does. Runs in the next
 * main-loop tick, through the door. */
void queue_set(Root root, const std::string &path, const int value, const bool is_bool);

/** Opens one of Blender's own menus (a `TOPBAR_MT_...`-style identifier), as Blender draws it. */
void open_menu(const char *name);

/** Opens one of Blender's own header popovers (`VIEW3D_PT_...`), kept open. */
void open_popover(const char *name);

/** A list of named choices as one of Blender's own popups: each item runs `pick` with its name
 * once chosen (after the popup closed). The chrome's two lists that are not Blender's own menus
 * — the workspace's and the scene's — open through it. */
void popup_list(bContext *C,
                std::vector<std::string> names,
                int icon_id,
                std::function<void(const std::string &name)> pick);

/* --- The chrome's tick and its sectors --- */

/** The chrome's part of the main loop: publishes the chrome's extents to the frame and redraws
 * when a label's state changed (the file's name, the workspace). Runs from `main_loop_tick`. */
void chrome_tick(bContext *C);

/** The top row (the General Mode chrome's first sector, from `sharit_touch_layout.mm`): drawn by
 * `chrome_draw`, served by `chrome_handle_event`, reset when Touch turns off. */
void toprow_draw(wmWindow *win);
bool toprow_handle_event(wmWindow *win, wmEvent *event);
void toprow_reset();

/** The top row's height in points: what the frame's chrome reserves at the window's top. */
float toprow_height_pt();

/** The safe area's top inset in points (RC-3): the distance from the window's physical top down
 * to the safe area's top edge, in the chrome's points. The frame reserves it above the row, so
 * the editors below start under the system bars and the cutout too. */
float toprow_safe_top_pt(const wmWindow *win);

}  // namespace blender::ed::sharit