/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Names, not pointers: what a native view keeps of Blender.
 *
 * A native view lives across frames; Blender frees and reuses its data, editors and regions
 * between them (a delete, an undo, a file load, a workspace switch, a closed window). So a view
 * keeps a *key*, which names the thing, and resolves it each time it is used:
 *
 * - #Data: a data-block by its session id, and a path inside it to a struct or a property (or
 *   one of the preferences' own).
 * - #Place: a window by its id, its screen by its session id, an editor by its type and place on
 *   the screen, a region by its type and place in the editor.
 *
 * `resolve()` returns nothing when the thing is gone; the view then drops its row, or itself, at
 * the next refresh. A pointer got from a key lives only inside one door action
 * (`sharit_door.hh`) or one refresh pass; none is kept in a member, an instance variable or a
 * static (`tools/sharit/checks/check_pointers.py` counts those).
 */

#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <tuple>
#include <vector>

#include "RNA_types.hh"

namespace blender {

struct ARegion;
struct ID;
struct Main;
struct ScrArea;
struct bContext;
struct wmWindow;

namespace ed::sharit::keys {

/* -------------------------------------------------------------------- */
/** \name Data
 * \{ */

/** What a data key names, found now. Valid until Blender's data next changes: used at once. */
struct DataFound {
  PointerRNA ptr = {};
  /** Null for a key that names a struct. */
  PropertyRNA *prop = nullptr;
  /** A component of an array property; -1: the whole property. */
  int index = -1;
};

/** The data-blocks found in one pass (a refresh): each key's data-block is searched for once.
 * Searching by session id walks the type's whole list in Main (3000 objects ahead of the cube:
 * 22 us a search, 3.3 ms for the Object tab's 151 rows; with this, one search). Holds pointers:
 * live on the stack of one pass only. */
class IdCache {
 public:
  explicit IdCache(Main *bmain) : bmain_(bmain) {}
  /** The data-block now; null when it is gone. */
  ID *find(short id_code, uint32_t session_uid);
  Main *bmain() const
  {
    return bmain_;
  }

 private:
  Main *bmain_;
  struct Entry {
    short id_code;
    uint32_t session_uid;
    ID *id;
  };
  /* (A panel names a handful of data-blocks: a short list beats a map.) */
  std::vector<Entry> found_;
};

/** A struct or a property of Blender's, by name. */
struct Data {
  enum class Root : uint8_t {
    /** Names nothing (a default key; never resolves). */
    None,
    /** Inside a data-block. */
    ID,
    /** Inside Blender's preferences. */
    Preferences,
  };
  Root root = Root::None;
  /** #Root::ID: the data-block's `session_uid` (kept through undo and redo; a new one after a
   * file load) and its type (`ID_OB`...), which makes the search short. */
  uint32_t session_uid = 0;
  short id_code = 0;
  /** The RNA path from the root to the struct or property; empty: the root itself. */
  std::string path;
  /** The path ends at a property (else at a struct). */
  bool is_property = false;
  /** A component of an array property; -1: the whole property. */
  int index = -1;

  /** A data-block. */
  static Data of_id(const ID *id);
  /** A struct (`prop` null) or a property, with a component of it. Nothing when Blender can make
   * no path to it (runtime data that belongs to no data-block and is not the preferences'). */
  static std::optional<Data> of(const PointerRNA &ptr, PropertyRNA *prop = nullptr, int index = -1);

  bool is_set() const
  {
    return root != Root::None;
  }
  /** The data-block now, in `bmain`. Null: deleted, or not a data-block's key. */
  ID *id(Main *bmain) const;
  /** The struct or property now. Nothing: its data-block is gone, or the path no longer leads
   * anywhere (a removed modifier, a shorter array). */
  std::optional<DataFound> resolve(Main *bmain) const;
  std::optional<DataFound> resolve(const bContext *C) const;
  /** The same, its data-block searched for through `ids` (many keys in one pass). */
  std::optional<DataFound> resolve(IdCache &ids) const;

  /** For traces and for map keys: `id:OB:12/modifiers["Bevel"].width[1]`. */
  std::string describe() const;

