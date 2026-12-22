/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * SHARiT's own panel descriptions (decision 15): which sections, rows and buttons a panel shows,
 * in what order and when. They are data (JSON), loaded at run time: built into the app, and
 * replaceable by a file in `Documents/sharit_panels/<name>.json` so a fix needs no rebuild.
 *
 * A description names Blender properties by RNA path and operators by idname; it holds no
 * logic beyond small conditions ("when"), written in a subset of Python's expression syntax:
 * `rotation_mode == 'QUATERNION'`, `type in {'MESH', 'CURVE'}`, `parent and parent_type ==
 * 'BONE'`, `engine == 'BLENDER_EEVEE'`, `not hide_render`.
 */

#pragma once

#include <memory>
#include <string>
#include <vector>

#include "BLI_string_ref.hh"

namespace blender::ed::sharit {

/* -------------------------------------------------------------------- */
/** \name Conditions
 * \{ */

/** A condition value: none, a boolean, a number, a string (enum identifiers are strings) or a
 * set of values (`{'MESH', 'CURVE'}`). */
struct CondValue {
  enum class Kind { None, Bool, Number, String, Set };
  Kind kind = Kind::None;
  bool b = false;
  double n = 0.0;
  std::string s;
  std::vector<CondValue> set;

  static CondValue none();
  static CondValue boolean(bool value);
  static CondValue number(double value);
  static CondValue string(std::string value);

  bool truthy() const;
  bool equals(const CondValue &other) const;
};

/** Resolves a name such as `rotation_mode` or `object.parent.type` to its value. */
class CondResolver {
 public:
  virtual ~CondResolver() = default;
  virtual CondValue resolve(StringRef dotted_name) const = 0;
};

struct CondNode;

/** A compiled condition. An empty condition is always true. */
class Condition {
 public:
  Condition();
  ~Condition();
  Condition(Condition &&other) noexcept;
  Condition &operator=(Condition &&other) noexcept;

  /** Compiles `text`; on a syntax error returns false and fills `r_error` (the condition is
   * then always false, so a broken description hides the row instead of showing wrong UI). */
  bool compile(StringRef text, std::string *r_error);
  bool empty() const;
  bool evaluate(const CondResolver &resolver) const;
  const std::string &source() const;

