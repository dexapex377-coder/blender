/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Classic Touch's chrome (Android port of -=S-=-, where `sharit_touch_layout.mm` holds it): the
 * host the frame's hooks call — `chrome_draw` from `ED_screen_draw_edges` (after the frame's gap
 * fill) and `chrome_handle_event` from `wm_event_do_handlers` (after the modal handlers, before
 * the region, area and window handlers) — and the shared machinery every sector's controls run
 * on: the main 3D view's place and context, operators and property edits queued through the door,
 * and Blender's own menus and popovers opened from native controls.
 *
 * The circuit was validated by the 2.3.A1 prototype (Blender's GPU immediate mode draws,
 * WindowManager's own event dispatch serves, the door's queue runs actions); that prototype's
 * single test control has been removed, and the General Mode sectors — the top row and the
 * floating groups first, then the dock, the drawer and the puck — plug into the two entry points
 * as they are ported.
 */

#include <functional>
#include <string>

#include "BLI_listbase_iterator.hh"
#include "BKE_context.hh"
#include "BKE_layer.hh"
#include "BKE_screen.hh"
#include "DNA_object_types.h"
#include "DNA_scene_types.h"
#include "DNA_screen_types.h"
#include "DNA_space_types.h"
#include "DNA_windowmanager_types.h"
#include "ED_screen.hh"
#include "ED_sharit_frame.hh"
#include "RNA_access.hh"
#include "RNA_path.hh"
#include "RNA_prototypes.hh"
#include "WM_api.hh"
#include "ED_sharit_chrome.hh"
#include "sharit_chrome.hh"
#include "sharit_door.hh"
#include "sharit_panel_bind.hh"

