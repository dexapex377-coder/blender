/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Shared by SHARiT's native editors (panels, Outliner): the edit queue that runs in Blender's
 * main loop with a real context, the main context for reads, and the key window.
 */

#pragma once

#ifdef __OBJC__
@class SKGlassView;
@class SKToggleButton;
@class SKButton;
#endif

#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "DNA_vec_types.h"

namespace blender {
/** A development script or check drives the app now: what it leaves unsaved gets no recovery
 * copy (`wm_ios_native_ui.cc`). */
void WM_ios_script_driven_mark();

struct ARegion;
struct AssetShelf;
struct ID;
struct PointerRNA;
struct PropertyRNA;
struct ScrArea;
struct bContext;
struct wmWindow;
struct WorkSpace;
}

namespace blender::ed::sharit {

/** Queues an edit to run in the next main-loop tick. A non-null `coalesce_key` replaces an older
 * queued edit with the same key (a drag's value changes). */
void enqueue_edit(const void *coalesce_key, std::function<void(bContext *)> run);

/** The main context (main thread only), for reads between main-loop iterations. */
bContext *main_context();

/** `HOME/Documents`. */
std::string documents_dir();

/** Development trace: one flushed line in `Documents/run/sharit_trace.log` per stage, while
 * either native switch is on, so a stall shows where it happened. */
void trace(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

/** Kit setup (once) and G2's finger counter for `uiwindow` (a `UIWindow *`). */
void kit_setup(void *uiwindow);
/** A native panel set in a popover (a mode's header popover: Texture Slots, Texture Masking):
 * a panel host placed in the main window's largest 3D view (its operators run there, as from
 * Blender's header), kept up to date while it is shown; a `UIView *` handed over retained (take
 * it with `__bridge_transfer`), or null when there is no 3D view. */
void *panel_popover_view(const char *panel_set);
/**
 * A panel set's rows as a view another native editor holds (a node's body in the node canvas):
 * the set's root `node` is `node` (a `Node` pointer whose owner is its tree: the root `tree`),
 * and its operators run in `region`. Built for `width` points, as tall as its rows
 * (`frame.size.height`; #panel_rows_refresh returns the height after a change). No background,
 * no scrolling and no pinch of its own; lay it out at one point per point and scale it with the
 * view's `transform` for the canvas' zoom. A `UIView *` handed over retained (take it with
 * `__bridge_transfer`); null without a context, a region or a node.
 * It is not refreshed by a timer: call #panel_rows_refresh when the node may have changed.
 */
void *panel_rows_view(const char *panel_set,
                      const PointerRNA &node,
                      wmWindow *win,
                      ScrArea *area,
                      ARegion *region,
                      float width);
/** A string row's names from the editor's own code: a row with `"search_provider": "<name>"`
 * asks the provider registered under that name when its picker opens, with the row's owner and
 * property (a node socket's attribute names from Blender's own search callback). Registering a
 * name again replaces its provider. */
using SearchProvider = std::function<
    std::vector<std::string>(bContext *C, const PointerRNA &owner, PropertyRNA *prop)>;
void register_search_provider(const char *name, SearchProvider provider);
/** Values from Blender again, and the rows built again when what the set shows changed (a
 * `when`, another node). `node`: the same node, or another one of the set's type (its pointer
 * after an undo). Returns the height now; 0 when the view's region is gone (drop the view). */
float panel_rows_refresh(void *view, const PointerRNA &node);
/** The height #panel_rows_view would have for `node` at `width`, without keeping a view: by what
 * the set shows for the node, measured once per distinct result (on a host built off screen)
 * and remembered, so asking for every node of a tree is cheap after the first of each kind. */
float panel_rows_height(const char *panel_set,
                        const PointerRNA &node,
                        wmWindow *win,
                        ScrArea *area,
                        ARegion *region,
                        float width);
/** The native set of Blender's Tool tab now (the one Touch's Properties shows in its Tool tab,
 * by the active object's mode and tool), read in `region`'s context; null where Blender's own
 * tab would show (no SHARiT description for the mode). A name that lives as long as the app. */
const char *tool_tab_panel_set(bContext *C, wmWindow *win, ScrArea *area, ARegion *region);
/** Development (`sharit_dialogs.mm`): the native operator question shown now ("alert '<title> |
 * <confirm>[ | destructive]', top, key, default '<title>'", "sheet '... | at x,y', ..." or "no
 * alert"); a press of its confirming (true) or Cancel button, as a tap; and the file-load path
 * (the question withdrawn and cancelled at once), as Blender's load callback runs it. */
std::string dialog_dev_state();
bool dialog_dev_press(bool ok);
bool dialog_dev_load_pre();
/** Development: a native question still up when a check ends is cancelled (Blender's cancel
 * path runs) and reported, so no check can leave one behind: true when there was one. Every
 * native self-test that can ask calls it at its end, and the land tests end with the header
 * request's "dialog:guard". */
bool dialog_dev_cancel_stranded();
/** Blender's redo panel ("Adjust Last Operation") would show now: there is a last operator that
 * can be repeated, has settings to show and passes its poll where it ran, and the user hasn't
 * turned the panel off in that editor (View > Adjust Last Operation). `r_name`: the operator's
 * name, the panel's title. The touch layout shows its capsule by this. */
bool redo_panel_wanted(bContext *C, std::string *r_name);
/** Told natively (`sharit_dialogs.mm`): `owner` may not use `value` (Blender's
 * `BKE_id_can_use_id`: data linked from a library can't point at data stored in this file), so a
 * native ID row's choice was not set. An alert with the reason; for the paint mode's own brush
 * also Blender's Save As Asset (its own operator, invoked where the row was). Outside Touch, or
 * when it can't be shown, a warning in Blender's reports. */
void id_assign_refused(bContext *C, ID *owner, ID *value);
/** A question with buttons of its own, asked natively as an alert (`sharit_dialogs.mm`; Blender's
 * "Save changes before closing?"). `done` runs once in Blender's main loop with the button's id,
 * or -1 when it was closed without one (its cancel button, the app going to the background, a
 * file load). False when nothing is shown (not Touch, a question up already, the checks' switch
 * `confirm_native_off_<n>`): `done` never runs. */
struct AlertButton {
  std::string title;
  int id = 0;
  bool is_default = false;
  bool cancel = false;
  bool destructive = false;
};
bool alert_native(bContext *C,
                  const std::string &title,
                  const std::string &message,
                  const std::vector<AlertButton> &buttons,
                  std::function<void(bContext *C, int id)> done);
/** Development: a press of the button named `title` of such a question. */
bool dialog_dev_press_button(const std::string &title);
/** An operator's native question is up (the welcome sheet waits for it). */
bool operator_confirm_showing();
/** The native welcome sheet (`sharit_welcome.mm`) taken away, shown or still waiting to be
 * shown, as a tap outside it does. */
void welcome_dismiss();
/** A sheet of text and links over everything (`sharit_info_sheet.mm`), for Blender's information
 * dialogs (About). A tapped link closes the sheet, then `picked(id)` runs; closed any other way
 * by the user, `cancelled` runs; each at most once, on the main thread outside Blender's
 * handling. False when it can't be shown (one is up already, no scene in front): nothing runs.
 * #info_sheet_close takes it away with neither callback (Blender closed its dialog itself). */
struct InfoSheetLink {
  std::string label;
  int id = 0;
};
/** `marked`: Blender's dialog is headed by the app's mark (About's S mark, an image), and the
 * sheet's title is the S mark (VoiceOver "S"), `title` unused (-=S=-). */
bool info_sheet_show(const std::string &title,
                     bool marked,
                     const std::vector<std::string> &paragraphs,
                     const std::vector<InfoSheetLink> &links,
                     std::function<void(int id)> picked,
                     std::function<void()> cancelled);
bool info_sheet_showing();
void info_sheet_close();
/** Development (the header request's "info:read" and "info:close"): "info sheet '<title>', n
 * paragraphs, links [...]; top, key" or "no info sheet"; closed as a tap outside closes it. */
std::string info_sheet_dev_state();
/** Its text: paragraphs joined by " / ", lines by "|". */
std::string info_sheet_dev_text();
bool info_sheet_dev_cancel();
/** Development: whether Blender's own (hidden) information dialog is still open under the sheet
 * (`sharit_popups.mm`). */
bool popups_info_dialog_open();
/** One result of a Blender search, as the native list shows it (`sharit_search_list.mm`). */
struct SearchRow {
  std::string name;
  /** The shortcut, or the menu path the item sits in (after Blender's separator, before its
   * arrows). */
  std::string detail;
  /** Blender's icon, by name; empty: none. */
  std::string icon;
  bool enabled = true;
  /** A preview grid's picture (Blender's preview of the item, its large size): RGBA bytes, top row
   * first, straight alpha; none while Blender is still making it (`picture_pending`). */
  std::shared_ptr<const std::vector<uint8_t>> picture;
  int picture_width = 0, picture_height = 0;
  bool picture_pending = false;
};
/** The native list for a Blender search: shown (false when it can't be: one is up already),
 * given what Blender's search box holds now, closed. `picked(index)` when a row is tapped,
 * `cancelled` when it is closed by a tap outside; each at most once. `anchor`: the native control
 * that opened the search, in the container's points (x, y, width, height): the list hangs from
 * it; null (a key opened it): near the top, centred. */
bool search_list_show(const std::string &title,
                      const double *anchor,
                      std::function<void(int index)> picked,
                      std::function<void()> cancelled,
                      int grid_columns = 0);
void search_list_update(const std::string &query,
                        const std::vector<SearchRow> &rows,
                        int active,
                        bool more);
bool search_list_showing();

/** Counts Blender's undo, redo and file loads. Anything that keeps pointers into Blender's data
 * (a list's rows) notes it when it reads them: while it differs, those pointers may be freed. */
uint64_t data_generation();
void search_list_close();
/** Development (the header request's "search:read|pick:<n>|cancel"): "search list '<title>',
 * typed '<text>', n rows [...], active i[, more][, grid of c columns, p of n pictures], shown"
 * or "no search list". A grid search (`grid_columns` above 0: Blender's preview columns) shows
 * cells with pictures instead of rows. */
std::string search_list_dev_state();
bool search_list_dev_pick(int index);
bool search_list_dev_cancel();
/** Development: Blender's own preview grid search (3 rows of 8) over the file's materials, opened
 * in the main view; the name Blender's exec was given by a pick ("none" before one). */
std::string search_grid_dev_open(bContext *C);
/** The main 3D view's native readouts (`sharit_view_text.mm`): dropped when the main area is no
 * longer that view (each main-loop tick); development: "native|none, n lines [...], at x,y wxh,
 * shown". */
void view_text_tick();
/** The readouts show the main view's text (Blender writes none there). */
bool view_text_native();
std::string view_text_dev_state();
std::string search_grid_dev_picked();
/** Development: how many of Blender's popups are open unseen under a native menu, sheet or
 * alert (0 when nothing native is up: none may stay behind). */
int popups_hidden_count();
/** Development: the newest native popup (a menu) cancelled; false when none is up. */
bool popups_dev_cancel_last();
/** Whether `set` is the native popover now shown for a menu with fields (C2's "menu: <title>"),
 * and closing it as a tap outside does (Blender's menu cancelled): an operator picked in such
 * a menu closes it, as in Blender's menu; fields and check boxes keep it open. */
bool popups_is_menu_popover(const char *set);
void popups_menu_popover_close(const char *set);
/** Development: how many of those have had their block rebuilt by Blender since they opened (a
 * refreshing dialog). */
int popups_rebuilt_count();
/** An operator's settings dialog as a sheet over everything (`sharit_settings_sheet.mm`): Cancel
 * and the confirm button `confirm` in its bar. Its body is asked for with `request_rows(width)`
 * (again when the sheet's width changes) and given with #settings_sheet_set_rows: a retained
 * `UIView *` built for that width, or null when there is nothing to show (the sheet then cancels
 * itself). The rows are taken down before either callback, since they are bound to data the
 * answer frees. `confirmed` after the confirm button
 * (the sheet is gone by then), `cancelled` after Cancel, a tap outside, a swipe or Esc; each at
 * most once. False when it can't be shown: nothing runs. #settings_sheet_close takes it away
 * with neither callback. `described`: what it holds, for the development read. */
bool settings_sheet_show(const std::string &title,
                         const std::string &confirm,
                         const std::string &described,
                         std::function<void(float width)> request_rows,
                         std::function<void()> confirmed,
                         std::function<void()> cancelled);
void settings_sheet_set_rows(void *retained_view, float width);
/** -=S=- (editors, 12-09, one Import): the confirm button on or off (off: pressing it does
 * nothing; on again with every new sheet); the rows taken down at once, the sheet kept (before
 * the operator they are bound to is freed); a new title and the rows asked for again. */
void settings_sheet_set_confirm_enabled(bool enabled);
void settings_sheet_rows_clear();
void settings_sheet_reload(const std::string &title, const std::string &described);
bool settings_sheet_showing();
/** Touch's native Preferences (`sharit_preferences.mm`, -=S=- 12-06): false when it can't show
 * now (then Blender's own opens). */
bool preferences_sheet_show();
/** The native sheet at Blender's current section (`U.space_data.section_active`): shown there,
 * or, already up, switched to it (its rows made anew). False when that section isn't native or
 * the sheet can't show: the caller opens Blender's own window, as before. */
bool preferences_sheet_show_current();
/** An add-on's sidebar category (Blender's N panel) shown natively in the dock: true when the
 * layout reader reads every panel of it whole (`sharit_panels.mm`), false otherwise (nothing
 * changes: editors' dock tab opens Blender's sidebar). The main editor is the frame's. */
bool addon_sidebar_native_show(bContext *C, ScrArea *main_area, const std::string &category);
/** The category the dock shows natively now ("" none). */
std::string addon_sidebar_native_shown();
/** The dock back to Properties' own tab. */
void addon_sidebar_native_clear();

/* -=S=- (interface, 12-09) The 3D view's own sidebar in Touch (`sharit_panels.mm`): a Liquid
 * Glass panel at the window's trailing edge; Blender keeps whether it is open (the region's
 * hidden flag) and its chosen tab (the region's active category). */
/** The main 3D view's sidebar categories that have a panel Blender would show now, in the
 * order Blender registered them (Item, Tool, View, then add-ons'). With `r_addon_only`, the
 * categories only add-ons fill go there instead (the sidebar's More menu), in the same order. */
std::vector<std::string> view3d_sidebar_categories(bContext *C,
                                                   wmWindow *win,
                                                   std::vector<std::string> *r_addon_only = nullptr);
/** The chosen category among `categories` (Blender's latest chosen that shows; else the first). */
std::string view3d_sidebar_category(wmWindow *win, const std::vector<std::string> &categories);
void view3d_sidebar_category_set(wmWindow *win, const std::string &category);
/** Whether the main editor is a 3D view whose sidebar Blender has open. */
bool view3d_sidebar_open(wmWindow *win);
/** A view of the chosen category's panels (retained; null: no main 3D view). */
void *view3d_sidebar_view(wmWindow *win);
void view3d_sidebar_view_refresh(void *view, bContext *C, wmWindow *win, const std::string &category);
/** The category the native sidebar refreshed on last holds an add-on's panel the layout reader
 * doesn't read whole: Blender's own sidebar draws that category in the native panel's place (its
 * tabs lead back), so nothing an add-on draws is out of reach. -=S=- (interface, 12-09) */
bool view3d_sidebar_blender_draws();
bool preferences_sheet_showing();
void preferences_sheet_close();
/** -=S=- (12-07, Preferences > Add-ons): one add-on's own Preferences (drawn by the add-on's
 * Python) in Blender's page: its Add-ons list narrowed to that add-on, expanded; the sheet comes
 * back when that page closes, as for a section not native yet. */
void preferences_addon_open_in_blender(const char *module);
void settings_sheet_close();
/** Development (the header request's "settings:read|ok|cancel"): "settings sheet '<title>',
 * confirm '<name>', settings [...], rows shown; top, key" or "no settings sheet"; a press of its
 * confirm button or of Cancel. */
std::string settings_sheet_dev_state();
bool settings_sheet_dev_press(bool confirm);
/** Development ("settings:set:<identifier>:<value>"): the sheet's row of that setting given a
 * value through the row's own binding (#panel_rows_dev_set). */
std::string settings_sheet_dev_set(const std::string &identifier, const std::string &value);
/** Development: the settings sheet's shown labels and texts, in order (" | " between). */
std::string settings_sheet_dev_labels();
/** Development: a rows view's row (by its property's identifier) given `value` through its
 * binding, as its control gives it: a number, a text, "1"/"0" for a switch, a choice's
 * identifier. "set", or why not. */
std::string panel_rows_dev_set(void *view, const std::string &identifier, const std::string &value);
/** Development: an operator row's button pressed as a finger does (`op`: the row's operator, in
 * Python's form, `object.select_all`). */
std::string panel_rows_dev_press(void *view, const std::string &op);
/** Development (the header request's "welcome:<what>"): `read` what the sheet offers ("sheet up:
 * templates [...]; recents n [...]; open; recover on; top, key; shown n, operators run n, last
 * '...'" or "no sheet; ..."), `open` it through `WM_OT_splash`, `close` it as a tap outside,
 * `new`, `template:<folder>` and `recent:<index>` as a tap on that choice, `guard` (closed when
 * up). */
std::string welcome_dev_step(bContext *C, const std::string &what);
/** Development (the tabs check): each shown Properties editor's tab, the native set the rule
 * expects there ("-": Blender's own) and the set its host shows ("-": none). */
std::string properties_host_report(bContext *C);
/** The same in a given editor's area and region (a described header's popover: the Image
 * Editor's Overlays). */
void *panel_popover_view_in(const char *panel_set, wmWindow *win, ScrArea *area, ARegion *region);
/** The native set of one of Blender's panels shown as a popover (`VIEW3D_PT_overlay`: the top
 * row's table), and its height in points; null: none. */
const char *touch_popover_set(const char *panel, float *r_height);
/** The main 3D view's tool in use: its toolbar icon id as the touch layout's tool column last
 * read it (0 while none is known; "tool:<id>" names it for the kit's icons). */
int touch_active_tool_icon();
/** Its name in Blender's toolbar (empty while none is known): a Tool tab's "@tool" label. */
std::string touch_active_tool_label();

/* For native editors' hosts (the shared canvas host, `sharit_editor_canvas`): */
/** Runs `fn` with the context's window, area and region set to these, then puts them back. */
void in_region_context(bContext *C,
                       wmWindow *win,
                       ScrArea *area,
                       ARegion *region,
                       const std::function<void()> &fn);
/** Runs `fn` on the next run-loop turn with the main context (skipped while there is none):
 * UIKit work never inside Blender's draw (creating or resizing views there crashed UIKit). */
void next_turn(std::function<void(bContext *C)> fn);

#ifdef __OBJC__
/** Touch's window bar: the game controller icon, shown while one is connected; a tap shows its
 * battery (`sharit_gamepad_status.mm`). */
SKButton *gamepad_status_button();
/** Preferences > Navigation > Gamepad: the controller and its battery, live while shown. */
UIView *gamepad_status_live_view();
/** Blender's own window (GHOST's), even while SHARiT's overlay window is key. */
UIWindow *blender_window();
/**
 * The pass-through container native editors put their views in: the root view of SHARiT's own
 * overlay window just above Blender's (the arrangement GHOST's native interface uses). Views
 * attached straight to Blender's window crashed UIKit's trait update.
 */
/** The view is hidden for now under one of Blender's popups (it comes back by itself). */
bool native_view_stepped_aside(UIView *view);
UIView *native_container();
/** Hides the overlay window once no native editor is in it. */
void native_container_tidy();
/** A region of `win` in `window`'s points (Blender's pixels, bottom-left origin, to UIKit's),
 * where a native host over it goes. */
CGRect native_region_frame(wmWindow *win, ARegion *region, UIWindow *window);
/** A native editor host's background: in Classic Touch's frame, glass over the 3D view that
 * runs on behind the dock (Blender leaves it visible there); else the content card colour. */
void sharit_host_background(UIView *host);
/** The dock part's card itself (the glass #sharit_host_background gives in Classic Touch's frame),
 * in any style: the SHARiT style's rail panels are dock parts (`sharit_sculpt_rail.mm`). */
void sharit_host_glass(UIView *host);
/** A host's clip: on its glass, `content` (the view it scrolls) clipped to the glass's rounded
 * shape and the host itself not clipped (a rectangle clip cut the glass's rim: the dock's faint
 * square corners); on a solid card, the host's rectangle. Call after #sharit_host_background. */
void sharit_host_clip(UIView *host, UIView *content);
/** Touch's right column, for both styles (`sharit_touch_layout.mm`): its glass around `stack`
 * (`sk_column:`), one of its toggles (`sk_dockToggle:`: bare icon, 38 pt, name and tooltip), and
 * its top under the safe area's top. */
SKGlassView *touch_column_glass(UIStackView *stack);
SKToggleButton *touch_column_toggle(NSString *icon, NSString *name);
CGFloat touch_right_column_top();
/** The native control whose action opens one of Blender's menus next: the native menu hangs
 * from it (`sharit_popups.mm`). */
void popups_anchor_next(UIView *view);
#endif

/* The native Outliner (`sharit_outliner.mm`). */
void outliner_tick(bContext *C);
/** Development (overlap check): the native Outliner's search controls (the magnifier, or the
 * open field and Cancel), in window pixels; and opening or closing the search. */
void outliner_search_rects(wmWindow *win, std::vector<std::pair<std::string, rcti>> &r_rects);
void outliner_search_set_open(bool open);
/** Development: while on, a main-loop gap over 60 ms has the main thread's stack sampled into
 * the trace (at most twice per run), to say what a stall was. */
void stall_sampler_set(bool on);
/** Classic Touch's frame (`sharit_screen_frame.cc`): window pixels per UIKit point, and the
 * per-tick check that lays screens out again when the frame turns on or off. */
void frame_set_pixels_per_point(float scale);
void frame_tick();
/** Development: the frame's land check (`Documents/touch_frame_check_request`). */
void frame_check_tick(bContext *C);
/** Development: the interface switched as a person does it (Preferences, the S menu). */
void style_check_tick(bContext *C);
/** Development: Preferences (and other temporary windows) as a panel (`sharit_panel_check.mm`). */
void panel_check_tick(bContext *C);
/** Development: the native file selector's request file (`sharit_files.mm`). */
void files_check_tick(bContext *C);
/** An Import or Save sheet closed as soon as its operator is gone (`sharit_files.mm`). */
void files_sheet_watch(bContext *C);
/** Development: Blender's window and every window above it in its scene, as a PNG at `path`. */
void write_screenshot_png(const char *path);
/** Classic Touch's top row and floating header groups over the 3D view (shown with the frame). */
void touch_layout_tick(bContext *C);
/** The SHARiT style's sculpting rail (`sharit_sculpt_rail.mm`). */
void sculpt_rail_tick(bContext *C);
/** Touch: Sculpt Mode's matcap follows the mode's state (`sharit_sculpt_matcap.cc`). */
void sculpt_matcap_tick(bContext *C);
/** Classic Touch's native popups (`sharit_popups.mm`): each tick, and whether a popup region is
 * one SHARiT shows natively (the native views don't step aside for it). */
void popups_tick();
/** Each tick: SHARiT's number pad registered with GHOST and the kit, once (`sharit_number_pad`);
 * the development request of the number pad check. */
void number_pad_tick();
void number_pad_request_if_asked(bContext *C);
/** The native control tapped a moment ago (#popups_anchor_next), in the container's points (x,
 * y from the top left, width, height). False: none. */
bool popups_anchor_peek(double r_rect[4]);
/** Puts Blender's newest popup in `win` under `control` (window pixels), or beside it for a
 * control in a side column, inside the window. */
void popups_place_newest(bContext *C, wmWindow *win, const rcti *control, float pixels_per_point);
/** Blender's own popups showing in the main window (drawn rectangles, window pixels); returns
 * how many there are. `r_other_window`: one is open in another window. */
int popups_blender_rects(rcti *r_rects, int rects_num, bool *r_other_window);
/** Development: whether a field of one of Blender's popups is in text entry; see the source. */
int popups_text_entry(bContext *C, bool end, rcti *r_field);
/** Development (anchor check): the line of the skip test that last answered (numbered from
 * its top), and how often the test was asked. */
void popups_skip_report(int *r_reason, int *r_asked);
/** Closes Blender's popups through its own path. */
void popups_close_blender(bContext *C);
/** Development: how many of Blender's popups are shown as native menus now. */
int popups_native_count();
/** Development: picks the item whose label starts with `label` in the native menu shown now. */
bool popups_dev_pick(const char *label);
/** The next pie opens here (the window's points: the finger that held the puck), not at
 * Blender's pointer; for a moment. */
void popups_pie_at_next(double x, double y);
/** The touch that opened the pie, moving and lifting (the window's points): to the native pie. */
void popups_pie_touch(double x, double y, bool ended);
/** (editors, 12-07) The native pie up now, in window points (x, y, width, height), or false. */
bool popups_pie_frame(double r_rect[4]);
/** Development (the pie's check): the native pie shown; a touch from its middle out to a
 * direction ("W", "NE": let go there with `release`, the kit's pick); the kit's cancel. */
std::string pie_dev_state();
bool pie_dev_point(const std::string &direction, bool release);
bool pie_dev_cancel();
/** Development: a finger tap on Blender's window at `xy` (window pixels), as events. */
/** The touch layout's views above the panel hosts in the view order (after a host is attached). */
void touch_layout_raise();
/** Development: how many parts of Blender's own interface of the main editor lie under a native
 * control or the dock (any other editor than a 3D view counts whole); the list, when asked. */
/** Switches `win` to `ws` with the window in the context (a switch frees the old screen's popups,
 * which needs it). Every workspace switch SHARiT makes goes through here. */
void workspace_switch(bContext *C, wmWindow *win, WorkSpace *ws);
int main_editor_overlaps(bContext *C, std::string *r_list);
/** Development (workspaces check): a main editor that isn't a 3D view fills the free room the
 * native views leave (the left column's edge to the right column's or the dock's, the top row to
 * the drawer or the status bar), measured from the views themselves. */
bool main_editor_fills_room(bContext *C, std::string *r_text);
/** Development (workspaces check): the drawer's drag without a finger (see `sharit_touch_layout`);
 * the handler is given a 60 pt upward drag, so the drawer's height grows by 60 pt. */
bool drawer_drag_probe(std::string *r_text);
/** Development (workspaces check): the Editors list's Full Screen entries all have different
 * names (`r_text`: them, in order). */
bool editors_list_names_unique(bContext *C, std::string *r_text);
/** Development: a pick in the Editors list ("m:home", "m:now", "m:<i>", ...), as a tap does. */
void editors_list_pick(bContext *C, const std::string &id);
/** Development: how many Full Screen entries' names start with `prefix`. */
int editors_list_count(bContext *C, const std::string &prefix);
/** Development: how many native views or dock editors lie over the drawer while it shows. */
int drawer_overlaps(bContext *C, std::string *r_list);
void check_tap(wmWindow *win, const int xy[2]);
/** Development: one pointer event on Blender's window with the given touch flags. */
void check_event(wmWindow *win, int type, int val, const int xy[2], int touch);
/** Development: #finger_move_enters_button answers false while set (to compare with and without). */
void finger_enter_dev_off(bool off);
/** Development: the dock's add buttons check (`Documents/touch_dock_buttons_check_request`). */
void dock_check_tick(bContext *C);
/** While one of Blender's popups is open and only the native views under it are hidden. */
bool native_views_giving_way();
/** Development: the popups' self-test (`Documents/touch_popups_check_request`). */
void popups_check_tick(bContext *C);
bool popup_is_native(const ARegion *region);

/** One of the Touch layout's native views that shows over the main window: its name (the
 * control's own label; "puck"; a glass group by its first labelled control, "Undo (group)") and
 * its frame in window pixels, the frame it rests in: a view that animates gives the frame it
 * will have, and the puck the frame it last rested in while a finger moves or resizes it. */
struct NativeRect {
  std::string name;
  rcti rect;
};
/** Every showing native view of the Touch layout (empty when the layout isn't up), for the other
 * native views that share the main editor's room (an editor canvas's strips): place yours clear
 * of these, #k_touch_layout_gap_pt between. When one of them shows, hides, is renamed or comes to
 * rest in another frame, an `NSNotification` named `SHTouchLayoutFramesChanged` is posted on the
 * main thread (`NSNotificationCenter.defaultCenter`, no object; at most a few a second). */
std::vector<NativeRect> touch_layout_native_rects(wmWindow *win);
/** The standard gap between the Touch layout's views, in points. */
inline constexpr float k_touch_layout_gap_pt = 10.0f;
/** Development: how many `SHTouchLayoutFramesChanged` notices have been posted. */
int touch_layout_frames_notices();
/** Development: the frame in every workspace (`sharit_workspace_check.mm`). */
void workspaces_check_tick(bContext *C);
/** Development: the glass and memory benchmark (`Documents/sharit_glass_bench_request`). */
void bench_tick(bContext *C);
/** Development: builds a native Object tab off screen for `region` (kept until the next call),
 * so its memory can be measured. */
void native_panel_build_offscreen(bContext *C, wmWindow *win, ScrArea *area, ARegion *region);
/** Its switch: `Documents/sharit_outliner_<n>` "on". */
bool outliner_switch_on();
/** The Outliner's display mode is drawn natively (A10: one mode at a time; the others Blender's,
 * with its own header so the mode can be switched back). */
bool outliner_area_mode_native(const ScrArea *area);

/** Development (the bench): a native popup's key kept across its close ("remember", "cancel",
 * "pick_remembered:<label>", "state"). */
std::string popups_dev_key_probe(const std::string &op);

/** The asset shelf popover's own shelf, now (Blender's instance for the popup: its catalog and
 * search its own); null when no shelf popover is open. Used at once (F2: never kept). */
AssetShelf *popover_asset_shelf_now();

}  // namespace blender::ed::sharit
