/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Classic Touch's top row (Android port of -=S-=-, `sharit_touch_layout.mm`'s top row and its
 * build): the General Mode chrome's first sector — the S mark and the Blender menu, New, Open,
 * Save, Import, Export and the ≡ editor menus at the left; the workspace button and the file's
 * name in the middle; Scene, Render, Help and Preferences at the right.
 *
 * Every control runs Blender's own machinery, as the origin's row does ("Blender's own menus and
 * popovers open from them as Blender draws them"): the S mark's, New's, Import's, Export's, ≡'s,
 * Render's and Help's menus are Blender's own top-bar menus opened through `WM_OT_call_menu`; Open,
 * Save and Preferences run Blender's own operators; the workspace's and the scene's lists — for
 * which Blender has no menu of its own — are Blender's own popups over Blender's own data, each
 * item running the origin's own switch (`workspace_switch`, `WM_window_set_active_scene`).
 *
 * The origin draws the row with UIKit (a black-to-clear gradient, Liquid Glass groups, the kit's
 * buttons and its S-mark icon); here it is Blender's GPU immediate mode and BLF in the frame's
 * points-to-pixels scale, over the window's editors — the 3D view runs under it by design. The
 * kit's glass is the theme's own card colour, solid and rounded, until the glass compositing
 * arrives; the S mark is a textual S in the kit's mark orange until the mark's artwork (an SVG
 * icon of the origin's, not materialised in this tree) can be ported; the gradient is uniform
 * strips of the immediate path this pass is proven with. The row's iOS-only controls (the Pencil
 * work-mode button, the gamepad's) have no Android counterpart and are not ported.
 */

#include <algorithm>
#include <string>
#include <vector>

#include "BLF_api.hh"
#include "BLI_listbase_iterator.hh"
#include "BLI_path_utils.hh"
#include "BLI_rect.hh"
#include "BKE_context.hh"
#include "BKE_global.hh"
#include "BKE_main.hh"
#include "DNA_scene_types.h"
#include "DNA_screen_types.h"
#include "DNA_theme_types.h"
#include "DNA_windowmanager_types.h"
#include "DNA_workspace_types.h"
#include "ED_screen.hh"
#include "ED_sharit_frame.hh"
#include "GPU_immediate.hh"
#include "GPU_shader.hh"
#include "UI_interface_c.hh"
#include "UI_interface_icons.hh"
#include "UI_resources.hh"
#include "WM_api.hh"
#include "WM_types.hh"
#include "ED_sharit_chrome.hh"
#include "sharit_chrome.hh"
#include "sharit_door.hh"
#include "sharit_internal.hh"

namespace blender::ed::sharit {

/* The origin's points (its UIKit layout), on the frame's scale: nothing native sets another on
 * Android, so the frame's own 2.0 default (sharit_screen_frame.cc) is what both run on. */
static constexpr float kPixelsPerPoint = 2.0f;
static constexpr float kTopRowPt = 40.0f;        /* The row's height (k_top_row). */
static constexpr float kTopItemPt = 38.0f;       /* The items' and groups' height (k_top_item). */
static constexpr float kTopIconWidthPt = 40.0f;  /* An icon button's width (k_top_icon_width). */
static constexpr float kGroupPaddingPt = 4.0f;   /* A group's inner side padding (sk_topGroup). */
static constexpr float kEdgeMarginPt = 12.0f;    /* The groups' margin from the window's ends. */
static constexpr float kGlyphPt = 26.0f;         /* An icon glyph's square (k_top_icon_scale). */
static constexpr float kMarkFontPt = 22.0f;      /* The textual S mark's size. */
static constexpr float kTitlePt = 14.0f;         /* The workspace's title (the kit's body text). */
static constexpr float kFileLabelPt = 12.0f;     /* The file's name (the kit's small text). */
static constexpr float kSectionCornerPt = 15.0f; /* A group's corners (SKSectionCornerRadius). */
static constexpr float kWorkIconPt = 20.0f;      /* The workspace button's icon. */
static constexpr float kWorkGapPt = 6.0f;        /* Its icon-to-title gap. */
static constexpr float kWorkPadPt = 12.0f;       /* Its side padding. */
static constexpr float kWorkMinPt = 44.0f;       /* Its smallest width. */
static constexpr float kItemMinPt = 28.0f;       /* A compressed item's touch floor (56 px). */
static constexpr float kRowFadeAlpha = 0.85f;    /* The gradient's top (the origin's 0.85 black). */
static constexpr int kRowFadeStrips = 16;

/* The kit theme's surfaces and accents (SKTheme.m): the card, the mark's orange, the lit yellow. */
static constexpr float kCardColor[4] = {0x1c / 255.0f, 0x1c / 255.0f, 0x1e / 255.0f, 1.0f};
static constexpr float kMarkOrange[4] = {0xee / 255.0f, 0x6e / 255.0f, 0x0e / 255.0f, 1.0f};
static constexpr float kAccentChip[4] = {255 / 255.0f, 176 / 255.0f, 43 / 255.0f, 0.25f};
static constexpr float kTextColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
/* The kit's secondary label on the dark interface (UIColor.secondaryLabelColor). */
static constexpr float kFileLabelColor[4] = {1.0f, 1.0f, 1.0f, 0.6f};

/** The row's controls, in the order the origin lays them out. */
enum class Control : int8_t {
  None = -1,
  Mark,
  New,
  Open,
  Save,
  Import,
  Export,
  Menus,
  Workspace,
  Scene,
  Render,
  Help,
  Preferences,
  Count
};

/** Whether a control is held down now: set by the events below, drawn here. */
static Control g_pressed = Control::None;

/** A control's icon (the mark is a letter, not an icon). */
static int control_icon(const Control c)
{
  switch (c) {
    case Control::New:
      return ICON_FILE_NEW;
    case Control::Open:
      return ICON_FILE_FOLDER;
    case Control::Save:
      return ICON_FILE_TICK;
    case Control::Import:
      return ICON_IMPORT;
    case Control::Export:
      return ICON_EXPORT;
    case Control::Menus:
      return ICON_COLLAPSEMENU;
    case Control::Workspace:
      return ICON_WORKSPACE;
    case Control::Scene:
      return ICON_SCENE_DATA;
    case Control::Render:
      return ICON_RENDER_STILL;
    case Control::Help:
      return ICON_HELP;
    case Control::Preferences:
      return ICON_PREFERENCES;
    default:
      return ICON_NONE;
  }
}

/** The row's geometry, in the window's pixels (bottom left, as `wmEvent.xy` and the frame's). */
struct Rects {
  rcti row;
  rcti left_card;
  rcti right_card;
  rcti work_button;
  /** Between the workspace button and the right card: the file's name, centred in it. */
  rcti room;
  rcti item[int(Control::Count)];
};

/** The state the row shows, read live: the chrome shows Blender's state, not a frozen one (the
 * tick redraws when either changes). */
static std::string toprow_workspace_name(const wmWindow *win)
{
  WorkSpace *ws = WM_window_get_active_workspace(win);
  return (ws != nullptr) ? std::string(ws->id.name + 2) : std::string();
}

static std::string toprow_file_name()
{
  Main *bmain = G_MAIN;
  if (bmain == nullptr) {
    return "Untitled";
  }
  const char *path = BKE_main_blendfile_path(bmain);
  return (path != nullptr && path[0] != '\0') ? std::string(BLI_path_basename(path))
                                              : std::string("Untitled");
}

static bool toprow_file_saved()
{
  Main *bmain = G_MAIN;
  wmWindowManager *wm = (bmain != nullptr) ? bmain->wm.first() : nullptr;
  return (wm == nullptr) ? true : wm->file_saved;
}

/* --- Safe area (RC-3) --- */

/** How far Android's system bars and the display cutout reach in from the window's physical
 * edges, in buffer pixels. The WM's own safe-area calc provides them (scaled by the native pixel
 * size — 1.0 here — and already flipped to Y-up), so no second conversion lives here. Zero until
 * Android has reported any: the row then sits against the window's top, the previous behaviour. */
struct SafeEdges {
  int top = 0;
  int left = 0;
  int right = 0;
};

static SafeEdges toprow_safe_edges(const wmWindow *win)
{
  rcti safe;
  WM_window_safe_area_calc(win, &safe);
  const int win_w = WM_window_native_pixel_x(win);
  const int win_h = WM_window_native_pixel_y(win);
  SafeEdges e;
  e.top = std::max(0, win_h - safe.ymax);
  e.left = std::max(0, safe.xmin);
  e.right = std::max(0, win_w - safe.xmax);
  return e;
}

/** One degradation level of the row's knobs, in the origin's points. The origin's AutoLayout
 * degraded under pressure with its centring a hair below required ("the gaps to the groups win
 * where the row is narrow", `sharit_touch_layout.mm`); here the ladder is explicit and
 * deterministic, and the centring never moves: the workspace stays on the window's middle, so
 * the file's room gives way first (its label is left out where the room cannot hold it), then
 * the paddings and gaps, then the widths, down to the 56 px touch floor. */
struct RowKnobs {
  float margin_pt;   /* The groups' margin from the window's ends. */
  float pad_pt;      /* A group's inner side padding. */
  float item_pt;     /* An icon button's width. */
  float work_pad_pt; /* The workspace button's side padding. */
  float gap_pt;      /* Its icon-to-title gap. */
};

/** The row's rects at one level of the knobs: the groups anchored to their ends, the workspace
 * on the window's middle, the file's room between the button and the right group. The margins
 * are measured from the safe area's edges and the controls' band sits below the safe area's top
 * (the origin anchors its row to `safe.top` and its groups to `safe.leading/trailing` the same
 * way); the row's glass still reaches the window's physical top, behind the system bars. */
static Rects toprow_build_rects(const int win_w, const int win_h, const RowKnobs &k,
                                const float title_w, const SafeEdges &edges)
{
  const float s = kPixelsPerPoint;
  Rects r;
  const int row_h = int(kTopRowPt * s);
  const int item_h = int(kTopItemPt * s);
  const int item_w = int(k.item_pt * s);
  const int pad = int(k.pad_pt * s);

  /* The row band: the window's full width from its physical top, the safe area's top inset and
   * the 40 pt row below it. */
  BLI_rcti_init(&r.row, 0, win_w, win_h - (edges.top + row_h), win_h);
  /* The items' band: the groups' height centred in the row's content band under the safe area
   * (the origin keeps 1 pt each side). */
  const int y_base = win_h - edges.top;
  const int y0 = y_base - row_h + (row_h - item_h) / 2;
  const int y1 = y0 + item_h;

  /* The left group: the mark, New, Open, Save, Import, Export, the ≡ menus. Its margin runs from
   * the safe area's left edge (the origin: `safe.leading + 12 pt`). */
  constexpr int left_n = 7;
  const int margin_l = edges.left + int(k.margin_pt * s);
  const int left_w = left_n * item_w + 2 * pad;
  BLI_rcti_init(&r.left_card, margin_l, margin_l + left_w, y0, y1);
  for (int i = 0; i < left_n; i++) {
    BLI_rcti_init(
        &r.item[i], margin_l + pad + i * item_w, margin_l + pad + (i + 1) * item_w, y0, y1);
  }

  /* The right group: Scene, Render, Help, Preferences (the origin: `safe.trailing − 12 pt`). */
  constexpr int right_n = 4;
  const Control right_controls[right_n] = {
      Control::Scene, Control::Render, Control::Help, Control::Preferences};
  const int right_w = right_n * item_w + 2 * pad;
  const int margin_r = edges.right + int(k.margin_pt * s);
  const int right_x0 = win_w - margin_r - right_w;
  BLI_rcti_init(&r.right_card, right_x0, right_x0 + right_w, y0, y1);
  for (int i = 0; i < right_n; i++) {
    const int x = right_x0 + pad + i * item_w;
    BLI_rcti_init(&r.item[int(right_controls[i])], x, x + item_w, y0, y1);
  }

  /* The workspace button: the window's middle, its width from its title. */
  const float icon_w = kWorkIconPt * s;
  const float gap = k.gap_pt * s;
  const float work_pad = k.work_pad_pt * s;
  int work_w = int(icon_w + gap + title_w + 2.0f * work_pad);
  work_w = std::max(work_w, int(kWorkMinPt * s));
  const int cx = win_w / 2;
  BLI_rcti_init(&r.work_button, cx - work_w / 2, cx + work_w / 2, y0, y1);
  r.item[int(Control::Workspace)] = r.work_button;

  /* The room between the button and the right group. */
  BLI_rcti_init(&r.room, r.work_button.xmax, r.right_card.xmin, y0, y1);
  return r;
}

/** Whether the distribution stands: neither gap negative — no control overlaps another, and the
 * file's room is never negative. The left gap is always the tighter one (the left group is wider
 * than the right by three items), but both are checked. */
static bool toprow_row_fits(const Rects &r)
{
  return (r.work_button.xmin - r.left_card.xmax) >= 0 &&
         (r.right_card.xmin - r.work_button.xmax) >= 0;
}

static Rects toprow_rects(const wmWindow *win)
{
  const int win_w = WM_window_native_pixel_x(win);
  const int win_h = WM_window_native_pixel_y(win);
  const SafeEdges edges = toprow_safe_edges(win);
  const std::string ws_name = toprow_workspace_name(win);
  BLF_size(BLF_default(), int(kTitlePt * kPixelsPerPoint));
  const float title_w = BLF_width(BLF_default(), ws_name.c_str(), ws_name.size());

  static const RowKnobs ladder[] = {
      {kEdgeMarginPt, kGroupPaddingPt, kTopIconWidthPt, kWorkPadPt, kWorkGapPt},
      {kEdgeMarginPt, 0.0f, kTopIconWidthPt, 6.0f, 3.0f},
      {8.0f, 0.0f, kTopIconWidthPt, 4.0f, 2.0f},
      {6.0f, 0.0f, kTopIconWidthPt, 4.0f, 2.0f},
  };
  for (const RowKnobs &k : ladder) {
    Rects r = toprow_build_rects(win_w, win_h, k, title_w, edges);
    if (toprow_row_fits(r)) {
      return r;
    }
  }
  /* The widths adapt proportionally: the widest item the window affords, down to the floor. */
  const float s = kPixelsPerPoint;
  RowKnobs k = {6.0f, 0.0f, kTopIconWidthPt, 4.0f, 2.0f};
  {
    const Rects probe = toprow_build_rects(win_w, win_h, k, title_w, edges);
    const float work_w = float(probe.work_button.xmax - probe.work_button.xmin);
    const float item_px =
        (win_w / 2.0f - work_w / 2.0f - float(edges.left + int(k.margin_pt * s))) / 7.0f;
    k.item_pt = std::clamp(item_px / s, kItemMinPt, kTopIconWidthPt);
  }
  Rects r = toprow_build_rects(win_w, win_h, k, title_w, edges);
  if (toprow_row_fits(r)) {
    return r;
  }
  /* The floors: below the feasible range (~900 px) no distribution centres all twelve controls
   * without overlap; the floors stand as the deterministic best effort. */
  k.item_pt = kItemMinPt;
  return toprow_build_rects(win_w, win_h, k, title_w, edges);
}

static Control toprow_hit(const Rects &r, const int xy[2])
{
  for (int i = 0; i < int(Control::Count); i++) {
    if (BLI_rcti_isect_pt_v(&r.item[i], xy)) {
      return Control(i);
    }
  }
  return Control::None;
}

/** Redraws the frame's main area — the editor the row floats over — so the pressed state and the
 * labels show at once, whatever the context happened to hold. */
static void toprow_tag_redraw(wmWindow *win)
{
  bScreen *screen = WM_window_get_active_screen(win);
  ScrArea *area = screen != nullptr ? frame_main_area(screen) : nullptr;
  if (area != nullptr) {
    ED_area_tag_redraw(area);
  }
}

/** The workspace's list: Blender's own popup over Blender's own workspaces, each item running the
 * origin's own switch (`workspace_switch`, with the window in the context as it requires). */
static void toprow_workspace_popup()
{
  door::run(door::Where::window(), [](bContext *C) {
    in_main_view(C, [C](const MainView &) {
      Main *bmain = CTX_data_main(C);
      if (bmain == nullptr) {
        return;
      }
      std::vector<std::string> names;
      for (WorkSpace &ws : bmain->workspaces) {
        names.emplace_back(ws.id.name + 2);
      }
      popup_list(C, std::move(names), ICON_NONE, [](const std::string &name) {
        door::run(door::Where::window(), [name](bContext *C2) {
          const MainView m = main_view(C2);
          Main *bmain2 = CTX_data_main(C2);
          if (bmain2 == nullptr || m.win == nullptr) {
            return;
          }
          for (WorkSpace &ws : bmain2->workspaces) {
            if (name == ws.id.name + 2) {
              workspace_switch(C2, m.win, &ws);
            }
          }
        }, nullptr);
      });
    });
  }, nullptr);
}

/** The scene's list: Blender's own popup over Blender's own scenes, each item running Blender's
 * own switch, as the origin's list did. */
static void toprow_scene_popup()
{
  door::run(door::Where::window(), [](bContext *C) {
    in_main_view(C, [C](const MainView &) {
      Main *bmain = CTX_data_main(C);
      if (bmain == nullptr) {
        return;
      }
      std::vector<std::string> names;
      for (Scene &sc : bmain->scenes) {
        names.emplace_back(sc.id.name + 2);
      }
      popup_list(C, std::move(names), ICON_SCENE_DATA, [](const std::string &name) {
        door::run(door::Where::window(), [name](bContext *C2) {
          const MainView m = main_view(C2);
          Main *bmain2 = CTX_data_main(C2);
          if (bmain2 == nullptr || m.win == nullptr) {
            return;
          }
          for (Scene &sc : bmain2->scenes) {
            if (name == sc.id.name + 2) {
              WM_window_set_active_scene(bmain2, C2, m.win, &sc);
            }
          }
        }, nullptr);
      });
    });
  }, nullptr);
}

/** A control's action: Blender's own menus, operators and popovers, through the shared machinery.
 * (The origin's Import ran its own picker over the system's document browser; here the Import
 * menu — Blender's own — leads to its importers and file browser, the Android-compatible way.) */
static void toprow_run(const Control c)
{
  switch (c) {
    case Control::Mark:
      open_menu("TOPBAR_MT_blender");
      break;
    case Control::New:
      open_menu("TOPBAR_MT_file_new");
      break;
    case Control::Open:
      queue_operator("WM_OT_open_mainfile", {});
      break;
    case Control::Save:
      queue_operator("WM_OT_save_mainfile", {});
      break;
    case Control::Import:
      open_menu("TOPBAR_MT_file_import");
      break;
    case Control::Export:
      open_menu("TOPBAR_MT_file_export");
      break;
    case Control::Menus:
      open_menu("TOPBAR_MT_editor_menus");
      break;
    case Control::Workspace:
      toprow_workspace_popup();
      break;
    case Control::Scene:
      toprow_scene_popup();
      break;
    case Control::Render:
      open_menu("TOPBAR_MT_render");
      break;
    case Control::Help:
      open_menu("TOPBAR_MT_help");
      break;
    case Control::Preferences:
      queue_operator("SCREEN_OT_userpref_show", {});
      break;
    default:
      break;
  }
}

void toprow_draw(wmWindow *win)
{
  const Rects r = toprow_rects(win);
  const float s = kPixelsPerPoint;

  /* The row's backdrop: black fading to clear down its height (the origin's gradient), in strips
   * of the uniform-colour immediate path this pass is proven with. */
  {
    GPUVertFormat *format = immVertexFormat();
    const uint pos = GPU_vertformat_attr_add(
        format, "pos", blender::gpu::VertAttrType::SFLOAT_32_32);
    immBindBuiltinProgram(GPU_SHADER_3D_UNIFORM_COLOR);
    int strip_h = BLI_rcti_size_y(&r.row) / kRowFadeStrips;
    strip_h = std::max(strip_h, 1);
    for (int i = 0; i < kRowFadeStrips; i++) {
      float col[4] = {0.0f, 0.0f, 0.0f, kRowFadeAlpha * (1.0f - float(i) / float(kRowFadeStrips))};
      immUniformColor4fv(col);
      const int y_top = r.row.ymax - i * strip_h;
      immRectf(pos, float(r.row.xmin), float(y_top - strip_h), float(r.row.xmax), float(y_top));
    }
    immUnbindProgram();
  }

  /* The groups' cards and the workspace button: the theme's card colour, solid and rounded as the
   * kit's sections, until the glass compositing arrives. */
  draw_roundbox_corner_set(ui::CNR_ALL);
  {
    const float rad = kSectionCornerPt * s;
    rctf card;
    BLI_rctf_rcti_copy(&card, &r.left_card);
    ui::draw_roundbox_4fv(&card, true, rad, kCardColor);
    BLI_rctf_rcti_copy(&card, &r.right_card);
    ui::draw_roundbox_4fv(&card, true, rad, kCardColor);
    BLI_rctf_rcti_copy(&card, &r.work_button);
    ui::draw_roundbox_4fv(&card, true, rad, kCardColor);
  }

  /* The held control: a lit chip of the accent under its glyph, as the kit's press showed. */
  if (g_pressed != Control::None) {
    const rcti &item = r.item[int(g_pressed)];
    const int inset = int(3.0f * s);
    rcti chip_i;
    BLI_rcti_init(&chip_i, item.xmin + inset, item.xmax - inset, item.ymin + inset,
                  item.ymax - inset);
    rctf chip;
    BLI_rctf_rcti_copy(&chip, &chip_i);
    ui::draw_roundbox_4fv(&chip, true, 8.0f * s, kAccentChip);
  }

  /* The icon buttons: Blender's own icons, drawn as the file browser draws its own. */
  {
    const float glyph = kGlyphPt * s;
    const float icon_scale = glyph / 16.0f; /* icon_draw_ex: its 16 pt base times the scale. */
    const Control icon_controls[] = {
        Control::New,     Control::Open,    Control::Save,      Control::Import,
        Control::Export,  Control::Menus,   Control::Scene,     Control::Render,
        Control::Help,    Control::Preferences};
    for (const Control c : icon_controls) {
      const rcti &item = r.item[int(c)];
      const float x = (item.xmin + item.xmax - glyph) * 0.5f;
      const float y = (item.ymin + item.ymax - glyph) * 0.5f;
      /* Fixed pixels, as the whole chrome: aspect 1.0 draws the glyph at its scale's pixels.
       * (UI_INV_SCALE_FAC grew them by U.scale_factor — 1.83 on Android — overflowing the
       * cards; the origin's kit glyphs were fixed points too.) */
      ui::icon_draw_ex(x, y, control_icon(c), 1.0f, 1.0f, 0.0f, nullptr, false,
                       UI_NO_ICON_OVERLAY_TEXT, false, icon_scale);
    }
  }

  /* The S mark: a textual S in the kit's mark orange, until the mark's artwork is ported. */
  {
    const rcti &item = r.item[int(Control::Mark)];
    const int fontid = BLF_default();
    const float size = kMarkFontPt * s;
    BLF_size(fontid, int(size));
    BLF_color4fv(fontid, kMarkOrange);
    const float tw = BLF_width(fontid, "S", 1);
    BLF_draw_default((item.xmin + item.xmax - tw) * 0.5f,
                     item.ymin + (BLI_rcti_size_y(&item) - size) * 0.5f,
                     0.0f,
                     "S",
                     1);
  }

  /* The workspace button's contents: its icon and the workspace's name. */
  {
    const rcti &b = r.work_button;
    const std::string ws_name = toprow_workspace_name(win);
    const int fontid = BLF_default();
    const float title_size = kTitlePt * s;
    BLF_size(fontid, int(title_size));
    BLF_color4fv(fontid, kTextColor);
    const float tw = BLF_width(fontid, ws_name.c_str(), ws_name.size());
    const float icon_size = kWorkIconPt * s;
    const float gap = kWorkGapPt * s;
    const float total = icon_size + gap + tw;
    const float cy = (b.ymin + b.ymax) * 0.5f;
    float x = (b.xmin + b.xmax - total) * 0.5f;
    ui::icon_draw_ex(x,
                     cy - icon_size * 0.5f,
                     ICON_WORKSPACE,
                     1.0f, /* Fixed pixels, as the icon buttons. */
                     1.0f,
                     0.0f,
                     nullptr,
                     false,
                     UI_NO_ICON_OVERLAY_TEXT,
                     false,
                     icon_size / 16.0f);
    x += icon_size + gap;
    BLF_draw_default(x, b.ymin + (BLI_rcti_size_y(&b) - title_size) * 0.5f, 0.0f, ws_name.c_str(),
                     ws_name.size());
  }

  /* The file's name, centred in the room between the button and the right group, marked unsaved
   * as Blender's own title does. */
  {
    const std::string file = toprow_file_name();
    const std::string text = toprow_file_saved() ? file : file + " •";
    const int fontid = BLF_default();
    const float size = kFileLabelPt * s;
    BLF_size(fontid, int(size));
    BLF_color4fv(fontid, kFileLabelColor);
    const float tw = BLF_width(fontid, text.c_str(), text.size());
    /* The first thing the row's pressure gives way to — the origin's label compressed with its
     * room: where the room cannot hold the name, it is left out rather than overlapping. */
    if (tw <= float(BLI_rcti_size_x(&r.room))) {
      const float x = (r.room.xmin + r.room.xmax - tw) * 0.5f;
      BLF_draw_default(x, r.room.ymin + (BLI_rcti_size_y(&r.room) - size) * 0.5f, 0.0f,
                       text.c_str(), text.size());
    }
  }
}

bool toprow_handle_event(wmWindow *win, wmEvent *event)
{
  const Rects r = toprow_rects(win);
  const Control hit = toprow_hit(r, event->xy);

  switch (event->type) {
    case LEFTMOUSE:
      if (event->val == KM_PRESS) {
        if (g_pressed != Control::None) {
          /* A press arrived while one was held: the earlier release never came. Start over. */
          g_pressed = Control::None;
        }
        if (hit == Control::None) {
          return false;
        }
        g_pressed = hit;
        toprow_tag_redraw(win);
        return true;
      }
      if (event->val == KM_RELEASE) {
        if (g_pressed == Control::None) {
          return false; /* Not the row's press: the viewport's own click. */
        }
        const Control pressed = g_pressed;
        g_pressed = Control::None;
        toprow_tag_redraw(win);
        if (hit == pressed) {
          toprow_run(pressed);
        }
        return true;
      }
      return false;
    case MOUSEMOVE:
      /* While a control is held, the drag stays on it: the viewport does not orbit under it. */
      return g_pressed != Control::None;
    default:
      /* Keys, the other buttons and the touch gestures (long-press RMB, two-finger taps,
       * navigation) are not the row's: they keep their normal route untouched. */
      return false;
  }
}

void toprow_reset()
{
  g_pressed = Control::None;
}

float toprow_height_pt()
{
  return kTopRowPt;
}

float toprow_safe_top_pt(const wmWindow *win)
{
  return float(toprow_safe_edges(win).top) / kPixelsPerPoint;
}

}  // namespace blender::ed::sharit