namespace blender::ed::sharit {

/* -------------------------------------------------------------------- */
/** \name Blender's side: the main 3D view, its data, operators and menus
 * \{ */

MainView main_view(bContext *C)
{
  MainView mv;
  wmWindowManager *wm = CTX_wm_manager(C);
  mv.win = wm ? static_cast<wmWindow *>(wm->windows.first()) : nullptr;
  mv.screen = mv.win ? WM_window_get_active_screen(mv.win) : nullptr;
  mv.area = mv.screen ? frame_main_area(mv.screen) : nullptr;
  if (mv.area && mv.area->spacetype == SPACE_VIEW3D) {
    mv.region = BKE_area_find_region_type(mv.area, RGN_TYPE_WINDOW);
    mv.v3d = reinterpret_cast<View3D *>(mv.area->spacedata.first());
  }
  mv.scene = mv.win ? WM_window_get_active_scene(mv.win) : nullptr;
  return mv;
}

/** Runs `fn` with Blender's context in the main 3D view (as its header's buttons have). */
void in_main_view(bContext *C, const std::function<void(const MainView &)> &fn)
{
  const MainView mv = main_view(C);
  if (!mv.win || !mv.area || !mv.region) {
    return;
  }
  /* (The door's name for the same place: the main editor while it is a 3D view.) */
  const door::Scope scope(C, door::Where::main_view(SPACE_VIEW3D));
  if (!scope.ok()) {
    return;
  }
  fn(mv);
}

/** A string in quotes, as an operator's settings take it (`door::OpSettings`). */
std::string quoted(const std::string &text)
{
  return "'" + text + "'";
}

/** A property of the main view's data, by RNA path from one of its roots. */
static Binding bind_path(const MainView &mv, const Root root, const char *path)
{
  Binding b;
  if (!mv.scene) {
    return b;
  }
  PointerRNA base;
  switch (root) {
    case Root::Scene:
      base = RNA_id_pointer_create(&mv.scene->id);
      break;
    case Root::ToolSettings:
      base = RNA_pointer_create_discrete(&mv.scene->id, RNA_ToolSettings, mv.scene->toolsettings);
      break;
    case Root::View3D:
      if (!mv.v3d) {
        return b;
      }
      base = RNA_pointer_create_discrete(&mv.screen->id, RNA_SpaceView3D, mv.v3d);
      break;
    case Root::ObjectData: {
      ViewLayer *view_layer = mv.win ? WM_window_get_active_view_layer(mv.win) : nullptr;
      if (view_layer == nullptr) {
        return b;
      }
      if (bContext *C = door::context()) {
        BKE_view_layer_synced_ensure(*CTX_data_main(C), mv.scene, view_layer);
      }
      Object *ob = BKE_view_layer_active_object_get(view_layer);
      if (ob == nullptr || ob->data == nullptr) {
        return b;
      }
      base = RNA_id_pointer_create(static_cast<ID *>(ob->data));
      break;
    }
  }
  PointerRNA r_ptr;
  PropertyRNA *r_prop = nullptr;
  int r_index = -1;
  if (RNA_path_resolve_property_full(&base, path, &r_ptr, &r_prop, &r_index) && r_prop) {
    b.ptr = r_ptr;
    b.prop = r_prop;
    b.index = r_index;
  }
  return b;
}

/** Queues an operator in the main 3D view, with its settings, through the door.
 *
 * (The origin re-anchors the popups its controls open to the tapped control, because UIKit
 * touches do not move Blender's pointer. Here the tap has just put the pointer on the control,
 * so Blender's own placement opens them from it; the origin's anchoring machinery has no Android
 * counterpart and is not ported.) */
void queue_operator(const char *idname, const door::OpSettings &props, const bool invoke)
{
  const std::string id = idname;
  door::run(door::Where::window(), [id, props, invoke](bContext *C) {
    in_main_view(C, [&](const MainView &mv) {
      wmOperatorType *ot = WM_operatortype_find(id.c_str(), true);
      if (ot == nullptr) {
        return;
      }
      /* (A button that starts a tool running on from the cursor: its start is prepared.) */
      if (ot->modal != nullptr) {
        door::tool_start(C);
      }
      door::operator_call(C, ot, invoke, props);
    });
  }, nullptr);
}

/** Sets an enum or boolean of the main view's data, as its header button does. */
void queue_set(Root root, const std::string &path, const int value, const bool is_bool)
{
  door::run(door::Where::window(), [root, path, value, is_bool](bContext *C) {
    in_main_view(C, [&](const MainView &mv) {
      const Binding b = bind_path(mv, root, path.c_str());
      if (!b.valid()) {
        return;
      }
      if (is_bool) {
        set_bool(C, b, -1, value != 0);
      }
      else {
        set_enum(C, b, value);
      }
      finish_edit(C, b, -1);
      ED_area_tag_redraw(mv.area);
    });
  }, nullptr);
}

void open_menu(const char *name)
{
  queue_operator("WM_OT_call_menu", {{"name", quoted(name)}});
}

void open_popover(const char *name)
{
  /* (The origin shows some of these as native kit popovers where it has them, and Blender's own
   * then; the Android port has no native panel views yet, so Blender's own open — faithful to the
   * origin's staged design.) */
  queue_operator("WM_OT_call_panel", {{"name", quoted(name)}, {"keep_open", "True"}});
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name The chrome's host: draw and events
 * \{ */

void chrome_draw(wmWindow *win)
{
  /* Classic keeps Blender's own interface: nothing of the chrome is drawn. */
  if (!frame_active() || win == nullptr) {
    return;
  }
  /* The sectors draw here as they are ported, over the window's editors. */
}

bool chrome_handle_event(wmWindow *win, wmEvent *event)
{
  /* Classic keeps Blender's own event routing. Turning Touch off mid-interaction must also drop
   * any state a sector holds (a press, an open menu's bookkeeping), so the gate comes first and
   * the sectors' own held state is cleared with it. */
  if (!frame_active()) {
    return false;
  }
  if (win == nullptr || event == nullptr) {
    return false;
  }
  /* The sectors hit-test and consume here as they are ported; an event no sector claims returns
   * false and keeps its normal route to the viewport, gestures untouched. */
  return false;
}

/** \} */

}  // namespace blender::ed::sharit