/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 */

#include <cctype>
#include <cmath>
#include <cstring>
#include <map>
#include <set>

#include "DNA_anim_types.h"
#include "DNA_brush_types.h"
#include "DNA_modifier_types.h"
#include "DNA_object_types.h"
#include "DNA_scene_types.h"
#include "DNA_screen_types.h"
#include "DNA_space_types.h"
#include "DNA_text_types.h"
#include "DNA_texture_types.h"
#include "DNA_userdef_types.h"
#include "DNA_viewer_path_types.h"

#include "BLI_listbase.hh"
#include "BLI_math_base.hh"
#include "BLI_string.hh"
#include "BLI_string_utf8.hh"

#include "MEM_guardedalloc.h"

#include "BKE_animsys.hh"
#include "BKE_context.hh"

#include "DNA_workspace_types.h"
#include "BKE_fcurve.hh"
#include "BKE_global.hh"
#include "BKE_layer.hh"
#include "BKE_lib_id.hh"
#include "BKE_main.hh"
#include "BKE_modifier.hh"
#include "BKE_nla.hh"
#include "BKE_paint.hh"
#include "BKE_report.hh"
#include "BKE_screen.hh"
#include "BKE_scene.hh"
#include "BKE_undo_system.hh"
#include "BKE_unit.hh"

#include "ANIM_fcurve.hh"
#include "ANIM_keyframing.hh"

#include "ED_keyframing.hh"
#include "ED_numinput.hh"
#include "ED_sharit_frame.hh"
#include "ED_text.hh"
#include "ED_undo.hh"

#include "BPY_extern_run.hh"

#include "RNA_access.hh"
#include "RNA_enum_types.hh"
#include "RNA_path.hh"
#include "RNA_prototypes.hh"

#include "WM_api.hh"
#include "WM_toolsystem.hh"
#include "WM_types.hh"
#include "gizmo/WM_gizmo_api.hh"
#include "gizmo/WM_gizmo_types.hh"

#include "sharit_door.hh"
#include "sharit_internal.hh"
#include "sharit_panel_bind.hh"

