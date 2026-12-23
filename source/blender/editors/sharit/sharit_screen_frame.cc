/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Classic Touch's screen frame (see `ED_sharit_frame.hh`). Run-time rectangles only: nothing it
 * does is written to a file.
 */

#include "BKE_global.hh"
#include "BKE_main.hh"
#include "BKE_screen.hh"
#include "BKE_wm_runtime.hh"

#include "BLI_listbase_iterator.hh"
#include "BLI_listbase.hh"
#include "BLI_rect.hh"
#include "BLI_sharit_dev_switch.hh"
#include "BLI_time.hh"
#include "BLI_vector.hh"

#include "GPU_immediate.hh"
#include "GPU_shader.hh"

#include "UI_resources.hh"

#include "DNA_screen_types.h"
#include "DNA_space_types.h"
#include "DNA_userdef_types.h"
#include "DNA_view2d_types.h"
#include "DNA_windowmanager_types.h"
#include "DNA_workspace_types.h"

#include <map>
#include <string>
#include <set>

#include "WM_api.hh"
#include "WM_types.hh"
#include "wm_event_system.hh"

#include "BLO_readfile.hh"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <sys/stat.h>
#include <unistd.h>

#include "DNA_theme_types.h"

#include "ED_asset_shelf.hh"
#include "ED_screen.hh"
#include "ED_sharit_frame.hh"

#include "sharit_internal.hh"

namespace blender::ed::sharit {

/** The dock's two editors, each opened on its own (one button each). */
static bool g_dock_outliner = false;
static bool g_dock_properties = false;
static bool dock_any()
{
  return g_dock_outliner || g_dock_properties;
}
/** The drawer: one more of the workspace's editors (the Timeline first), floating along the
 * bottom of the main editor. Which editor (the user's pick; else the first timeline-type one)
 * and the editor picked to fill the window are kept by address only and looked up in the screen
 * before use (never read through). */
static bool g_drawer_open = false;
static int g_drawer_detent = 1;
static const ScrArea *g_drawer_pick = nullptr;
static const ScrArea *g_main_pick = nullptr;
static rcti g_drawer_rect_px = {0, 0, 0, 0};
/** Folded down to its handle; the height the user dragged it to (points; 0: the detent's); the
 * status bar's top (the drawer's bottom edge), in pixels; each workspace's own state. */
static bool g_drawer_collapsed = false;
static float g_drawer_height_pt = 0.0f;
static int g_drawer_base_px = 0;
/** The drawer's edge in this workspace: the left edge where Blender has the drawer's editor
 * beside the main one (UV Editing, Texture Paint), else the bottom (#ScreenRoles); the width the
 * user dragged a side drawer to (points; 0: half the window); and where a side drawer starts
 * under the native rows at the window's top (points from the top; 0: the default). */
static bool g_drawer_left = false;
static float g_drawer_width_pt = 0.0f;
static float g_drawer_side_top_pt = 0.0f;
static float g_drawer_side_top_now_pt = 0.0f; /* Where the side drawer starts now. */
struct DrawerState {
  bool open = false;
  bool collapsed = false;
  float height_pt = 0.0f;
  int detent = 1;
  bool shelf = false; /* The slot shows the asset shelf (its rows are the 3D view's own). */
  float width_pt = 0.0f;
};
/** By the file's own workspace (its name and its number in this session): a file loaded later
 * has workspaces of its own, which open as Blender arranges them, whatever a workspace of the
 * same name in the file before was left as. */
static std::map<std::string, DrawerState> g_drawer_states;
static std::string g_drawer_workspace;
/** Blender's own regions of the main 3D view. The native controls cover Object mode: in every
 * other mode Blender's header (its menus, the selection modes), tool settings and toolbar show
 * as well, so nothing of a mode is out of reach. Each can also be shown by hand (the Editors
 * list), as can the sidebar. */
static bool g_view3d_object_mode = true;
static bool g_show_header = false;
/** The main editor's header is SHARiT's described one (#frame_main_header_native_set). */
static bool g_main_header_native = false;
static bool g_show_toolbar = false;
static bool g_show_sidebar = false;
/** -=S=- (interface, 12-09) The touch layout shows the main 3D view's sidebar natively
 * (#frame_view3d_sidebar_native_set): Blender's own region doesn't draw. */
static bool g_view3d_sidebar_native = false;
/** -=S=- (interface, 12-09) With the native panel: its category is an add-on's the reader doesn't
 * read whole, so Blender's own region draws it, open by its own flag (N, View > Sidebar, the
 * rail's tab), in the panel's place (#frame_view3d_sidebar_blender_draws_set). */
static bool g_view3d_sidebar_blender_draws = false;
/** The asset shelf (and the little handle that reopens it at the view's lower edge): off, as the
 * tool column's Brushes button is the way to the brushes; the Editors list brings it back. */
static bool g_show_asset_shelf = false;
/** The drawer's slot shows the main 3D view's asset shelf instead of an editor (its Editors list
 * choice: "exactly where the timeline is"), where the mode has a shelf
 * (else the slot's editor, as before). */
static bool g_drawer_shelf = false;
/** The shelf in the slot, SHARiT's own view over the shelf's assets (Blender's shelf
 * region stays hidden): the main area's rectangle (window pixels), whether it shows, the slot's
 * top whatever it shows (0: nothing), and a new layout wanted when that moved while the dock is
 * open. Its sizes (points) come from the native view: the bar on top (catalogs, search), one row
 * of tiles, the padding under the last row; its row count is the shelf's own (Blender's
 * `AssetShelf.preferred_row_count`, saved with the 3D view). */
static rcti g_pane_rect_px = {0, 0, 0, 0};
static bool g_shelf_shown = false;
static int g_slot_top_px = 0;
static float g_shelf_bar_pt = 52.0f;
static float g_shelf_row_pt = 150.0f;
static float g_shelf_pad_pt = 10.0f;
static bool g_slot_dirty = false;

/** The native chrome over the main 3D view (UIKit points from the window's top left): Blender's
 * overlays there (navigation gizmo, its buttons, the view text) keep inside it. */
struct Chrome {
  float top = 0.0f;     /* The top row and the floating groups end here. */
  float left = 0.0f;    /* The tool column (and undo) end here. */
  float right_x = 0.0f; /* The right column (or the tab rail beside the dock) start here. */
  bool operator!=(const Chrome &o) const
  {
    return top != o.top || left != o.left || right_x != o.right_x;
  }
};
static Chrome g_chrome;
/** Where the dock may go (UIKit points; 0: the defaults): its top just under the floating
 * groups, its right edge just left of the right column (no wasted space). */
static float g_dock_top_pt = 0.0f;
static float g_dock_right_pt = 0.0f;
/** Room kept free above the dock's Properties (UIKit points): its strip of scene tabs. */
static float g_dock_properties_top_pt = 0.0f;
/** The drawer editor's native header bar (the Timeline's), in points (0: none, Blender's own
 * header): the drawer's area starts that much lower, the bar in the room it leaves, and Blender's
 * header region of that area takes none (#frame_set_drawer_header). */
static float g_drawer_header_pt = 0.0f;
/** That bar holds the editor's native header (the Timeline's): Blender's header region of the
 * drawer's area is hidden. Without (the bar has the editor's name and Fill Screen only),
 * Blender's header stays, as content under the bar. */
static bool g_drawer_header_native = false;
/** The native bar along the top of an editor the user put full screen (its name and Exit Full
 * Screen), in points (0: none): that editor starts that much lower (#frame_set_main_bar). */
static float g_main_bar_pt = 0.0f;
/** Fill Screen (Blender's Ctrl Space, from the drawer's bar): the drawer's editor that fills the
 * screen now, and the editor that was picked as the main one before it (null: the workspace's
 * own). Leaving puts both back and opens the drawer again (#frame_drawer_fill_set). By address
 * only, as the picks. */
/** What the main 3D view keeps of the window's height above a bottom drawer, in points (0: no
 * such floor): the layout's left column there needs it (#frame_set_main_view_floor). */
static float g_main_view_floor_pt = 0.0f;
static const ScrArea *g_fill_area = nullptr;
static const ScrArea *g_fill_main_before = nullptr;
static void fill_leave(const bScreen *screen);
/** The dock's rectangle in window pixels while it is open (the 3D view's overlays keep clear). */
static rcti g_dock_rect_px = {0, 0, 0, 0};
static bool g_chrome_dirty = false;
/** The main window's main 3D view region (compared, never read) and the window's height. */
static const ARegion *g_main_region = nullptr;
static int g_main_win_ymax = 0;
/** Window pixels per UIKit point (set by the native side; the iPad Pro's is 2). */
static float g_pixels_per_point = 2.0f;

void frame_set_pixels_per_point(const float scale)
{
  if (scale > 0.5f) {
    g_pixels_per_point = scale;
  }
}

bool frame_active()
{
  return U.interface_style.style == USER_INTERFACE_STYLE_TOUCH;
}

static int vert_area(const ScrArea &area)
{
  return (area.v4->vec.x - area.v1->vec.x) * (area.v2->vec.y - area.v1->vec.y);
}

/**
 * Which of a screen's editors is which in Touch: the one place that decides it. `main` fills the
 * window, `outliner` and `properties` are the dock's, `drawer` is the one the drawer's button
 * shows; every other editor is reached from the Editors list. How Blender weights a workspace is
 * read from its own saved layout (the areas' vertices, which the frame never changes), so each
 * workspace keeps its character:
 * - the main editor: the largest 3D view, else the largest editor;
 * - the dock's: the first Outliner and the first Properties that are not the main editor;
 * - the drawer's: the largest editor left (Geometry Nodes: its node editor; Shading: the Shader
 *   Editor; Compositing: the Image Editor; Scripting: the Text Editor; Layout: the Timeline),
 *   never a 3D view (Blender's own header and tool header would show in it; a 3D view left over
 *   is one of the Editors list's full screen editors). Until 11-28 it was the first timeline-type
 *   editor, else the first left: the drawer's button then opened the Timeline in Geometry Nodes
 *   and Info in Scripting, and the workspace's own editor was two taps away.
 * With `picks`, the user's choices from the Editors list come first (the editor put full screen,
 * the editor chosen for the drawer); without, the workspace's own arrangement.
 */
struct ScreenRoles {
  ScrArea *main = nullptr;
  ScrArea *outliner = nullptr;
  ScrArea *properties = nullptr;
  ScrArea *drawer = nullptr;
  /** Where the drawer is in this workspace, "as Blender arranges" (the user's decision 26): on
   * the left edge where Blender has the workspace's drawer editor beside the main one, to its
   * left (UV Editing, Texture Paint); else along the bottom (Shading, Animation, Geometry Nodes;
   * Compositing too, where Blender has it above: a vertical pair is always main above, second
   * below, by the master's ruling). The workspace's own arrangement: an editor picked for the
   * drawer from the Editors list shows in the same place. */
  bool drawer_left = false;
  /** The workspace has two main editors and opens with the second one showing: the drawer's
   * editor has at least a quarter of Blender's window. */
  bool drawer_opens = false;
};

/** An area's rectangle in Blender's saved layout (its vertices). */
static rcti vert_rect(const ScrArea &area)
{
  rcti r;
  BLI_rcti_init(&r, area.v1->vec.x, area.v4->vec.x, area.v1->vec.y, area.v2->vec.y);
  return r;
}

static ScreenRoles screen_roles(const bScreen *screen, const bool picks)
{
  ScreenRoles roles;
  ScrArea *best_view = nullptr, *best_any = nullptr;
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    if (picks && &area == g_main_pick) {
      roles.main = &area; /* The editor the user put full screen (this workspace's). */
    }
    if (area.spacetype == SPACE_VIEW3D && (!best_view || vert_area(area) > vert_area(*best_view))) {
      best_view = &area;
    }
    if (!best_any || vert_area(area) > vert_area(*best_any)) {
      best_any = &area;
    }
  }
  if (roles.main == nullptr) {
    /* The workspace's largest 3D view, unless Blender gives it less than half the room of the
     * workspace's largest editor: then that editor fills the screen (Scripting: the Text Editor
     * has half of Blender's window, the 3D view a tenth; the user's decision 26). The 3D view is
     * then one of the Editors list's Full Screen rows. */
    roles.main = (best_view && int64_t(vert_area(*best_view)) * 2 >= int64_t(vert_area(*best_any))) ?
                     best_view :
                     best_any;
  }
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    if (&area == roles.main) {
      continue; /* An Outliner or Properties put full screen isn't in the dock too. */
    }
    if (picks && &area == g_drawer_pick) {
      /* (editors, 12-07) The drawer's editor made an Outliner or Properties from the Editors
       * list stays the drawer's: the dock keeps its own. */
      continue;
    }
    if (area.spacetype == SPACE_OUTLINER && !roles.outliner) {
      roles.outliner = &area;
    }
    if (area.spacetype == SPACE_PROPERTIES && !roles.properties) {
      roles.properties = &area;
    }
  }
  ScrArea *largest = nullptr;
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    if (ELEM(&area, roles.main, roles.outliner, roles.properties) ||
        area.spacetype == SPACE_VIEW3D)
    {
      continue;
    }
    if (picks && &area == g_drawer_pick) {
      roles.drawer = &area;
    }
    if (!largest || vert_area(area) > vert_area(*largest)) {
      largest = &area;
    }
  }
  if (roles.drawer == nullptr) {
    roles.drawer = largest;
  }
  if (largest != nullptr && roles.main != nullptr) {
    int64_t total = 0;
    for (const ScrArea &area : screen->areabase) {
      total += vert_area(area);
    }
    roles.drawer_opens = int64_t(vert_area(*largest)) * 4 >= total;
    /* Beside the main editor, to its left: the two share most of their height, and the drawer's
     * editor ends where the main one begins (or before). */
    const rcti m = vert_rect(*roles.main), d = vert_rect(*largest);
    const int shared = std::min(m.ymax, d.ymax) - std::max(m.ymin, d.ymin);
    const int lower = std::min(BLI_rcti_size_y(&m), BLI_rcti_size_y(&d));
    roles.drawer_left = shared * 2 > lower && BLI_rcti_cent_x(&d) < m.xmin + 4;
  }
  return roles;
}