  friend bool operator==(const Data &a, const Data &b)
  {
    return a.root == b.root && a.session_uid == b.session_uid && a.id_code == b.id_code &&
           a.is_property == b.is_property && a.index == b.index && a.path == b.path;
  }
  friend bool operator!=(const Data &a, const Data &b)
  {
    return !(a == b);
  }
};

/** \} */

/* -------------------------------------------------------------------- */
/** \name Place
 * \{ */

/** What a place key names, found now. */
struct PlaceFound {
  wmWindow *win = nullptr;
  ScrArea *area = nullptr;
  ARegion *region = nullptr;
};

/** A window, an editor of it and a region of the editor, by name. */
struct Place {
  /** The window's `winid`; 0: names nothing. (Blender gives a closed window's number to the
   * next one opened; that one shows a screen of its own, so the screen below tells them
   * apart.) */
  int winid = 0;
  /** The window's screen as it was (`session_uid`): another workspace's screen is another
   * place, though it may hold an editor of the same type at the same position; and every
   * screen is new after a file load. */
  uint32_t screen_uid = 0;
  /** The editor: its type (`SPACE_*`) and which of the screen's editors of that type it is, in
   * the screen's order (0: the first); -1: no editor, the window alone. */
  short spacetype = 0;
  int area_index = -1;
  /** The region: its type (`RGN_TYPE_*`) and which of the editor's regions of that type it is
   * (a quad view has four main regions); -1: no region, the editor alone. */
  short regiontype = 0;
  int region_index = -1;

  /** The place of these three now (`area` and `region` may be null). The pointers are read, not
   * kept. */
  static Place of(const wmWindow *win, const ScrArea *area, const ARegion *region);
  /** The context's own window, editor and region. */
  static Place of_context(const bContext *C);

  bool is_set() const
  {
    return winid != 0;
  }
  /** The place now. Nothing: the window is closed, shows another screen, or the editor or the
   * region is no longer there or is of another type. */
  std::optional<PlaceFound> resolve(const bContext *C) const;

  /** For traces: `win 1, screen 40, editor 1 #0, region 0 #0` (the types as their numbers). */
  std::string describe() const;

  friend bool operator==(const Place &a, const Place &b)
  {
    return a.winid == b.winid && a.screen_uid == b.screen_uid && a.spacetype == b.spacetype &&
           a.area_index == b.area_index && a.regiontype == b.regiontype &&
           a.region_index == b.region_index;
  }
  friend bool operator!=(const Place &a, const Place &b)
  {
    return !(a == b);
  }
  /** (An order, for maps keyed by place.) */
  friend bool operator<(const Place &a, const Place &b)
  {
    return std::tie(a.winid, a.screen_uid, a.spacetype, a.area_index, a.regiontype,
                    a.region_index) < std::tie(b.winid,
                                               b.screen_uid,
                                               b.spacetype,
                                               b.area_index,
                                               b.regiontype,
                                               b.region_index);
  }
};

/** \} */

/* -------------------------------------------------------------------- */
/** \name Temporary Region
 * \{ */

/** What a temporary-region key names, found now. */
struct TempRegionFound {
  wmWindow *win = nullptr;
  ARegion *region = nullptr;
};

/**
 * A temporary region of a window's screen (a popup, a menu, a search box, a popover), by name:
 * the window's id and the region's own serial (`ARegionRuntime::serial`, never given again in a
 * session). Blender gives a freed popup's address to the next popup at once, so the address
 * never names one; the serial does, whatever the next one's address.
 */
struct TempRegion {
  /** 0: any window's (the serial alone names it; the window makes the search short). */
  int winid = 0;
  /** 0: names nothing. */
  uint32_t serial = 0;

  static TempRegion of(const wmWindow *win, const ARegion *region);

  bool is_set() const
  {
    return serial != 0;
  }
  /** The region now, among its window's screen's temporary regions. Nothing: closed. */
  std::optional<TempRegionFound> resolve(const bContext *C) const;

  friend bool operator==(const TempRegion &a, const TempRegion &b)
  {
    return a.winid == b.winid && a.serial == b.serial;
  }
  friend bool operator!=(const TempRegion &a, const TempRegion &b)
  {
    return !(a == b);
  }
};

/** \} */

}  // namespace ed::sharit::keys

}  // namespace blender
