/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The dialogue the bindings need, told through Blender's own UI (Paso 2.2B of the Android port
 * of -=S-; the origin's file is `sharit_dialogs.mm`, UIKit).
 *
 * `id_assign_refused` keeps the origin's title, message, the "Save As Asset…" option — as
 * Blender's own operator button, running `BRUSH_OT_asset_save_as` in the popup's context — and
 * the origin's `BKE_report` path for when there is no UI to ask in. The popup is Blender's
 * (`popup_block_invoke` with `popup_block_template_confirm[_op]`), the WindowManager's own
 * modal popup system; no UIKit, no JNI alert.
 *
 * Not ported (decision 2): the origin's native alert state (`g_window`, `g_pending`,
 * `ask_native`, `operator_confirm_native`) and the `wm_operators.cc` hook. On Android, operator
 * confirmation is the WindowManager's own popup; `operator_confirm_showing` therefore has no
 * definition here, and its only consumer (a development diagnostic in `sharit_panel_bind.cc`)
 * is compiled out outside the Apple cross-platform build.
 */

#include <algorithm>
#include <optional>
#include <string>

#include "BLF_api.hh"
#include "BLT_translation.hh"
#include "BLI_string.hh"
#include "BLI_utildefines.hh"
#include "BKE_context.hh"
#include "BKE_global.hh"
#include "BKE_paint.hh"
#include "BKE_report.hh"
#include "DNA_ID.h"
#include "DNA_brush_types.h"
#include "DNA_screen_types.h"
#include "DNA_windowmanager_types.h"
#include "MEM_guardedalloc.h"
#include "RNA_types.hh"
#include "UI_interface.hh"
#include "UI_interface_c.hh"
#include "UI_interface_layout.hh"
#include "WM_api.hh"
#include "WM_types.hh"
#include "ED_sharit_frame.hh"
#include "sharit_door.hh"
#include "sharit_internal.hh"