ScrArea *frame_default_main_area(const bScreen *screen)
{
  return screen_roles(screen, false).main;
}

ScrArea *frame_main_area(const bScreen *screen)
{
  return screen_roles(screen, true).main;
}

enum class Role { Main, DockOutliner, DockProperties, Drawer, Hidden, Keep };

bool frame_status_bar_hidden()
{
  /* Touch has no status bar (Apple's way: no permanent strip): what it said shows natively only
   * while there is something to say (a report, a running job: the touch layout's capsules), and
   * its row goes to the main editor and the drawer. The development switch `touch_statusbar_on_`
   * brings Blender's own bar back (bench builds only, -=S=- F6). */
  return frame_active() && !SHARIT_DEV_SWITCH("touch_statusbar_on_");
}

/** Whether `area` shows a fullscreen temporary space — Preferences, the file browser
 * (#ED_screen_temp_space_open): Blender's own fullscreen overlay on top of the workspace, not
 * one of its editors. The frame leaves those areas be: their geometry and regions are Blender's,
 * and the native controls that would stand in for them do not exist here. */
static bool area_is_temp_space(const ScrArea *area)
{
  const SpaceLink *sl = area->spacedata.first_as<SpaceLink>();
  return sl != nullptr && (sl->link_flag & SPACE_FLAG_TYPE_TEMPORARY) != 0;
}

/** Whether `screen` shows a fullscreen temporary space area. */
static bool screen_has_temp_space(const bScreen *screen)
{
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    if (area_is_temp_space(&area)) {
      return true;
    }
  }
  return false;
}

/** What the frame does with an area of `screen` (global areas included). */
static Role area_role(const bScreen *screen, const ScrArea *area)
{
  if (ED_area_is_global(area)) {
    /* Blender's top bar gives way to the native top row, its status bar to the native report
     * and job capsules (#frame_status_bar_hidden). */
    if (area->spacetype == SPACE_STATUSBAR) {
      return frame_status_bar_hidden() ? Role::Hidden : Role::Keep;
    }
    if (area->spacetype == SPACE_TOPBAR) {
      /* While a fullscreen temporary space is up (Preferences, the file browser), Blender's top
       * bar stays: it carries "Back to Previous" — the only way back until the native top row
       * (a later phase) stands in for it. */
      return screen_has_temp_space(screen) ? Role::Keep : Role::Hidden;
    }
    return Role::Keep;
  }
  const ScreenRoles roles = screen_roles(screen, true);
  if (area == roles.main) {
    return Role::Main;
  }
  if (area == roles.outliner) {
    return Role::DockOutliner;
  }
  if (area == roles.properties) {
    return Role::DockProperties;
  }
  return area == roles.drawer ? Role::Drawer : Role::Hidden;
}

static const wmWindow *window_of(const bScreen *screen)
{
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  if (wm == nullptr) {
    return nullptr;
  }
  for (wmWindow &win : wm->windows) {
    if (WM_window_get_active_screen(&win) == screen) {
      return &win;
    }
  }
  return nullptr;
}

static void set_rect(ScrArea *area, const rcti &rect)
{
  area->totrct = rect;
  area->winx = BLI_rcti_size_x(&rect) + 1;
  area->winy = BLI_rcti_size_y(&rect) + 1;
}

/** Off the window and one pixel big: no region fits, nothing draws, no event lands in it. */
static rcti hidden_rect()
{
  rcti r;
  BLI_rcti_init(&r, -8192, -8192, -8192, -8192);
  return r;
}

/** Whether the screen has an editor for the drawer (one more editor than the main one and the
 * dock's, not a 3D view). */
static bool screen_has_drawer(const bScreen *screen)
{
  for (ScrArea &a : const_cast<bScreen *>(screen)->areabase) {
    if (area_role(screen, &a) == Role::Drawer) {
      return true;
    }
  }
  return false;
}

static bool is_main_window(const wmWindow *win)
{
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  return win != nullptr && wm != nullptr && win == wm->windows.first();
}

/** The main window's main 3D view's asset shelf (the shelf instance for the mode: Sculpt's and
 * the paint modes' brushes, Pose mode's poses), else null. */
static AssetShelf *main_view_shelf(const bScreen *screen)
{
  if (!frame_active() || screen == nullptr || !is_main_window(window_of(screen))) {
    return nullptr;
  }
  ScrArea *area = frame_main_area(screen);
  return (area && area->spacetype == SPACE_VIEW3D) ? asset::shelf::active_shelf_from_area(area) :
                                                      nullptr;
}

static int shelf_rows(const AssetShelf *shelf)
{
  return std::clamp(int(shelf->preferred_row_count), 1, 12);
}

