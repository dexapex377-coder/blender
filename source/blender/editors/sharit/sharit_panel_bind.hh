/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Binds SHARiT's panel rows to Blender's data: resolves RNA paths, reads each property's
 * metadata (name, description, type, unit, ranges, step, enum items, icons) and its animation
 * state, and writes values through RNA the way Blender's own buttons do: update, auto-keying,
 * the info report and an undo push at the end of an edit.
 *
 * No UIKit here; `sharit_panels.mm` turns these into kit controls.
 */

#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include "BLI_span.hh"
#include "BLI_string_ref.hh"

#include "RNA_types.hh"

#include "sharit_keys.hh"
#include "sharit_panel_desc.hh"

namespace blender {
struct bContext;
struct Main;
struct Scene;
struct wmOperator;
}  // namespace blender

namespace blender::ed::sharit {

/** The roots a description's paths start from. */
struct Roots {
  /** The context they were read in: an enum whose items depend on it (the Node Editor's
   * `node_tree_sub_type`) gives its identifier only with it. Null: none (static items only). */
  bContext *C = nullptr;
  PointerRNA object = {};
  PointerRNA scene = {};
  PointerRNA view_layer = {};
  PointerRNA space = {};
  /** The active pose bone (the Bone Constraints tab's root). */
  PointerRNA pose_bone = {};
  /** The Bone tab's: Blender's Properties context `bone` (a Bone, outside Edit Mode),
   * `edit_bone` (in Edit Mode) and `armature` (the bone's armature data). */
  PointerRNA bone = {};
  PointerRNA edit_bone = {};
  PointerRNA armature = {};
  /** The Collection tab's collection (Blender's context `collection`), and whether it is the
   * scene's own (whose tab shows no panels). */
  PointerRNA collection = {};
  /** The Texture tab's: Blender's Properties context `texture`, `texture_slot` (a TextureSlot,
   * ParticleSettingsTextureSlot or LineStyleTextureSlot) and `texture_user` (the ID or struct
   * the texture is used by, as the tab's user menu picked it). */
  PointerRNA texture = {};
  PointerRNA texture_slot = {};
  PointerRNA texture_user = {};
  /** A node and its tree (`node`, `tree`): given by a rows host (#panel_rows_view: a node's
   * body in the node canvas), not read from the context. */
  PointerRNA node = {};
  PointerRNA tree = {};
  bool collection_is_scene = false;
  /** The window's workspace (the Tool tab's Workspace panels). */
  PointerRNA workspace = {};
  /** The window (`context.window`: its `scene` and `view_layer`, which the Scene and View Layer
   * tabs' pickers switch, as Blender's `template_ID(window, "scene")`). */
  PointerRNA window = {};
  /** The main editor's space in Classic Touch (`main_space`: the Image Editor's while it is the
   * main editor): for a set the dock shows about that editor (its sidebar's panels in the Tool
   * tab), whose own `space` is the Properties editor's. None outside Classic Touch. */
  PointerRNA main_space = {};
  /** Blender's preferences (`context.preferences`: the Shading popover's Studio Light Edit,
   * the debug sections' experimental options). */
  PointerRNA preferences = {};
  /** -=S=- (12-07): Blender's window manager (`context.window_manager`: Preferences > Add-ons'
   * search, `addon_search`, and its tags, `addon_tags`). */
  PointerRNA window_manager = {};
  /** The armature posed while weight painting (`context.pose_object`: the Bones overlay in
   * Weight Paint). */
  PointerRNA pose_object = {};
  /** The object's first modifier of a type (Blender's Properties context pointers `cloth`,
   * `soft_body`, `collision`, `fluid`, `dynamic_paint`; and the first Geometry Nodes modifier):
   * the Physics tab's panels. None when it has none. */
  PointerRNA cloth_modifier = {};
  PointerRNA soft_body_modifier = {};
  PointerRNA collision_modifier = {};
  PointerRNA fluid_modifier = {};
  PointerRNA dynamic_paint_modifier = {};
  PointerRNA nodes_modifier = {};
  std::string engine;
  bool has_collections = false;
  /** The file has been saved (`bpy.data.is_saved`: the cache panels' Disk Cache). */
  bool is_saved = false;
  /** The workspace's sequencer scene is another scene than the window's (the Image Editor
   * header's Sequencer Scene toggle: `context.sequencer_scene != context.scene`). */
  bool sequencer_scene_differs = false;
  /** The 3D view's active tool for the mode now (the Tool tab's): its id, its fallback (the
   * Drag tool), and its stored settings by root name (`tool_op:MESH_OT_bevel`: the operator's
   * properties as the tool keeps them, Blender's `tool.operator_properties("mesh.bevel")`;
   * `tool_gizmo:VIEW3D_GGT_xform_extrude`: a gizmo group's, `tool.gizmo_group_properties`),
   * made when first asked for, as Blender's tool settings make them. */
  void *tool_ref = nullptr;
  std::string tool_idname, tool_fallback;
  mutable std::map<std::string, PointerRNA> tool_props;
};

Roots roots_from_context(bContext *C);

/** Output's Frame Rate: the shown rate ("24 fps", "Custom (12.5 fps)") and whether FPS and Base
 * show (a rate no preset has, or Custom picked from the menu), as Blender's
 * `RENDER_PT_format._draw_framerate_label`. */
std::string framerate_label(const Scene *scene, bool *r_custom);

/** The choice picked in the `categories` row named `name` (a condition's `category.<name>`), ""
 * while none was picked this session. Main thread. */
std::string panel_category_get(StringRef name);
void panel_category_set(StringRef name, StringRef category);
/** Custom was picked from the Frame Rate menu (Blender keeps it as the menu class's label; any
 * other preset clears it). */
void framerate_custom_picked_set(bool picked);

/** One property (and array index; -1 for the whole array). */
struct Binding {
  PointerRNA ptr = {};
  PropertyRNA *prop = nullptr;
  int index = -1;
  /** Its name (F2, `sharit_keys.hh`), made while `ptr` was known to be alive (#binding_keyed):
   * an action taken later finds the property again by it, never through `ptr`. None until
   * keyed, or when Blender can make no path to it. */
  std::optional<keys::Data> key;
  bool keyed = false;