namespace blender::ed::sharit {

/** The popup's content: what the origin's alert showed (title, message) and the operator its
 * "Save As Asset…" button runs, when there is one. */
struct IdAssignRefusedArgs {
  std::string title;
  std::string message;
  wmOperatorType *save_as;  /* null: a message with OK alone */
};

static ui::Block *id_assign_refused_block(bContext *C, ARegion *region, void *arg)
{
  const IdAssignRefusedArgs *args = static_cast<const IdAssignRefusedArgs *>(arg);
  const uiStyle *style = ui::style_get_dpi();

  /* The block's setup, as Blender's own confirmation dialogs make it (`wm_block_dialog_create`,
   * wm_operators.cc). Its dummy panel is not set: that ties a popup to an operator's idname,
   * and this popup has none of its own. */
  ui::Block *block = block_begin(C, region, "SHARiT_id_assign_refused", ui::EmbossType::Emboss);
  block_flag_disable(block, ui::BLOCK_LOOP);
  block_theme_style_set(block, ui::BLOCK_THEME_STYLE_POPUP);
  block_flag_enable(block, ui::BLOCK_KEEP_OPEN | ui::BLOCK_NUMSELECT | ui::BLOCK_POPUP);
  ui::fontstyle_set(&style->widget);

  /* Width from the text, as those dialogs do: the message wraps within it. */
  int text_width = std::max(
      120 * UI_SCALE_FAC,
      BLF_width(style->widget.uifont_id, args->title.c_str(), BLF_DRAW_STR_DUMMY_MAX));
  const int message_width_max = std::max(int(230 * UI_SCALE_FAC), 30 * UI_UNIT_X);
  const int line_width =
      BLF_width(style->widget.uifont_id, args->message.c_str(), BLF_DRAW_STR_DUMMY_MAX);
  text_width = std::max(text_width, std::min(line_width, message_width_max));
  int dialog_width = std::max(text_width + int(style->columnspace * 2.5), int(230 * UI_SCALE_FAC));
  const int longest_button_text = std::max(
      BLF_width(style->widget.uifont_id,
                args->save_as != nullptr ? "Save As Asset\u2026" : IFACE_("OK"),
                BLF_DRAW_STR_DUMMY_MAX),
      BLF_width(style->widget.uifont_id, IFACE_("Cancel"), BLF_DRAW_STR_DUMMY_MAX));
  dialog_width = std::max(dialog_width, 3 * longest_button_text);

  ui::Layout &layout = ui::block_layout(block,
                                         ui::LayoutDirection::Vertical,
                                         ui::LayoutType::Panel,
                                         0,
                                         0,
                                         dialog_width,
                                         0,
                                         0,
                                         style);

  /* Title and message, as the origin's alert showed them. */
  uiItemL_ex(&layout, args->title.c_str(), ICON_NONE, true, false);
  layout.separator(0.1f);
  layout.label_multiline(args->message.c_str(), ICON_NONE);
  layout.separator(0.5f);

  /* The buttons, through the popup templates: each closes the popup when clicked, and the
   * origin's default (its `preferredAction`) is kept. With `save_as`, the confirm button is
   * Blender's own operator button, running the operator in the popup's context (the origin ran
   * it from the alert's answer, `door::operator_call(C, ot, true)` — as a button starts it). */
  if (args->save_as != nullptr) {
    /* (The operator's properties pointer, an out parameter of the template; the button exists
     * either way.) */
    PointerRNA op_ptr = {};
    popup_block_template_confirm_op(&layout,
                                    args->save_as,
                                    StringRef("Save As Asset\u2026"),
                                    std::nullopt,
                                    ICON_NONE,
                                    false,
                                    &op_ptr);
  }
  else {
    /* A message with OK alone, as the origin's notice. */
    popup_block_template_confirm(block,
                                 false,
                                 [&layout]() -> ui::Button * {
                                   return uiDefIconTextBut(layout.block(),
                                                           ui::ButtonType::But,
                                                           ICON_NONE,
                                                           IFACE_("OK"),
                                                           0,
                                                           0,
                                                           UI_UNIT_X,
                                                           UI_UNIT_Y,
                                                           nullptr,
                                                           "");
                                 },
                                 nullptr);
  }

  return block;
}

void id_assign_refused(bContext *C, ID *owner, ID *value)
{
  const std::string owner_name = owner->name + 2, value_name = value->name + 2;
  /* Asked in the main window when the caller has none in context (the native rows always
   * have theirs; the checks' request doesn't, and without this told nothing). */
  std::optional<door::Scope> in_main_window;
  if (CTX_wm_window(C) == nullptr) {
    wmWindowManager *wm = CTX_wm_manager(C);
    if (wm != nullptr && !wm->windows.is_empty()) {
      in_main_window.emplace(C, door::Where::given(wm->windows.first(), nullptr, nullptr));
    }
  }
  /* Blender's Save As Asset for the paint mode's own brush, when it can run where the row is:
   * a brush of the user's own can use the file's textures. */
  wmOperatorType *save_as = nullptr;
  if (GS(owner->name) == ID_BR) {
    Paint *paint = BKE_paint_get_active_from_context(C);
    const Brush *active = paint ? BKE_paint_brush(paint) : nullptr;
    if (active != nullptr && &active->id == owner) {
      save_as = WM_operatortype_find("BRUSH_OT_asset_save_as", true);
      if (save_as != nullptr && !WM_operator_poll(C, save_as)) {
        save_as = nullptr;
      }
    }
  }
  const std::string title = GS(owner->name) == ID_BR ? "Brush From a Library" : "Linked Data";
  std::string message = "\u201c" + owner_name +
                        "\u201d comes from a library, so it can\u2019t use \u201c" + value_name +
                        "\u201d, which is stored in this file.";
  if (save_as != nullptr) {
    message += " Save the brush as your own asset, then choose it again.";
  }

  /* The origin asks through the native alert, and reports when it cannot show one; the guards
   * that have a Blender counterpart are kept (the frame, background mode, a window to ask in).
   * The iOS-only ones (one question at a time through `g_pending`/`g_window`, the native dev
   * switch) are not ported: there is no parallel state here (decision 2). */
  if (!frame_active() || G.background || CTX_wm_window(C) == nullptr) {
    BKE_report(CTX_wm_reports(C), RPT_WARNING, message.c_str());
    trace("id row: '%s' may not use '%s' (reported)", owner_name.c_str(), value_name.c_str());
    return;
  }

  /* Blender's own popup, a modal of the WindowManager: the message, and the buttons that close
   * it (and run the operator, when there is one). */
  IdAssignRefusedArgs *args = MEM_new<IdAssignRefusedArgs>(__func__);
  args->title = title;
  args->message = message;
  args->save_as = save_as;
  popup_block_invoke(C, id_assign_refused_block, args, MEM_delete_void);
  trace("id row: '%s' may not use '%s' (told via popup)", owner_name.c_str(), value_name.c_str());
}

}  // namespace blender::ed::sharit