void frame_area_rect(const bScreen *screen, ScrArea *area, const rcti *window_rect)
{
  if (!frame_active() || screen == nullptr) {
    return;
  }
  /* A fullscreen temporary space (Preferences, the file browser) keeps the rectangle Blender
   * gives it: the frame's roles are for the workspace's editors. */
  if (area_is_temp_space(area)) {
    return;
  }
  const bScreen *owner = screen;
  const Role role = area_role(owner, area);
  if (role == Role::Keep) {
    return;
  }
  if (role == Role::Hidden) {
    set_rect(area, hidden_rect());
    return;
  }
  const wmWindow *win = window_of(owner);
  rcti full = *window_rect;
  if (win) {
    WM_window_rect_calc(win, &full);
  }
  /* The editor fills the window up to the top edge (the native top row floats over it) and
   * down to the bottom edge; with Blender's own status bar shown (the development switch), down
   * to that bar, which `window_rect` excludes. */
  rcti main = *window_rect;
  main.ymax = full.ymax;
  if (frame_status_bar_hidden()) {
    main.ymin = full.ymin;
  }
  /* The dock: one floating panel on the right, below the top row; Outliner above Properties. */
  const float s = g_pixels_per_point;
  /* Right of the dock: the right column of dock buttons (16 pt margin, 52 pt, 10 pt gap). */
  /* The dock fills the room between the native controls with the groups' own spacing (10 pt):
   * under the floating groups, left of the right column, above Blender's status bar. */
  const int spacing = int(10.0f * s), width = int(340.0f * s), gap = int(8.0f * s);
  const int dock_right = g_dock_right_pt > 0.0f ? int(g_dock_right_pt * s) :
                                                  main.xmax - int(78.0f * s);
  const int dock_top = g_dock_top_pt > 0.0f ? full.ymax - int(g_dock_top_pt * s) :
                                              main.ymax - int(116.0f * s);
  /* The drawer: the whole width, flush on the status bar (the user: "timeline should
   * stretch the whole length of the bottom of the interface, there should be no space under
   * it ... nothing is behind it"). A third of the height under the floating groups by default
   * (small, medium, large), or the height it was dragged to, between 120 pt and two thirds of
   * it (the user's decision 26; half until 11-29). */
  static const float detents[3] = {0.22f, 0.34f, 0.5f};
  g_drawer_base_px = main.ymin;
  /* The slot shows the asset shelf where it's the choice and the mode has one: SHARiT's
   * own view across the width, flush on the status bar, as tall as its bar and the
   * shelf's rows. */
  const bool slot_open = g_drawer_open && !g_drawer_collapsed;
  int shelf_height = 0;
  if (const AssetShelf *shelf = (slot_open && g_drawer_shelf) ? main_view_shelf(owner) : nullptr) {
    shelf_height = int((g_shelf_bar_pt + float(shelf_rows(shelf)) * g_shelf_row_pt +
                        g_shelf_pad_pt) *
                       s);
  }
  const bool shelf_shown = shelf_height > 0;
  /* An editor shown: switched on, not folded, not the shelf, and an editor to show (switched on
   * in a workspace with none, nothing is on screen and nothing keeps room for it). */
  const bool drawer_shown = slot_open && !shelf_shown && screen_has_drawer(owner);
  if (!drawer_shown) {
    g_drawer_rect_px = rcti{0, 0, 0, 0};
  }
  const int drawer_room = dock_top - main.ymin;
  int drawer_height = g_drawer_height_pt > 0.0f ?
                          int(g_drawer_height_pt * s) :
                          int(float(drawer_room) * detents[std::clamp(g_drawer_detent, 0, 2)]);
  int drawer_max = drawer_room * 2 / 3;
  if (g_main_view_floor_pt > 0.0f) {
    /* Above a 3D view, never so tall that the view's tool column has no whole tool left over
     * Undo, Redo and the puck's place (at two thirds of an iPad's height the column was a
     * sliver and no tool could be reached); never under half of the room, the limit until
     * 11-29. */
    const ScrArea *main_area = screen_roles(owner, true).main;
    if (main_area != nullptr && main_area->spacetype == SPACE_VIEW3D) {
      drawer_max = std::min(drawer_max,
                            std::max(drawer_room / 2,
                                     full.ymax - main.ymin - int(g_main_view_floor_pt * s)));
    }
  }
  drawer_height = std::clamp(drawer_height, int(120.0f * s), std::max(int(120.0f * s), drawer_max));
  rcti drawer_rect;
  BLI_rcti_init(&drawer_rect, main.xmin, main.xmax, main.ymin, main.ymin + drawer_height);
  /* The drawer on the left edge (#ScreenRoles::drawer_left): the same drawer on another edge,
   * from under the native rows at the window's top down to its bottom; half the window wide, or
   * as wide as it was dragged, between 320 pt and two thirds of the window, and never so wide
   * that the main editor beside it has less than 320 pt in sight left of the open dock (it
   * narrows while the dock is open and is back when the dock closes). */
  const bool drawer_left = drawer_shown && screen_roles(owner, true).drawer_left;
  if (drawer_left) {
    const int min_w = int(320.0f * s);
    const int window_w = BLI_rcti_size_x(&main) + 1;
    int w = g_drawer_width_pt > 0.0f ? int(g_drawer_width_pt * s) : window_w / 2;
    w = std::clamp(w, min_w, std::max(min_w, window_w * 2 / 3));
    /* (What is in sight of the main editor: between its tool column, 78 pt with its margins,
     * and the open dock, or the Properties' tab rail that stands left of it, 52 pt.) */
    int right_edge = main.xmax;
    if (dock_any()) {
      right_edge = dock_right - width - spacing - (g_dock_properties ? int(52.0f * s) : 0);
    }
    w = std::min(w, std::max(min_w, right_edge - main.xmin - min_w - int(78.0f * s)));
    const float top_pt = g_drawer_side_top_pt > 0.0f ? g_drawer_side_top_pt :
                         g_chrome.top > 0.0f         ? g_chrome.top :
                                                       104.0f;
    BLI_rcti_init(&drawer_rect, main.xmin, main.xmin + w - 1, main.ymin,
                  full.ymax - int(top_pt * s));
    if (is_main_window(win)) {
      g_drawer_side_top_now_pt = top_pt;
    }
  }
  if (is_main_window(win)) {
    g_drawer_left = drawer_left;
  }
  /* The slot's top (inclusive; 0: nothing in it). */
  const int slot_top = shelf_shown                   ? main.ymin + shelf_height - 1 :
                       (drawer_shown && !drawer_left) ? drawer_rect.ymax :
                                                        0;
  if (is_main_window(win)) {
    BLI_rcti_init(&g_pane_rect_px, main.xmin, main.xmax, main.ymin, main.ymax);
    g_shelf_shown = shelf_shown;
    if (slot_top != g_slot_top_px) {
      g_slot_top_px = slot_top;
      g_slot_dirty = g_slot_dirty || dock_any();
    }
  }
  rcti dock;
  /* The dock ends above the drawer's slot while it shows something. */
  BLI_rcti_init(&dock, dock_right - width, dock_right,
                (slot_top > 0 ? slot_top : main.ymin) + spacing, dock_top);
  if (role == Role::Main) {
    /* The 3D view stays the whole window: the dock floats over it (the viewport
     * runs on behind the dock). Events over the dock go to the dock only, and the dock is drawn
     * over the view (see #frame_area_covered, #frame_area_floats). */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    const bool main_window = wm && win == wm->windows.first();
    if (area->spacetype != SPACE_VIEW3D && main_window) {
      /* Another editor full screen (Blender's own drawing, with its header): under the native
       * top row and left of the right column, which would cover its controls. */
      rcti r = main;
      r.ymax = full.ymax - int((g_chrome.top > 0.0f ? g_chrome.top : 64.0f) * s);
      /* An editor the user put full screen: its native bar (its name, Exit Full Screen) has the
       * strip above it. */
      r.ymax -= int(g_main_bar_pt * s);
      r.xmax = dock_right + spacing / 2;
      /* Unlike the 3D view, this editor is Blender's own drawing with its own header, toolbar and
       * sidebar at its edges, so nothing native may float over it (in the
       * Rendering workspace the Image Editor's sidebar lay across the dock, its header behind
       * the tab strip). It ends left of the dock while the dock is open, right of the native
       * left column, and above the drawer. */
      if (dock_any()) {
        r.xmax = dock.xmin - spacing;
      }
      /* And left of the native views on the right (the dock's tab rail stands left of the dock;
       * the right column when the dock is closed). */
      if (g_chrome.right_x > 0.0f) {
        r.xmax = std::min(r.xmax, int(g_chrome.right_x * s) - spacing);
      }
      if (g_chrome.left > 0.0f) {
        r.xmin = std::max(r.xmin, int(g_chrome.left * s) + spacing);
      }
      /* Down to the drawer's top: the divider is a hairline on that edge, its touch zone
       * straddling it over both panes (Apple's split-view divider), no space kept. Beside a
       * drawer on the left edge: from its right edge. */
      if (drawer_left) {
        r.xmin = std::max(r.xmin, drawer_rect.xmax + 1);
      }
      else if (drawer_shown && drawer_rect.ymax + 1 < r.ymax - int(200.0f * s)) {
        r.ymin = std::max(r.ymin, drawer_rect.ymax + 1);
      }
      if (BLI_rcti_size_x(&r) < int(240.0f * s)) {
        r.xmin = main.xmin; /* (A window too narrow for all of it keeps a usable editor.) */
      }
      set_rect(area, r);
      g_main_region = nullptr;
      return;
    }
    /* A drawer on the left edge: the 3D view is the part beside it, as in Blender's own split
     * (its middle, its gizmo and the view text are in what is seen). */
    if (drawer_left && main_window) {
      main.xmin = drawer_rect.xmax + 1;
    }
    else if (drawer_shown && main_window && drawer_rect.ymax + 1 < main.ymax - int(200.0f * s)) {
      /* And above a drawer along the bottom, for the same reason: with the drawer over the
       * view's lower part, what the view is centred on (the cube, as Shading or Geometry Nodes
       * opens with its drawer showing) sat half behind the drawer's top edge. */
      main.ymin = drawer_rect.ymax + 1;
    }
    set_rect(area, main);
    /* The main window's 3D view: its overlays keep inside the native chrome. */
    if (main_window && area->spacetype == SPACE_VIEW3D) {
      g_main_region = BKE_area_find_region_type(area, RGN_TYPE_WINDOW);
      g_main_win_ymax = full.ymax;
    }
    return;
  }
  if (role == Role::Drawer) {
    if (!drawer_shown) {
      g_drawer_rect_px = rcti{0, 0, 0, 0};
      set_rect(area, hidden_rect());
      return;
    }
    g_drawer_rect_px = drawer_rect;
    rcti r = drawer_rect;
    if (g_drawer_header_pt > 0.0f) {
      r.ymax -= int(g_drawer_header_pt * s);
    }
    set_rect(area, r);
    return;
  }
  const bool open = role == Role::DockOutliner ? g_dock_outliner : g_dock_properties;
  if (!open) {
    set_rect(area, hidden_rect());
    return;
  }
  g_dock_rect_px = dock;
  /* One editor open: it has the dock. Both: Outliner above Properties. */
  rcti r = dock;
  if (g_dock_outliner && g_dock_properties) {
    const int split = dock.ymax - int(float(BLI_rcti_size_y(&dock)) * 0.35f);
    if (role == Role::DockOutliner) {
      r.ymin = split + gap / 2;
    }
    else {
      r.ymax = split - gap / 2;
    }
  }
  if (role == Role::DockProperties) {
    r.ymax -= int(g_dock_properties_top_pt * s);
  }
  set_rect(area, r);
}

/** Hidden by Blender's own switch (View > Sidebar...; a region that hides with the one before
 * it, as the asset shelf's tab bar). A region the frame lets through that Blender hides would
 * show only its reopen arrow: the frame hides it too (else "a triangle shows up
 * with an empty interface"). */
static bool blender_hides(const ARegion *region)
{
  return (region->flag & RGN_FLAG_HIDDEN) ||
         ((region->alignment & RGN_ALIGN_HIDE_WITH_PREV) && region->prev &&
          (region->prev->flag & RGN_FLAG_HIDDEN));
}

