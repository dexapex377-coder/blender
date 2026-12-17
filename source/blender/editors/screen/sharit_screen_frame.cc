/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edscreen
 *
 * Touch UI screen frame (ported from SHARiT Classic Touch). Run-time rectangles
 * only: nothing it does is written to a file.
 */

#include "BKE_global.hh"
#include "BKE_main.hh"
#include "BKE_screen.hh"
#include "BKE_wm_runtime.hh"

#include <cstdio>
#include <sys/stat.h>

#include "BLI_listbase_iterator.hh"
#include "BLI_listbase.hh"
#include "BLI_rect.hh"
#include <cstdio>
#include <cstring>
#include <time.h>
#include <sys/stat.h>

#include <pthread.h>

#include "BLI_time.hh"
#include "BLI_vector.hh"

#include "GPU_immediate.hh"
#include "GPU_shader.hh"
#include "GPU_state.hh"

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

namespace blender::ed::touch {

/* -------------------------------------------------------------------- */
/** \name Startup Diagnostics
 * \{ */

/* Temporary diagnostic instrumentation for startup crash investigation.
 * Prefix: BLENDER_STARTUP_DIAG. Logs timestamp, thread ID, phase, entry/exit,
 * and result to stderr. */
#if !defined(BLENDER_DIAG)
#  define BLENDER_DIAG(phase, msg) \
  do { \
    struct timespec __diag_ts = {0, 0}; \
    if (clock_gettime(CLOCK_MONOTONIC, &__diag_ts) != 0) { \
      __diag_ts.tv_sec = 0; \
      __diag_ts.tv_nsec = 0; \
    } \
    fprintf(stderr, "BLENDER_STARTUP_DIAG [%ld.%09ld] [%lu] %s %s\n", \
            (long)__diag_ts.tv_sec, (long)__diag_ts.tv_nsec, \
            (unsigned long)pthread_self(), phase, msg); \
  } while (0)
#endif

/** \} */

/** The dock's two editors, each opened on its own (one button each). */
static bool g_dock_outliner = false;
static bool g_dock_properties = false;
static bool dock_any()
{
  return g_dock_outliner || g_dock_properties;
}

/** The drawer: one more of the workspace's editors (the Timeline first),
 * floating along the bottom of the main editor. Which editor (the user's pick;
 * else the first timeline-type one) and the editor picked to fill the window
 * are kept by address only and looked up in the screen before use (never read
 * through). */
static bool g_drawer_open = false;
static int g_drawer_detent = 1;
static const ScrArea *g_drawer_pick = nullptr;
static const ScrArea *g_main_pick = nullptr;
static rcti g_drawer_rect_px = {0, 0, 0, 0};

/** Folded down to its handle; the height the user dragged it to (points; 0:
 * the detent's); the status bar's top (the drawer's bottom edge), in pixels;
 * each workspace's own state. */
static bool g_drawer_collapsed = false;
static float g_drawer_height_pt = 0.0f;
static int g_drawer_base_px = 0;

/** The drawer's edge in this workspace: the left edge where Blender has the
 * drawer's editor beside the main one (UV Editing, Texture Paint), else the
 * bottom (#ScreenRoles); the width the user dragged a side drawer to (points;
 * 0: half the window); and where a side drawer starts under the native rows at
 * the window's top (points from the top; 0: the default). */
static bool g_drawer_left = false;
static float g_drawer_width_pt = 0.0f;
static float g_drawer_side_top_pt = 0.0f;
static float g_drawer_side_top_now_pt = 0.0f;

struct DrawerState {
  bool open = false;
  bool collapsed = false;
  float height_pt = 0.0f;
  int detent = 1;
  bool shelf = false;
  float width_pt = 0.0f;
};

/** By the file's own workspace (its name and its number in this session): a
 * file loaded later has workspaces of its own, which open as Blender arranges
 * them, whatever a workspace of the same name in the file before was left as. */
static std::map<std::string, DrawerState> g_drawer_states;
static std::string g_drawer_workspace;

static bool g_view3d_object_mode = true;
static bool g_show_header = false;
static bool g_main_header_native = false;
static bool g_show_toolbar = false;
static bool g_show_sidebar = false;
static bool g_view3d_sidebar_native = false;
static bool g_view3d_sidebar_blender_draws = false;
static bool g_show_asset_shelf = false;
static bool g_drawer_shelf = false;

static rcti g_pane_rect_px = {0, 0, 0, 0};
static bool g_shelf_shown = false;
static int g_slot_top_px = 0;
static float g_shelf_bar_pt = 52.0f;
static float g_shelf_row_pt = 150.0f;
static float g_shelf_pad_pt = 10.0f;
static bool g_slot_dirty = false;

struct Chrome {
  float top = 0.0f;
  float left = 0.0f;
  float right_x = 0.0f;
  bool operator!=(const Chrome &o) const
  {
    return top != o.top || left != o.left || right_x != o.right_x;
  }
};
static Chrome g_chrome;

static float g_dock_top_pt = 0.0f;
static float g_dock_right_pt = 0.0f;
static float g_dock_properties_top_pt = 0.0f;

static float g_drawer_header_pt = 0.0f;
static bool g_drawer_header_native = false;
static float g_main_bar_pt = 0.0f;

static const ScrArea *g_fill_area = nullptr;
static const ScrArea *g_fill_main_before = nullptr;
static float g_main_view_floor_pt = 0.0f;

static void fill_leave(const bScreen *screen);

static rcti g_dock_rect_px = {0, 0, 0, 0};
static bool g_chrome_dirty = false;

static const ARegion *g_main_region = nullptr;
static int g_main_win_ymax = 0;

static float g_pixels_per_point = 2.0f;

void frame_set_pixels_per_point(const float scale)
{
  if (scale > 0.5f) {
    g_pixels_per_point = scale;
  }
}

bool frame_active()
{
  static bool first_call = true;

  if (first_call) {
    BLENDER_DIAG("frame_active", "entry");
  }

  static int cached_style = -1;
  static double cached_mtime = 0.0;

  const char *home = getenv("HOME");
  if (!home) {
    if (first_call) {
      BLENDER_DIAG("frame_active", "exit: HOME not set, result=false");
    }
    first_call = false;
    return false;
  }

  char path[1024];
  snprintf(path, sizeof(path), "%s/.blender_interface_style", home);

  struct stat st;
  if (stat(path, &st) != 0) {
    cached_style = 0;
    cached_mtime = 0.0;
    if (first_call) {
      BLENDER_DIAG("frame_active", "exit: stat failed, result=false");
    }
    first_call = false;
    return false;
  }

  if (st.st_mtime != cached_mtime) {
    cached_mtime = st.st_mtime;
    FILE *f = fopen(path, "r");
    if (f) {
      char buf[64];
      if (fgets(buf, sizeof(buf), f)) {
        cached_style = (strncmp(buf, "TOUCH", 5) == 0) ? 1 : 0;
      }
      fclose(f);
    } else {
      cached_style = 0;
    }
  }

  bool result = cached_style == 1;
  if (first_call) {
    BLENDER_DIAG("frame_active", "exit");
  }
  first_call = false;
  return result;
}

static int vert_area(const ScrArea &area)
{
  return (area.v4->vec.x - area.v1->vec.x) * (area.v2->vec.y - area.v1->vec.y);
}

struct ScreenRoles {
  ScrArea *main = nullptr;
  ScrArea *outliner = nullptr;
  ScrArea *properties = nullptr;
  ScrArea *drawer = nullptr;
  bool drawer_left = false;
  bool drawer_opens = false;
};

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
      roles.main = &area;
    }
    if (area.spacetype == SPACE_VIEW3D && (!best_view || vert_area(area) > vert_area(*best_view))) {
      best_view = &area;
    }
    if (!best_any || vert_area(area) > vert_area(*best_any)) {
      best_any = &area;
    }
  }
  if (roles.main == nullptr) {
    roles.main = (best_view && int64_t(vert_area(*best_view)) * 2 >= int64_t(vert_area(*best_any))) ?
                     best_view :
                     best_any;
  }
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    if (&area == roles.main) {
      continue;
    }
    if (picks && &area == g_drawer_pick) {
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
  return frame_active();
}