  bool valid() const
  {
    return prop != nullptr && ptr.data != nullptr;
  }
};

/** `b` with its key (#Binding::key) made now: call only while `b.ptr` is alive (in the build or
 * refresh pass that resolved it). Kept only when it finds `b`'s property again at once. */
Binding &binding_keyed(Binding &b, keys::IdCache *ids = nullptr);

/** A keyed binding's pointer found again from its key, in this pass (the value refresh, F2): no
 * pointer of an earlier pass is read. False: what the key names is gone (a modifier removed, an
 * object deleted, a rename); the caller builds again. An unkeyed binding is left as it is (true):
 * its guards are the data generation and its data-block's presence. */
bool binding_rebind(Binding &b, keys::IdCache &ids);

/** A struct pointer from a data path ("object", "object.lineart"). Null when it doesn't
 * resolve (e.g. no motion path yet). */
PointerRNA resolve_data(const Roots &roots, StringRef data_path);
/** -=S=-: a local data-block as `resolve_data`'s "id:<ID code>:<name>" ("" for a linked or an
 * embedded one: it has no such name). */
std::string id_data_ref(const ID *id);
/** A new refresh of a host: the `py:` data answers of the last one are dropped (each expression
 * then runs once in this refresh). */
void py_data_new_refresh();

/** A property's address for a row (`@id:<session_uid>/<path from the data-block>`), made from a
 * button's data and property; none when the data isn't inside a data-block (preferences' or the
 * window manager's runtime data). #resolve_property finds it again by data-block every time. */
std::optional<std::string> property_address(const PointerRNA &ptr, PropertyRNA *prop);

/** A property from a row path, relative to `data` unless the path starts with a root name. */
Binding resolve_property(const Roots &roots, const PointerRNA &data, StringRef path, int index);

/** Evaluates condition names: a property of `data`, a rooted path, or a special name
 * (`engine`, `has_collections`). Enums give their identifier, pointers and collections their
 * truthiness, numbers and booleans their value. */
class RnaResolver : public CondResolver {
 public:
  RnaResolver(const Roots &roots, const PointerRNA &data) : roots_(roots), data_(data) {}
  CondValue resolve(StringRef dotted_name) const override;