static bool native_region_registered(const ARegion *region);

bool frame_drawer_sidebar_native(const int spacetype)
{
  return spacetype == SPACE_CLIP;
}

bool frame_region_hidden(const ScrArea *area, const ARegion *region)
{
  if (!frame_active() || area == nullptr || region == nullptr || ED_area_is_global(area)) {
    return false;
  }
  /* A fullscreen temporary space (Preferences, the file browser) keeps Blender's own regions:
   * the frame's rules are for the workspace's editors, and the native controls that would
   * replace them do not exist here — hiding, say, Preferences' navigation left it without
   * one, and a header-less view under a hidden top bar could not be navigated back from. */
  if (area_is_temp_space(area)) {
    return false;
  }
  const int type = region->regiontype;
  if (type == RGN_TYPE_HUD) {
    /* Blender's redo panel ("Adjust Last Operation"), in whichever editor the operator ran: the
     * touch layout's capsule and its native popover stand in for it (`redo_panel_wanted`). */
    return true;
  }
  if (ELEM(type, RGN_TYPE_TOOLS, RGN_TYPE_UI) && frame_drawer_sidebar_native(area->spacetype)) {
    /* (editors, 12-07: decision 40) The drawer's editor whose sidebar and tool region show
     * natively from the drawer's bar (its Sidebar button): Blender's own go there. */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && area_role(screen, area) == Role::Drawer) {
      return true;
    }
  }
  if (ELEM(type, RGN_TYPE_ASSET_SHELF, RGN_TYPE_ASSET_SHELF_HEADER) &&
      !ELEM(area->spacetype, SPACE_VIEW3D, SPACE_PROPERTIES, SPACE_OUTLINER))
  {
    /* Another editor as the main one (the node editor in Compositing): its asset shelf goes, as
     * the 3D view's does, until the Editors list brings it back (it lay under the puck). */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    return screen && frame_main_area(screen) == area &&
           (!g_show_asset_shelf || blender_hides(region));
  }
  if (type == RGN_TYPE_HEADER && g_main_header_native &&
      !ELEM(area->spacetype, SPACE_VIEW3D, SPACE_PROPERTIES, SPACE_OUTLINER))
  {
    /* Another editor as the main one, its header described (the Image Editor's): the native
     * groups in the floating row stand in for it. */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && frame_main_area(screen) == area) {
      return true;
    }
  }
  if (type == RGN_TYPE_HEADER && g_drawer_header_pt > 0.0f && g_drawer_header_native) {
    /* The drawer's editor with a native header in its bar (the Timeline's): the bar stands in
     * for it. */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && area_role(screen, area) == Role::Drawer) {
      return true;
    }
  }
  if (type == RGN_TYPE_UI && area->spacetype == SPACE_FILE) {
    /* -=S=- (interface, 12-10: decision 40) The File Browser's Directory Path bar (Back, Forward,
     * Parent, the folder, search, display, filter): its header's `path` and `file_view` groups,
     * where that header stands in for Blender's (`k_header_file_browser`). Not the Asset
     * Browser's. */
    const SpaceFile *sfile = reinterpret_cast<const SpaceFile *>(area->spacedata.first());
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && sfile && sfile->browse_mode == FILE_BROWSE_MODE_FILES &&
        ((g_main_header_native && frame_main_area(screen) == area) ||
         (g_drawer_header_pt > 0.0f && g_drawer_header_native &&
          area_role(screen, area) == Role::Drawer)))
    {
      return true;
    }
  }
  if ((type == RGN_TYPE_UI && area->spacetype == SPACE_ACTION) ||
      (type == RGN_TYPE_TOOLS && area->spacetype == SPACE_SPREADSHEET))
  {
    /* -=S=- (interface, 12-10: decision 40) In the drawer, the Dope Sheet's sidebar and the
     * Spreadsheet's dataset tree (its header's pickers choose the dataset): closed. Full screen,
     * the Editors list's "Blender's Sidebar" and "Blender's Toolbar" open them, by the main
     * editor's rules below. */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && area_role(screen, area) == Role::Drawer) {
      return true;
    }
  }
  if (type == RGN_TYPE_UI &&
      !ELEM(area->spacetype, SPACE_VIEW3D, SPACE_PROPERTIES, SPACE_OUTLINER))
  {
    /* Another editor as the main one (the Image Editor in Rendering, a node editor in Shading):
     * its sidebar is closed until the Editors list's "Blender's Sidebar" opens it, as the 3D
     * view's is. Its header and toolbar are its interface and stay. */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    return screen && frame_main_area(screen) == area && (!g_show_sidebar || blender_hides(region));
  }
  if (type == RGN_TYPE_TOOLS &&
      (ELEM(area->spacetype, SPACE_CLIP, SPACE_SPREADSHEET) ||
       (ELEM(area->spacetype, SPACE_SEQ, SPACE_NODE) &&
        native_region_registered(BKE_area_find_region_type(area, RGN_TYPE_WINDOW)))))
  {
    /* The Movie Clip editor as the main one: its tool region holds panels, not tools (Track,
     * Solve, Mask), and the dock's Tool tab shows them natively with its sidebar's
     * (`tooltab_clip_editor`); closed as its sidebar is, until the Editors list's "Blender's
     * Toolbar" opens it. The Video Sequencer and the node editors as the main one: while their
     * native canvas draws, its tool control holds their toolbar's tools, so the toolbar closes
     * the same way; with the canvas off (not the Touch style), Blender's toolbar stays. -=S=-
     * (interface, 12-10: decision 40) The Spreadsheet as the main one: its dataset tree, chosen
     * by its header's pickers, the same way. */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    /* (editors, 12-07: decision 40) The Video Sequencer and the node editors in the drawer: their
     * canvas's tool control holds the toolbar's tools there too (the clip editor's, its bar's
     * Sidebar button: #frame_drawer_sidebar_native, above). */
    if (screen && area_role(screen, area) == Role::Drawer) {
      return true;
    }
    return screen && frame_main_area(screen) == area && (!g_show_toolbar || blender_hides(region));
  }
  if (type == RGN_TYPE_FOOTER && ELEM(area->spacetype, SPACE_TEXT, SPACE_SPREADSHEET)) {
    /* (editors, 12-07: decision 40) The Text Editor's footer (its file and whether it is saved),
     * in the drawer and full screen. -=S=- (interface, 12-10) Its header says that line
     * (`k_header_text`'s `file` group), so it goes as the main editor with a native header as
     * well. The Spreadsheet's (its rows and columns): the pane's bar says it (`footer_detail`). */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && ((g_drawer_header_pt > 0.0f && area_role(screen, area) == Role::Drawer) ||
                   (frame_main_area_picked(screen) && frame_main_area(screen) == area) ||
                   (area->spacetype == SPACE_TEXT && g_main_header_native &&
                    frame_main_area(screen) == area)))
    {
      return true;
    }
  }
  if (type == RGN_TYPE_FOOTER && ELEM(area->spacetype, SPACE_SEQ, SPACE_ACTION)) {
    /* (editors, 12-07: decision 40) The Video Sequencer's playback footer: its native header
     * holds the same controls (`header_sequence_editor`'s playback, transport and frame groups),
     * where that header stands in for Blender's (the main editor's row, the drawer's bar). -=S=-
     * (interface, 12-10) The Dope Sheet's, the same: its header's playback groups (the
     * Timeline's, and the `ds_` ones in its other modes, `k_header_dopesheet`). */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && ((g_main_header_native && frame_main_area(screen) == area) ||
                   (g_drawer_header_pt > 0.0f && g_drawer_header_native &&
                    area_role(screen, area) == Role::Drawer)))
    {
      return true;
    }
  }
  switch (area->spacetype) {
    case SPACE_VIEW3D: {
      /* Native floating groups, the tool column and the dock replace these in the main
       * window's main 3D view (any other 3D view, in the drawer or another window, keeps
       * Blender's own). */
      wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
      wmWindow *win = wm ? wm->windows.first() : nullptr;
      const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
      if (screen == nullptr || frame_main_area(screen) != area) {
        return false;
      }
      /* A switch stays where what it opens has content of its own,
       * and goes where it would be empty or the native controls already have it. The header and
       * its tool settings (the top row's mode, menus and popovers; the dock's Tool tab) and the
       * toolbar (the tool column's own tools) are always hidden, in every mode. The sidebar
       * (Item, Tool, View) shows by its Editors list switch. Hidden by the frame, a region gets
       * no reopen arrow (`area.cc`), and takes no part in Blender's overlap fixing. */
      switch (type) {
        case RGN_TYPE_HEADER:
        case RGN_TYPE_TOOL_HEADER:
        case RGN_TYPE_TOOLS:
          return g_view3d_object_mode;
        case RGN_TYPE_UI:
          /* -=S=- (interface, 12-09) Native, the touch layout's glass panel is the sidebar. */
          if (g_view3d_sidebar_native) {
            return !g_view3d_sidebar_blender_draws || blender_hides(region);
          }
          return !g_show_sidebar || blender_hides(region);
        case RGN_TYPE_ASSET_SHELF:
        case RGN_TYPE_ASSET_SHELF_HEADER:
          /* SHARiT's own view shows the shelf, in the drawer's slot. */
          return true;
        default:
          return false;
      }
    }
    case SPACE_PROPERTIES:
      /* The native tab rail replaces the tab bar. */
      return ELEM(type, RGN_TYPE_HEADER, RGN_TYPE_NAV_BAR);
    case SPACE_OUTLINER:
#if defined(WITH_APPLE_CROSSPLATFORM)
      /* Its header, unless the display mode isn't native yet (sharit_outliner.mm): then Blender's
       * Outliner, header and all, so the mode can be switched back. */
      return type == RGN_TYPE_HEADER && outliner_area_mode_native(area);
#else
      /* No native SHARiT outliner view on Android: Blender's own Outliner stays, header and all
       * (there is no native mode to switch back from). This also keeps frame_region_hidden from
       * referencing outliner_area_mode_native, defined only in the iOS sharit_outliner.mm. */
      return false;
#endif
    default:
      return false;
  }
}

bool frame_area_hidden(const ScrArea *area)
{
  if (!frame_active() || area == nullptr) {
    return false;
  }
  /* A hidden area's rectangle is the off-window one. */
  return area->totrct.xmin == -8192 && area->totrct.xmax == -8192;
}