namespace blender::ed::sharit {

/* -------------------------------------------------------------------- */
/** \name Roots and Paths
 * \{ */

Roots roots_from_context(bContext *C)
{
  Roots roots;
  roots.C = C;
  Scene *scene = CTX_data_scene(C);
  ViewLayer *view_layer = CTX_data_view_layer(C);
  roots.object = CTX_data_pointer_get_type(C, "object", RNA_Object);
  roots.pose_bone = CTX_data_pointer_get_type(C, "pose_bone", RNA_PoseBone);
  if (roots.pose_bone.data == nullptr) {
    /* Outside the Bone tabs (an armature's Data tab: Motion Paths): the active pose bone. */
    roots.pose_bone = CTX_data_pointer_get_type(C, "active_pose_bone", RNA_PoseBone);
  }
  if (WorkSpace *workspace = CTX_wm_workspace(C)) {
    roots.workspace = RNA_id_pointer_create(&workspace->id);
  }
  roots.bone = CTX_data_pointer_get_type(C, "bone", RNA_Bone);
  roots.edit_bone = CTX_data_pointer_get_type(C, "edit_bone", RNA_EditBone);
  roots.armature = CTX_data_pointer_get_type(C, "armature", RNA_Armature);
  roots.collection = CTX_data_pointer_get_type(C, "collection", RNA_Collection);
  roots.texture = CTX_data_pointer_get_type(C, "texture", RNA_Texture);
  roots.texture_slot = CTX_data_pointer_get(C, "texture_slot");
  roots.texture_user = CTX_data_pointer_get(C, "texture_user");
  roots.collection_is_scene = scene && roots.collection.data == scene->master_collection;
  roots.preferences = RNA_pointer_create_discrete(nullptr, RNA_Preferences, &U);
  if (wmWindowManager *wm = CTX_wm_manager(C)) {
    roots.window_manager = RNA_id_pointer_create(reinterpret_cast<ID *>(wm));
  }
  /* (Blender's screen context member: the active object's posed armature in Weight Paint.) */
  roots.pose_object = CTX_data_pointer_get_type(C, "pose_object", RNA_Object);
  if (wmWindow *win = CTX_wm_window(C)) {
    roots.window = RNA_pointer_create_discrete(
        reinterpret_cast<ID *>(CTX_wm_manager(C)), RNA_Window, win);
  }
  if (frame_active()) {
    /* (The frame's main editor, in the main window: the dock is that window's.) */
    wmWindowManager *wm = CTX_wm_manager(C);
    wmWindow *main_win = wm ? wm->windows.first() : nullptr;
    bScreen *screen = main_win ? WM_window_get_active_screen(main_win) : nullptr;
    ScrArea *main_area = screen ? frame_main_area(screen) : nullptr;
    /* SHARiT (editors, 12-08: decision 40) A drawer editor whose sidebar the drawer's bar shows
     * in a popover (the Movie Clip editor's, #frame_drawer_sidebar_native): the set is about
     * that editor, the popover's own area. */
    if (ScrArea *own = CTX_wm_area(C); own && own != main_area && own->spacedata.first() &&
                                        frame_drawer_sidebar_native(own->spacetype))
    {
      main_area = own;
    }
    if (main_area && main_area->spacedata.first()) {
      roots.main_space = RNA_pointer_create_discrete(
          &screen->id, RNA_Space, main_area->spacedata.first());
    }
  }
  if (Object *ob = static_cast<Object *>(roots.object.data)) {
    auto first = [&](const ModifierType type) {
      ModifierData *md = BKE_modifiers_findby_type(ob, type);
      /* (Refined to the modifier's own type: ClothModifier...) */
      return md ? RNA_pointer_create_discrete(&ob->id, RNA_Modifier, md) : PointerRNA{};
    };
    roots.cloth_modifier = first(eModifierType_Cloth);
    roots.soft_body_modifier = first(eModifierType_Softbody);
    roots.collision_modifier = first(eModifierType_Collision);
    roots.fluid_modifier = first(eModifierType_Fluid);
    roots.dynamic_paint_modifier = first(eModifierType_DynamicPaint);
    roots.nodes_modifier = first(eModifierType_Nodes);
  }
  if (scene) {
    roots.scene = RNA_id_pointer_create(&scene->id);
    roots.engine = scene->r.engine;
    if (view_layer) {
      roots.view_layer = RNA_pointer_create_discrete(&scene->id, RNA_ViewLayer, view_layer);
    }
  }
  if (SpaceLink *space = CTX_wm_space_data(C)) {
    roots.space = RNA_pointer_create_discrete(
        reinterpret_cast<ID *>(CTX_wm_screen(C)), RNA_Space, space);
  }
  /* The 3D view's tool for the mode (the Tool tab's, as `ToolSelectPanelHelper` finds it). */
  if (WorkSpace *workspace = CTX_wm_workspace(C)) {
    if (Main *bmain = CTX_data_main(C); bmain && scene && view_layer) {
      bToolKey tkey;
      tkey.space_type = SPACE_VIEW3D;
      tkey.mode = WM_toolsystem_mode_from_spacetype(*bmain, scene, view_layer, nullptr, SPACE_VIEW3D);
      if (bToolRef *tref = WM_toolsystem_ref_find(workspace, &tkey)) {
        roots.tool_ref = tref;
        roots.tool_idname = tref->idname;
        roots.tool_fallback = tref->idname_fallback;
      }
    }
  }
  if (Scene *seq_scene = CTX_data_sequencer_scene(C)) {
    roots.sequencer_scene_differs = seq_scene != scene;
  }
  if (Main *bmain = CTX_data_main(C)) {
    roots.has_collections = !BLI_listbase_is_empty(&bmain->collections);
    roots.is_saved = bmain->filepath[0] != '\0'; /* (`rna_Main_is_saved_get`) */
  }
  return roots;
}

static const PointerRNA *root_pointer(const Roots &roots, StringRef name)
{
  if (name == "object") {
    return &roots.object;
  }
  if (name == "scene") {
    return &roots.scene;
  }
  if (name == "view_layer") {
    return &roots.view_layer;
  }
  if (name == "space") {
    return &roots.space;
  }
  if (name == "pose_bone") {
    return &roots.pose_bone;
  }
  if (name == "workspace") {
    return &roots.workspace;
  }
  if (name == "preferences") {
    return &roots.preferences;
  }
  if (name == "pose_object") {
    return &roots.pose_object;
  }
  if (name == "window") {
    return &roots.window;
  }
  if (name == "window_manager") {
    return &roots.window_manager;
  }
  if (name == "main_space") {
    return &roots.main_space;
  }
  if (name == "bone") {
    return &roots.bone;
  }
  if (name == "edit_bone") {
    return &roots.edit_bone;
  }
  if (name == "armature") {
    return &roots.armature;
  }
  if (name == "collection") {
    return &roots.collection;
  }
  if (name == "texture") {
    return &roots.texture;
  }
  if (name == "texture_slot") {
    return &roots.texture_slot;
  }
  if (name == "texture_user") {
    return &roots.texture_user;
  }
  if (name == "node") {
    return &roots.node;
  }
  if (name == "tree") {
    return &roots.tree;
  }
  /* The tool's stored settings (`tool_op:<operator>`, `tool_gizmo:<gizmo group>`). */
  if (name.startswith("tool_op:") || name.startswith("tool_gizmo:")) {
    bToolRef *tref = static_cast<bToolRef *>(roots.tool_ref);
    if (tref == nullptr) {
      return nullptr;
    }
    const std::string key(name);
    auto found = roots.tool_props.find(key);
    if (found != roots.tool_props.end()) {
      return &found->second;
    }
    PointerRNA ptr = {};
    if (name.startswith("tool_op:")) {
      if (wmOperatorType *ot = WM_operatortype_find(key.c_str() + 8, true)) {
        WM_toolsystem_ref_properties_ensure_from_operator(tref, ot, &ptr);
      }
    }
    else if (wmGizmoGroupType *gzgt = WM_gizmogrouptype_find(key.c_str() + 11, true)) {
      WM_toolsystem_ref_properties_ensure_from_gizmo_group(tref, gzgt, &ptr);
    }
    return &roots.tool_props.emplace(key, ptr).first->second;
  }
  static const std::pair<const char *, PointerRNA Roots::*> modifiers[] = {
      {"cloth_modifier", &Roots::cloth_modifier},
      {"soft_body_modifier", &Roots::soft_body_modifier},
      {"collision_modifier", &Roots::collision_modifier},
      {"fluid_modifier", &Roots::fluid_modifier},
      {"dynamic_paint_modifier", &Roots::dynamic_paint_modifier},
      {"nodes_modifier", &Roots::nodes_modifier},
  };
  for (const auto &m : modifiers) {
    if (name == m.first) {
      return &(roots.*m.second);
    }
  }
  return nullptr;
}

/** Splits "object.lineart.usage" into the root name and the rest. */
static bool split_root(StringRef path, StringRef &r_root, StringRef &r_rest)
{
  const int64_t dot = path.find('.');
  r_root = (dot == StringRef::not_found) ? path : path.substr(0, dot);
  r_rest = (dot == StringRef::not_found) ? StringRef() : path.substr(dot + 1);
  return r_root == "object" || r_root == "scene" || r_root == "view_layer" || r_root == "space" ||
         r_root == "pose_bone" || r_root == "workspace" || r_root == "preferences" || r_root == "pose_object" ||
         r_root == "window" || r_root == "window_manager" || r_root == "main_space" ||
         r_root == "bone" || r_root == "edit_bone" ||
         r_root == "armature" || r_root == "collection" || r_root == "texture" ||
         r_root == "texture_slot" || r_root == "texture_user" || r_root == "node" || r_root == "tree" || r_root.startswith("tool_op:") || r_root.startswith("tool_gizmo:") ||
         r_root == "cloth_modifier" || r_root == "soft_body_modifier" ||
         r_root == "collision_modifier" || r_root == "fluid_modifier" ||
         r_root == "dynamic_paint_modifier" || r_root == "nodes_modifier";
}

static bool g_framerate_custom_picked = false;

void framerate_custom_picked_set(const bool picked)
{
  g_framerate_custom_picked = picked;
}

std::string framerate_label(const Scene *scene, bool *r_custom)
{
  *r_custom = g_framerate_custom_picked;
  if (scene == nullptr) {
    return "";
  }
  const double fps = scene->r.frs_sec, base = scene->r.frs_sec_base;
  const double rate = (base == 1.0) ? std::round(fps) : std::round(fps / base * 100.0) / 100.0;
  bool preset = false;
  for (const double p : {6.0, 8.0, 12.0, 23.98, 24.0, 25.0, 29.97, 30.0, 50.0, 59.94, 60.0, 120.0, 240.0})
  {
    preset |= std::fabs(rate - p) < 1e-6;
  }
  char buf[64];
  if (!preset) {
    *r_custom = true;
    SNPRINTF(buf, "Custom (%.4g fps)", rate);
  }
  else {
    SNPRINTF(buf, "%.4g fps", rate);
  }
  return buf;
}

/* -------------------------------------------------------------------- */
/* Data that Blender's own Python finds (a section's `"data": "py:<expression>"`). */

/** This refresh's answers, by expression: "<ID type>\x1f<ID name>\x1f<path from the ID>", or
 * empty (None, or a failure). */
static std::map<std::string, std::string> g_py_data;

void py_data_new_refresh()
{
  g_py_data.clear();
}

/**
 * A struct Blender reaches through a function (an Image strip's element for the current frame:
 * `strip.strip_elem_from_frame(frame)`): the expression, lifted from Blender's panel, run by
 * Blender's Python with `C` (bpy.context) and `smpte_from_frame`; the struct it gives is named by
 * its ID and its path from it, and found again here through RNA, so the rows bind to it as to any
 * data. A struct RNA gives no path for (`StripElement`) is given as `(owner, "collection", index)`:
 * the owner's path and that item. A data-block itself (an object) is named by its ID alone. Once per expression per refresh (#py_data_new_refresh); a failure is traced once per
 * expression for the session; None: no data (the section hides).
 */
static PointerRNA resolve_py_data(const Roots &roots, const std::string &expr)
{
  if (roots.C == nullptr || expr.empty()) {
    return {};
  }
  auto found = g_py_data.find(expr);
  if (found == g_py_data.end()) {
    const std::string wrapped =
        "(lambda name: (lambda r: '' if r is None else ((lambda o, c, i: name(o, o.path_from_id() + "
        "'.%s[%d]' % (c, i)))(*r) if isinstance(r, tuple) else name(r, '' if r == r.id_data else "
        "r.path_from_id()))))("
        "lambda o, p: '%s\x1f%s\x1f%s' % (o.id_data.bl_rna.identifier, o.id_data.name, p))("
        "(lambda C, smpte_from_frame: (" +
        expr + "))(bpy.context, bpy.utils.smpte_from_frame))";
    const char *imports[] = {"bpy", nullptr};
    char *result = nullptr;
    char *error = nullptr;
    BPy_RunErrInfo err_info = {};
    err_info.use_single_line_error = true;
    err_info.r_string = &error;
    const bool ok = BPY_run_string_as_string(roots.C, imports, wrapped.c_str(), &err_info, &result);
    if (!ok) {
      static std::set<std::string> traced;
      if (traced.insert(expr).second) {
        trace("panels: section data '%s' failed: %s", expr.c_str(), error ? error : "?");
      }
    }
    found = g_py_data.emplace(expr, ok && result ? std::string(result) : std::string()).first;
    if (result) {
      MEM_delete(result);
    }
    if (error) {
      MEM_delete(error);
    }
  }
  const std::string &text = found->second;
  const size_t a = text.find('\x1f');
  const size_t b = a == std::string::npos ? std::string::npos : text.find('\x1f', a + 1);
  if (b == std::string::npos) {
    return {};
  }
  StructRNA *type = RNA_struct_find(text.substr(0, a).c_str());
  const short code = type ? RNA_type_to_ID_code(type) : 0;
  Main *bmain = CTX_data_main(roots.C);
  ID *id = (code && bmain) ? BKE_libblock_find_name(bmain, code, text.substr(a + 1, b - a - 1).c_str()) :
                             nullptr;
  if (id == nullptr) {
    return {};
  }
  PointerRNA id_ptr = RNA_id_pointer_create(id);
  const std::string path = text.substr(b + 1);
  if (path.empty()) {
    return id_ptr;
  }
  PointerRNA r_ptr;
  PropertyRNA *r_prop = nullptr;
  if (!RNA_path_resolve(&id_ptr, path.c_str(), &r_ptr, &r_prop)) {
    return {};
  }
  if (r_prop && RNA_property_type(r_prop) == PROP_POINTER) {
    return RNA_property_pointer_get(&r_ptr, r_prop);
  }
  return r_prop ? PointerRNA{} : r_ptr;
}

Binding &binding_keyed(Binding &b, keys::IdCache *ids)
{
  if (!b.keyed) {
    b.key = b.valid() ? keys::Data::of(b.ptr, b.prop, b.index) : std::nullopt;
    b.keyed = true;
    if (b.key) {
      /* A key is kept only when it finds this very property again now (piece 2: the refresh
       * rebinds from it, and one that never resolves would build the rows again at every
       * refresh). One that does not stays unkeyed, guarded as before (#binding_rebind). */
      keys::IdCache own(G_MAIN);
      const std::optional<keys::DataFound> found = b.key->resolve(ids ? *ids : own);
      if (!found || found->ptr.data != b.ptr.data || found->prop != b.prop) {
        b.key = std::nullopt;
      }
    }
  }
  return b;
}

bool binding_rebind(Binding &b, keys::IdCache &ids)
{
  if (!b.key) {
    return true;
  }
  const std::optional<keys::DataFound> found = b.key->resolve(ids);
  if (!found || found->prop == nullptr) {
    return false;
  }
  b.ptr = found->ptr;
  b.prop = found->prop;
  return true;
}

std::string id_data_ref(const ID *id)
{
  if (id == nullptr || id->lib != nullptr || (id->flag & ID_FLAG_EMBEDDED_DATA)) {
    return "";
  }
  return "id:" + std::string(id->name, 2) + ":" + std::string(id->name + 2);
}

PointerRNA resolve_data(const Roots &roots, StringRef data_path)
{
  if (data_path.startswith("py:")) {
    return resolve_py_data(roots, std::string(data_path.substr(3)));
  }
  /* -=S=- (12-08): "id:<ID code>:<name>", a local data-block by its type's two letters and its
   * name (Blender's `BKE_libblock_find_name`): the data an add-on's dialog or panel shows, read
   * by SHARiT (`sharit_layout_reader.cc`, `sharit_popups.mm`). No Python: a set made at run time
   * may name data this way, where `py:` is only for SHARiT's built-in sets. */
  if (data_path.startswith("id:")) {
    const StringRef rest = data_path.substr(3);
    if (rest.size() < 4 || rest[2] != ':') {
      return {};
    }
    short code = 0;
    memcpy(&code, rest.data(), sizeof(code));
    Main *bmain = roots.C ? CTX_data_main(roots.C) : G_MAIN;
    ID *id = bmain ? BKE_libblock_find_name(bmain, code, std::string(rest.substr(3)).c_str(), nullptr) :
                     nullptr;
    return id ? RNA_id_pointer_create(id) : PointerRNA();
  }
  /* "<collection>[<index property>]": the collection's item at that index (a list's active item
   * where RNA has only its index: `annotation.layers[active_index]`, the property looked up on the
   * collection's own struct first, `layers.active_index`, then on the collection's owner). */
  if (data_path.endswith("]")) {
    const int64_t open = data_path.rfind('[');
    const StringRef inside = open == StringRef::not_found ?
                                 StringRef() :
                                 data_path.substr(open + 1, data_path.size() - open - 2);
    if (!inside.is_empty() && !std::isdigit((unsigned char)inside[0]) && inside[0] != '"' &&
        inside[0] != '\'')
    {
      const StringRef coll_path = data_path.substr(0, open);
      StringRef croot, crest;
      if (!split_root(coll_path, croot, crest) || crest.is_empty()) {
        return {};
      }
      const PointerRNA *base = root_pointer(roots, croot);
      if (base == nullptr || base->data == nullptr) {
        return {};
      }
      PointerRNA owner;
      PropertyRNA *coll = nullptr;
      const std::string crest_str(crest);
      if (!RNA_path_resolve(base, crest_str.c_str(), &owner, &coll) || coll == nullptr ||
          RNA_property_type(coll) != PROP_COLLECTION)
      {
        return {};
      }
      const std::string index_path = crest_str + "." + std::string(inside);
      PointerRNA index_owner;
      PropertyRNA *index_prop = nullptr;
      if (!RNA_path_resolve(base, index_path.c_str(), &index_owner, &index_prop) ||
          index_prop == nullptr)
      {
        index_owner = owner;
        index_prop = RNA_struct_find_property(&owner, std::string(inside).c_str());
      }
      if (index_prop == nullptr || RNA_property_type(index_prop) != PROP_INT) {
        return {};
      }
      const int index = RNA_property_int_get(&index_owner, index_prop);
      PointerRNA item;
      if (index < 0 || !RNA_property_collection_lookup_int(&owner, coll, index, &item)) {
        return {};
      }
      return item;
    }
  }
  StringRef root, rest;
  if (!split_root(data_path, root, rest)) {
    return {};
  }
  const PointerRNA *base = root_pointer(roots, root);
  if (base == nullptr || base->data == nullptr) {
    return {};
  }
  if (rest.is_empty()) {
    return *base;
  }
  PointerRNA r_ptr;
  PropertyRNA *r_prop = nullptr;
  const std::string rest_str(rest);
  if (!RNA_path_resolve(base, rest_str.c_str(), &r_ptr, &r_prop)) {
    return {};
  }
  if (r_prop && RNA_property_type(r_prop) == PROP_POINTER) {
    return RNA_property_pointer_get(&r_ptr, r_prop);
  }
  return r_prop ? PointerRNA{} : r_ptr;
}

/** A bare root name the data has as a property of its own is that property (a modifier's
 * `object`: Boolean's, Armature's, Hook's; Displace's `space`); `object.mode` is still the
 * root's. */
static bool own_property(const PointerRNA &data, StringRef path)
{
  return data.data && path.find('.') == StringRef::not_found &&
         RNA_struct_find_property(const_cast<PointerRNA *>(&data), std::string(path).c_str());
}

/** Blender's preferences as RNA (`context.preferences`). */
static PointerRNA preferences_pointer()
{
  return RNA_pointer_create_discrete(nullptr, RNA_Preferences, &U);
}

std::optional<std::string> property_address(const PointerRNA &ptr, PropertyRNA *prop)
{
  if (prop == nullptr || ptr.data == nullptr) {
    return std::nullopt;
  }
  if (ptr.owner_id == nullptr) {
    /* Blender's preferences (not a data-block): `@prefs/<struct>.<property>`, the struct found
     * as one of the preferences' own (View, Edit, Input...). */
    const std::string identifier = RNA_property_identifier(prop);
    PointerRNA prefs = preferences_pointer();
    if (ptr.data == prefs.data && ptr.type == prefs.type) {
      return "@prefs/" + identifier;
    }
    std::optional<std::string> found;
    RNA_STRUCT_BEGIN (&prefs, sub) {
      if (!found && RNA_property_type(sub) == PROP_POINTER) {
        const PointerRNA sub_ptr = RNA_property_pointer_get(&prefs, sub);
        if (sub_ptr.data == ptr.data && sub_ptr.type == ptr.type) {
          found = "@prefs/" + std::string(RNA_property_identifier(sub)) + "." + identifier;
        }
      }
    }
    RNA_STRUCT_END;
    return found;
  }
  const std::optional<std::string> path = RNA_path_from_ID_to_property(&ptr, prop);
  if (!path || path->empty()) {
    return std::nullopt;
  }
  return "@id:" + std::to_string(ptr.owner_id->session_uid) + "/" + *path;
}

/** The data an address names: its data-block found again by `session_uid` in the current Main,
 * the path inside it in `r_path`. None when the data-block is gone. */
static PointerRNA address_base(const Roots &roots, StringRef address, std::string &r_path)
{
  if (address.startswith("@prefs/")) {
    r_path = std::string(address.substr(7));
    return preferences_pointer();
  }
  if (!address.startswith("@id:")) {
    return {};
  }
  const int64_t slash = address.find('/');
  if (slash == StringRef::not_found) {
    return {};
  }
  const std::string uid_str(address.substr(4, slash - 4));
  char *end = nullptr;
  const unsigned long uid = strtoul(uid_str.c_str(), &end, 10);
  if (uid_str.empty() || end == nullptr || *end != '\0') {
    return {};
  }
  Main *bmain = roots.C ? CTX_data_main(roots.C) : nullptr;
  ID *id = bmain ? BKE_libblock_find_session_uid(bmain, uint32_t(uid)) : nullptr;
  if (id == nullptr) {
    return {};
  }
  r_path = std::string(address.substr(slash + 1));
  return RNA_id_pointer_create(id);
}

Binding resolve_property(const Roots &roots, const PointerRNA &data, StringRef path, int index)
{
  /* An address (`@id:<session_uid>/<path>`): a row made from one of Blender's buttons, its data
   * found again by data-block at every use, never a kept pointer. */
  if (path.startswith("@")) {
    Binding binding;
    std::string sub;
    const PointerRNA base = address_base(roots, path, sub);
    PointerRNA r_ptr;
    PropertyRNA *r_prop = nullptr;
    int r_index = -1;
    if (base.data && !sub.empty() &&
        RNA_path_resolve_property_full(&base, sub.c_str(), &r_ptr, &r_prop, &r_index) && r_prop)
    {
      binding.ptr = r_ptr;
      binding.prop = r_prop;
      binding.index = (index >= 0) ? index : r_index;
    }
    return binding;
  }
  /* `id_data.`: the data-block that owns the data (Python's `id_data`: a shape key's Key, for
   * the Shape Keys list's `use_relative`). */
  if (path.startswith("id_data.") && data.owner_id) {
    const PointerRNA id_ptr = RNA_id_pointer_create(data.owner_id);
    return resolve_property(roots, id_ptr, path.substr(8), index);
  }
  Binding binding;
  StringRef root, rest;
  const PointerRNA *base = &data;
  std::string sub(path);
  if (split_root(path, root, rest) && !own_property(data, path)) {
    base = root_pointer(roots, root);
    sub = std::string(rest);
  }
  if (base == nullptr || base->data == nullptr || sub.empty()) {
    return binding;
  }
  PointerRNA r_ptr;
  PropertyRNA *r_prop = nullptr;
  int r_index = -1;
  if (!RNA_path_resolve_property_full(base, sub.c_str(), &r_ptr, &r_prop, &r_index) ||
      r_prop == nullptr)
  {
    return binding;
  }
  binding.ptr = r_ptr;
  binding.prop = r_prop;
  binding.index = (index >= 0) ? index : r_index;
  return binding;
}

static std::map<std::string, std::string> &panel_categories()
{
  static std::map<std::string, std::string> categories;
  return categories;
}

std::string panel_category_get(const StringRef name)
{
  const auto &categories = panel_categories();
  const auto it = categories.find(std::string(name));
  return it == categories.end() ? "" : it->second;
}

void panel_category_set(const StringRef name, const StringRef category)
{
  panel_categories()[std::string(name)] = std::string(category);
}

CondValue RnaResolver::resolve(StringRef name) const
{
  if (name.startswith("category.")) {
    return CondValue::string(panel_category_get(name.substr(9)));
  }
  if (name == "engine") {
    return CondValue::string(roots_.engine);
  }
  if (name == "has_collections") {
    return CondValue::boolean(roots_.has_collections);
  }
  if (name == "is_saved") {
    return CondValue::boolean(roots_.is_saved);
  }
  if (name == "collection_is_scene") {
    return CondValue::boolean(roots_.collection_is_scene);
  }
  if (name == "tool") {
    return CondValue::string(roots_.tool_idname);
  }
  if (name == "tool_fallback") {
    return CondValue::string(roots_.tool_fallback);
  }
  if (name == "sequencer_scene_differs") {
    return CondValue::boolean(roots_.sequencer_scene_differs);
  }
  /* The Text Editor's header (`TEXT_HT_header`, `space_text.py`): its Text can be highlighted
   * (`SpaceTextEditor.is_syntax_highlight_supported()`), and is an OSL shader (its name ends in
   * ".osl" or ".oso"). */
  if (name == "text_syntax_supported" || name == "text_is_osl") {
    const SpaceLink *sl = static_cast<const SpaceLink *>(roots_.space.data);
    Text *text = (sl && sl->spacetype == SPACE_TEXT) ?
                     reinterpret_cast<const SpaceText *>(sl)->text :
                     nullptr;
    if (text == nullptr) {
      return CondValue::boolean(false);
    }
    if (name == "text_syntax_supported") {
      return CondValue::boolean(ED_text_is_syntax_highlight_supported(text));
    }
    const StringRef text_name = text->id.name + 2;
    return CondValue::boolean(text_name.endswith(".osl") || text_name.endswith(".oso"));
  }
  /* The Spreadsheet's header (`SPREADSHEET_HT_header._selection_filter_available`,
   * `space_spreadsheet.py`): Show Only Selected applies (its viewer path starts at an Object, a
   * mesh or point cloud in Edit Mode, curves in Edit or Sculpt Mode). */
  if (name == "spreadsheet_selection_filter") {
    const SpaceLink *sl = static_cast<const SpaceLink *>(roots_.space.data);
    if (sl == nullptr || sl->spacetype != SPACE_SPREADSHEET) {
      return CondValue::boolean(false);
    }
    const ViewerPath &path = reinterpret_cast<const SpaceSpreadsheet *>(sl)->geometry_id.viewer_path;
    const ViewerPathElem *first = path.path.first();
    if (first == nullptr || first->type != VIEWER_PATH_ELEM_TYPE_ID) {
      return CondValue::boolean(false);
    }
    const ID *id = reinterpret_cast<const IDViewerPathElem *>(first)->id;
    if (id == nullptr || GS(id->name) != ID_OB) {
      return CondValue::boolean(false);
    }
    const Object *ob = reinterpret_cast<const Object *>(id);
    switch (ob->type) {
      case OB_MESH:
      case OB_POINTCLOUD:
        return CondValue::boolean(ob->mode == OB_MODE_EDIT);
      case OB_CURVES:
        return CondValue::boolean(ELEM(ob->mode, OB_MODE_SCULPT_CURVES, OB_MODE_EDIT));
      default:
        return CondValue::boolean(false);
    }
  }
  if (name == "framerate_custom") {
    bool custom = false;
    framerate_label(static_cast<const Scene *>(roots_.scene.data), &custom);
    return CondValue::boolean(custom);
  }
  StringRef root, rest;
  if (split_root(name, root, rest) && rest.is_empty() && !own_property(data_, name)) {
    const PointerRNA *p = root_pointer(roots_, root);
    return CondValue::boolean(p && p->data);
  }
  /* `name[N]`: one item of an array; without it an array reads as its first item. */
  int item = 0;
  bool indexed = false;
  StringRef path = name;
  if (name.endswith("]")) {
    const int64_t open = name.rfind('[');
    if (open > 0) {
      item = std::atoi(std::string(name.substr(open + 1)).c_str());
      path = name.substr(0, open);
      indexed = true;
    }
  }
  Binding b = resolve_property(roots_, data_, path, -1);
  if (!b.valid()) {
    return CondValue::none();
  }
  PointerRNA *ptr = &b.ptr;
  PropertyRNA *prop = b.prop;
  const bool is_array = RNA_property_array_check(prop);
  if (is_array && (item < 0 || item >= RNA_property_array_length(ptr, prop))) {
    return CondValue::none();
  }
  switch (RNA_property_type(prop)) {
    case PROP_BOOLEAN:
      return CondValue::boolean(is_array ? RNA_property_boolean_get_index(ptr, prop, item) :
                                           RNA_property_boolean_get(ptr, prop));
    case PROP_INT:
      return CondValue::number(is_array ? RNA_property_int_get_index(ptr, prop, item) :
                                          RNA_property_int_get(ptr, prop));
    case PROP_FLOAT:
      return CondValue::number(is_array ? RNA_property_float_get_index(ptr, prop, item) :
                                          RNA_property_float_get(ptr, prop));
    case PROP_ENUM: {
      const char *identifier = nullptr;
      const int value = RNA_property_enum_get(ptr, prop);
      if (RNA_property_flag(prop) & PROP_ENUM_FLAG) {
        /* A multi-select enum: the set of its items' names (`'VERTEX' in snap_elements`). */
        CondValue set;
        set.kind = CondValue::Kind::Set;
        const char *identifiers[RNA_ENUM_BITFLAG_SIZE + 1] = {nullptr};
        RNA_property_enum_bitflag_identifiers(roots_.C, ptr, prop, value, identifiers);
        for (int i = 0; identifiers[i]; i++) {
          set.set.push_back(CondValue::string(identifiers[i]));
        }
        return set;
      }
      if (RNA_property_enum_identifier(roots_.C, ptr, prop, value, &identifier) && identifier) {
        return CondValue::string(identifier);
      }
      return CondValue::number(value);
    }
    case PROP_STRING:
      return CondValue::string(RNA_property_string_get(ptr, prop));
    case PROP_POINTER:
      return CondValue::boolean(RNA_property_pointer_get(ptr, prop).data != nullptr);
    case PROP_COLLECTION:
      /* `material_slots[1]`: there is an item N (more than one slot). */
      return CondValue::boolean(indexed ? RNA_property_collection_length(ptr, prop) > item :
                                          !RNA_property_collection_is_empty(ptr, prop));
  }
  return CondValue::none();
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Metadata
 * \{ */

std::string icon_name(const int icon)
{
  if (icon <= 0) {
    return "";
  }
  const char *identifier = nullptr;
  if (RNA_enum_identifier(rna_enum_icon_items, icon, &identifier) && identifier) {
    return identifier;
  }
  return "";
}

int icon_id(StringRef name)
{
  if (name.is_empty()) {
    return 0;
  }
  int value = 0;
  const std::string name_str(name);
  return RNA_enum_value_from_id(rna_enum_icon_items, name_str.c_str(), &value) ? value : 0;
}

PropInfo prop_info(bContext *C, const Binding &binding)
{
  PropInfo info;
  if (!binding.valid()) {
    return info;
  }
  PointerRNA ptr = binding.ptr;
  PropertyRNA *prop = binding.prop;
  /* Any of these can be null (an ID property without UI data has no description). */
  auto str = [](const char *s) { return s ? std::string(s) : std::string(); };
  info.identifier = str(RNA_property_identifier(prop));
  info.name = str(RNA_property_ui_name(prop, &ptr));
  info.description = str(RNA_property_ui_description(prop, &ptr));
  info.icon = icon_name(RNA_property_ui_icon(prop));
  info.subtype = int(RNA_property_subtype(prop));
  info.unit_type = RNA_SUBTYPE_UNIT_VALUE(RNA_property_subtype(prop) & 0x00FF0000);
  info.array_length = RNA_property_array_length(&ptr, prop);
  info.editable = RNA_property_editable(&ptr, prop);
  info.animatable = RNA_property_anim_editable(&ptr, prop);

  const PropertySubType subtype = RNA_property_subtype(prop);
  info.is_axis_vector = ELEM(subtype,
                             PROP_TRANSLATION,
                             PROP_DIRECTION,
                             PROP_VELOCITY,
                             PROP_ACCELERATION,
                             PROP_XYZ,
                             PROP_XYZ_LENGTH,
                             PROP_EULER,
                             PROP_QUATERNION,
                             PROP_AXISANGLE,
                             PROP_COORDS);
  info.is_color = ELEM(subtype, PROP_COLOR, PROP_COLOR_GAMMA);

  switch (RNA_property_type(prop)) {
    case PROP_BOOLEAN:
      info.kind = ValueKind::Bool;
      break;
    case PROP_INT: {
      info.kind = ValueKind::Int;
      int hmin, hmax, smin, smax, step;
      RNA_property_int_range(&ptr, prop, &hmin, &hmax);
      RNA_property_int_ui_range(&ptr, prop, &smin, &smax, &step);
      info.hard_min = hmin;
      info.hard_max = hmax;
      info.soft_min = smin;
      info.soft_max = smax;
      info.step = step;
      info.precision = 0;
      break;
    }
    case PROP_FLOAT: {
      info.kind = ValueKind::Float;
      float hmin, hmax, smin, smax, step, precision;
      RNA_property_float_range(&ptr, prop, &hmin, &hmax);
      RNA_property_float_ui_range(&ptr, prop, &smin, &smax, &step, &precision);
      info.hard_min = hmin;
      info.hard_max = hmax;
      info.soft_min = smin;
      info.soft_max = smax;
      info.step = step;
      info.precision = int(precision);
      break;
    }
    case PROP_ENUM: {
      info.kind = (RNA_property_flag(prop) & PROP_ENUM_FLAG) ? ValueKind::EnumFlag :
                                                               ValueKind::Enum;
      const EnumPropertyItem *items = nullptr;
      int totitem = 0;
      bool free = false;
      RNA_property_enum_items_gettexted(C, &ptr, prop, &items, &totitem, &free);
      for (int i = 0; items && i < totitem; i++) {
        EnumItemInfo item;
        if (items[i].identifier == nullptr) {
          continue;
        }
        item.identifier = items[i].identifier ? items[i].identifier : "";
        item.separator = item.identifier.empty();
        item.name = items[i].name ? items[i].name : "";
        item.description = items[i].description ? items[i].description : "";
        item.icon = icon_name(items[i].icon);
        item.icon_id = items[i].icon;
        item.value = items[i].value;
        info.items.push_back(std::move(item));
      }
      if (free) {
        MEM_delete(items);
      }
      break;
    }
    case PROP_STRING:
      info.kind = ValueKind::String;
      break;
    case PROP_POINTER: {
      info.kind = ValueKind::Pointer;
      if (StructRNA *type = RNA_property_pointer_type(&ptr, prop)) {
        info.pointer_type = str(RNA_struct_ui_name(type));
      }
      break;
    }
    case PROP_COLLECTION:
      info.kind = ValueKind::Collection;
      break;
  }
  return info;
}

bool prop_range_now(const Binding &binding,
                    double *r_hard_min,
                    double *r_hard_max,
                    double *r_soft_min,
                    double *r_soft_max)
{
  if (!binding.valid()) {
    return false;
  }
  PointerRNA ptr = binding.ptr;
  switch (RNA_property_type(binding.prop)) {
    case PROP_INT: {
      int hmin, hmax, smin, smax, step;
      RNA_property_int_range(&ptr, binding.prop, &hmin, &hmax);
      RNA_property_int_ui_range(&ptr, binding.prop, &smin, &smax, &step);
      *r_hard_min = hmin;
      *r_hard_max = hmax;
      *r_soft_min = smin;
      *r_soft_max = smax;
      return true;
    }
    case PROP_FLOAT: {
      float hmin, hmax, smin, smax, step, precision;
      RNA_property_float_range(&ptr, binding.prop, &hmin, &hmax);
      RNA_property_float_ui_range(&ptr, binding.prop, &smin, &smax, &step, &precision);
      *r_hard_min = hmin;
      *r_hard_max = hmax;
      *r_soft_min = smin;
      *r_soft_max = smax;
      return true;
    }
    default:
      return false;
  }
}

uint32_t prop_state(bContext *C, const Binding &binding, const int index)
{
  if (!binding.valid()) {
    return 0;
  }
  uint32_t state = 0;
  PointerRNA ptr = binding.ptr;
  if (RNA_property_overridden(&ptr, binding.prop)) {
    state |= 8;
  }
  AnimData *adt = nullptr;
  bAction *action = nullptr;
  bool driven = false, special = false;
  const int rnaindex = (index < 0) ? 0 : index;
  FCurve *fcu = BKE_fcurve_find_by_rna_context_ui(
      C, &ptr, binding.prop, rnaindex, &adt, &action, &driven, &special);
  if (fcu == nullptr) {
    return state;
  }
  if (driven) {
    return state | 4;
  }
  if (BKE_fcurve_is_empty(fcu)) {
    return state;
  }
  state |= 1;
  Scene *scene = CTX_data_scene(C);
  const AnimationEvalContext anim_eval_context = BKE_animsys_eval_context_construct(
      CTX_data_depsgraph_pointer(C), BKE_scene_frame_get(scene));
  float cfra = anim_eval_context.eval_time;
  if (adt) {
    cfra = BKE_nla_tweakedit_remap(adt, cfra, NLATIME_CONVERT_UNMAP);
  }
  if (animrig::fcurve_frame_has_keyframe(fcu, cfra)) {
    state |= 2;
  }
  if (adt) {
    for (NlaTrack &nla_track : adt->nla_tracks) {
      if (!(nla_track.flag & NLATRACK_MUTED)) {
        return state;
      }
    }
  }
  const AnimationEvalContext remapped = BKE_animsys_eval_context_construct_at(&anim_eval_context,
                                                                              cfra);
  if (fcurve_is_changed(ptr, binding.prop, fcu, &remapped)) {
    state |= 16;
  }
  return state;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Values
 * \{ */

double get_number(const Binding &b, const int index)
{
  PointerRNA ptr = b.ptr;
  const bool is_array = RNA_property_array_check(b.prop);
  const int i = (index < 0) ? 0 : index;
  if (RNA_property_type(b.prop) == PROP_INT) {
    return is_array ? RNA_property_int_get_index(&ptr, b.prop, i) :
                      RNA_property_int_get(&ptr, b.prop);
  }
  if (RNA_property_type(b.prop) == PROP_FLOAT) {
    return is_array ? RNA_property_float_get_index(&ptr, b.prop, i) :
                      RNA_property_float_get(&ptr, b.prop);
  }
  return 0.0;
}

bool get_bool(const Binding &b, const int index)
{
  PointerRNA ptr = b.ptr;
  if (RNA_property_array_check(b.prop)) {
    return RNA_property_boolean_get_index(&ptr, b.prop, (index < 0) ? 0 : index);
  }
  return RNA_property_boolean_get(&ptr, b.prop);
}

int get_enum(const Binding &b)
{
  PointerRNA ptr = b.ptr;
  return RNA_property_enum_get(&ptr, b.prop);
}

std::string get_string(const Binding &b)
{
  PointerRNA ptr = b.ptr;
  return RNA_property_string_get(&ptr, b.prop);
}

PointerRNA get_pointer(const Binding &b)
{
  PointerRNA ptr = b.ptr;
  return RNA_property_pointer_get(&ptr, b.prop);
}

std::string pointer_name(const PointerRNA &ptr)
{
  if (ptr.data == nullptr) {
    return "";
  }
  char buf[256];
  PointerRNA p = ptr;
  if (char *name = RNA_struct_name_get_alloc(&p, buf, sizeof(buf), nullptr)) {
    std::string r = name;
    if (name != buf) {
      MEM_delete(name);
    }
    return r;
  }
  return "";
}

std::vector<std::pair<std::string, double>> pad_units(bContext *C, const PropInfo &info)
{
  const Scene *scene = C ? CTX_data_scene(C) : nullptr;
  if (scene == nullptr || info.unit_type == 0) {
    return {};
  }
  if (info.unit_type == RNA_SUBTYPE_UNIT_VALUE(PROP_UNIT_ROTATION)) {
    if (scene->unit.system_rotation == USER_UNIT_ROT_RADIANS) {
      return {};
    }
    return {{"\u00b0", 1.0}};
  }
  if (info.unit_type == RNA_SUBTYPE_UNIT_VALUE(PROP_UNIT_LENGTH)) {
    /* (The names are Blender's own: `unit.cc`, the metric and imperial length collections.) */
    if (scene->unit.system == USER_UNIT_METRIC) {
      return {{"m", 1.0}, {"cm", 0.01}, {"mm", 0.001}};
    }
    if (scene->unit.system == USER_UNIT_IMPERIAL) {
      return {{"ft", 1.0}, {"in", 1.0 / 12.0}};
    }
  }
  return {};
}

double display_factor(bContext *C, const PropInfo &info)
{
  Scene *scene = CTX_data_scene(C);
  if (scene == nullptr || info.unit_type == 0) {
    return 1.0;
  }
  if (info.unit_type == RNA_SUBTYPE_UNIT_VALUE(PROP_UNIT_ROTATION)) {
    return (scene->unit.system_rotation == USER_UNIT_ROT_RADIANS) ? 1.0 : 180.0 / M_PI;
  }
  if (info.unit_type == RNA_SUBTYPE_UNIT_VALUE(PROP_UNIT_TIME)) {
    return 1.0;
  }
  return BKE_unit_value_scale(scene->unit, info.unit_type, 1.0);
}

static void after_set(bContext *C, const Binding &b)
{
  PointerRNA ptr = b.ptr;
  RNA_property_update(C, &ptr, b.prop);
}

void set_number(bContext *C, const Binding &b, const int index, const double value)
{
  PointerRNA ptr = b.ptr;
  const bool is_array = RNA_property_array_check(b.prop);
  const int i = (index < 0) ? 0 : index;
  if (RNA_property_type(b.prop) == PROP_INT) {
    int v = int(std::lround(value));
    RNA_property_int_clamp(&ptr, b.prop, &v);
    if (is_array) {
      RNA_property_int_set_index(&ptr, b.prop, i, v);
    }
    else {
      RNA_property_int_set(&ptr, b.prop, v);
    }
  }
  else if (RNA_property_type(b.prop) == PROP_FLOAT) {
    float v = float(value);
    RNA_property_float_clamp(&ptr, b.prop, &v);
    if (is_array) {
      RNA_property_float_set_index(&ptr, b.prop, i, v);
    }
    else {
      RNA_property_float_set(&ptr, b.prop, v);
    }
  }
  after_set(C, b);
}

void set_bool(bContext *C, const Binding &b, const int index, const bool value)
{
  PointerRNA ptr = b.ptr;
  if (RNA_property_array_check(b.prop)) {
    RNA_property_boolean_set_index(&ptr, b.prop, (index < 0) ? 0 : index, value);
  }
  else {
    RNA_property_boolean_set(&ptr, b.prop, value);
  }
  after_set(C, b);
}

bool set_enum_identifier(bContext *C, PointerRNA ptr, const char *prop, const char *identifier)
{
  PropertyRNA *p = ptr.data ? RNA_struct_find_property(&ptr, prop) : nullptr;
  int value = 0;
  if (p == nullptr || RNA_property_type(p) != PROP_ENUM ||
      !RNA_property_enum_value(C, &ptr, p, identifier, &value))
  {
    return false;
  }
  RNA_property_enum_set(&ptr, p, value);
  RNA_property_update(C, &ptr, p);
  return true;
}

void set_floats(bContext *C, const Binding &b, const float *values, const int count)
{
  PointerRNA ptr = b.ptr;
  RNA_property_float_set_array_at_most(&ptr, b.prop, values, count);
  after_set(C, b);
}

void set_enum(bContext *C, const Binding &b, const int value)
{
  PointerRNA ptr = b.ptr;
  RNA_property_enum_set(&ptr, b.prop, value);
  after_set(C, b);
}

void set_string(bContext *C, const Binding &b, StringRef value)
{
  PointerRNA ptr = b.ptr;
  const std::string v(value);
  RNA_property_string_set(&ptr, b.prop, v.c_str());
  after_set(C, b);
}

void set_operator_string(bContext *C, wmOperator *op, const char *name, StringRef value)
{
  PropertyRNA *prop = RNA_struct_find_property(op->ptr, name);
  if (prop == nullptr || RNA_property_type(prop) != PROP_STRING) {
    return;
  }
  const std::string text(value);
  const std::string before = RNA_property_string_get(op->ptr, prop);
  RNA_property_string_set(op->ptr, prop, text.c_str());
  if (RNA_property_update_check(prop) && before != text) {
    RNA_property_update(C, op->ptr, prop);
  }
}

void set_operator_names(wmOperator *op, const char *collection, Span<std::string> names)
{
  PropertyRNA *prop = RNA_struct_find_property(op->ptr, collection);
  if (prop == nullptr || RNA_property_type(prop) != PROP_COLLECTION) {
    return;
  }
  RNA_property_collection_clear(op->ptr, prop);
  for (const std::string &name : names) {
    PointerRNA item;
    RNA_property_collection_add(op->ptr, prop, &item);
    RNA_string_set(&item, "name", name.c_str());
  }
}

bool set_pointer(bContext *C, const Binding &b, const PointerRNA &value)
{
  PointerRNA ptr = b.ptr;
  /* (The test RNA's generated setters make before they return without setting anything.) */
  if (value.data != nullptr && value.type != nullptr && RNA_struct_is_ID(value.type) &&
      ptr.owner_id != nullptr && value.owner_id != nullptr &&
      !BKE_id_can_use_id(*ptr.owner_id, *value.owner_id))
  {
    id_assign_refused(C, ptr.owner_id, value.owner_id);
    return false;
  }
  RNA_property_pointer_set(&ptr, b.prop, value, CTX_wm_reports(C));
  after_set(C, b);
  return true;
}

std::string dev_assign_brush_texture(bContext *C, const std::string &what)
{
  /* "<L|F>:<brush>:<texture>" */
  const size_t first = what.find(':');
  const size_t last = what.rfind(':');
  if (first == std::string::npos || last == first) {
    return "bad assign step FAIL";
  }
  const bool linked = what.substr(0, first) == "L";
  const std::string brush_name = what.substr(first + 1, last - first - 1);
  const std::string tex_name = what.substr(last + 1);
  Main *bmain = CTX_data_main(C);
  ID *brush = nullptr, *tex = nullptr;
  for (Brush &item : bmain->brushes) {
    if (brush_name == item.id.name + 2 && (item.id.lib != nullptr) == linked) {
      brush = &item.id;
    }
  }
  for (Tex &item : bmain->textures) {
    if (tex_name == item.id.name + 2 && item.id.lib == nullptr) {
      tex = &item.id;
    }
  }
  if (brush == nullptr || tex == nullptr) {
    return std::string(brush ? "" : "no such brush ") + (tex ? "" : "no such texture ") + "FAIL";
  }
  Binding b;
  b.ptr = RNA_id_pointer_create(brush);
  b.prop = RNA_struct_find_property(&b.ptr, "texture");
  if (b.prop == nullptr) {
    return "no texture property FAIL";
  }
  const bool set = set_pointer(C, b, RNA_id_pointer_create(tex));
  PointerRNA ptr = b.ptr;
  const bool has = RNA_property_pointer_get(&ptr, b.prop).data == tex;
  return std::string(set ? "set" : "refused") + (has ? ", the brush has the texture" :
                                                       ", the brush is unchanged") +
         /* The iOS native-alert state (`g_window`/`g_pending` of `sharit_dialogs.mm`) is not
          * ported: on Android, operator confirmation is the WindowManager's own popup, which
          * has no generic "is a confirm showing" query (only `WM_operator_find_modal_by_type`,
          * which needs a concrete operator type). The diagnostic clause is therefore compiled
          * only in the Apple cross-platform build; see Paso 2.2B (decision 2). */
#if defined(WITH_APPLE_CROSSPLATFORM)
         (operator_confirm_showing() ? ", told natively" : ", nothing shown")
#else
         ""
#endif
         ;
}

/** The place the redo operator ran in: the main window, the area holding Blender's redo panel
 * (its HUD region is made in the operator's area), else the largest 3D view; its main region. */
void redo_context_set(bContext *C)
{
  door::enter(C, door::Where::last_operator());
}

void finish_edit(bContext *C, const Binding &b, const int index)
{
  if (!b.valid()) {
    return;
  }
  /* An operator's settings (Adjust Last Operation): repeat it with them, as Blender's redo
   * panel does; that replaces its undo step, so no undo push or report of our own. */
  if (RNA_struct_is_a(b.ptr.type, RNA_OperatorProperties)) {
    wmOperator *op = WM_operator_last_redo(C);
    if (op && op->ptr && op->ptr->data == b.ptr.data) {
      /* Where the operator ran, as Blender's redo panel repeats it from its HUD region's area:
       * from SHARiT's queue the context has a window but no area and no region, and the repeat
       * read the region (`ED_undo_operator_repeat`, a crash on any change in the panel). */
      const door::Scope scope(C, door::Where::last_operator());
      if (CTX_wm_area(C) && CTX_wm_region(C)) {
        ED_undo_operator_repeat(C, op);
      }
    }
    return;
  }
  Scene *scene = CTX_data_scene(C);
  PointerRNA ptr = b.ptr;

  /* Auto-key, only properties that are already keyed (as buttons do). */
  if (scene) {
    animrig::autokeyframe_property(
        C, scene, &ptr, b.prop, index, BKE_scene_frame_get(scene), true);
  }

  /* The info report Blender's buttons add ("bpy.data.objects["Cube"].location[0] = 1"). */
  if (RNA_property_subtype(b.prop) != PROP_PASSWORD) {
    std::optional<const std::string> str = WM_prop_pystring_assign(C, &ptr, b.prop, index);
    if (str.has_value()) {
      BKE_report(CTX_wm_reports(C), RPT_PROPERTY, str.value().c_str());
      WM_event_add_notifier(C, NC_SPACE | ND_SPACE_INFO_REPORT, nullptr);
    }
  }

  /* One undo step per edit, named after the property; none in sculpt mode (Blender skips UI
   * undo pushes there, see #71434). */
  std::optional<UndoEncodeHints> hints = UndoEncodeHints::None;
  if (ptr.owner_id && !ELEM(b.prop, &rna_ID_name, &rna_Object_active_shape_key_index)) {
    hints = ED_undo_is_legacy_compatible_for_property(C, ptr.owner_id, ptr, *b.prop);
  }
  if (hints.has_value() && BKE_paintmode_get_active_from_context(C) == PaintMode::Sculpt) {
    hints = std::nullopt;
  }
  if (hints.has_value()) {
    ED_undo_push(C, RNA_property_ui_name(b.prop, &ptr), *hints);
  }
  WM_event_add_notifier(C, NC_WINDOW, nullptr);
}

std::string format_number(bContext *C, const Binding &b, const PropInfo &info, const double v)
{
  char buf[128];
  Scene *scene = CTX_data_scene(C);
  if (info.kind == ValueKind::Int) {
    SNPRINTF_UTF8(buf, "%d", int(v));
    return buf;
  }
  if (scene && info.unit_type != 0 &&
      info.unit_type != RNA_SUBTYPE_UNIT_VALUE(PROP_UNIT_NONE) &&
      (scene->unit.system != USER_UNIT_NONE ||
       info.unit_type == RNA_SUBTYPE_UNIT_VALUE(PROP_UNIT_ROTATION)))
  {
    BKE_unit_value_as_string_scaled(
        buf, sizeof(buf), v, info.precision, info.unit_type, scene->unit, false, true);
    return buf;
  }
  if (info.subtype == PROP_PERCENTAGE) {
    SNPRINTF_UTF8(buf, "%.*f%%", info.precision, v);
    return buf;
  }
  if (info.subtype == PROP_FACTOR || info.precision > 0) {
    SNPRINTF_UTF8(buf, "%.*f", std::max(info.precision, 0), v);
    return buf;
  }
  SNPRINTF_UTF8(buf, "%g", v);
  UNUSED_VARS(b);
  return buf;
}

bool parse_number(bContext *C, const PropInfo &info, StringRef text, double *r_value)
{
  Scene *scene = CTX_data_scene(C);
  const std::string str(text);
  if (scene) {
    char *error = nullptr;
    const bool ok = user_string_to_number(
        C, str.c_str(), scene->unit, info.unit_type, r_value, nullptr, true, &error);
    if (error) {
      MEM_delete(error);
    }
    if (ok) {
      return true;
    }
  }
  char *end = nullptr;
  const double v = std::strtod(str.c_str(), &end);
  if (end && end != str.c_str()) {
    *r_value = v;
    return true;
  }
  return false;
}

std::vector<std::pair<std::string, PointerRNA>> pointer_candidates(bContext *C,
                                                                   const Binding &binding,
                                                                   const PointerRNA &search_ptr,
                                                                   PropertyRNA *search_prop)
{
  std::vector<std::pair<std::string, PointerRNA>> result;
  if (search_prop && search_ptr.data) {
    PointerRNA sp = search_ptr;
    CollectionPropertyIterator iter{};
    for (RNA_property_collection_begin(&sp, search_prop, &iter); iter.valid;
         RNA_property_collection_next(&iter))
    {
      result.emplace_back(pointer_name(iter.ptr), iter.ptr);
    }
    RNA_property_collection_end(&iter);
    return result;
  }
  if (!binding.valid()) {
    return result;
  }
  PointerRNA ptr = binding.ptr;
  StructRNA *type = RNA_property_pointer_type(&ptr, binding.prop);
  Main *bmain = CTX_data_main(C);
  if (type == nullptr || bmain == nullptr || !RNA_struct_is_ID(type)) {
    return result;
  }
  /* Every ID of the pointer's type that the property's poll accepts. */
  PointerRNA main_ptr = RNA_main_pointer_create(bmain);
  PropertyRNA *iter_prop = nullptr;
  RNA_STRUCT_BEGIN (&main_ptr, prop) {
    if (RNA_property_type(prop) != PROP_COLLECTION) {
      continue;
    }
    if (RNA_property_pointer_type(&main_ptr, prop) == type) {
      iter_prop = prop;
      break;
    }
  }
  RNA_STRUCT_END;
  if (iter_prop == nullptr) {
    return result;
  }
  CollectionPropertyIterator iter{};
  for (RNA_property_collection_begin(&main_ptr, iter_prop, &iter); iter.valid;
       RNA_property_collection_next(&iter))
  {
    PointerRNA candidate = iter.ptr;
    if (RNA_property_pointer_poll(&ptr, binding.prop, &candidate)) {
      result.emplace_back(pointer_name(candidate), candidate);
    }
  }
  RNA_property_collection_end(&iter);
  return result;
}

/** \} */

}  // namespace blender::ed::sharit