 private:
  const Roots &roots_;
  PointerRNA data_;
};

enum class ValueKind { Bool, Int, Float, Enum, EnumFlag, String, Pointer, Collection, Other };

struct EnumItemInfo {
  std::string identifier;
  std::string name;
  std::string description;
  std::string icon; /* Blender icon name, e.g. "MESH_CUBE". */
  /** Blender's icon id (a preview's for studio lights, MatCaps and HDRIs). */
  int icon_id = 0;
  int value = 0;
  /** A separator (empty identifier); a heading when it has a name. */
  bool separator = false;
};

struct PropInfo {
  ValueKind kind = ValueKind::Other;
  int array_length = 0;
  int subtype = 0;
  /** `B_UNIT_*` type of the property (`RNA_SUBTYPE_UNIT_VALUE`), 0 for none. */
  int unit_type = 0;
  std::string identifier;
  std::string name;
  std::string description;
  std::string icon;
  double hard_min = 0.0, hard_max = 0.0, soft_min = 0.0, soft_max = 0.0;
  double step = 1.0;
  int precision = 3;
  std::vector<EnumItemInfo> items;
  bool editable = true;
  bool animatable = false;
  /** Subtypes shown as an X/Y/Z(/W) stack with axis colors. */
  bool is_axis_vector = false;
  bool is_color = false;
  /** Pointer: the struct it points to, for pickers ("Object", "Collection"). */
  std::string pointer_type;
};

PropInfo prop_info(bContext *C, const Binding &binding);
/** A number property's range as Blender gives it now (RNA's range functions: a Multires
 * modifier's levels end at its subdivisions so far, a frame field at the scene's end...). A row
 * reads it at every refresh, never only when it is built. False: not a number. */
bool prop_range_now(const Binding &binding,
                    double *r_hard_min,
                    double *r_hard_max,
                    double *r_soft_min,
                    double *r_soft_max);

/** Animation and override state as kit `SKPropertyState` bits: 1 animated, 2 keyed, 4 driven,
 * 8 overridden, 16 changed since the key. Mirrors Blender's `button_anim_flag`. */
uint32_t prop_state(bContext *C, const Binding &binding, int index);

/* Values. Numbers are in Blender's internal units; #display_factor converts to what the user
 * sees (degrees, the scene's length scale). */
double get_number(const Binding &binding, int index);
bool get_bool(const Binding &binding, int index);
int get_enum(const Binding &binding);
std::string get_string(const Binding &binding);
PointerRNA get_pointer(const Binding &binding);
std::string pointer_name(const PointerRNA &ptr);

/** Display value = internal value × factor (degrees for rotations when the scene uses them,
 * the scene's unit scale for lengths). */
double display_factor(bContext *C, const PropInfo &info);
/** The unit keys of the number pad for this property: the symbols Blender's own text reading
 * takes with the scene's units, each with its size in the first one (the pad marks the first
 * as the field's own). A length in a metric scene: m, cm, mm; in an imperial one: ft, in; an
 * angle shown in degrees: °. Nothing for a value without a unit, or a scene with units off
 * (Blender then reads no unit names). */
std::vector<std::pair<std::string, double>> pad_units(bContext *C, const PropInfo &info);

/** Each setter writes, clamps and runs the property's update (Blender's `RNA_property_update`).
 * They do not push undo or auto-key: #finish_edit does, once per edit. */
void set_number(bContext *C, const Binding &binding, int index, double value);
void set_bool(bContext *C, const Binding &binding, int index, bool value);
void set_enum(bContext *C, const Binding &binding, int value);
/** An enum of `ptr` by the property's and the item's identifiers (an editor's own setting: the
 * Properties editor's tab). False when there is no such property or item. */
bool set_enum_identifier(bContext *C, PointerRNA ptr, const char *prop, const char *identifier);
/** A float array's first `count` values at once (a colour, a direction). */
void set_floats(bContext *C, const Binding &binding, const float *values, int count);
void set_string(bContext *C, const Binding &binding, StringRef value);
/** A waiting operator's own settings (the file operator while the native picker is up): a text
 * of it, with the property's update when the text changed; and a collection of it as a list of
 * names (`files`, `dirs`), cleared first. No undo step: an operator's settings are not Blender's
 * data. */
void set_operator_string(bContext *C, wmOperator *op, const char *name, StringRef value);
void set_operator_names(wmOperator *op, const char *collection, Span<std::string> names);
/** False when the value was not set: Blender's own setter drops, without a word, an ID its owner
 * may not use (a brush linked from a library and a texture stored in this file); the user is
 * told instead (#id_assign_refused), and there is no edit to finish. */
bool set_pointer(bContext *C, const Binding &binding, const PointerRNA &value);
/** Development (the header request's "assign:<L or F>:<brush>:<texture>"): a texture of this
 * file given to a brush (L: one linked from a library, F: one of this file) through
 * #set_pointer, as the native ID rows give it. */
std::string dev_assign_brush_texture(bContext *C, const std::string &what);

/** The place the redo operator ran in, set in the context: the main window, the area holding
 * Blender's redo panel (its HUD region is made in the operator's area), else the largest 3D
 * view; its main region. */
void redo_context_set(bContext *C);

/** Auto-keys the property if it is keyed and auto-keying is on, adds the info report and pushes
 * one undo step named after the property, as Blender does when a button edit ends. An operator's
 * setting (Adjust Last Operation) repeats the operator with it instead, where it ran. */
void finish_edit(bContext *C, const Binding &binding, int index);

/** Blender's text for a number (units, precision), from the internal value. */
std::string format_number(bContext *C, const Binding &binding, const PropInfo &info, double v);

/** Parses typed text (units, expressions; Python evaluation as Blender's buttons do) into an
 * internal value. */
bool parse_number(bContext *C, const PropInfo &info, StringRef text, double *r_value);

/** Blender's icon name for an icon id ("NONE" for none). */
std::string icon_name(int icon_id);
/** The icon id for a Blender icon name, 0 when unknown. */
int icon_id(StringRef name);

/** Candidate items for a pointer picker: every ID of the pointer's type, or the items of a
 * search collection. */
std::vector<std::pair<std::string, PointerRNA>> pointer_candidates(bContext *C,
                                                                   const Binding &binding,
                                                                   const PointerRNA &search_ptr,
                                                                   PropertyRNA *search_prop);

}  // namespace blender::ed::sharit