/** Only the main window's screen (the dock, its strip and the chrome are the main window's):
 * other windows (Preferences, with a popup being built) are left alone. */
static void refresh_main_screen()
{
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  if (bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr) {
    screen->do_refresh = true;
    ED_screen_areas_iter (win, screen, area) {
      ED_area_tag_redraw(area);
    }
  }
}

static void refresh_all_screens()
{
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  if (wm == nullptr) {
    return;
  }
  for (wmWindow &win : wm->windows) {
    if (bScreen *screen = WM_window_get_active_screen(&win)) {
      screen->do_refresh = true;
      ED_screen_areas_iter (&win, screen, area) {
        ED_area_tag_redraw(area);
      }
    }
  }
}

ScrArea *frame_dock_area(const int spacetype, rcti *r_rect)
{
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? static_cast<wmWindow *>(wm->windows.first()) : nullptr;
  bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  if (!frame_active() || !frame_dock_part_open(spacetype) || screen == nullptr) {
    return nullptr;
  }
  for (ScrArea &area : screen->areabase) {
    const Role role = area_role(screen, &area);
    if ((role == Role::DockOutliner && spacetype == SPACE_OUTLINER) ||
        (role == Role::DockProperties && spacetype == SPACE_PROPERTIES))
    {
      if (r_rect) {
        *r_rect = area.totrct;
      }
      return &area;
    }
  }
  return nullptr;
}

bool frame_dock_open()
{
  return dock_any();
}

void frame_dock_set(const bool open)
{
  if (open == g_dock_outliner && open == g_dock_properties) {
    return;
  }
  g_dock_outliner = g_dock_properties = open;
  refresh_main_screen();
}

bool frame_dock_part_open(const int spacetype)
{
  return spacetype == SPACE_OUTLINER    ? g_dock_outliner :
         spacetype == SPACE_PROPERTIES ? g_dock_properties :
                                         false;
}

void frame_dock_part_set(const int spacetype, const bool open)
{
  bool *part = spacetype == SPACE_OUTLINER    ? &g_dock_outliner :
               spacetype == SPACE_PROPERTIES ? &g_dock_properties :
                                               nullptr;
  if (part == nullptr || *part == open) {
    return;
  }
  *part = open;
  refresh_main_screen();
}

void frame_set_dock_bounds(const float top_pt, const float right_pt)
{
  if (top_pt != g_dock_top_pt || right_pt != g_dock_right_pt) {
    g_dock_top_pt = top_pt;
    g_dock_right_pt = right_pt;
    refresh_main_screen();
  }
}

bool frame_drawer_open()
{
  return g_drawer_open;
}

void frame_drawer_set(const bool open)
{
  if (open != g_drawer_open) {
    g_drawer_open = open;
    g_drawer_collapsed = false; /* Shown by its button: unfolded. */
    if (!open) {
      g_drawer_rect_px = rcti{0, 0, 0, 0};
    }
    refresh_main_screen();
  }
}

bool frame_drawer_collapsed()
{
  return g_drawer_open && g_drawer_collapsed;
}

void frame_drawer_collapsed_set(const bool collapsed)
{
  if (collapsed != g_drawer_collapsed) {
    g_drawer_collapsed = collapsed;
    if (collapsed) {
      g_drawer_rect_px = rcti{0, 0, 0, 0};
    }
    refresh_main_screen();
  }
}

float frame_drawer_side_pt()
{
  return (g_drawer_left && g_drawer_open && !g_drawer_collapsed && !frame_shelf_shown() &&
          BLI_rcti_size_x(&g_drawer_rect_px) > 0) ?
             float(g_drawer_rect_px.xmax + 1) / g_pixels_per_point :
             0.0f;
}

float frame_drawer_side_top_pt()
{
  return frame_drawer_side_pt() > 0.0f ? g_drawer_side_top_now_pt : 0.0f;
}

void frame_drawer_width_set(const float width_pt)
{
  const float width = std::max(width_pt, 0.0f);
  if (fabsf(width - g_drawer_width_pt) > 0.25f) {
    g_drawer_width_pt = width;
    refresh_main_screen();
  }
}

void frame_set_drawer_side_top(const float top_pt)
{
  if (fabsf(top_pt - g_drawer_side_top_pt) > 0.25f) {
    g_drawer_side_top_pt = top_pt;
    refresh_main_screen();
  }
}

float frame_drawer_height_pt()
{
  if (frame_shelf_shown()) {
    return frame_shelf_height_pt();
  }
  if (g_drawer_left) {
    return 0.0f; /* On the left edge: nothing along the bottom (#frame_drawer_side_pt). */
  }
  return (g_drawer_open && !g_drawer_collapsed && BLI_rcti_size_y(&g_drawer_rect_px) > 0) ?
             float(BLI_rcti_size_y(&g_drawer_rect_px) + 1) / g_pixels_per_point :
             0.0f;
}

static void shelf_height_set(float height_pt);

void frame_drawer_height_set(const float height_pt)
{
  if (frame_shelf_shown()) {
    shelf_height_set(height_pt);
    return;
  }
  const float height = std::max(height_pt, 0.0f);
  if (fabsf(height - g_drawer_height_pt) > 0.25f) {
    g_drawer_height_pt = height;
    refresh_main_screen();
  }
}

float frame_drawer_top_pt()
{
  if (frame_shelf_shown()) {
    return float(g_slot_top_px + 1) / g_pixels_per_point;
  }
  if (g_drawer_left) {
    return 0.0f; /* On the left edge: nothing along the bottom (#frame_drawer_side_pt). */
  }
  return (g_drawer_open && !g_drawer_collapsed && BLI_rcti_size_y(&g_drawer_rect_px) > 0) ?
             float(g_drawer_rect_px.ymax + 1) / g_pixels_per_point :
             0.0f;
}

float frame_drawer_base_pt()
{
  return float(g_drawer_base_px) / g_pixels_per_point;
}

float frame_drawer_divider_pt()
{
  return frame_drawer_top_pt();
}

float frame_drawer_hide_pt()
{
  return frame_shelf_shown() ? frame_shelf_row_pt() * 0.5f : 70.0f;
}

bool frame_drawer_shelf()
{
  return g_drawer_shelf;
}

void frame_drawer_shelf_set(const bool shelf)
{
  if (shelf != g_drawer_shelf) {
    g_drawer_shelf = shelf;
    refresh_main_screen();
  }
}

bool frame_shelf_shown()
{
  return frame_active() && g_shelf_shown;
}

static AssetShelf *main_shelf()
{
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  return main_view_shelf(win ? WM_window_get_active_screen(win) : nullptr);
}

float frame_shelf_height_pt()
{
  const AssetShelf *shelf = frame_shelf_shown() ? main_shelf() : nullptr;
  return shelf ? g_shelf_bar_pt + float(shelf_rows(shelf)) * g_shelf_row_pt + g_shelf_pad_pt :
                 0.0f;
}

float frame_shelf_row_pt()
{
  return frame_shelf_shown() ? g_shelf_row_pt : 0.0f;
}

void frame_shelf_metrics_set(const float bar_pt, const float row_pt, const float pad_pt)
{
  if (bar_pt <= 0.0f || row_pt <= 0.0f) {
    return;
  }
  if (fabsf(bar_pt - g_shelf_bar_pt) > 0.25f || fabsf(row_pt - g_shelf_row_pt) > 0.25f ||
      fabsf(pad_pt - g_shelf_pad_pt) > 0.25f)
  {
    g_shelf_bar_pt = bar_pt;
    g_shelf_row_pt = row_pt;
    g_shelf_pad_pt = pad_pt;
    refresh_main_screen();
  }
}

/** The shelf's height: the whole rows nearest `height_pt`, between one row and half of the room
 * under the top row (as the editors'), kept as the shelf's own row count (as its edge sets it in
 * Blender; saved with the 3D view, so each workspace has its own). */
static void shelf_height_set(const float height_pt)
{
  AssetShelf *shelf = frame_shelf_shown() ? main_shelf() : nullptr;
  if (shelf == nullptr) {
    return;
  }
  int rows = std::max(
      1, int(std::lround((height_pt - g_shelf_bar_pt - g_shelf_pad_pt) / g_shelf_row_pt)));
  const float room_pt = float(g_pane_rect_px.ymax - g_pane_rect_px.ymin) / g_pixels_per_point -
                        std::max(g_chrome.top, 64.0f);
  const int rows_max = std::max(
      1, int((room_pt * 0.5f - g_shelf_bar_pt - g_shelf_pad_pt) / g_shelf_row_pt));
  rows = std::min(rows, rows_max);
  if (rows == shelf->preferred_row_count) {
    return;
  }
  shelf->preferred_row_count = short(rows);
  refresh_main_screen();
}

void frame_drawer_workspace(const char *name)
{
  /* The main window's workspace and screen (the name alone would be the same workspace in every
   * file loaded this session). */
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  const WorkSpace *workspace = win ? WM_window_get_active_workspace(win) : nullptr;
  const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  const std::string now = std::string(name ? name : "") + "#" +
                          std::to_string(workspace ? workspace->id.session_uid : 0);
  if (now == g_drawer_workspace) {
    return;
  }
  if (g_fill_area != nullptr) {
    /* Left while its drawer's editor filled the screen: the workspace keeps its drawer as it was
     * before Fill Screen, open (the picks go with the screen). */
    g_fill_area = nullptr;
    g_fill_main_before = nullptr;
    g_drawer_open = true;
  }
  if (!g_drawer_workspace.empty()) {
    g_drawer_states[g_drawer_workspace] = {g_drawer_open,   g_drawer_collapsed, g_drawer_height_pt,
                                           g_drawer_detent, g_drawer_shelf,     g_drawer_width_pt};
  }
  g_drawer_workspace = now;
  DrawerState state;
  if (g_drawer_states.count(now)) {
    state = g_drawer_states[now]; /* As the user left it this session. */
  }
  else if (screen != nullptr && screen_roles(screen, false).drawer_opens) {
    /* Its first showing: a workspace with two main editors opens with the second one in sight,
     * at the drawer's large size (the user's decision 26, "as Blender arranges"). */
    state.open = true;
    state.detent = 2;
  }
  g_drawer_open = state.open;
  g_drawer_collapsed = state.collapsed;
  g_drawer_height_pt = state.height_pt;
  g_drawer_detent = state.detent;
  g_drawer_shelf = state.shelf;
  g_drawer_width_pt = state.width_pt;
  if (!g_drawer_open || g_drawer_collapsed) {
    g_drawer_rect_px = rcti{0, 0, 0, 0};
  }
  refresh_main_screen();
}