 private:
  std::unique_ptr<CondNode> root_;
  std::string source_;
  bool broken_ = false;
};

/** \} */

/* -------------------------------------------------------------------- */
/** \name Descriptions
 * \{ */

enum class RowKind {
  /** A property: `prop`, with an optional `index`. */
  Property,
  /** An operator button: `operator`, `text`, `icon`. */
  Operator,
  /** A plain label. */
  Label,
  /** A gap. */
  Separator,
  /** The data-block picker for an ID pointer (`template_ID`). */
  IDPicker,
  /** Every property of `prop`'s struct (or the section's data), by the automatic layout. */
  Auto,
  /** A curve widget for the curve data `prop` points at (`template_curveprofile`; later
   * `template_curve_mapping`): the kit's #SKCurveView, see `sharit_curve_bind.hh`. */
  Curve,
  /** A list of the collection `prop` (`template_list`), see #ListDesc: the kit's #SKListView
   * (active row, rename, reorder, row toggles) and Blender's buttons beside it. */
  List,
  /** A colour ramp (`template_color_ramp`) for the ColorRamp `prop` points at: the kit's
   * #SKColorRamp, the active stop's position and colour, the ramp's modes. */
  Ramp,
  /** A palette's colours (`template_palette`) for the Palette `prop` points at: swatches (a tap
   * paints with the colour, as Blender's), Add and Remove. */
  Palette,
  /** A set's categories (the tabs of an editor's sidebar and tool regions in Blender: the Movie
   * Clip editor's Track, Solve, Footage...): `categories` names the group, `segments` its
   * choices (`category`, `text`); segments, or a pop-up where they don't fit. The pick is kept
   * for the session (#panel_category_get); sections follow it by `category.<name>` in their
   * `when` ("" while nothing was picked: the first). */
  Categories,
  /** Operator buttons side by side (`row = layout.row()` with several `row.operator(...)`:
   * Multicam's Cut To, four to a row): `buttons` holds them, each with its own `when` and
   * `enabled`; `columns` keeps Blender's column count when fewer show (the rest left empty). */
  Buttons,
  /** (editors, 12-09) A label with its icon and Blender's icon-only toggles at its end, as the
   * layout reader reads a label followed on its line by only those (the 3D view's Selectability
   * & Visibility: a type's pointer and eye): `text`, `icon`, the toggles in `trailing`. */
  IconToggles,
  /** -=S=- (interface, 12-09) One of Blender's own value buttons, on a C pointer and applied by
   * its function and the block's handle function (the 3D view's Transform: Dimensions, Median,
   * Global / Local), as the layout reader reads it: `prop` the panel's idname, `index` the
   * button's place in the panel's block, `text`, and #BlenderButtonDesc. The host reads its value
   * and runs it through Blender (`blender_button_values`, `blender_button_apply`). */
  BlenderButton,
};

/** How a #RowKind::BlenderButton shows: a number field or a switch. */
struct BlenderButtonDesc {
  bool number = false;
  double min = 0.0, max = 0.0, soft_min = 0.0, soft_max = 0.0, step = 0.0;
  int precision = 0;
  bool integer = false, slider = false;
  /** "length", "rotation" or "". */
  std::string unit;
};

/** A button drawn after the row's control, in the decorator column's place (Blender draws the
 * lock toggles of Location, Rotation and Scale there). */
struct TrailingDesc {
  std::string prop;
  int index = -1;
  std::string icon_on;
  std::string icon_off;
  /** An enum's toggle instead of a boolean's: on while the enum is `enum_on`, and a tap sets
   * `enum_on` or `enum_off` (a Geometry Nodes input's attribute toggle: Attribute or Value). */
  int enum_on = -1;
  int enum_off = -1;
  /** VoiceOver and tooltip name (a list row's toggle: "Lock"). */
  std::string name;
  /** A list row's toggle for an enum, by identifiers: on while the item's enum is `enum_on_id`;
   * a tap sets the other one (a material slot's Link: Object or Data). */
  std::string enum_on_id, enum_off_id;
  /** A list row's button instead of a toggle: this operator, run with `op_props`, where the
   * value "@item" is the item's name and "@owner" the name of the struct holding the list (a
   * bone's collections: Unassign, by the collection's and the bone's names). Drawn with
   * `icon_off`. */
  std::string op;
  std::vector<std::pair<std::string, std::string>> op_props;
  /* (editors, 12-09) An icon toggles row's toggle (#RowKind::IconToggles): shown on while the
   * value is off (`invert_checkbox`), and dimmed (still answering) while the boolean `active`
   * names is off ("not <prop>": while it is on), as Blender's `rowsub.active`. */
  bool invert = false;
  std::string active;
};

/** A list row (`template_list` and its column of buttons, as Blender's list panels draw them):
 * the collection is the row's `prop`, relative to the row's data. */
struct ListDesc {
  /** The int property holding the active item's index (`active_index`). */
  std::string active;
  /** Item properties as toggles at the row's end (a vertex group's lock). */
  std::vector<TrailingDesc> toggles;
  /** One item marked among all, by its index in an int property (`render_color_index`), or by an
   * operator run with the item's name (`index_toggle_op`). */
  TrailingDesc index_toggle;
  std::string index_toggle_op;
  /** Item properties shown at the row's end, joined (an attribute's domain and type); only for
   * the items from `detail_from` on and while `detail_when` holds (else `detail_else`): a shape
   * key's value, none on the Basis, its frame while the keys aren't relative. */
  std::vector<std::string> detail, detail_else;
  Condition detail_when;
  int detail_from = 0;
  /** Items drawn dimmed (a muted shape key), as Blender's `active_set(false)`. */
  Condition inactive_when;
  /** The items listed (Blender's `filter_items`); the item is the condition's data. */
  Condition item_when;
  /** Blender's buttons beside the list: add, remove (the active item), the specials menu, and
   * the move operator with its direction property ("direction" or "type": 'UP' / 'DOWN'). */
  std::string add, remove, menu, move, move_prop = "direction";
  std::vector<std::pair<std::string, std::string>> add_props, remove_props;
  /** Rows shown (0: Blender's usual 3, or 5 with an active item). */
  int rows = 0;
  /** A tree (Blender's tree views: Bone Collections, Grease Pencil layers and groups): each
   * item's collection of children (`children`), the bool that keeps an item open (`expanded`:
   * `is_expanded`), and the icon of an item that can hold children (a layer group). */
  std::string children, expanded, icon_group;
  /** The active item as pointers (`data.collections.active`; Grease Pencil's `layers.active` and
   * `layer_groups.active`): a tap sets the one whose type the item is. Instead of `active`. */
  std::vector<std::string> active_ptr;
};

struct RowDesc {
  RowKind kind = RowKind::Property;
  /** RNA path, relative to the section's data unless it starts with a root name. */
  std::string prop;
  int index = -1;
  /** Label override; empty uses the RNA name, "-" shows none. */
  std::string text;
  std::string icon;
  /** A label row that is the Tool tab's active tool header (Blender's
   * `draw_active_tool_header`): the mode's active tool's own icon before the text, in the
   * label's primary colour. */
  bool tool_icon = false;
  /** Blender's column heading ("Show", "Ray Visibility"): shown on the first row of a run. */
  std::string heading;
  /** A `categories` row: the group's name; one of its segments: the choice's identifier. */
  std::string category;
  std::string op;
  /** Operator properties as `name=value` pairs (strings quoted). */
  std::vector<std::pair<std::string, std::string>> op_props;
  /** An operator row as Blender's `operator_menu_enum`: a menu of this enum property's choices;
   * the pick runs the operator with it (Add Texture Paint Slot's types). */
  std::string op_enum_menu;
  /** A context pointer the operator runs with, as `name=path` (Blender's
   * `layout.context_pointer_set`): `edit_image=image`, the image `template_image`'s Pack, Reload
   * and Save act on. The path is relative to the row's data. */
  std::string op_context;
  /** A boolean shown as a switch at the start of the value column, before this row's control
   * (Blender's `row.prop(..., text="")` before a value: Wireframe's, X-Ray's check boxes); the
   * control is dimmed while it is off (Blender's `sub.active`). */
  std::string leading;
  /** False: the control isn't dimmed by the leading switch (Blender sets no `sub.active` there:
   * Sculpt overlays' Face Sets). */
  bool leading_dims = true;
  /** `prop_search`: the collection to pick from, as a path (`parent.data.bones`). */
  std::string search;
  /** A string row's names from the editor's own code instead: the provider registered under
   * this name (#register_search_provider) is asked when the picker opens (a node socket's
   * attribute, layer or grid names, as Blender's own search callbacks give them). */
  std::string search_provider;
  bool invert = false;
  bool slider = false;
  /** Enum: show all items (segmented) instead of a pull-down. */
  bool expand = false;
  /** Draw a boolean as a toggle button instead of a switch. */
  bool toggle = false;
  /** Enum: its items' previews as a strip of thumbnails (Blender's `template_icon_view`: the
   * MatCaps, studio lights and HDRIs of Viewport Shading). */
  bool icon_view = false;
  /** More boolean properties shown with this one as one row of toggles, as Blender lays out
   * separate properties side by side (Shrinkwrap's and Smooth's X Y Z). */
  std::vector<std::string> with;
  /** The toggles' titles in order (default: each property's own name; "-": icon only). */
  std::vector<std::string> labels;
  /** The toggles' icons in order (Mesh Edit Mode's Bevel / Crease / Seam / Sharp). */
  std::vector<std::string> icons;
  std::vector<TrailingDesc> trailing;
  ListDesc list;
  /** A data-block picker's New (`template_ID`'s `new`): the operator that makes one; what it
   * made is assigned (Blender's button does that through its own context). */
  std::string id_new;
  Condition when;
  /** Blender's `active`: false dims the row; it stays editable. (A list row's comes from its
   * `list_active` key: its `active` names the list's active index.) */
  Condition active;
  /** Blender's `enabled`: false dims the row and it can't be edited (as RNA's own "not editable
   * now", which every row also follows). */
  Condition enabled;

