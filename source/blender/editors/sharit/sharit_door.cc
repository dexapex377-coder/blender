/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The door (see `sharit_door.hh`): the queue of native controls' actions, the main context, and
 * the only code of the native interface that sets the context's window, area and region.
 */

#include <cmath>
#include <cstdlib>
#include <utility>
#include <vector>

#include "DNA_screen_types.h"
#include "DNA_space_types.h"
#include "DNA_windowmanager_types.h"

#include "BLI_assert.hh"
#include "BLI_listbase_iterator.hh"

#include "BKE_context.hh"
#include "BKE_screen.hh"

#include "ED_sharit_frame.hh"
#include "ED_undo.hh"

#include "RNA_access.hh"

#include "WM_api.hh"

#include "sharit_door.hh"
#include "sharit_internal.hh"

namespace blender::ed::sharit::door {

/* -------------------------------------------------------------------- */
/** \name Where
 * \{ */

Where Where::window()
{
  return Where();
}

Where Where::editor(const short spacetype, const Role role, const short regiontype)
{
  Where where;
  where.kind = Kind::Editor;
  where.spacetype = spacetype;
  where.role = role;
  where.regiontype = regiontype != 0 ? regiontype : short(RGN_TYPE_WINDOW);
  return where;
}

Where Where::main_view(const short spacetype)
{
  return editor(spacetype, Role::Main, RGN_TYPE_WINDOW);
}

Where Where::popup()
{
  Where where;
  where.kind = Kind::Popup;
  return where;
}

Where Where::last_operator()
{
  Where where;
  where.kind = Kind::LastOperator;
  return where;
}

Where Where::current()
{
  Where where;
  where.kind = Kind::Current;
  return where;
}

Where Where::with_tool_start() const
{
  Where where = *this;
  where.tool_start = true;
  return where;
}

Where Where::at(const keys::Place &place)
{
  Where where;
  where.kind = Kind::Place;
  where.place = place;
  return where;
}

Where Where::region_of(wmWindow *win, ScrArea *area, ARegion *region)
{
  Where where;
  where.kind = Kind::Region;
  where.win = win;
  where.area = area;
  where.region = region;
  return where;
}

Where Where::given(wmWindow *win, ScrArea *area, ARegion *region, ARegion *region_popup)
{
  Where where;
  where.kind = Kind::Given;
  where.win = win;
  where.area = area;
  where.region = region;
  where.region_popup = region_popup;
  return where;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Resolve
 * \{ */

static std::function<bool(Target &)> &popup_resolver()
{
  static std::function<bool(Target &)> resolver;
  return resolver;
}

void popup_resolver_set(std::function<bool(Target &r_target)> resolver)
{
  popup_resolver() = std::move(resolver);
}

static wmWindow *main_window(bContext *C)
{
  wmWindowManager *wm = CTX_wm_manager(C);
  return wm ? static_cast<wmWindow *>(wm->windows.first()) : nullptr;
}

static bool window_alive(bContext *C, const wmWindow *window)
{
  if (wmWindowManager *wm = CTX_wm_manager(C)) {
    for (wmWindow &win : wm->windows) {
      if (&win == window) {
        return true;
      }
    }
  }
  return false;
}

static ScrArea *editor_area(bScreen *screen, const short spacetype, const Role role)
{
  const auto fits = [&](ScrArea *area) {
    return area != nullptr && (spacetype == SPACE_EMPTY || area->spacetype == spacetype);
  };
  if (ELEM(role, Role::Main, Role::Any)) {
    if (ScrArea *area = frame_main_area(screen); fits(area)) {
      return area;
    }
  }
  if (ELEM(role, Role::Drawer, Role::Any)) {
    if (ScrArea *area = frame_drawer_area(screen, nullptr); fits(area)) {
      return area;
    }
  }
  if (ELEM(role, Role::Dock, Role::Any) && spacetype != SPACE_EMPTY) {
    if (ScrArea *area = frame_dock_area(spacetype, nullptr); fits(area)) {
      return area;
    }
  }
  if (role == Role::Any) {
    for (ScrArea &area : screen->areabase) {
      if (fits(&area)) {
        return &area;
      }
    }
  }
  return nullptr;
}

std::optional<Target> resolve(bContext *C, const Where &where)
{
  Target target;
  switch (where.kind) {
    case Where::Kind::Current: {
      target.keep = true;
      return target;
    }
    case Where::Kind::Window: {
      /* (As Blender's own handlers would give it: the window, its screen, no area. With no
       * window manager yet the action still runs, in the context as it is.) */
      if (CTX_wm_window(C) != nullptr) {
        target.keep = true;
        return target;
      }
      target.win = main_window(C);
      target.keep = target.win == nullptr;
      return target;
    }
    case Where::Kind::Editor: {
      target.win = main_window(C);
      bScreen *screen = target.win ? WM_window_get_active_screen(target.win) : nullptr;
      target.area = screen ? editor_area(screen, where.spacetype, where.role) : nullptr;
      target.region = target.area ? BKE_area_find_region_type(target.area, where.regiontype) :
                                    nullptr;
      if (target.region == nullptr) {
        return std::nullopt;
      }
      return target;
    }
    case Where::Kind::Popup: {
      if (!popup_resolver() || !popup_resolver()(target)) {
        return std::nullopt;
      }
      return target;
    }
    case Where::Kind::LastOperator: {
      target.win = CTX_wm_window(C);
      if (target.win == nullptr) {
        target.win = main_window(C);
      }
      bScreen *screen = target.win ? WM_window_get_active_screen(target.win) : nullptr;
      if (screen == nullptr) {
        return std::nullopt;
      }
      /* (Blender shows the panel in one area, the operator's, and marks the others' hidden: that
       * one first; an area that only keeps an old, hidden one after it.) */
      for (const bool shown_only : {true, false}) {
        for (ScrArea &area : screen->areabase) {
          const ARegion *hud = BKE_area_find_region_type(&area, RGN_TYPE_HUD);
          if (hud && (!shown_only || !(hud->flag & RGN_FLAG_HIDDEN))) {
            target.area = &area;
            break;
          }
        }
        if (target.area) {
          break;
        }
      }
      if (target.area == nullptr) {
        target.area = BKE_screen_find_big_area(screen, SPACE_VIEW3D, 0);
      }
      if (target.area) {
        target.region = BKE_area_find_region_type(target.area, RGN_TYPE_WINDOW);
      }
      return target;
    }
    case Where::Kind::Place: {
      const std::optional<keys::PlaceFound> found = where.place.resolve(C);
      if (!found) {
        return std::nullopt;
      }
      target.win = found->win;
      target.area = found->area;
      target.region = found->region;
      return target;
    }
    case Where::Kind::Region: {
      if (where.win == nullptr || !window_alive(C, where.win)) {
        return std::nullopt;
      }
      bScreen *screen = WM_window_get_active_screen(where.win);
      if (screen == nullptr) {
        return std::nullopt;
      }
      for (ScrArea &area : screen->areabase) {
        if (&area != where.area) {
          continue;
        }
        for (ARegion &region : area.regionbase) {
          if (&region == where.region) {
            target.win = where.win;
            target.area = &area;
            target.region = &region;
            return target;
          }
        }
      }
      return std::nullopt;
    }
    case Where::Kind::Given: {
      target.win = where.win;
      target.area = where.area;
      target.region = where.region;
      target.region_popup = where.region_popup;
      return target;
    }
  }
  return std::nullopt;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Scope
 * \{ */

static void context_apply(bContext *C, const Target &target)
{
  if (target.keep) {
    return;
  }
  CTX_wm_window_set(C, target.win);
  CTX_wm_area_set(C, target.area);
  CTX_wm_region_set(C, target.region);
  if (target.region_popup != nullptr) {
    CTX_wm_region_popup_set(C, target.region_popup);
  }
}

Scope::Scope(bContext *C)
    : C_(C),
      prev_win_(CTX_wm_window(C)),
      prev_area_(CTX_wm_area(C)),
      prev_region_(CTX_wm_region(C)),
      prev_region_popup_(CTX_wm_region_popup(C))
{
  target_.keep = true;
}

Scope::Scope(bContext *C, const Where &where) : Scope(C)
{
  if (const std::optional<Target> found = resolve(C, where)) {
    target_ = *found;
    context_apply(C, target_);
  }
  else {
    ok_ = false;
  }
}

Scope::~Scope()
{
  /* (Windows may have been freed inside the scope: a file load. Only the window manager's own
   * are put back.) */
  const bool prev_alive = prev_win_ == nullptr || window_alive(C_, prev_win_);
  CTX_wm_window_set(C_, prev_alive ? prev_win_ : nullptr);
  CTX_wm_area_set(C_, prev_alive ? prev_area_ : nullptr);
  CTX_wm_region_set(C_, prev_alive ? prev_region_ : nullptr);
  if (target_.region_popup != nullptr) {
    CTX_wm_region_popup_set(C_, prev_alive ? prev_region_popup_ : nullptr);
  }
}

bool enter(bContext *C, const Where &where)
{
  const std::optional<Target> found = resolve(C, where);
  if (!found) {
    return false;
  }
  context_apply(C, *found);
  return true;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name A Tool's Start
 * \{ */

static std::function<void(bContext *)> &tool_start_hook()
{
  static std::function<void(bContext *)> hook;
  return hook;
}

void tool_start_hook_set(std::function<void(bContext *)> hook)
{
  tool_start_hook() = std::move(hook);
}

void tool_start(bContext *C)
{
  if (tool_start_hook()) {
    tool_start_hook()(C);
  }
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name The Main Context
 * \{ */

static bContext *g_C = nullptr;

bContext *context()
{
  return g_C;
}

void context_set(bContext *C)
{
  g_C = C;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Run and Drain
 *
 * The queue of native controls' actions (Paso 2.2C, the origin's "Run and Read" section of
 * `sharit_door.mm`): controls never touch Blender directly — they enqueue, and the main loop's
 * tick runs them (`main_loop_tick` → #drain). The origin's `read`, `inside`, `undo_push` and
 * `operator_call` are not ported yet: their consumers (the native views) come in a later phase.
 * (The origin's `GHOST_iosPerfWake()` calls are not ported either: the Android main loop polls
 * (~5 ms), so a queued action is picked up by the next iteration without a wake.)
 * \{ */

struct Action {
  Where where;
  const void *coalesce_key = nullptr; /* Same key: the newer action replaces the older one. */
  std::function<void(bContext *)> run;
  /** #data_generation when it was asked: an action holds pointers into Blender's data as it was
   * then (a row's binding), and after an undo, a redo or a file load those may be freed. Such an
   * action is dropped, not run (11-29, a crash: a name still being typed when the file was
   * loaded again; ending the entry wrote through the old file's pointers). */
  uint64_t generation = 0;
};

static std::vector<Action> g_queue;
static int g_inside = 0;

void run(const Where &where, std::function<void(bContext *)> action, const void *coalesce_key)
{
  const uint64_t generation = data_generation();
  if (coalesce_key) {
    for (Action &queued : g_queue) {
      if (queued.coalesce_key == coalesce_key) {
        queued.where = where;
        queued.run = std::move(action);
        queued.generation = generation;
        return;
      }
    }
  }
  g_queue.push_back({where, coalesce_key, std::move(action), generation});
}

bool pending()
{
  return !g_queue.empty();
}

static std::function<void(const void *, const char *)> &drop_hook()
{
  static std::function<void(const void *, const char *)> hook;
  return hook;
}

void drop_hook_set(std::function<void(const void *coalesce_key, const char *why)> hook)
{
  drop_hook() = std::move(hook);
}

void drain(bContext *C)
{
  if (g_queue.empty()) {
    return;
  }
  /* (An action may ask for another: that one waits for the next tick.) */
  std::vector<Action> queue = std::move(g_queue);
  g_queue.clear();
  for (Action &action : queue) {
    const Scope scope(C, action.where);
    if (!scope.ok()) {
      trace("door: an action dropped, its place is gone (kind %d)", int(action.where.kind));
      if (drop_hook()) {
        drop_hook()(action.coalesce_key, "its editor or region is gone");
      }
      continue;
    }
    if (action.generation != data_generation()) {
      trace("door: an action dropped, Blender's data was replaced since it was asked");
      if (drop_hook()) {
        drop_hook()(action.coalesce_key, "an undo, redo or file load came after it was asked");
      }
      continue;
    }
    if (action.where.tool_start) {
      tool_start(C);
    }
    g_inside++;
    action.run(C);
    g_inside--;
  }
  /* The actions' notifiers redraw the regions, which refreshes the native views. */
}

bool read(const Where &where, FunctionRef<void(bContext *)> fn)
{
  bContext *C = g_C;
  if (C == nullptr) {
    return false;
  }
  const Scope scope(C, where);
  if (!scope.ok()) {
    return false;
  }
  fn(C);
  return true;
}

bool inside()
{
  return g_inside > 0;
}

void undo_push(bContext *C, const char *name)
{
  BLI_assert(inside());
  ED_undo_push(C, name);
}

static void settings_fill(bContext *C, PointerRNA &ptr, const OpSettings &settings);
static void collections_fill(PointerRNA &ptr, const OpCollections &collections);

wmOperatorStatus operator_call(bContext *C,
                               wmOperatorType *ot,
                               const bool invoke,
                               const OpSettings &settings,
                               const OpCollections &collections)
{
  return operator_call(
      C,
      ot,
      invoke ? wm::OpCallContext::InvokeDefault : wm::OpCallContext::ExecDefault,
      [&](PointerRNA &ptr) {
        settings_fill(C, ptr, settings);
        collections_fill(ptr, collections);
      });
}

/** One item's property from its numbers; a name the item has not, a kind not listed, or an array
 * of another length is skipped. */
static void item_property_fill(
    PointerRNA &item, const char *name, const std::vector<float> &values)
{
  PropertyRNA *prop = RNA_struct_find_property(&item, name);
  if (prop == nullptr || values.empty()) {
    return;
  }
  const bool is_array = RNA_property_array_check(prop);
  const int length = is_array ? RNA_property_array_length(&item, prop) : 1;
  if (int(values.size()) != length) {
    return;
  }
  switch (RNA_property_type(prop)) {
    case PROP_BOOLEAN:
      if (is_array) {
        for (int i = 0; i < length; i++) {
          RNA_property_boolean_set_index(&item, prop, i, values[i] != 0.0f);
        }
      }
      else {
        RNA_property_boolean_set(&item, prop, values[0] != 0.0f);
      }
      break;
    case PROP_INT:
      if (is_array) {
        for (int i = 0; i < length; i++) {
          RNA_property_int_set_index(&item, prop, i, int(std::lround(values[i])));
        }
      }
      else {
        RNA_property_int_set(&item, prop, int(std::lround(values[0])));
      }
      break;
    case PROP_FLOAT:
      if (is_array) {
        RNA_property_float_set_array(&item, prop, values.data());
      }
      else {
        RNA_property_float_set(&item, prop, values[0]);
      }
      break;
    default:
      break;
  }
}

static void collections_fill(PointerRNA &ptr, const OpCollections &collections)
{
  for (const auto &[name, items] : collections) {
    PropertyRNA *prop = RNA_struct_find_property(&ptr, name.c_str());
    if (prop == nullptr || RNA_property_type(prop) != PROP_COLLECTION) {
      continue;
    }
    for (const OpItem &values : items) {
      PointerRNA item;
      RNA_property_collection_add(&ptr, prop, &item);
      for (const auto &[item_name, numbers] : values) {
        item_property_fill(item, item_name.c_str(), numbers);
      }
    }
  }
}

static void settings_fill(bContext *C, PointerRNA &ptr, const OpSettings &settings)
{
  for (const auto &[name, value] : settings) {
    PropertyRNA *prop = RNA_struct_find_property(&ptr, name.c_str());
    if (prop == nullptr) {
      continue;
    }
    /* (Without the quotes of a string or an identifier.) */
    const std::string text = (value.size() >= 2 && (value.front() == '\'' || value.front() == '"'))
                                 ? value.substr(1, value.size() - 2)
                                 : value;
    switch (RNA_property_type(prop)) {
      case PROP_BOOLEAN:
        RNA_property_boolean_set(&ptr, prop, value == "True");
        break;
      case PROP_INT:
        RNA_property_int_set(&ptr, prop, std::atoi(value.c_str()));
        break;
      case PROP_FLOAT:
        RNA_property_float_set(&ptr, prop, float(std::atof(value.c_str())));
        break;
      case PROP_ENUM:
        RNA_enum_set_identifier(C, &ptr, name.c_str(), text.c_str());
        break;
      case PROP_STRING:
        RNA_property_string_set(&ptr, prop, text.c_str());
        break;
      default:
        break;
    }
  }
}

wmOperatorStatus operator_call(bContext *C,
                               wmOperatorType *ot,
                               const wm::OpCallContext context,
                               const FunctionRef<void(PointerRNA &)> fill)
{
  BLI_assert(inside());
  if (ot == nullptr) {
    return OPERATOR_CANCELLED;
  }
  PointerRNA ptr = WM_operator_properties_create_ptr(ot);
  if (fill) {
    fill(ptr);
  }
  const wmOperatorStatus status = WM_operator_name_call_ptr(C, ot, context, &ptr, nullptr);
  WM_operator_properties_free(&ptr);
  return status;
}

/** \} */

}  // namespace blender::ed::sharit::door