int frame_drawer_detent()
{
  return g_drawer_detent;
}

void frame_drawer_detent_set(const int detent)
{
  const int d = std::clamp(detent, 0, 2);
  if (d != g_drawer_detent || g_drawer_height_pt > 0.0f) {
    g_drawer_detent = d;
    g_drawer_height_pt = 0.0f; /* A size picked from the list replaces a dragged height. */
    refresh_main_screen();
  }
}

void frame_drawer_area_set(const ScrArea *area)
{
  if (area != g_drawer_pick) {
    g_drawer_pick = area;
    refresh_main_screen();
  }
}

void frame_main_area_set(const ScrArea *area)
{
  if (area == nullptr && frame_drawer_filled()) {
    /* The Editors list's way back while the drawer's editor fills the screen: as Exit Full
     * Screen, everything as it was. */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    fill_leave(win ? WM_window_get_active_screen(win) : nullptr);
    refresh_main_screen();
    return;
  }
  if (area != g_main_pick) {
    g_fill_area = nullptr; /* Another editor full screen: Fill Screen is over, the drawer stays shut. */
    g_main_pick = area;
    if (area != nullptr && area == g_drawer_pick) {
      g_drawer_pick = nullptr;
    }
    refresh_main_screen();
  }
}

bool frame_main_area_picked(const bScreen *screen)
{
  if (screen == nullptr || g_main_pick == nullptr) {
    return false;
  }
  for (const ScrArea &area : screen->areabase) {
    if (&area == g_main_pick) {
      /* The workspace's own main editor picked is no pick (it was listed twice). */
      return &area != frame_default_main_area(screen);
    }
  }
  return false;
}

ScrArea *frame_drawer_area(const bScreen *screen, rcti *r_rect)
{
  if (!frame_active() || screen == nullptr) {
    return nullptr;
  }
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    if (area_role(screen, &area) == Role::Drawer) {
      if (r_rect) {
        *r_rect = g_drawer_open ? area.totrct : rcti{0, 0, 0, 0};
      }
      return &area;
    }
  }
  return nullptr;
}

int frame_drawer_areas(const bScreen *screen, ScrArea **r_areas, const int areas_num)
{
  ScrArea *all[64];
  const int n = frame_other_areas(screen, all, 64);
  int out = 0;
  for (int i = 0; i < n && out < areas_num; i++) {
    if (all[i]->spacetype != SPACE_VIEW3D) {
      r_areas[out++] = all[i];
    }
  }
  return out;
}

int frame_other_areas(const bScreen *screen, ScrArea **r_areas, const int areas_num)
{
  int n = 0;
  if (!frame_active() || screen == nullptr) {
    return 0;
  }
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    const Role role = area_role(screen, &area);
    if (ELEM(role, Role::Drawer, Role::Hidden) && n < areas_num) {
      r_areas[n++] = &area;
    }
  }
  return n;
}

void frame_set_drawer_header(const float height_pt, const bool native_header)
{
  if (height_pt != g_drawer_header_pt || native_header != g_drawer_header_native) {
    g_drawer_header_pt = height_pt;
    g_drawer_header_native = native_header;
    refresh_main_screen();
  }
}

void frame_set_main_view_floor(const float height_pt)
{
  if (fabsf(height_pt - g_main_view_floor_pt) > 0.5f) {
    g_main_view_floor_pt = height_pt;
    refresh_main_screen();
  }
}

void frame_set_main_bar(const float height_pt)
{
  if (height_pt != g_main_bar_pt) {
    g_main_bar_pt = height_pt;
    refresh_main_screen();
  }
}

/** `area` is still one of `screen`'s editors (a pick is kept by address only). */
static bool screen_has_area(const bScreen *screen, const ScrArea *area)
{
  if (screen == nullptr || area == nullptr) {
    return false;
  }
  for (const ScrArea &a : screen->areabase) {
    if (&a == area) {
      return true;
    }
  }
  return false;
}

bool frame_drawer_filled()
{
  return g_fill_area != nullptr && g_main_pick == g_fill_area;
}

/** Leaves Fill Screen as it was entered: the main editor of before, the drawer's editor back in
 * the drawer, the drawer open (its size was never touched). */
static void fill_leave(const bScreen *screen)
{
  const ScrArea *filled = g_fill_area;
  g_fill_area = nullptr;
  g_main_pick = screen_has_area(screen, g_fill_main_before) ? g_fill_main_before : nullptr;
  g_fill_main_before = nullptr;
  g_drawer_pick = filled;
  g_drawer_open = true;
  g_drawer_collapsed = false;
}

void frame_drawer_fill_set(const bScreen *screen, const bool fill)
{
  if (screen == nullptr) {
    return;
  }
  if (fill) {
    ScrArea *drawer = screen_roles(screen, true).drawer;
    if (drawer == nullptr || !g_drawer_open || g_drawer_collapsed || g_drawer_shelf) {
      return; /* Nothing in the drawer to fill the screen with. */
    }
    g_fill_main_before = g_main_pick;
    g_fill_area = drawer;
    g_main_pick = drawer;
    g_drawer_pick = drawer; /* (Its place when it comes back; as the main editor it is no drawer editor.) */
    g_drawer_open = false;
    refresh_main_screen();
    return;
  }
  if (frame_drawer_filled()) {
    fill_leave(screen);
  }
  else {
    /* An editor put full screen from the Editors list: the workspace's own main editor again. */
    g_fill_area = nullptr;
    g_main_pick = nullptr;
  }
  refresh_main_screen();
}

bool frame_drawer_rect(rcti *r_rect)
{
  if (BLI_rcti_size_y(&g_drawer_rect_px) <= 0 || !g_drawer_open || g_drawer_collapsed) {
    return false;
  }
  *r_rect = g_drawer_rect_px;
  return true;
}

void frame_set_dock_properties_top(const float top_pt)
{
  if (top_pt != g_dock_properties_top_pt) {
    g_dock_properties_top_pt = top_pt;
    refresh_main_screen();
  }
}

/* The glass dock: the regions shown natively. The address is a number to compare, never read
 * through: Blender may have freed the region before its owner says it is no longer native (an
 * Outliner whose screen went). What the list needs of a region is noted when it is registered,
 * while it exists. */
struct NativeRegion {
  short regiontype = 0;
};
static std::map<const ARegion *, NativeRegion> g_native_regions;

static bool native_region_registered(const ARegion *region)
{
  return region != nullptr && g_native_regions.count(region) != 0;
}

/** Every region that exists in the file (its address): the areas' regions of every screen, the
 * regions kept by an area's editors that are not shown, and the screens' own (popups).
 * Development only (#frame_native_regions_count); see #region_exists for the tick. */
static std::set<const ARegion *> regions_that_exist()
{
  std::set<const ARegion *> regions;
  if (G_MAIN == nullptr) {
    return regions;
  }
  for (bScreen &screen : G_MAIN->screens) {
    for (ARegion &region : screen.regionbase) {
      regions.insert(&region);
    }
    for (ScrArea &area : screen.areabase) {
      for (ARegion &region : area.regionbase) {
        regions.insert(&region);
      }
      for (SpaceLink &link : area.spacedata) {
        for (ARegion &region : link.regionbase) {
          regions.insert(&region);
        }
      }
    }
  }
  return regions;
}

/** A region the TOOLS rule reads: a Sequencer's or a node editor's WINDOW region (in any window).
 * An area changed from the Sequencer (or a node editor) to another editor unregisters its region
 * after it stopped being one, so this is false then and nothing is refreshed: none is needed, the
 * area's new editor is laid out by Blender's own editor change (`ED_area_newspace` re-inits it) and
 * follows its own rules, and the TOOLS rule no longer reads that area. */
static bool tools_rule_reads(const ARegion *region, const short regiontype)
{
  /* (\a region may be gone: it is only compared with the regions that exist.) */
  if (region == nullptr || regiontype != RGN_TYPE_WINDOW) {
    return false;
  }
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  for (wmWindow *win = wm ? wm->windows.first() : nullptr; win; win = win->next) {
    bScreen *screen = WM_window_get_active_screen(win);
    if (screen == nullptr) {
      continue;
    }
    for (ScrArea &area : screen->areabase) {
      if (ELEM(area.spacetype, SPACE_SEQ, SPACE_NODE) &&
          BKE_area_find_region_type(&area, RGN_TYPE_WINDOW) == region)
      {
        return true;
      }
    }
  }
  return false;
}
static bool g_native_hidden = false;

/** The window is put together again (the dock's regions are drawn another way). */
static void native_regions_changed()
{
  if (frame_active() && dock_any()) {
    WM_main_add_notifier(NC_WINDOW, nullptr);
  }
}

bool frame_region_native(const ARegion *region)
{
  return !g_native_hidden && g_native_regions.count(region) != 0;
}

/** Drops the entries of regions that no longer exist (every tick, #frame_tick), so that a new
 * region Blender makes at the same address is not taken for the old one. */
/** Whether a region at that address exists in the file (the address only compared). */
static bool region_exists(const ARegion *region)
{
  if (G_MAIN == nullptr) {
    return false;
  }
  for (bScreen &screen : G_MAIN->screens) {
    for (ARegion &other : screen.regionbase) {
      if (&other == region) {
        return true;
      }
    }
    for (ScrArea &area : screen.areabase) {
      for (ARegion &other : area.regionbase) {
        if (&other == region) {
          return true;
        }
      }
      for (SpaceLink &link : area.spacedata) {
        for (ARegion &other : link.regionbase) {
          if (&other == region) {
            return true;
          }
        }
      }
    }
  }
  return false;
}

static void native_regions_prune()
{
  /* (Every tick: a walk for each entry, a handful, and nothing allocated.) */
  bool dropped = false;
  for (auto it = g_native_regions.begin(); it != g_native_regions.end();) {
    if (!region_exists(it->first)) {
      it = g_native_regions.erase(it);
      dropped = true;
    }
    else {
      ++it;
    }
  }
  if (dropped) {
    native_regions_changed();
  }
}

void frame_native_regions_count(int *r_regions, int *r_gone)
{
  const std::set<const ARegion *> exist = regions_that_exist();
  *r_regions = int(g_native_regions.size());
  *r_gone = 0;
  for (const auto &item : g_native_regions) {
    *r_gone += exist.count(item.first) == 0 ? 1 : 0;
  }
}