  /* A described header's item (`sharit_header.mm`): */
  /** "enum", "toggle", "segments", "operator", "toggle_popover", "id", "search", "menus",
   * "template"; empty for a panel row. */
  std::string header_kind;
  /** An enum's button shows its current item's name too (`prop(..., text="")` on a mode). */
  bool show_text = false;
  /** A segment (operator) shown pressed while this holds (Blender's `depress=`). */
  Condition depress;
  /** The toggle's icon while a condition holds (Blender's `icon='PROP_CON' if ... else
   * 'PROP_ON'`): the first that holds wins, else `icon`. */
  std::vector<std::pair<Condition, std::string>> icon_when;
  /** The header popover (a Blender panel idname) a chevron opens; with `popover_prop`, an enum
   * shown before it (`prop_with_popover`: the falloff). */
  std::string popover, popover_prop;
  /** The popover's native panel set and its height in points (none: Blender's own popover). */
  std::string popover_set;
  int popover_height = 0;
  /** A data-block picker's Open and Unlink (`template_ID`'s `open`, `unlink`: `font.open`,
   * `font.unlink`), on a header item or a picker row. Unlink replaces the picker's own clear. */
  std::string id_open, id_unlink;
  /** A value label (`value_label`): Blender's caption (`text`) and a read-only value Blender's own
   * Python computes, the expression lifted from Blender's panel (`from`: its file and line, so a
   * Blender update can be checked mechanically). Taken only from SHARiT's built-in sets: one
   * from a file, a registered text or an add-on is dropped with a warning. The expression sees
   * `C` (`bpy.context` in the host region's context), `D` (the row's data) and
   * `smpte_from_frame`. */
  std::string value_expr, value_from;
  /** A color shown as Blender's wheel (`template_color_picker`, value slider on): `wheel`, with
   * Blender's `lock_luminosity` and `cubic`. The color's row stays below it. */
  bool wheel = false, wheel_lock_luminosity = false, wheel_cubic = false;
  /** A button row's column count (#RowKind::Buttons; 0: as many as show). */
  int columns = 0;
  /** A menu row (`layout.menu`): the menu Blender's `wm.call_menu` opens. */
  std::string menu;
  /** A template built in C++ by name ("image_layers"). */
  std::string template_name;
  /** A group of items in one control: the segments of a "segments" item, the menus of a
   * "menus" item. */
  std::vector<RowDesc> segments;
  /** #RowKind::BlenderButton's control. */
  BlenderButtonDesc blender_button;
};

/** A header's preset menu (Blender's `draw_header_preset` with a `PresetPanel`): the presets in
 * `presets/<subdir>` of the script folders, run with Blender's operator. */
struct PresetDesc {
  /** "camera", "cycles/sampling". */
  std::string subdir;
  /** The preset panel's idname (`script.execute_preset`'s `menu_idname`: its label follows). */
  std::string menu;
  /** "script.execute_preset" (FFmpeg's: "script.python_file_run"). */
  std::string op = "script.execute_preset";
  /** The add-preset operator (asks for a name); empty: none. */
  std::string add;
  /** Shown / editable (Blender's `draw_header_preset` returning early, `layout.enabled`). */
  Condition when;
  Condition enabled;
};

struct SectionDesc {
  /** Blender's panel idname, kept so open states and search map one to one. */
  std::string id;
  std::string title;
  /** RNA path of the data rows are relative to (default: the panel set's root). */
  std::string data;
  bool default_closed = false;
  /** No header (Blender's `HIDE_HEADER`): rows only. */
  bool hide_header = false;
  /** Where Blender keeps this section's open state, when the section's own id does not say
   * it. `state_panel`: the idname of Blender's panel or sub-panel it stands for (a modifier's
   * sub-panel registered by Blender, `MOD_PT_Multires_advanced`). `open_prop`: the boolean of
   * the section's data that Blender's layout panel is bound to (`layout.panel_prop`: the
   * Subdivision Surface modifier's `open_advanced_panel`). */
  std::string state_panel;
  std::string open_prop;
  /** A boolean shown in the header before the title (Blender's `draw_header` check box). */
  std::string header_prop;
  /** The header check box runs this operator instead of setting `header_prop`, which only shows
   * the state (Dyntopo: `sculpt.dynamic_topology_toggle` over a read-only property). */
  std::string header_operator;
  /** The header check box greyed while this is false (Blender's `draw_header` setting
   * `layout.active`: Cavity under X-Ray, Motion Tracking with overlays off). */
  Condition header_active;
  /** The header check box not editable while this is false (Blender's `draw_header` setting
   * `layout.enabled`: EEVEE's Depth of Field for a panoramic camera). */
  Condition header_enabled;
  /** The header's preset menu (empty `subdir`: none). */
  PresetDesc header_preset;
  /** A header built by SHARiT for the section's data: "modifier" (Blender's modifier panel
   * header: fold, type icon, name, the show toggles, the extra menu, delete, reorder). */
  std::string header;
  /** A described header's group: "leading" or "trailing" (either side of Blender's
   * `separator_spacer`). */
  std::string side;
  /** Add-on files: the panel idname this section goes after (empty: at the end). */
  std::string after;
  /** The add-on that added this section (empty for SHARiT's own). */
  std::string addon;
  /**
   * A collection property (relative to the data): the section repeats once per item, with the
   * item as its data and the item's name as its title (Blender's `for collection in
   * obj.users_collection:` loops in `draw`).
   */
  std::string each;
  /** The context pointer name the section's operator rows and list buttons get its data as
   * (Blender's `context_pointer_set`): with `each`, each item ("collection" for
   * `object.collection_remove`); without, the section's data ("point_cache" for a cache
   * panel's `ptcache.bake`, "modifier" for Physics' Remove buttons). Sub-sections keep it. */
  std::string each_context;
  /** The Blender panel whose rows these are (for the parity check): the parent's id for an
   * `each` section, otherwise the section's own id. */
  std::string panel_id;
  Condition when;
  std::vector<RowDesc> rows;
  std::vector<SectionDesc> children;
};

struct PanelSetDesc {
  /** File name without extension, e.g. "properties_object". */
  std::string name;
  /** The root data path rows default to ("object"). */
  std::string root;
  /** `"plain": true`: rows as they sit on something that is the card already (a node's body, a
   * socket's value on a node): no card and no margins (one row is exactly one kit row tall), no
   * keyframe column (keyframing stays in a row's context menu), a choice as a menu unless its
   * row says `"expand"`, a curve eight rows tall and a direction's ball three, as Blender's
   * node has them. */
  bool plain = false;
  /** What a Properties tab's set needs to be shown natively (`"needs"`; by default its root:
   * "object", "collection"...; empty: always): without it, Blender's own tab shows. */
  Condition needs;
  /** `"context": "main_editor"`: the set's operators run in Classic Touch's main editor (its
   * area and main region), not in the editor that shows the set: the Image Editor's sidebar
   * panels in the dock's Tool tab (Add Render Slot polls on the Image Editor). */
  bool main_context = false;
  std::vector<SectionDesc> sections;
  /** Problems found while loading (shown in the debug log, never fatal). */
  std::vector<std::string> warnings;
};

/** Loads (and caches) a panel set: `Documents/sharit_panels/<name>.json` when it exists and
 * parses, otherwise the built-in one; then merges add-on description files (an enabled add-on's
 * `sharit_panels/<name>.json`, or `Documents/sharit_panels/addons/<add-on>/<name>.json`).
 * Reloads when any of those files changes. */
std::shared_ptr<const PanelSetDesc> panel_set_get(StringRef name);

/** Parses a description; used by the loader and by tests. */
std::shared_ptr<PanelSetDesc> panel_set_parse(StringRef name, StringRef json_text);

/** Registers a built-in description from another part of SHARiT (another session's editor: a node
 * editor's header `header_node_editor`, its sidebar's sets), as if it were in
 * `sharit_panel_builtin.cc`; call before the first #panel_set_get of that name (at startup). A
 * file in `Documents/sharit_panels` still overrides it. */
void panel_set_register(StringRef name, std::string json_text);

/** The built-in description text for `name`, or empty. */
StringRef panel_set_builtin(StringRef name);
/** The described headers' built-in sets and their popovers (`sharit_header_builtin.cc`). */
StringRef header_set_builtin(StringRef name);
/** The Tool tab's sets for the other modes (`sharit_tooltab_builtin.cc`, generated). */
StringRef tooltab_set_builtin(StringRef name);
/** The Tool tab of the modes `tool_drafts2` covers (`sharit_tooltab2_builtin.cc`). */
StringRef tooltab2_set_builtin(StringRef name);
/** More Properties tabs (`sharit_props_more_builtin.cc`: the Bone tab...). */
StringRef props_more_set_builtin(StringRef name);
/** The Texture tab (`sharit_props_drafts_builtin.cc`, generated), and the Freestyle panels of the
 * "render", "view_layer" and "material" tabs (JSON sections, comma separated, appended to those
 * tabs' sets). */
StringRef props_drafts_set_builtin(StringRef name);
StringRef freestyle_sections(StringRef tab);
/** The Video Sequencer's Strip and Strip Modifiers tabs (`sharit_strip_builtin.cc`, generated). */
StringRef strip_set_builtin(StringRef name);
/** The Data tab of empties, lattices, speakers, light probes, hair curves, point clouds, volumes
 * and metaballs (`sharit_data_builtin.cc`, generated from `tools/sharit/data_drafts`). */
StringRef data_set_builtin(StringRef name);

/** \} */

}  // namespace blender::ed::sharit
