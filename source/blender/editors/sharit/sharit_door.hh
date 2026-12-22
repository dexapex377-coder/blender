/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The door: the one place where a native control's action enters Blender.
 *
 * A native control is touched between Blender's events, when the context names no window, no
 * editor and no region. Its action says *where* it belongs (#Where, by name), and the door runs it
 * inside the main loop with the context set from that place as it is then, and puts the context
 * back afterwards. A place that is gone drops the action.
 *
 * - #run: an action that changes Blender (queued, run at the next tick, the loop is woken).
 * - #read: the same place, for reading only, at once.
 * - #Scope: the context set for a C++ scope (what the older helpers `in_main_view`,
 *   `with_region_context`, `HostContext`, `ContextScope`, `in_popup_context`, `with_context` and
 *   `redo_context_set` are now made of; they go as their callers move to #run and #read).
 *
 * Nothing else in the native code sets the context's window, area or region.
 */

#pragma once

#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "DNA_windowmanager_enums.h"

#include "BLI_function_ref.hh"

#include "WM_types.hh"

#include "sharit_keys.hh"

namespace blender {

struct ARegion;
struct ScrArea;
struct bContext;
struct wmOperatorType;
struct wmWindow;

namespace ed::sharit::door {

/** Which of the frame's editors (`ED_sharit_frame.hh`). */
enum class Role : uint8_t {
  /** The first that fits: the main editor, the drawer's, the dock's, then any on the screen. */
  Any,
  /** The editor that fills the window (#frame_main_area). */
  Main,
  /** The drawer's editor (#frame_drawer_area). */
  Drawer,
  /** The dock's editor of the type (#frame_dock_area). */
  Dock,
};

/** Where an action belongs, by name. Resolved each time it is used (#resolve). */
struct Where {
  enum class Kind : uint8_t {
    /** The context as it is; with no window in it, the main window (no editor, no region). */
    Window,
    /** An editor of the main window by type and role, and a region of it by type. */
    Editor,
    /** The popup that is open: its window, the editor and region it was opened from, and its own
     * region as the context's popup region (as Blender's popup handler gives its buttons). */
    Popup,
    /** The last operator's editor: the area holding Blender's redo panel, else the largest 3D
     * view; its main region. */
    LastOperator,
    /** The context as it is, untouched (only put back afterwards). */
    Current,
    /** A place by its key (`sharit_keys.hh`): the window, editor and region it names, found
     * now; gone, and the action is dropped. What a native view that stands on one region (a
     * panel host, a canvas, an Outliner) keeps of it. */
    Place,
    /** This window, editor and region, found again among Blender's own before use (the window
     * among the window manager's, the editor on its screen, the region in the editor): gone, and
     * the action is dropped. For a native view that stands on one region (a panel host, a
     * canvas) until the keys of `sharit_keys.hh` name it. */
    Region,
    /** These pointers, unchecked: the caller vouches for them now. Only for the older helpers,
     * whose callers hold pointers; goes with them (the keys of `sharit_keys.hh` replace it). */
    Given,
  };
  Kind kind = Kind::Window;
  /** #Kind::Editor: the editor's type (`SPACE_*`; `SPACE_EMPTY`: any), its role and the region's
   * type (`RGN_TYPE_*`). */
  short spacetype = 0;
  Role role = Role::Any;
  short regiontype = 0;
  /** The action starts an operator in a view: the tool's start is prepared first
   * (#tool_start_hook_set). */
  bool tool_start = false;
  /** #Kind::Region, #Kind::Given. */
  wmWindow *win = nullptr;
  ScrArea *area = nullptr;
  ARegion *region = nullptr;
  ARegion *region_popup = nullptr;
  /** #Kind::Place. */
  keys::Place place;

  static Where window();
  /** An editor's region. `regiontype` defaults to the main region (`RGN_TYPE_WINDOW`). */
  static Where editor(short spacetype, Role role = Role::Any, short regiontype = 0);
  /** The main editor's main region, whatever its type; or only while it is of `spacetype`. */
  static Where main_view(short spacetype = 0);
  static Where popup();
  static Where last_operator();
  static Where current();
  /** The same place, with #tool_start on. */
  Where with_tool_start() const;
  static Where at(const keys::Place &place);
  static Where region_of(wmWindow *win, ScrArea *area, ARegion *region);
  static Where given(wmWindow *win,
                     ScrArea *area,
                     ARegion *region,
                     ARegion *region_popup = nullptr);
};

/** A place found: what the context is set to. */
struct Target {
  wmWindow *win = nullptr;
  ScrArea *area = nullptr;
  ARegion *region = nullptr;
  ARegion *region_popup = nullptr;
  /** Leave the context as it is (#Where::Kind::Current; #Where::Kind::Window with a window). */
  bool keep = false;
};

/** Finds `where` now. Nothing: the place is gone (no such editor, no popup open...). */
std::optional<Target> resolve(bContext *C, const Where &where);

/** The context set to a place for as long as this lives, then put back as it was (a window that
 * was freed meanwhile, by a file load, is not put back: the context then names none). */
class Scope {
 public:
  /** Only puts the context back. */
  explicit Scope(bContext *C);
  /** Sets the context to `where`; not found: sets nothing (#ok is false). */
  Scope(bContext *C, const Where &where);
  Scope(const Scope &) = delete;
  Scope &operator=(const Scope &) = delete;
  ~Scope();

  /** Whether the place was found. */
  bool ok() const
  {
    return ok_;
  }
  /** What the context was set to (empty with #ok false or a kept context). */
  const Target &target() const
  {
    return target_;
  }

 private:
  bContext *C_;
  wmWindow *prev_win_;
  ScrArea *prev_area_;
  ARegion *prev_region_;
  ARegion *prev_region_popup_;
  Target target_;
  bool ok_ = true;
};

/** Sets the context to `where` and leaves it so: for a caller that holds a #Scope around it
 * (the redo panel's repeat). False, and nothing set, when the place is gone. */
bool enter(bContext *C, const Where &where);

/**
 * Runs `action` at the next main-loop tick with the context set from `where` as resolved then,
 * and puts the context back. Dropped when the place is gone, and when Blender's data was replaced
 * since it was asked (an undo, a redo, a file load: what the action captured may be freed). The
 * loop is woken, so it runs in the same frame. A non-null `coalesce_key` replaces an action
 * still waiting with the same key (a drag's values).
 */
void run(const Where &where,
         std::function<void(bContext *)> action,
         const void *coalesce_key = nullptr);

/** Runs `fn` at once with the context set from `where`, for reading. False when there is no
 * context yet or the place is gone (`fn` is not run). */
bool read(const Where &where, FunctionRef<void(bContext *)> fn);

/**
 * A tool's start. Bevel, Inset, Shrink/Fatten and the like measure from where Blender's cursor is
 * when they start; started from a native control that was wherever the last touch on Blender's
 * window had been. A caller that starts an operator in a view asks for the start to be prepared
 * (#Where::with_tool_start, or #tool_start from inside its action): the door then calls the hook
 * as the last thing before the action, with the context's window, area and region already set to
 * the target. The hook is given by the running-tool code (`running_tool::start_cursor_place`:
 * the cursor beside the selection's middle; nothing outside a 3D view's main region). Not for
 * reads, property writes or scripts.
 */
void tool_start_hook_set(std::function<void(bContext *)> hook);
/** Calls the hook now, in the context as it is (nothing without a hook). */
void tool_start(bContext *C);

/** True while an action of #run runs. */
bool inside();

/** An undo step of its own for an action of #run that Blender gives none (an operator that leaves
 * its undo step to the button it was started from: Reset to Default Value, Copy to Selected). */
void undo_push(bContext *C, const char *name);

/** An operator's settings by name, each as a panel description writes it, a Python literal:
 * `True`, `12`, `0.5`, `'NAME'` (an enum's identifier or a string, in quotes). */
using OpSettings = std::vector<std::pair<std::string, std::string>>;
/** One item of a collection setting: each of its properties by name, as numbers (a bool: 0 or 1;
 * an int: rounded; a float array: all its components, in order). */
using OpItem = std::vector<std::pair<std::string, std::vector<float>>>;
/** Collection settings by name: the items added, in order (a lasso's `path`, a stroke). */
using OpCollections = std::vector<std::pair<std::string, std::vector<OpItem>>>;

/** Calls an operator from an action of #run, with its settings filled here (the one place that
 * fills them; a name the operator has not is skipped). `invoke`: as a button starts it
 * (`InvokeDefault`), else run at once (`ExecDefault`). `collections` are filled after the
 * scalars. */
wmOperatorStatus operator_call(bContext *C,
                               wmOperatorType *ot,
                               bool invoke,
                               const OpSettings &settings = {},
                               const OpCollections &collections = {});
/** The same for settings Blender fills itself (an asset's reference): `fill` is given the
 * operator's settings, made and freed here, and the operator is called as `context` says. */
wmOperatorStatus operator_call(bContext *C,
                               wmOperatorType *ot,
                               wm::OpCallContext context,
                               FunctionRef<void(PointerRNA &)> fill);

/** Fault finding (`sharit_field_trace.hh`; goes with it): told of each action the door drops, by
 * its coalesce key, and why. */
void drop_hook_set(std::function<void(const void *coalesce_key, const char *why)> hook);

/** The main loop's part: runs what waits (`main_loop_tick`). */
void drain(bContext *C);
/** Whether anything waits. */
bool pending();

/** The main context (main thread only): as the main loop and the regions' layout last gave it.
 * The one copy; null before the first tick. */
bContext *context();
void context_set(bContext *C);

/** How #Where::Kind::Popup is found (given by `sharit_popups.mm`, which keeps the open popups). */
void popup_resolver_set(std::function<bool(Target &r_target)> resolver);

}  // namespace ed::sharit::door
}  // namespace blender