void frame_region_native_set(const ARegion *region, const bool native)
{
  /* (With \a native false the region may be freed already: nothing here reads through it.) */
  const auto found = g_native_regions.find(region);
  if ((found != g_native_regions.end()) == native) {
    return;
  }
  short regiontype = 0;
  if (native) {
    regiontype = region->regiontype;
    g_native_regions[region] = {regiontype};
  }
  else {
    regiontype = found->second.regiontype;
    g_native_regions.erase(found);
  }
  native_regions_changed();
  if (tools_rule_reads(region, regiontype)) {
    /* The TOOLS rule reads the registration (S5a, C6): the layout asks again, only for the regions
     * it reads (any other editor's layout left as it is: a whole refresh moved the Dope Sheet's view
     * a pixel when its canvas went). */
    refresh_main_screen();
  }
}

void frame_native_hidden_set(const bool hidden)
{
  if (hidden != g_native_hidden) {
    g_native_hidden = hidden;
    if (!g_native_regions.empty()) {
      native_regions_changed();
    }
  }
}

bool frame_dock_bottom_check(char *r_text, const int text_size)
{
  rcti dock;
  if (!frame_dock_part_open(SPACE_PROPERTIES) || !frame_dock_area(SPACE_PROPERTIES, &dock)) {
    if (!frame_dock_part_open(SPACE_OUTLINER) || !frame_dock_area(SPACE_OUTLINER, &dock)) {
      snprintf(r_text, size_t(text_size), "the dock is closed");
      return true;
    }
  }
  const float s = g_pixels_per_point;
  const bool drawer = BLI_rcti_size_y(&g_drawer_rect_px) > 0;
  const bool shelf = g_shelf_shown && g_slot_top_px > 0;
  const int want = (shelf  ? g_slot_top_px :
                    drawer ? g_drawer_rect_px.ymax :
                             g_drawer_base_px) +
                   int(10.0f * s);
  snprintf(r_text, size_t(text_size), "the dock's bottom %.1f pt, %s's top + 10 pt %.1f pt",
           float(dock.ymin) / s,
           shelf  ? "the asset shelf" :
           drawer ? "the drawer" :
                    "the status bar",
           float(want) / s);
  return abs(dock.ymin - want) <= 2;
}

bool frame_area_floats(const ScrArea *area)
{
  if (!frame_active() || area == nullptr || frame_area_hidden(area)) {
    return false;
  }
  if (g_drawer_open && BLI_rcti_size_x(&g_drawer_rect_px) > 0 &&
      BLI_rcti_inside_rcti(&g_drawer_rect_px, &area->totrct))
  {
    return true; /* The drawer's editor. */
  }
  return ELEM(area->spacetype, SPACE_OUTLINER, SPACE_PROPERTIES) &&
         frame_dock_part_open(area->spacetype) &&
         BLI_rcti_inside_rcti(&g_dock_rect_px, &area->totrct);
}

/** The radius of SHARiT's cards and the dock (points); Blender's editors in Touch match it. */
static constexpr float k_card_radius_pt = 14.0f;

bool frame_area_rounded(const ScrArea *area)
{
  if (!frame_active() || area == nullptr || frame_area_hidden(area)) {
    return false;
  }
  if (frame_area_floats(area)) {
    return true;
  }
  /* Another editor as the main one (the main window's; a 3D view fills the window). */
  if (area->spacetype == SPACE_VIEW3D || ED_area_is_global(area)) {
    return false;
  }
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  return screen && frame_main_area(screen) == area;
}

void frame_area_corner_radii(const ScrArea *area, float r_radii[4])
{
  const float r = k_card_radius_pt * g_pixels_per_point;
  r_radii[0] = r_radii[1] = r_radii[2] = r_radii[3] = r;
  const bool drawer = g_drawer_open && BLI_rcti_size_x(&g_drawer_rect_px) > 0 &&
                      BLI_rcti_inside_rcti(&g_drawer_rect_px, &area->totrct);
  if (drawer) {
    /* On the status bar: the bottom corners square (the bar continues the surface). */
    r_radii[2] = r_radii[3] = 0.0f;
  }
}

bool frame_area_covered(const ScrArea *area, const int xy[2])
{
  if (!frame_active() || area == nullptr || !(dock_any() || g_drawer_open) ||
      frame_area_floats(area))
  {
    return false;
  }
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  if (screen == nullptr || BLI_findindex(&screen->areabase, area) == -1) {
    return false; /* Another window's area (Preferences...). */
  }
  for (const ScrArea &a : screen->areabase) {
    if (&a != area && frame_area_floats(&a) && BLI_rcti_isect_pt_v(&a.totrct, xy)) {
      return true;
    }
  }
  return false;
}

void frame_set_chrome(const float top_pt, const float left_pt, const float right_x_pt)
{
  Chrome c;
  c.top = top_pt;
  c.left = left_pt;
  c.right_x = right_x_pt;
  if (c != g_chrome) {
    g_chrome = c;
    g_chrome_dirty = true;
  }
}

void frame_view3d_object_mode_set(const bool object_mode)
{
  if (object_mode != g_view3d_object_mode) {
    g_view3d_object_mode = object_mode;
    if (frame_active()) {
      refresh_main_screen();
    }
  }
}

bool frame_blender_region_shown(const int regiontype)
{
  switch (regiontype) {
    case RGN_TYPE_HEADER:
    case RGN_TYPE_TOOL_HEADER:
      return g_show_header || !g_view3d_object_mode;
    case RGN_TYPE_TOOLS:
      return g_show_toolbar || !g_view3d_object_mode;
    case RGN_TYPE_UI:
      return g_show_sidebar;
    case RGN_TYPE_ASSET_SHELF:
    case RGN_TYPE_ASSET_SHELF_HEADER:
      return g_show_asset_shelf;
    default:
      return false;
  }
}

static std::map<const ScrArea *, std::string> &status_texts()
{
  static std::map<const ScrArea *, std::string> map;
  return map;
}

void frame_area_status_text_set(const ScrArea *area, const char *str)
{
  if (area == nullptr) {
    return;
  }
  if (str) {
    status_texts()[area] = str;
  }
  else {
    status_texts().erase(area);
  }
}

void frame_area_status_texts_prune(const std::function<bool(const ScrArea *)> &keep)
{
  for (auto it = status_texts().begin(); it != status_texts().end();) {
    if (keep(it->first)) {
      ++it;
    }
    else {
      it = status_texts().erase(it);
    }
  }
}

const char *frame_area_status_text(const ScrArea *area)
{
  auto found = status_texts().find(area);
  return found != status_texts().end() ? found->second.c_str() : nullptr;
}

bool frame_area_header_native(const bScreen *screen, const ScrArea *area)
{
  /* (editors, 12-09) As the Video Sequencer's footer above asks it. */
  return screen != nullptr && area != nullptr &&
         ((g_main_header_native && frame_main_area(screen) == area) ||
          (g_drawer_header_pt > 0.0f && g_drawer_header_native &&
           area_role(screen, area) == Role::Drawer));
}

void frame_main_header_native_set(const bool native)
{
  if (native != g_main_header_native) {
    g_main_header_native = native;
    if (frame_active()) {
      refresh_main_screen();
    }
  }
}

void frame_view3d_sidebar_native_set(const bool native)
{
  if (native != g_view3d_sidebar_native) {
    g_view3d_sidebar_native = native;
    if (frame_active()) {
      refresh_main_screen();
    }
  }
}

void frame_view3d_sidebar_blender_draws_set(const bool blender_draws)
{
  if (blender_draws != g_view3d_sidebar_blender_draws) {
    g_view3d_sidebar_blender_draws = blender_draws;
    if (frame_active()) {
      refresh_main_screen();
    }
  }
}

void frame_blender_region_set(const int regiontype, const bool show)
{
  bool *flag = ELEM(regiontype, RGN_TYPE_HEADER, RGN_TYPE_TOOL_HEADER) ? &g_show_header :
               regiontype == RGN_TYPE_TOOLS                              ? &g_show_toolbar :
               regiontype == RGN_TYPE_UI                                 ? &g_show_sidebar :
               ELEM(regiontype, RGN_TYPE_ASSET_SHELF, RGN_TYPE_ASSET_SHELF_HEADER) ?
                                                                           &g_show_asset_shelf :
                                                                           nullptr;
  if (flag && *flag != show) {
    *flag = show;
    refresh_main_screen();
  }
}

static void chrome_room(rcti *rect);

void frame_overlap_rect(const ScrArea *area, rcti *rect)
{
  if (!frame_active() || area == nullptr || area->spacetype != SPACE_VIEW3D ||
      g_main_region == nullptr || g_chrome.top <= 0.0f ||
      BKE_area_find_region_type(area, RGN_TYPE_WINDOW) != g_main_region)
  {
    return;
  }
  /* The room the native controls leave free: Blender's own regions over the view (toolbar,
   * sidebar, header, tool settings, asset shelf) are laid out in it. */
  chrome_room(rect);
  /* A little under the floating groups (not edge to edge with them), and the native spacing
   * (10 pt) from the tool column and the dock or right column: the sidebar opened from the
   * Editors list stands beside the dock as a group does. */
  rect->ymax -= int(8.0f * g_pixels_per_point);
  if (BLI_rcti_size_x(rect) > int(440.0f * g_pixels_per_point)) {
    rect->xmin += int(10.0f * g_pixels_per_point);
    rect->xmax -= int(10.0f * g_pixels_per_point);
  }
  /* And right of the puck's home (bottom left), as the drawer is: the asset shelf and the redo
   * panel sit along the bottom and would go under it. */
  const int left = int(192.0f * g_pixels_per_point);
  if (BLI_rcti_size_x(rect) > left + int(400.0f * g_pixels_per_point)) {
    rect->xmin = std::max(rect->xmin, left);
  }
}

