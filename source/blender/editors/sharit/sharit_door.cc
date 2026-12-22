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

}  // namespace blender::ed::sharit::door
