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

#include "sharit_door.hh"

namespace blender {
struct ARegion;
struct bContext;
struct bScreen;
struct Scene;
struct ScrArea;
struct View3D;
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

}  // namespace blender::ed::sharit