static Role area_role(const bScreen *screen, const ScrArea *area)
{
  if (ED_area_is_global(area)) {
    if (area->spacetype == SPACE_STATUSBAR) {
      return frame_status_bar_hidden() ? Role::Hidden : Role::Keep;
    }
    return area->spacetype == SPACE_TOPBAR ? Role::Hidden : Role::Keep;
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

static rcti hidden_rect()
{
  rcti r;
  BLI_rcti_init(&r, -8192, -8192, -8192, -8192);
  return r;
}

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
  static bool first_call = true;

  if (first_call) {
    BLENDER_DIAG("frame_area_rect", "entry");
  }

  if (!frame_active() || screen == nullptr) {
    if (first_call) {
      BLENDER_DIAG("frame_area_rect", "exit: frame_active=false or screen==nullptr");
    }
    first_call = false;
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
  rcti main = *window_rect;
  main.ymax = full.ymax;
  if (frame_status_bar_hidden()) {
    main.ymin = full.ymin;
  }
  const float s = g_pixels_per_point;
  const int spacing = int(10.0f * s), width = int(340.0f * s), gap = int(8.0f * s);
  const int dock_right = g_dock_right_pt > 0.0f ? int(g_dock_right_pt * s) :
                                                  main.xmax - int(78.0f * s);
  const int dock_top = g_dock_top_pt > 0.0f ? full.ymax - int(g_dock_top_pt * s) :
                                              main.ymax - int(116.0f * s);
  static const float detents[3] = {0.22f, 0.34f, 0.5f};
  g_drawer_base_px = main.ymin;
  const bool slot_open = g_drawer_open && !g_drawer_collapsed;
  int shelf_height = 0;
  if (const AssetShelf *shelf = (slot_open && g_drawer_shelf) ? main_view_shelf(owner) : nullptr) {
    shelf_height = int((g_shelf_bar_pt + float(shelf_rows(shelf)) * g_shelf_row_pt +
                        g_shelf_pad_pt) *
                       s);
  }
  const bool shelf_shown = shelf_height > 0;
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
  const bool drawer_left = drawer_shown && screen_roles(owner, true).drawer_left;
  if (drawer_left) {
    const int min_w = int(320.0f * s);
    const int window_w = BLI_rcti_size_x(&main) + 1;
    int w = g_drawer_width_pt > 0.0f ? int(g_drawer_width_pt * s) : window_w / 2;
    w = std::clamp(w, min_w, std::max(min_w, window_w * 2 / 3));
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
  BLI_rcti_init(&dock, dock_right - width, dock_right,
                (slot_top > 0 ? slot_top : main.ymin) + spacing, dock_top);
  if (role == Role::Main) {
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    const bool main_window = wm && win == wm->windows.first();
    if (area->spacetype != SPACE_VIEW3D && main_window) {
      rcti r = main;
      r.ymax = full.ymax - int((g_chrome.top > 0.0f ? g_chrome.top : 64.0f) * s);
      r.ymax -= int(g_main_bar_pt * s);
      r.xmax = dock_right + spacing / 2;
      if (dock_any()) {
        r.xmax = dock.xmin - spacing;
      }
      if (g_chrome.right_x > 0.0f) {
        r.xmax = std::min(r.xmax, int(g_chrome.right_x * s) - spacing);
      }
      if (g_chrome.left > 0.0f) {
        r.xmin = std::max(r.xmin, int(g_chrome.left * s) + spacing);
      }
      if (drawer_left) {
        r.xmin = std::max(r.xmin, drawer_rect.xmax + 1);
      }
      else if (drawer_shown && drawer_rect.ymax + 1 < r.ymax - int(200.0f * s)) {
        r.ymin = std::max(r.ymin, drawer_rect.ymax + 1);
      }
      if (BLI_rcti_size_x(&r) < int(240.0f * s)) {
        r.xmin = main.xmin;
      }
      set_rect(area, r);
      g_main_region = nullptr;
      return;
    }
    if (drawer_left && main_window) {
      main.xmin = drawer_rect.xmax + 1;
    }
    else if (drawer_shown && main_window && drawer_rect.ymax + 1 < main.ymax - int(200.0f * s)) {
      main.ymin = drawer_rect.ymax + 1;
    }
    set_rect(area, main);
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

static bool blender_hides(const ARegion *region)
{
  return (region->flag & RGN_FLAG_HIDDEN) ||
         ((region->alignment & RGN_ALIGN_HIDE_WITH_PREV) && region->prev &&
          (region->prev->flag & RGN_FLAG_HIDDEN));
}

static bool native_region_registered(const ARegion *region)
{
  (void)region;
  return false;
}

bool outliner_area_mode_native(const ScrArea *area)
{
  (void)area;
  return false;
}

bool frame_drawer_sidebar_native(const int spacetype)
{
  return spacetype == SPACE_CLIP;
}

bool frame_region_hidden(const ScrArea *area, const ARegion *region)
{
  if (!frame_active() || area == nullptr || region == nullptr || ED_area_is_global(area)) {
    return false;
  }
  const int type = region->regiontype;
  if (type == RGN_TYPE_HUD) {
    return true;
  }
  if (ELEM(type, RGN_TYPE_TOOLS, RGN_TYPE_UI) && frame_drawer_sidebar_native(area->spacetype)) {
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
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    return screen && frame_main_area(screen) == area &&
           (!g_show_asset_shelf || blender_hides(region));
  }
  if (type == RGN_TYPE_HEADER && g_main_header_native &&
      !ELEM(area->spacetype, SPACE_VIEW3D, SPACE_PROPERTIES, SPACE_OUTLINER))
  {
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && frame_main_area(screen) == area) {
      return true;
    }
  }
  if (type == RGN_TYPE_HEADER && g_drawer_header_pt > 0.0f && g_drawer_header_native) {
    wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
    wmWindow *win = wm ? wm->windows.first() : nullptr;
    const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
    if (screen && area_role(screen, area) == Role::Drawer) {
      return true;
    }
  }
  switch (area->spacetype) {
    case SPACE_VIEW3D: {
      wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
      wmWindow *win = wm ? wm->windows.first() : nullptr;
      const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
      if (screen == nullptr || frame_main_area(screen) != area) {
        return false;
      }
      switch (type) {
        case RGN_TYPE_HEADER:
        case RGN_TYPE_TOOL_HEADER:
        case RGN_TYPE_TOOLS:
          return g_view3d_object_mode;
        case RGN_TYPE_UI:
          if (g_view3d_sidebar_native) {
            return !g_view3d_sidebar_blender_draws || blender_hides(region);
          }
          return !g_show_sidebar || blender_hides(region);
        case RGN_TYPE_ASSET_SHELF:
        case RGN_TYPE_ASSET_SHELF_HEADER:
          return true;
        default:
          return false;
      }
    }
    case SPACE_PROPERTIES:
      return ELEM(type, RGN_TYPE_HEADER, RGN_TYPE_NAV_BAR);
    case SPACE_OUTLINER:
      return type == RGN_TYPE_HEADER && outliner_area_mode_native(area);
    default:
      return false;
  }
}

bool frame_area_hidden(const ScrArea *area)
{
  if (!frame_active() || area == nullptr) {
    return false;
  }
  return area->totrct.xmin == -8192 && area->totrct.xmax == -8192;
}

void frame_overlap_rect(const ScrArea *area, rcti *rect)
{
  static bool first_call = true;

  if (first_call) {
    BLENDER_DIAG("frame_overlap_rect", "entry");
  }

  if (!frame_active() || area == nullptr || rect == nullptr) {
    if (first_call) {
      BLENDER_DIAG("frame_overlap_rect", "exit: frame_active=false or null pointer");
    }
    first_call = false;
    return;
  }
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  if (!screen || frame_main_area(screen) != area || area->spacetype != SPACE_VIEW3D) {
    return;
  }
  const float s = g_pixels_per_point;
  rect->ymin = std::max(rect->ymin, int(std::max(g_chrome.top, 64.0f) * s));
  if (g_chrome.left > 0.0f) {
    rect->xmin = std::max(rect->xmin, int(g_chrome.left * s) + int(10.0f * s));
  }
  if (g_chrome.right_x > 0.0f) {
    rect->xmax = std::min(rect->xmax, int(g_chrome.right_x * s) - int(10.0f * s));
  }
}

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

void frame_set_dock_properties_top(const float top_pt)
{
  if (fabsf(top_pt - g_dock_properties_top_pt) > 0.25f) {
    g_dock_properties_top_pt = top_pt;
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
    g_drawer_collapsed = false;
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
    return 0.0f;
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
    return 0.0f;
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
    g_fill_area = nullptr;
    g_fill_main_before = nullptr;
    g_drawer_open = true;
  }
  if (!g_drawer_workspace.empty()) {
    g_drawer_states[g_drawer_workspace] = {g_drawer_open,   g_drawer_collapsed, g_drawer_height_pt,
                                           g_drawer_detent, g_drawer_shelf,       g_drawer_width_pt};
  }
  g_drawer_workspace = now;
  const auto it = g_drawer_states.find(now);
  if (it != g_drawer_states.end()) {
    const DrawerState &st = it->second;
    g_drawer_open = st.open;
    g_drawer_collapsed = st.collapsed;
    g_drawer_height_pt = st.height_pt;
    g_drawer_detent = st.detent;
    g_drawer_shelf = st.shelf;
    g_drawer_width_pt = st.width_pt;
  }
  else {
    g_drawer_open = false;
    g_drawer_collapsed = false;
    g_drawer_height_pt = 0.0f;
    g_drawer_detent = 1;
    g_drawer_shelf = false;
    g_drawer_width_pt = 0.0f;
  }
  refresh_main_screen();
}

void frame_drawer_area_set(const ScrArea *area)
{
  g_drawer_pick = area;
  refresh_main_screen();
}

void frame_main_area_set(const ScrArea *area)
{
  g_main_pick = area;
  refresh_main_screen();
}

bool frame_main_area_picked(const bScreen *screen)
{
  return g_main_pick != nullptr && screen_roles(screen, true).main == g_main_pick;
}

int frame_other_areas(const bScreen *screen, ScrArea **r_areas, int areas_num)
{
  int n = 0;
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    const Role role = area_role(screen, &area);
    if (role != Role::Main && role != Role::DockOutliner && role != Role::DockProperties) {
      if (n < areas_num) {
        r_areas[n] = &area;
      }
      n++;
    }
  }
  return n;
}

int frame_drawer_areas(const bScreen *screen, ScrArea **r_areas, int areas_num)
{
  int n = 0;
  for (ScrArea &area : const_cast<bScreen *>(screen)->areabase) {
    const Role role = area_role(screen, &area);
    if (role == Role::Drawer) {
      continue;
    }
    if (area.spacetype == SPACE_VIEW3D) {
      continue;
    }
    if (n < areas_num) {
      r_areas[n] = &area;
    }
    n++;
  }
  return n;
}

bool frame_dock_bottom_check(char *r_text, int text_size)
{
  if (!frame_active()) {
    return false;
  }
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  if (!screen) {
    return false;
  }
  snprintf(r_text, text_size, "dock drawer drawer_top=%.1f", frame_drawer_top_pt());
  return true;
}

void frame_set_chrome(const float top_pt, const float left_pt, const float right_x_pt)
{
  if (g_chrome.top != top_pt || g_chrome.left != left_pt || g_chrome.right_x != right_x_pt) {
    g_chrome.top = top_pt;
    g_chrome.left = left_pt;
    g_chrome.right_x = right_x_pt;
    g_chrome_dirty = true;
    refresh_main_screen();
  }
}

void frame_set_drawer_header(const float height_pt, const bool native_header)
{
  if (fabsf(height_pt - g_drawer_header_pt) > 0.25f || native_header != g_drawer_header_native) {
    g_drawer_header_pt = height_pt;
    g_drawer_header_native = native_header;
    refresh_main_screen();
  }
}

void frame_set_main_bar(const float height_pt)
{
  if (fabsf(height_pt - g_main_bar_pt) > 0.25f) {
    g_main_bar_pt = height_pt;
    refresh_main_screen();
  }
}

void frame_set_main_view_floor(const float height_pt)
{
  if (fabsf(height_pt - g_main_view_floor_pt) > 0.25f) {
    g_main_view_floor_pt = height_pt;
    refresh_main_screen();
  }
}

void frame_drawer_fill_set(const bScreen *screen, const bool fill)
{
  if (fill) {
    g_fill_main_before = frame_main_area(screen);
    g_fill_area = frame_drawer_area(screen, nullptr);
  }
  else {
    if (g_fill_main_before != nullptr) {
      g_main_pick = g_fill_main_before;
    }
    g_drawer_open = true;
    g_fill_area = nullptr;
    g_fill_main_before = nullptr;
  }
  refresh_main_screen();
}

bool frame_drawer_filled()
{
  return g_fill_area != nullptr;
}

bool frame_drawer_rect(rcti *r_rect)
{
  if (r_rect && BLI_rcti_size_x(&g_drawer_rect_px) > 0 && BLI_rcti_size_y(&g_drawer_rect_px) > 0) {
    *r_rect = g_drawer_rect_px;
    return true;
  }
  return false;
}

bool frame_area_floats(const ScrArea *area)
{
  if (!frame_active() || area == nullptr) {
    return false;
  }
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  if (!screen) {
    return false;
  }
  const Role role = area_role(screen, area);
  return ELEM(role, Role::DockOutliner, Role::DockProperties) && (role == Role::DockOutliner ? g_dock_outliner : g_dock_properties);
}

bool frame_region_native(const ARegion *region)
{
  (void)region;
  return false;
}

void frame_region_native_set(const ARegion *region, const bool native)
{
  (void)region;
  (void)native;
}

void frame_native_regions_count(int *r_regions, int *r_gone)
{
  *r_regions = 0;
  *r_gone = 0;
}

void frame_native_hidden_set(const bool hidden)
{
  (void)hidden;
}

bool frame_area_covered(const ScrArea *area, const int xy[2])
{
  if (!frame_active() || area == nullptr) {
    return false;
  }
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  if (!screen || frame_main_area(screen) != area) {
    return false;
  }
  for (ScrArea &a : const_cast<bScreen *>(screen)->areabase) {
    const Role role = area_role(screen, &a);
    if (ELEM(role, Role::DockOutliner, Role::DockProperties) &&
        (role == Role::DockOutliner ? g_dock_outliner : g_dock_properties))
    {
      if (xy[0] >= a.totrct.xmin && xy[0] < a.totrct.xmax &&
          xy[1] >= a.totrct.ymin && xy[1] < a.totrct.ymax)
      {
        return true;
      }
    }
  }
  return false;
}

void frame_visible_rect(const ARegion *region, rcti *rect)
{
  if (!frame_active() || region == nullptr || rect == nullptr) {
    return;
  }
  wmWindowManager *wm = G_MAIN ? static_cast<wmWindowManager *>(G_MAIN->wm.first()) : nullptr;
  wmWindow *win = wm ? wm->windows.first() : nullptr;
  const bScreen *screen = win ? WM_window_get_active_screen(win) : nullptr;
  if (!screen) {
    return;
  }
  const ScrArea *area = BKE_screen_find_area_xy(screen, SPACE_TYPE_ANY,
                                              int2{rect->xmin, rect->ymin});
  if (area && frame_main_area(screen) == area && area->spacetype == SPACE_VIEW3D) {
    const float s = g_pixels_per_point;
    rect->ymin = std::max(rect->ymin, int(std::max(g_chrome.top, 64.0f) * s));
    if (g_chrome.left > 0.0f) {
      rect->xmin = std::max(rect->xmin, int(g_chrome.left * s) + int(10.0f * s));
    }
    if (g_chrome.right_x > 0.0f) {
      rect->xmax = std::min(rect->xmax, int(g_chrome.right_x * s) - int(10.0f * s));
    }
  }
}

void frame_draw_gaps(wmWindow *win)
{
  if (!frame_active()) {
    return;
  }
  bScreen *screen = WM_window_get_active_screen(win);
  if (!screen) {
    return;
  }
  rcti window_rect;
  WM_window_rect_calc(win, &window_rect);
  uint pos = GPU_vertformat_attr_add(immVertexFormat(), "pos", gpu::VertAttrType::SFLOAT_32_32);
  immBindBuiltinProgram(GPU_SHADER_3D_UNIFORM_COLOR);
  GPU_blend(GPU_BLEND_NONE);
  float col[4];
  ui::theme::get_color_4fv(TH_EDITOR_BORDER, col);
  immUniformColor4fv(col);
  for (ScrArea &area : screen->areabase) {
    if (frame_area_hidden(&area)) {
      continue;
    }
    rcti gap = area.totrct;
    if (gap.xmin > window_rect.xmin) {
      rcti left = {window_rect.xmin, gap.xmin - 1, gap.ymin, gap.ymax};
      immRectf(pos, left.xmin, left.ymin, left.xmax, left.ymax);
    }
    if (gap.xmax < window_rect.xmax) {
      rcti right = {gap.xmax + 1, window_rect.xmax, gap.ymin, gap.ymax};
      immRectf(pos, right.xmin, right.ymin, right.xmax, right.ymax);
    }
    if (gap.ymin > window_rect.ymin) {
      rcti bottom = {gap.xmin, gap.xmax, window_rect.ymin, gap.ymin - 1};
      immRectf(pos, bottom.xmin, bottom.ymin, bottom.xmax, bottom.ymax);
    }
    if (gap.ymax < window_rect.ymax) {
      rcti top = {gap.xmin, gap.xmax, gap.ymax + 1, window_rect.ymax};
      immRectf(pos, top.xmin, top.ymin, top.xmax, top.ymax);
    }
  }
}

void frame_register()
{
  BLENDER_DIAG("frame_register", "entry");
  BLENDER_DIAG("frame_register", "exit");
}

bool fileselect_native(bContext *C, wmOperator *op)
{
  (void)C;
  (void)op;
  return false;
}

bool fileselect_native_take(const wmOperator *op)
{
  (void)op;
  return false;
}

bool file_unreadable_ask(bContext *C, const char *filepath)
{
  (void)C;
  (void)filepath;
  return false;
}

void asset_shelf_file_loaded()
{
}

bool drag_feedback(bContext *C, wmWindow *win, wmDrag *drag, const int xy[2])
{
  (void)C;
  (void)win;
  (void)drag;
  (void)xy;
  return false;
}

std::string dev_drag_feedback_state()
{
  return "no drag feedback";
}

bool dev_drag_start(bContext *C, const char *kind)
{
  (void)C;
  (void)kind;
  return false;
}

bool dev_drag_move(float x_px, float y_px)
{
  (void)x_px;
  (void)y_px;
  return false;
}

bool dev_drag_cancel(bContext *C)
{
  (void)C;
  return false;
}

bool touch_quick_menu_open()
{
  return false;
}

bool touch_quick_pie_open()
{
  return false;
}

void touch_pad_mirror(bool connected,
                      uint32_t buttons,
                      float left_x,
                      float left_y,
                      float left_trigger)
{
  (void)connected;
  (void)buttons;
  (void)left_x;
  (void)left_y;
  (void)left_trigger;
}

void touch_transform_mirror(bool running,
                            int axis,
                            int axes,
                            const char *orientation,
                            bool snap_invert,
                            bool snap_active,
                            bool is_2d,
                            const float colors[3][3])
{
  (void)running;
  (void)axis;
  (void)axes;
  (void)orientation;
  (void)snap_invert;
  (void)snap_active;
  (void)is_2d;
  (void)colors;
}

void touch_quick_pie_point(float x, float y, bool ended)
{
  (void)x;
  (void)y;
  (void)ended;
}

void touch_quick_pie_cancel(bContext *C)
{
  (void)C;
}

}  // namespace blender::ed::touch
