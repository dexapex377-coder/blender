/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Names, not pointers (`sharit_keys.hh`).
 */

#include "DNA_ID.h"
#include "DNA_screen_types.h"
#include "DNA_userdef_types.h"
#include "DNA_windowmanager_types.h"

#include "BLI_listbase_iterator.hh"

#include "BKE_context.hh"
#include "BKE_global.hh"
#include "BKE_idtype.hh"
#include "BKE_lib_id.hh"
#include "BKE_main.hh"
#include "BKE_screen.hh"

#include "RNA_access.hh"
#include "RNA_path.hh"
#include "RNA_prototypes.hh"

#include "WM_api.hh"

#include "sharit_keys.hh"

namespace blender::ed::sharit::keys {

/* -------------------------------------------------------------------- */
/** \name Data
 * \{ */

static PointerRNA preferences_pointer()
{
  return RNA_pointer_create_discrete(nullptr, RNA_Preferences, &U);
}

Data Data::of_id(const ID *id)
{
  Data key;
  if (id != nullptr) {
    key.root = Root::ID;
    key.session_uid = id->session_uid;
    key.id_code = GS(id->name);
  }
  return key;
}

/** The path from the preferences to one of their own structs (View, Edit, Input...); nothing
 * for any other data. */
static std::optional<std::string> preferences_struct_path(const PointerRNA &ptr)
{
  PointerRNA prefs = preferences_pointer();
  if (ptr.data == prefs.data && ptr.type == prefs.type) {
    return std::string();
  }
  std::optional<std::string> found;
  RNA_STRUCT_BEGIN (&prefs, sub) {
    if (!found && RNA_property_type(sub) == PROP_POINTER) {
      const PointerRNA sub_ptr = RNA_property_pointer_get(&prefs, sub);
      if (sub_ptr.data == ptr.data && sub_ptr.type == ptr.type) {
        found = std::string(RNA_property_identifier(sub));
      }
    }
  }
  RNA_STRUCT_END;
  return found;
}

std::optional<Data> Data::of(const PointerRNA &ptr, PropertyRNA *prop, const int index)
{
  if (ptr.data == nullptr) {
    return std::nullopt;
  }
  Data key;
  key.is_property = prop != nullptr;
  key.index = prop != nullptr ? index : -1;
  if (ptr.owner_id == nullptr) {
    const std::optional<std::string> base = preferences_struct_path(ptr);
    if (!base) {
      return std::nullopt;
    }
    key.root = Root::Preferences;
    key.path = *base;
    if (prop != nullptr) {
      key.path += (key.path.empty() ? "" : ".") + std::string(RNA_property_identifier(prop));
    }
    return key;
  }
  key.root = Root::ID;
  if (ptr.owner_id->flag & ID_FLAG_EMBEDDED_DATA) {
    /* An embedded data-block (a material's or a world's node tree, a scene's master
     * collection) is in no list of Main, so its session UID finds nothing: the key names its
     * owner and the path through it (`node_tree.nodes[...]`), as Blender's own real-ID paths. */
    ID *real = nullptr;
    const std::optional<std::string> path =
        prop != nullptr ?
            RNA_path_from_real_ID_to_property_index(nullptr, &ptr, prop, 0, -1, &real) :
            RNA_path_from_real_ID_to_struct(nullptr, &ptr, &real);
    if (real == nullptr || !path || path->empty()) {
      return std::nullopt;
    }
    key.session_uid = real->session_uid;
    key.id_code = GS(real->name);
    key.path = *path;
    return key;
  }
  key.session_uid = ptr.owner_id->session_uid;
  key.id_code = GS(ptr.owner_id->name);
  if (prop != nullptr) {
    const std::optional<std::string> path = RNA_path_from_ID_to_property(&ptr, prop);
    if (!path || path->empty()) {
      return std::nullopt;
    }
    key.path = *path;
    return key;
  }
  if (ptr.data == ptr.owner_id && RNA_struct_is_ID(ptr.type)) {
    return key;
  }
  const std::optional<std::string> path = RNA_path_from_ID_to_struct(&ptr);
  if (!path || path->empty()) {
    return std::nullopt;
  }
  key.path = *path;
  return key;
}

ID *Data::id(Main *bmain) const
{
  if (root != Root::ID || bmain == nullptr) {
    return nullptr;
  }
  return BKE_libblock_find_session_uid(bmain, id_code, session_uid);
}

ID *IdCache::find(const short id_code, const uint32_t session_uid)
{
  for (const Entry &e : found_) {
    if (e.id_code == id_code && e.session_uid == session_uid) {
      return e.id;
    }
  }
  ID *id = bmain_ != nullptr ? BKE_libblock_find_session_uid(bmain_, id_code, session_uid) :
                               nullptr;
  found_.push_back({id_code, session_uid, id});
  return id;
}

std::optional<DataFound> Data::resolve(Main *bmain) const
{
  IdCache ids(bmain);
  return this->resolve(ids);
}

std::optional<DataFound> Data::resolve(IdCache &ids) const
{
  PointerRNA base;
  switch (root) {
    case Root::None:
      return std::nullopt;
    case Root::ID: {
      ID *found = ids.find(id_code, session_uid);
      if (found == nullptr) {
        return std::nullopt;
      }
      base = RNA_id_pointer_create(found);
      break;
    }
    case Root::Preferences:
      base = preferences_pointer();
      break;
  }
  DataFound out;
  if (path.empty()) {
    out.ptr = base;
    return out;
  }
  if (!is_property) {
    PropertyRNA *last = nullptr;
    int last_index = -1;
    if (!RNA_path_resolve_full(&base, path.c_str(), &out.ptr, &last, &last_index) ||
        out.ptr.data == nullptr || last != nullptr)
    {
      return std::nullopt;
    }
    return out;
  }
  int path_index = -1;
  if (!RNA_path_resolve_property_full(&base, path.c_str(), &out.ptr, &out.prop, &path_index) ||
      out.prop == nullptr || out.ptr.data == nullptr)
  {
    return std::nullopt;
  }
  out.index = index >= 0 ? index : path_index;
  if (out.index >= 0) {
    /* (An array that got shorter since: a component that is no longer there.) */
    if (!RNA_property_array_check(out.prop) ||
        out.index >= RNA_property_array_length(&out.ptr, out.prop))
    {
      return std::nullopt;
    }
  }
  return out;
}

std::optional<DataFound> Data::resolve(const bContext *C) const
{
  return this->resolve(C != nullptr ? CTX_data_main(C) : nullptr);
}

std::string Data::describe() const
{
  std::string out;
  switch (root) {
    case Root::None:
      return "none";
    case Root::ID: {
      const char *type = BKE_idtype_idcode_to_name(id_code);
      out = "id:" + std::string(type ? type : "?") + ":" + std::to_string(session_uid);
      break;
    }
    case Root::Preferences:
      out = "prefs";
      break;
  }
  if (!path.empty()) {
    out += "/" + path;
  }
  if (index >= 0) {
    out += "[" + std::to_string(index) + "]";
  }
  return out;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Place
 * \{ */

Place Place::of(const wmWindow *win, const ScrArea *area, const ARegion *region)
{
  Place key;
  if (win == nullptr) {
    return key;
  }
  key.winid = win->winid;
  const bScreen *screen = WM_window_get_active_screen(win);
  if (screen == nullptr) {
    return key;
  }
  key.screen_uid = screen->id.session_uid;
  if (area == nullptr) {
    return key;
  }
  int area_index = 0;
  bool area_found = false;
  for (const ScrArea &other : screen->areabase) {
    if (&other == area) {
      area_found = true;
      break;
    }
    if (other.spacetype == area->spacetype) {
      area_index++;
    }
  }
  if (!area_found) {
    /* (An editor that is not on the window's screen: no name for it; the window alone.) */
    return key;
  }
  key.spacetype = area->spacetype;
  key.area_index = area_index;
  if (region == nullptr) {
    return key;
  }
  int region_index = 0;
  for (const ARegion &other : area->regionbase) {
    if (&other == region) {
      key.regiontype = region->regiontype;
      key.region_index = region_index;
      break;
    }
    if (other.regiontype == region->regiontype) {
      region_index++;
    }
  }
  return key;
}

Place Place::of_context(const bContext *C)
{
  return Place::of(CTX_wm_window(C), CTX_wm_area(C), CTX_wm_region(C));
}

std::optional<PlaceFound> Place::resolve(const bContext *C) const
{
  wmWindowManager *wm = C != nullptr ? CTX_wm_manager(C) : nullptr;
  if (wm == nullptr || winid == 0) {
    return std::nullopt;
  }
  PlaceFound out;
  for (wmWindow &win : wm->windows) {
    if (win.winid == winid) {
      out.win = &win;
      break;
    }
  }
  if (out.win == nullptr) {
    return std::nullopt;
  }
  bScreen *screen = WM_window_get_active_screen(out.win);
  if (screen == nullptr || screen->id.session_uid != screen_uid) {
    return std::nullopt;
  }
  if (area_index < 0) {
    return out;
  }
  int area_at = 0;
  for (ScrArea &area : screen->areabase) {
    if (area.spacetype != spacetype) {
      continue;
    }
    if (area_at++ == area_index) {
      out.area = &area;
      break;
    }
  }
  if (out.area == nullptr) {
    return std::nullopt;
  }
  if (region_index < 0) {
    return out;
  }
  int region_at = 0;
  for (ARegion &region : out.area->regionbase) {
    if (region.regiontype != regiontype) {
      continue;
    }
    if (region_at++ == region_index) {
      out.region = &region;
      break;
    }
  }
  if (out.region == nullptr) {
    return std::nullopt;
  }
  return out;
}

std::string Place::describe() const
{
  if (winid == 0) {
    return "none";
  }
  std::string out = "win " + std::to_string(winid) + ", screen " + std::to_string(screen_uid);
  if (area_index >= 0) {
    out += ", editor " + std::to_string(spacetype) + " #" + std::to_string(area_index);
  }
  if (region_index >= 0) {
    out += ", region " + std::to_string(regiontype) + " #" + std::to_string(region_index);
  }
  return out;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Temporary Region
 * \{ */

TempRegion TempRegion::of(const wmWindow *win, const ARegion *region)
{
  TempRegion key;
  if (region == nullptr || region->runtime == nullptr) {
    return key;
  }
  key.winid = win ? win->winid : 0; /* (None given: any window's, see #resolve.) */
  key.serial = region->runtime->serial;
  return key;
}

std::optional<TempRegionFound> TempRegion::resolve(const bContext *C) const
{
  /* (Before the first main-loop turn gave a context: Main's window manager, as Blender's.) */
  wmWindowManager *wm = C != nullptr ? CTX_wm_manager(C) :
                        G_MAIN != nullptr ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) :
                                            nullptr;
  if (wm == nullptr || serial == 0) {
    return std::nullopt;
  }
  for (wmWindow &win : wm->windows) {
    /* (No window named: every window's, the serial alone is enough.) */
    if (winid != 0 && win.winid != winid) {
      continue;
    }
    bScreen *screen = WM_window_get_active_screen(&win);
    if (screen == nullptr) {
      continue;
    }
    for (ARegion &region : screen->regionbase) {
      if (region.runtime != nullptr && region.runtime->serial == serial) {
        return TempRegionFound{&win, &region};
      }
    }
  }
  return std::nullopt;
}

/** \} */

}  // namespace blender::ed::sharit::keys