void frame_visible_rect(const ARegion *region, rcti *rect)
{
  if (!frame_active() || region == nullptr || region != g_main_region || g_chrome.top <= 0.0f) {
    return;
  }
  chrome_room(rect);
  /* Blender's own regions over the view (toolbar, header, sidebar, asset shelf): they sit inside
   * the native controls, not at the view's edges, so Blender's own test (a region at the very
   * edge) doesn't take them off the visible rectangle. Done here by their side. */
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  ScrArea *area = screen ? frame_main_area(screen) : nullptr;
  if (area == nullptr || BKE_area_find_region_type(area, RGN_TYPE_WINDOW) != region) {
    return;
  }
  rcti r = *rect;
  for (const ARegion &other : area->regionbase) {
    if (&other == region || !other.overlap || other.winx <= 8 || other.winy <= 8 ||
        (other.flag & (RGN_FLAG_HIDDEN | RGN_FLAG_TOO_SMALL)) ||
        !BLI_rcti_isect(&r, &other.winrct, nullptr))
    {
      continue;
    }
    switch (RGN_ALIGN_ENUM_FROM_MASK(other.alignment)) {
      case RGN_ALIGN_LEFT:
        r.xmin = std::max(r.xmin, other.winrct.xmax + 1);
        break;
      case RGN_ALIGN_RIGHT:
        r.xmax = std::min(r.xmax, other.winrct.xmin - 1);
        break;
      case RGN_ALIGN_TOP:
        r.ymax = std::min(r.ymax, other.winrct.ymin - 1);
        break;
      case RGN_ALIGN_BOTTOM:
        r.ymin = std::max(r.ymin, other.winrct.ymax + 1);
        break;
      default:
        break;
    }
  }
  if (BLI_rcti_size_x(&r) > int(200.0f * g_pixels_per_point) &&
      BLI_rcti_size_y(&r) > int(200.0f * g_pixels_per_point))
  {
    *rect = r;
  }
}

/** The room the native controls leave free in the main 3D view. */
static void chrome_room(rcti *rect)
{
  const float s = g_pixels_per_point;
  rcti r = *rect;
  r.ymax = std::min(r.ymax, g_main_win_ymax - int(g_chrome.top * s));
  r.xmin = std::max(r.xmin, int(g_chrome.left * s));
  if (g_chrome.right_x > 0.0f) {
    r.xmax = std::min(r.xmax, int(g_chrome.right_x * s));
  }
  if (dock_any() && BLI_rcti_size_x(&g_dock_rect_px) > 0) {
    /* The dock floats over the view: the overlays stay left of it (Blender's own offsets keep
     * them clear of its edge). */
    r.xmax = std::min(r.xmax, g_dock_rect_px.xmin);
  }
  if (g_drawer_open && BLI_rcti_size_y(&g_drawer_rect_px) > 0) {
    /* And above the drawer, while this workspace shows one. */
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    rcti drawer;
    if (screen && !g_drawer_left && frame_drawer_area(screen, &drawer) &&
        BLI_rcti_size_y(&drawer) > 0)
    {
      r.ymin = std::max(r.ymin, drawer.ymax);
    }
  }
  if (g_shelf_shown && g_slot_top_px > 0) {
    /* And above the asset shelf in the slot. */
    r.ymin = std::max(r.ymin, g_slot_top_px);
  }
  /* Never less than a usable view (a narrow window keeps Blender's own rectangle). */
  if (BLI_rcti_size_x(&r) > int(200.0f * s) && BLI_rcti_size_y(&r) > int(200.0f * s)) {
    *rect = r;
  }
}

/** `a` less `b`, as up to four rectangles (inclusive pixel bounds). */
static void rect_subtract(const rcti &a, const rcti &b, Vector<rcti> &r_out)
{
  rcti isect;
  if (!BLI_rcti_isect(&a, &b, &isect)) {
    r_out.append(a);
    return;
  }
  if (isect.ymax < a.ymax) { /* Above. */
    r_out.append(rcti{a.xmin, a.xmax, isect.ymax + 1, a.ymax});
  }
  if (isect.ymin > a.ymin) { /* Below. */
    r_out.append(rcti{a.xmin, a.xmax, a.ymin, isect.ymin - 1});
  }
  if (isect.xmin > a.xmin) { /* Left, beside the intersection. */
    r_out.append(rcti{a.xmin, isect.xmin - 1, isect.ymin, isect.ymax});
  }
  if (isect.xmax < a.xmax) { /* Right. */
    r_out.append(rcti{isect.xmax + 1, a.xmax, isect.ymin, isect.ymax});
  }
}

void frame_draw_gaps(wmWindow *win)
{
  bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  if (screen == nullptr) {
    return;
  }
  rcti window;
  BLI_rcti_init(&window, 0, WM_window_native_pixel_x(win) - 1, 0,
                WM_window_native_pixel_y(win) - 1);
  Vector<rcti> free_rects = {window};
  auto cover = [&](const ScrArea &area) {
    if (frame_area_hidden(&area) || BLI_rcti_is_empty(&area.totrct)) {
      return;
    }
    Vector<rcti> next;
    for (const rcti &r : free_rects) {
      rect_subtract(r, area.totrct, next);
    }
    free_rects = std::move(next);
  };
  ED_screen_areas_iter (win, screen, area) {
    cover(*area);
  }
  {
    /* Development trace, when it changes: what the fill covers. */
    static std::string last;
    std::string list;
    for (const rcti &r : free_rects) {
      char buf[64];
      snprintf(buf, sizeof(buf), " %d..%d x %d..%d", r.xmin, r.xmax, r.ymin, r.ymax);
      list += buf;
    }
    if (list != last) {
      last = list;
      trace("frame gaps: %d rects:%s", int(free_rects.size()), list.c_str());
    }
  }
  if (free_rects.is_empty()) {
    return;
  }
  /* The 3D view's own background: the view seems to run on under the dock (the editors' border
   * color read as a black band). */
  float color[4];
  ui::theme::get_color_type_4fv(TH_BACK, SPACE_VIEW3D, color);
  color[3] = 1.0f;
  GPUVertFormat *format = immVertexFormat();
  const uint pos = GPU_vertformat_attr_add(
      format, "pos", blender::gpu::VertAttrType::SFLOAT_32_32);
  immBindBuiltinProgram(GPU_SHADER_3D_UNIFORM_COLOR);
  immUniformColor4fv(color);
  for (const rcti &r : free_rects) {
    immRectf(pos, float(r.xmin), float(r.ymin), float(r.xmax + 1), float(r.ymax + 1));
  }
  immUnbindProgram();
}

/** Each main-loop tick: the frame turning on or off (style change, development switch) lays the
 * screens out again. */
#if defined(WITH_APPLE_CROSSPLATFORM)
/* The editor pick-up toggle is an Apple GHOST responsibility (GHOST_WindowIOS.mm of -=S-=-): on
 * iOS "finger held, then dragged" picks the editor up (Classic Desktop), and Blender turns that
 * off only while Classic Touch's frame is up. The Android GHOST (SDL3) has no editor pick-up
 * gesture and no such symbol, so declaration and call stay inside this guard (no stub, no
 * substitute; the Android gestures are untouched). */
extern "C" void GHOST_iosSetEditorPickUp(bool on);
#endif

void frame_tick()
{
  native_regions_prune();
#if defined(WITH_APPLE_CROSSPLATFORM)
  /* Editors are picked up (a finger held, then dragged) only where the frame is off: in Classic
   * Touch a drag is never "held" (it orbits, scrolls or runs the tool). */
  {
    static int told = -1;
    const int pick_up = frame_active() ? 0 : 1;
    if (pick_up != told) {
      told = pick_up;
      GHOST_iosSetEditorPickUp(pick_up != 0);
    }
  }
#endif
  if (g_chrome_dirty) {
    /* The native chrome moved (built, rotated, the dock opened): the overlays follow. */
    g_chrome_dirty = false;
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    ScrArea *area = screen ? frame_main_area(screen) : nullptr;
    ARegion *region = area ? BKE_area_find_region_type(area, RGN_TYPE_WINDOW) : nullptr;
    if (region && region == g_main_region) {
      region->runtime->visible_rect = rcti{};
      ED_region_tag_redraw(region);
      if (g_show_sidebar || (g_view3d_sidebar_native && g_view3d_sidebar_blender_draws)) {
        /* Blender's sidebar is laid out in the room the chrome leaves: it follows (the dock's
         * tab rail comes after the dock opens, and the sidebar stayed under it). */
        refresh_main_screen();
      }
    }
    else if (area && area->spacetype != SPACE_VIEW3D) {
      refresh_main_screen(); /* Another editor full screen sits under the native top row. */
    }
  }
  if (g_slot_dirty) {
    /* The slot's top moved after the dock was placed (the shelf sizes itself as it draws): the
     * dock follows. */
    g_slot_dirty = false;
    refresh_main_screen();
  }
  {
    /* Another workspace (another screen): the picks were the old screen's editors. */
    static const bScreen *last_screen = nullptr;
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen != last_screen) {
      last_screen = screen;
      g_main_pick = nullptr;
      g_drawer_pick = nullptr;
      if (g_fill_area != nullptr) {
        /* Left while its drawer's editor filled the screen (and before the layout named the new
         * workspace, #frame_drawer_workspace): its drawer is kept as it was before, open. */
        g_fill_area = nullptr;
        g_fill_main_before = nullptr;
        g_drawer_open = true;
      }
    }
  }
  static bool was_active = false;
  const bool active = frame_active();
  if (active != was_active) {
    was_active = active;
    trace("frame: %s", active ? "Classic Touch's frame on" : "off");
    refresh_all_screens();
  }
}

/** `BKE_screen_area_map_find_area_xy` in the frame: by run-time rectangle, the smallest one
 * that holds the point (a dock editor over the main one), never a hidden area. */
static bool area_find_cb(const ScrAreaMap *areamap,
                         const int spacetype,
                         const int xy[2],
                         ScrArea **r_area)
{
  if (!frame_active()) {
    return false;
  }
  ScrArea *best = nullptr;
  for (ScrArea &area : const_cast<ScrAreaMap *>(areamap)->areabase) {
    if (frame_area_hidden(&area) || !BLI_rcti_isect_pt_v(&area.totrct, xy)) {
      continue;
    }
    if (!best || BLI_rcti_size_x(&area.totrct) * BLI_rcti_size_y(&area.totrct) <
                     BLI_rcti_size_x(&best->totrct) * BLI_rcti_size_y(&best->totrct))
    {
      best = &area;
    }
  }
  *r_area = (best && ELEM(spacetype, SPACE_TYPE_ANY, best->spacetype)) ? best : nullptr;
  return true;
}

void frame_register()
{
  static bool done = false;
  if (!done) {
    done = true;
    BKE_screen_area_frame_find_cb = area_find_cb;
  }
}

}  // namespace blender::ed::sharit
