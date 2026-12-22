/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Built-in panel descriptions. Each is SHARiT's re-description of Blender's panels for one
 * editor and context, written from Blender's Python panel files (here
 * `scripts/startup/bl_ui/properties_object.py`, Blender 5.3) with the same names, order and
 * conditions. A copy in `Documents/sharit_panels/<name>.json` replaces it at run time.
 */

#include <string>

#include "BLI_assert.hh"

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

/** Preferences > Themes, generated once from the theme's RNA (`sharit_preferences.mm`). */
const char *prefs_themes_json();

static const char *const k_properties_object = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "OBJECT_PT_context_object", "hide_header": true,
      "rows": [ { "id_picker": "view_layer.objects.active", "text": "-" } ]
    },
    {
      "id": "OBJECT_PT_transform", "title": "Transform",
      "rows": [
        { "prop": "location",
          "trailing": [ { "prop": "lock_location" } ] },
        { "prop": "rotation_quaternion", "text": "Rotation",
          "when": "rotation_mode == 'QUATERNION'",
          "trailing": [ { "prop": "lock_rotation_w" }, { "prop": "lock_rotation" } ] },
        { "prop": "rotation_axis_angle", "text": "Rotation",
          "when": "rotation_mode == 'AXIS_ANGLE'",
          "trailing": [ { "prop": "lock_rotation_w" }, { "prop": "lock_rotation" } ] },
        { "prop": "rotation_euler", "text": "Rotation",
          "when": "rotation_mode not in {'QUATERNION', 'AXIS_ANGLE'}",
          "trailing": [ { "prop": "lock_rotation" } ] },
        { "prop": "rotation_mode", "text": "Mode" },
        { "prop": "scale",
          "trailing": [ { "prop": "lock_scale" } ] }
      ],
      "children": [
        {
          "id": "OBJECT_PT_delta_transform", "title": "Delta Transform", "closed": true,
          "rows": [
            { "prop": "delta_location", "text": "Location" },
            { "prop": "delta_rotation_quaternion", "text": "Rotation",
              "when": "rotation_mode == 'QUATERNION'" },
            { "label": "Not for Axis-Angle", "when": "rotation_mode == 'AXIS_ANGLE'" },
            { "prop": "delta_rotation_euler", "text": "Rotation",
              "when": "rotation_mode not in {'QUATERNION', 'AXIS_ANGLE'}" },
            { "prop": "delta_scale", "text": "Scale" }
          ]
        },
        {
          "id": "OBJECT_PT_parent_inverse_transform", "title": "Parent Inverse Transform",
          "closed": true, "when": "parent",
          "rows": [
            { "operator": "object.parent_clear", "text": "Clear Parent Inverse Transform",
              "props": { "type": "CLEAR_INVERSE" } }
          ]
        }
      ]
    },
    {
      "id": "OBJECT_PT_relations", "title": "Relations", "closed": true,
      "rows": [
        { "prop": "parent" },
        { "prop": "parent_type", "active": "parent" },
        { "prop": "parent_bone", "search": "parent.data.bones", "active": "parent",
          "when": "parent and parent_type == 'BONE' and parent.type == 'ARMATURE'" },
        { "prop": "parent_bone_head_tail_factor", "text": "Head/Tail", "active": "parent",
          "when": "parent and parent_type == 'BONE' and parent.type == 'ARMATURE'" },
        { "prop": "parent_vertices", "text": "Parent Vertex", "index": 0,
          "when": "parent_type == 'VERTEX'" },
        { "prop": "parent_vertices", "text": "Parent Vertices",
          "when": "parent_type == 'VERTEX_3'" },
        { "prop": "use_parent_final_indices", "active": "parent",
          "when": "parent_type in {'VERTEX', 'VERTEX_3'}" },
        { "prop": "use_camera_lock_parent", "active": "parent" },
        { "separator": true },
        { "prop": "track_axis", "text": "Tracking Axis" },
        { "prop": "up_axis", "text": "Up Axis" },
        { "separator": true },
        { "prop": "pass_index" }
      ]
    },
    {
      "id": "OBJECT_PT_collections", "title": "Collections", "closed": true,
      "rows": [
        { "operator": "object.collection_link", "text": "Add to Collection",
          "when": "has_collections" },
        { "operator": "object.collection_add", "text": "Add to Collection",
          "when": "not has_collections" },
        { "operator": "object.collection_add", "text": "New Collection", "icon": "ADD" }
      ],
      "children": [
        {
          "id": "SHARIT_PT_object_collection_item", "title": "Collection",
          "each": "users_collection", "each_context": "collection",
          "rows": [
            { "prop": "name", "text": "-", "icon": "OUTLINER_COLLECTION" },
            { "operator": "object.collection_remove", "text": "Remove from Collection",
              "icon": "X" },
            { "prop": "instance_offset", "text": "Instance Offset" }
          ]
        }
      ]
    },
    {
      "id": "OBJECT_PT_instancing", "title": "Instancing", "closed": true,
      "when": "type in {'MESH', 'EMPTY', 'FONT'}",
      "rows": [
        { "prop": "instance_type", "expand": true, "text": "-" },
        { "prop": "use_instance_vertices_rotation", "text": "Align to Vertex Normal",
          "when": "instance_type == 'VERTS'" },
        { "prop": "instance_collection", "text": "Collection",
          "when": "instance_type == 'COLLECTION'" },
        { "prop": "show_instancer_for_viewport", "text": "Viewport", "heading": "Show Instancer",
          "when": "instance_type != 'NONE' or particle_systems" },
        { "prop": "show_instancer_for_render", "text": "Render",
          "when": "instance_type != 'NONE' or particle_systems" }
      ],
      "children": [
        {
          "id": "OBJECT_PT_instancing_size", "title": "Scale by Face Size",
          "when": "instance_type == 'FACES'", "header_prop": "use_instance_faces_scale",
          "rows": [
            { "prop": "instance_faces_scale", "text": "Factor",
              "active": "use_instance_faces_scale" }
          ]
        }
      ]
    },
    {
      "id": "OBJECT_PT_motion_paths", "title": "Motion Paths", "closed": true,
      "data": "object.animation_visualization.motion_path",
      "rows": [
        { "prop": "type", "text": "Type" },
        { "prop": "frame_step", "text": "Step" },
        { "prop": "range", "text": "Calculation Range" },
        { "prop": "frame_start", "text": "Frame Start", "when": "type == 'RANGE'" },
        { "prop": "frame_end", "text": "End", "when": "type == 'RANGE'" },
        { "prop": "frame_before", "text": "Frame Range Before",
          "when": "type == 'CURRENT_FRAME'" },
        { "prop": "frame_after", "text": "After", "when": "type == 'CURRENT_FRAME'" },
        { "prop": "use_camera_space_bake", "text": "Bake to Active Camera" },
        { "prop": "object.motion_path.frame_start", "text": "Cached Range",
          "when": "object.motion_path" },
        { "prop": "object.motion_path.frame_end", "text": "End", "when": "object.motion_path" },
        { "operator": "object.paths_calculate", "text": "Calculate...", "icon": "OBJECT_DATA",
          "when": "not object.motion_path" },
        { "operator": "object.paths_update", "text": "Update Path", "icon": "OBJECT_DATA",
          "when": "object.motion_path" },
        { "operator": "object.paths_clear", "text": "Clear", "icon": "X",
          "props": { "only_selected": true }, "when": "object.motion_path" },
        { "operator": "object.paths_update_visible", "text": "Update All Paths", "icon": "WORLD" },
        { "operator": "object.paths_clear", "text": "Clear All", "icon": "X",
          "props": { "only_selected": false } }
      ],
      "children": [
        {
          "id": "OBJECT_PT_motion_paths_display", "title": "Display", "closed": true,
          "rows": [
            { "prop": "show_frame_numbers", "text": "Frame Numbers", "heading": "Show" },
            { "prop": "show_keyframe_highlight", "text": "Keyframes" },
            { "prop": "show_keyframe_numbers", "text": "Keyframe Numbers",
              "active": "show_keyframe_highlight" },
            { "prop": "object.motion_path.lines", "text": "Lines",
              "when": "object.motion_path" },
            { "prop": "object.motion_path.line_thickness", "text": "Thickness",
              "when": "object.motion_path" },
            { "prop": "object.motion_path.use_custom_color", "text": "Custom Color",
              "when": "object.motion_path" },
            { "prop": "object.motion_path.color", "text": "Before",
              "active": "object.motion_path.use_custom_color", "when": "object.motion_path" },
            { "prop": "object.motion_path.color_post", "text": "After",
              "active": "object.motion_path.use_custom_color", "when": "object.motion_path" }
          ]
        }
      ]
    },
    {
      "id": "OBJECT_PT_visibility", "title": "Visibility", "closed": true,
      "rows": [
        { "prop": "hide_select", "text": "Selectable", "invert": true },
        { "prop": "hide_surface_pick", "text": "Surface Picking", "invert": true },
        { "separator": true },
        { "prop": "hide_viewport", "text": "Viewports", "invert": true, "heading": "Show In" },
        { "prop": "hide_render", "text": "Renders", "invert": true },
        { "prop": "visible_camera", "text": "Camera", "heading": "Ray Visibility",
          "when": "engine == 'BLENDER_EEVEE' and type in {'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'CURVES', 'POINTCLOUD', 'VOLUME', 'LIGHT'}" },
        { "prop": "visible_shadow", "text": "Shadow",
          "when": "engine == 'BLENDER_EEVEE' and type in {'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'CURVES', 'POINTCLOUD', 'VOLUME'}" },
        { "prop": "visible_raycast", "text": "Raycast",
          "when": "engine == 'BLENDER_EEVEE' and type in {'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'CURVES', 'POINTCLOUD', 'VOLUME'}" },
        { "prop": "visible_diffuse", "text": "Diffuse",
          "when": "engine == 'BLENDER_EEVEE' and type == 'LIGHT'" },
        { "prop": "visible_glossy", "text": "Glossy",
          "when": "engine == 'BLENDER_EEVEE' and type == 'LIGHT'" },
        { "prop": "visible_transmission", "text": "Transmission",
          "when": "engine == 'BLENDER_EEVEE' and type == 'LIGHT'" },
        { "prop": "visible_volume_scatter", "text": "Volume Scatter",
          "when": "engine == 'BLENDER_EEVEE' and type == 'LIGHT'" },
        { "prop": "hide_probe_volume", "text": "Volume", "invert": true, "heading": "Light Probes",
          "when": "engine == 'BLENDER_EEVEE' and type in {'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'CURVES', 'POINTCLOUD', 'VOLUME'}" },
        { "prop": "hide_probe_sphere", "text": "Sphere", "invert": true,
          "when": "engine == 'BLENDER_EEVEE' and type in {'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'CURVES', 'POINTCLOUD', 'VOLUME'}" },
        { "prop": "hide_probe_plane", "text": "Plane", "invert": true,
          "when": "engine == 'BLENDER_EEVEE' and type in {'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'CURVES', 'POINTCLOUD', 'VOLUME'}" },
        { "prop": "use_grease_pencil_lights", "heading": "Grease Pencil",
          "when": "type == 'GREASEPENCIL'" },
        { "prop": "is_holdout", "heading": "Mask" }
      ]
    },
    {
      "id": "OBJECT_PT_display", "title": "Viewport Display", "closed": true,
      "rows": [
        { "prop": "show_name", "text": "Name", "heading": "Show" },
        { "prop": "show_axis", "text": "Axes" },
        { "prop": "show_wire", "text": "Wireframe",
          "when": "type in {'EMPTY', 'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'VOLUME', 'CURVES', 'POINTCLOUD'} or instance_type != 'NONE'" },
        { "prop": "show_all_edges", "text": "All Edges",
          "when": "type == 'MESH' or instance_type != 'NONE'" },
        { "prop": "show_texture_space", "text": "Texture Space",
          "when": "type in {'EMPTY', 'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'VOLUME', 'CURVES', 'POINTCLOUD'}" },
        { "prop": "display.show_shadows", "text": "Shadow",
          "when": "type in {'EMPTY', 'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'VOLUME', 'CURVES', 'POINTCLOUD'}" },
        { "prop": "show_in_front", "text": "In Front" },
        { "prop": "display_type", "text": "Display As", "active": "type != 'CAMERA'" },
        { "prop": "color",
          "when": "type in {'EMPTY', 'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'VOLUME', 'CURVES', 'POINTCLOUD', 'GREASEPENCIL'} or instance_type != 'NONE'" },
        { "prop": "show_bounds", "text": "Bounds", "heading": "Bounds",
          "when": "type in {'EMPTY', 'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'VOLUME', 'CURVES', 'POINTCLOUD', 'LATTICE', 'ARMATURE', 'LIGHT_PROBE'}" },
        { "prop": "display_bounds_type", "text": "Shape",
          "active": "show_bounds or display_type == 'BOUNDS'",
          "when": "type in {'EMPTY', 'MESH', 'CURVE', 'SURFACE', 'META', 'FONT', 'VOLUME', 'CURVES', 'POINTCLOUD', 'LATTICE', 'ARMATURE', 'LIGHT_PROBE'}" }
      ]
    },
    {
      "id": "OBJECT_PT_lineart", "title": "Line Art", "closed": true,
      "data": "object.lineart", "when": "object.type in {'MESH', 'FONT', 'CURVE', 'SURFACE', 'CURVES'}",
      "rows": [
        { "prop": "usage" },
        { "prop": "use_crease_override", "text": "Override Crease" },
        { "prop": "crease_threshold", "slider": true, "text": "Crease",
          "active": "use_crease_override" },
        { "prop": "use_intersection_priority_override", "text": "Intersection Priority" },
        { "prop": "intersection_priority", "text": "Priority",
          "active": "use_intersection_priority_override" }
      ]
    },
    {
      "id": "OBJECT_PT_shading", "title": "Shading", "closed": true,
      "when": "engine in {'BLENDER_EEVEE', 'CYCLES', 'BLENDER_WORKBENCH'}",
      "rows": [],
      "children": [
        {
          "id": "OBJECT_PT_shadow_terminator", "title": "Shadow Terminator", "closed": true,
          "when": "type != 'LIGHT'",
          "rows": [
            { "prop": "shadow_terminator_normal_offset", "text": "Normal Offset",
              "when": "engine == 'BLENDER_EEVEE'" },
            { "prop": "shadow_terminator_geometry_offset", "text": "Geometry Offset" },
            { "prop": "shadow_terminator_shading_offset", "text": "Shading Offset",
              "when": "engine != 'BLENDER_EEVEE'" }
          ]
        },
        {
          "id": "OBJECT_PT_light_linking", "title": "Light Linking", "closed": true,
          "rows": [
            { "prop": "light_linking.receiver_collection", "text": "Receiver Collection" }
          ]
        },
        {
          "id": "OBJECT_PT_shadow_linking", "title": "Shadow Linking", "closed": true,
          "rows": [
            { "prop": "light_linking.blocker_collection", "text": "Blocker Collection" }
          ]
        }
      ]
    },
    {
      "id": "OBJECT_PT_animation", "title": "Animation", "closed": true,
      "rows": [
        { "prop": "animation_data.action", "text": "Action", "when": "animation_data" },
        { "prop": "animation_data.action_slot", "text": "Slot",
          "when": "animation_data and animation_data.action" },
        { "label": "No animation yet: insert a keyframe to make an Action.",
          "when": "not animation_data" }
      ]
    },
    {
      "id": "OBJECT_PT_custom_props", "title": "Custom Properties", "closed": true,
      "rows": [
        { "operator": "wm.properties_add", "text": "New", "icon": "ADD",
          "props": { "data_path": "object" } },
        { "auto": "custom" }
      ]
    },
    {
      "id": "SHARIT_PT_object_automatic", "title": "All Properties (automatic layout)",
      "closed": true,
      "rows": [ { "auto": "object" } ]
    }
  ]
}
)JSON";

/**
 * Properties' Modifiers tab. Blender draws modifier panels in C++ (`MOD_*.cc`), so these are
 * automatic layouts for now (decision 15): a Geometry Nodes modifier shows its node group's
 * inputs by the interface's names and limits; any other modifier shows its settings. Hand-made
 * rows per modifier type replace the automatic ones: Array (Legacy) first,
 * after Blender's own panel (`MOD_array.cc`), so a field that only acts with its toggle on
 * (Constant Offset's Distance, Merge's Distance) is drawn inactive until then (else
 * "the distance field dosent seem to do anything"). Multires after `MOD_multires.cc`
 * (the user: "make it more like desktop in layout, so its familiar to blender users"): its
 * levels, then its sub-panels as foldable sections (Subdivision open, Shape, Generate and
 * Advanced closed, as Blender opens them), the operators with Blender's arguments. Every card
 * has Blender's modifier header (see `sk_modifierHeader`), so no Delete row at its foot. Bevel and Solidify the same way,
 * after `MOD_bevel.cc` and `MOD_solidify.cc` (their sub-panels as headed groups of rows): what
 * Blender greys out (an edge-only setting while the bevel affects vertices, a vertex group's
 * Invert and Factor with no group, the Rim fields with Fill off, Angle Clamp at Clamp 0) is
 * drawn inactive.
 */
static const char *const k_properties_modifiers = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "SHARIT_PT_modifier_add", "hide_header": true,
      "rows": [
        { "operator": "wm.call_menu", "text": "Add Modifier", "icon": "ADD",
          "props": { "name": "OBJECT_MT_modifier_add" } }
      ]
    },
    {
      "id": "SHARIT_PT_modifier", "title": "Modifier",
      "each": "modifiers", "each_context": "modifier", "header": "modifier",
      "rows": [
        { "prop": "levels", "text": "Levels Viewport", "when": "type == 'MULTIRES'" },
        { "prop": "sculpt_levels", "text": "Sculpt", "when": "type == 'MULTIRES'" },
        { "prop": "render_levels", "text": "Render", "when": "type == 'MULTIRES'" },
        { "prop": "use_sculpt_base_mesh", "text": "Sculpt Base Mesh", "when": "type == 'MULTIRES'",
          "active": "object.mode == 'SCULPT'" },
        { "prop": "show_only_control_edges", "when": "type == 'MULTIRES'" },
        { "prop": "node_group", "text": "Node Group", "when": "type == 'NODES'" },
        { "auto": "nodes_inputs", "when": "type == 'NODES'" },
        { "prop": "fit_type", "when": "type == 'ARRAY'" },
        { "prop": "count", "when": "type == 'ARRAY' and fit_type == 'FIXED_COUNT'" },
        { "prop": "fit_length", "when": "type == 'ARRAY' and fit_type == 'FIT_LENGTH'" },
        { "prop": "curve", "when": "type == 'ARRAY' and fit_type == 'FIT_CURVE'" },
        { "prop": "use_relative_offset", "text": "Relative Offset", "when": "type == 'ARRAY'" },
        { "prop": "relative_offset_displace", "text": "Factor", "when": "type == 'ARRAY'",
          "active": "use_relative_offset" },
        { "prop": "use_constant_offset", "text": "Constant Offset", "when": "type == 'ARRAY'" },
        { "prop": "constant_offset_displace", "text": "Distance", "when": "type == 'ARRAY'",
          "active": "use_constant_offset" },
        { "prop": "use_object_offset", "text": "Object Offset", "when": "type == 'ARRAY'" },
        { "prop": "offset_object", "text": "Object", "when": "type == 'ARRAY'",
          "active": "use_object_offset" },
        { "prop": "use_merge_vertices", "text": "Merge", "when": "type == 'ARRAY'" },
        { "prop": "merge_threshold", "text": "Distance", "when": "type == 'ARRAY'",
          "active": "use_merge_vertices" },
        { "prop": "use_merge_vertices_cap", "text": "First and Last Copies",
          "when": "type == 'ARRAY'", "active": "use_merge_vertices" },
        { "prop": "offset_u", "text": "Offset U", "heading": "UVs", "when": "type == 'ARRAY'" },
        { "prop": "offset_v", "text": "V", "when": "type == 'ARRAY'" },
        { "prop": "start_cap", "text": "Cap Start", "heading": "Caps", "when": "type == 'ARRAY'" },
        { "prop": "end_cap", "text": "End", "when": "type == 'ARRAY'" },
        { "prop": "affect", "expand": true, "when": "type == 'BEVEL'" },
        { "prop": "offset_type", "when": "type == 'BEVEL'" },
        { "prop": "width_pct", "when": "type == 'BEVEL' and offset_type == 'PERCENT'" },
        { "prop": "width", "text": "Amount", "when": "type == 'BEVEL' and offset_type != 'PERCENT'" },
        { "prop": "segments", "when": "type == 'BEVEL'" },
        { "prop": "limit_method", "when": "type == 'BEVEL'" },
        { "prop": "angle_limit", "when": "type == 'BEVEL' and limit_method == 'ANGLE'", "active": "affect == 'EDGES'" },
        { "prop": "edge_weight", "when": "type == 'BEVEL' and limit_method == 'WEIGHT' and affect == 'EDGES'" },
        { "prop": "vertex_weight", "when": "type == 'BEVEL' and limit_method == 'WEIGHT' and affect == 'VERTICES'" },
        { "prop": "vertex_group", "when": "type == 'BEVEL' and limit_method == 'VGROUP'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'BEVEL' and limit_method == 'VGROUP'" },
        { "prop": "profile_type", "heading": "Profile", "expand": true, "when": "type == 'BEVEL'" },
        { "prop": "profile", "text": "Shape", "slider": true,
          "when": "type == 'BEVEL' and profile_type == 'SUPERELLIPSE'" },
        { "prop": "profile", "text": "Miter Shape", "slider": true,
          "when": "type == 'BEVEL' and profile_type == 'CUSTOM'",
          "active": "affect == 'EDGES' and not (miter_inner == 'MITER_SHARP' and miter_outer == 'MITER_SHARP')" },
        { "curve": "custom_profile", "when": "type == 'BEVEL' and profile_type == 'CUSTOM'" },
        { "prop": "custom_profile.use_sample_straight_edges", "text": "Sample Straight Edges",
          "when": "type == 'BEVEL' and profile_type == 'CUSTOM'" },
        { "prop": "custom_profile.use_sample_even_lengths", "text": "Sample Even Lengths",
          "when": "type == 'BEVEL' and profile_type == 'CUSTOM'" },
        { "prop": "miter_outer", "text": "Miter Outer", "heading": "Geometry", "when": "type == 'BEVEL'",
          "active": "affect == 'EDGES'" },
        { "prop": "miter_inner", "text": "Inner", "when": "type == 'BEVEL'", "active": "affect == 'EDGES'" },
        { "prop": "spread", "when": "type == 'BEVEL' and miter_inner == 'MITER_ARC'", "active": "affect == 'EDGES'" },
        { "prop": "vmesh_method", "text": "Intersections", "when": "type == 'BEVEL'", "active": "affect == 'EDGES'" },
        { "prop": "use_clamp_overlap", "when": "type == 'BEVEL'" },
        { "prop": "loop_slide", "when": "type == 'BEVEL'", "active": "affect == 'EDGES'" },
        { "prop": "harden_normals", "heading": "Shading", "when": "type == 'BEVEL'" },
        { "prop": "mark_seam", "text": "Seam", "heading": "Mark", "when": "type == 'BEVEL'", "active": "affect == 'EDGES'" },
        { "prop": "mark_sharp", "text": "Sharp", "when": "type == 'BEVEL'", "active": "affect == 'EDGES'" },
        { "prop": "material", "when": "type == 'BEVEL'" },
        { "prop": "face_strength_mode", "when": "type == 'BEVEL'" },
        { "prop": "solidify_mode", "when": "type == 'SOLIDIFY'" },
        { "prop": "nonmanifold_thickness_mode", "text": "Thickness Mode", "when": "type == 'SOLIDIFY' and solidify_mode == 'NON_MANIFOLD'" },
        { "prop": "nonmanifold_boundary_mode", "text": "Boundary", "when": "type == 'SOLIDIFY' and solidify_mode == 'NON_MANIFOLD'" },
        { "prop": "thickness", "when": "type == 'SOLIDIFY'" },
        { "prop": "offset", "when": "type == 'SOLIDIFY'" },
        { "prop": "nonmanifold_merge_threshold", "when": "type == 'SOLIDIFY' and solidify_mode == 'NON_MANIFOLD'" },
        { "prop": "use_even_offset", "when": "type == 'SOLIDIFY' and not solidify_mode == 'NON_MANIFOLD'" },
        { "prop": "use_rim", "text": "Fill", "heading": "Rim", "when": "type == 'SOLIDIFY'" },
        { "prop": "use_rim_only", "when": "type == 'SOLIDIFY'", "active": "use_rim" },
        { "prop": "vertex_group", "when": "type == 'SOLIDIFY'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'SOLIDIFY'", "active": "vertex_group" },
        { "prop": "thickness_vertex_group", "text": "Factor", "when": "type == 'SOLIDIFY'", "active": "vertex_group" },
        { "prop": "use_flat_faces", "when": "type == 'SOLIDIFY' and solidify_mode == 'NON_MANIFOLD'", "active": "vertex_group" },
        { "prop": "use_flip_normals", "text": "Flip", "heading": "Normals", "when": "type == 'SOLIDIFY'" },
        { "prop": "use_quality_normals", "text": "High Quality", "when": "type == 'SOLIDIFY' and solidify_mode == 'EXTRUDE'" },
        { "prop": "material_offset", "heading": "Materials", "when": "type == 'SOLIDIFY'" },
        { "prop": "material_offset_rim", "text": "Rim", "when": "type == 'SOLIDIFY'", "active": "use_rim" },
        { "prop": "edge_crease_inner", "text": "Crease Inner", "heading": "Edge Data",
          "when": "type == 'SOLIDIFY' and solidify_mode == 'EXTRUDE'" },
        { "prop": "edge_crease_outer", "text": "Outer", "when": "type == 'SOLIDIFY' and solidify_mode == 'EXTRUDE'" },
        { "prop": "edge_crease_rim", "text": "Rim", "when": "type == 'SOLIDIFY' and solidify_mode == 'EXTRUDE'" },
        { "prop": "bevel_convex", "slider": true, "when": "type == 'SOLIDIFY' and solidify_mode == 'EXTRUDE'" },
        { "prop": "bevel_convex", "slider": true, "heading": "Edge Data", "when": "type == 'SOLIDIFY' and not solidify_mode == 'EXTRUDE'" },
        { "prop": "thickness_clamp", "text": "Clamp", "heading": "Thickness", "when": "type == 'SOLIDIFY'" },
        { "prop": "use_thickness_angle_clamp", "when": "type == 'SOLIDIFY'", "active": "thickness_clamp > 0" },
        { "prop": "shell_vertex_group", "text": "Shell", "heading": "Output Vertex Groups",
          "when": "type == 'SOLIDIFY'" },
        { "prop": "rim_vertex_group", "text": "Rim", "when": "type == 'SOLIDIFY'" },
        { "prop": "subdivision_type", "expand": true, "text": "-", "when": "type == 'SUBSURF'" },
        { "prop": "levels", "text": "Levels Viewport", "when": "type == 'SUBSURF'" },
        { "prop": "render_levels", "text": "Render", "when": "type == 'SUBSURF'" },
        { "prop": "show_only_control_edges", "when": "type == 'SUBSURF'" },
        { "prop": "use_axis", "text": "Axis", "when": "type == 'MIRROR'" },
        { "prop": "use_bisect_axis", "text": "Bisect", "when": "type == 'MIRROR'" },
        { "prop": "use_bisect_flip_axis", "text": "Flip", "when": "type == 'MIRROR'", "active": "use_bisect_axis[0] or use_bisect_axis[1] or use_bisect_axis[2]" },
        { "prop": "mirror_object", "when": "type == 'MIRROR'" },
        { "prop": "use_clip", "text": "Clipping", "when": "type == 'MIRROR'" },
        { "prop": "use_mirror_merge", "text": "Merge", "when": "type == 'MIRROR'" },
        { "prop": "merge_threshold", "text": "Distance", "when": "type == 'MIRROR'", "active": "use_mirror_merge" },
        { "prop": "bisect_threshold", "text": "Bisect Distance", "when": "type == 'MIRROR'", "active": "use_bisect_axis[0] or use_bisect_axis[1] or use_bisect_axis[2]" },
        { "prop": "operation", "expand": true, "text": "-", "when": "type == 'BOOLEAN'" },
        { "prop": "operand_type", "when": "type == 'BOOLEAN'" },
        { "prop": "object", "when": "type == 'BOOLEAN' and operand_type == 'OBJECT'" },
        { "prop": "collection", "when": "type == 'BOOLEAN' and operand_type == 'COLLECTION'" },
        { "prop": "solver", "expand": true, "when": "type == 'BOOLEAN'" },
        { "prop": "decimate_type", "expand": true, "text": "-", "when": "type == 'DECIMATE'" },
        { "prop": "ratio", "slider": true, "when": "type == 'DECIMATE' and decimate_type == 'COLLAPSE'" },
        { "prop": "use_symmetry", "text": "Symmetry", "when": "type == 'DECIMATE' and decimate_type == 'COLLAPSE'" },
        { "prop": "symmetry_axis", "text": "Axis", "expand": true, "when": "type == 'DECIMATE' and decimate_type == 'COLLAPSE'", "active": "use_symmetry" },
        { "prop": "use_collapse_triangulate", "when": "type == 'DECIMATE' and decimate_type == 'COLLAPSE'" },
        { "prop": "vertex_group", "when": "type == 'DECIMATE' and decimate_type == 'COLLAPSE'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'DECIMATE' and decimate_type == 'COLLAPSE'", "active": "vertex_group" },
        { "prop": "vertex_group_factor", "when": "type == 'DECIMATE' and decimate_type == 'COLLAPSE'", "active": "vertex_group" },
        { "prop": "iterations", "when": "type == 'DECIMATE' and decimate_type == 'UNSUBDIV'" },
        { "prop": "angle_limit", "when": "type == 'DECIMATE' and decimate_type == 'DISSOLVE'" },
        { "prop": "delimit", "when": "type == 'DECIMATE' and decimate_type == 'DISSOLVE'" },
        { "prop": "use_dissolve_boundaries", "when": "type == 'DECIMATE' and decimate_type == 'DISSOLVE'" },
        { "prop": "face_count", "text": "Face Count", "when": "type == 'DECIMATE'" },
        { "prop": "mode", "expand": true, "text": "-", "when": "type == 'REMESH'" },
        { "prop": "voxel_size", "when": "type == 'REMESH' and mode == 'VOXEL'" },
        { "prop": "adaptivity", "when": "type == 'REMESH' and mode == 'VOXEL'" },
        { "prop": "octree_depth", "when": "type == 'REMESH' and mode != 'VOXEL'" },
        { "prop": "scale", "when": "type == 'REMESH' and mode != 'VOXEL'" },
        { "prop": "sharpness", "when": "type == 'REMESH' and mode == 'SHARP'" },
        { "prop": "use_remove_disconnected", "when": "type == 'REMESH' and mode != 'VOXEL'" },
        { "prop": "threshold", "when": "type == 'REMESH' and mode != 'VOXEL'", "active": "use_remove_disconnected" },
        { "prop": "use_smooth_shade", "when": "type == 'REMESH'" },
        { "prop": "wrap_method", "when": "type == 'SHRINKWRAP'" },
        { "prop": "wrap_mode", "when": "type == 'SHRINKWRAP' and wrap_method in {'PROJECT', 'NEAREST_SURFACEPOINT', 'TARGET_PROJECT'}" },
        { "prop": "project_limit", "text": "Limit", "when": "type == 'SHRINKWRAP' and wrap_method == 'PROJECT'" },
        { "prop": "subsurf_levels", "when": "type == 'SHRINKWRAP' and wrap_method == 'PROJECT'" },
        { "prop": "use_project_x", "with": ["use_project_y", "use_project_z"], "labels": ["X", "Y", "Z"], "text": "Axis", "when": "type == 'SHRINKWRAP' and wrap_method == 'PROJECT'" },
        { "prop": "use_negative_direction", "when": "type == 'SHRINKWRAP' and wrap_method == 'PROJECT'" },
        { "prop": "use_positive_direction", "when": "type == 'SHRINKWRAP' and wrap_method == 'PROJECT'" },
        { "prop": "cull_face", "expand": true, "when": "type == 'SHRINKWRAP' and wrap_method == 'PROJECT'" },
        { "prop": "use_invert_cull", "when": "type == 'SHRINKWRAP' and wrap_method == 'PROJECT'", "active": "use_negative_direction and cull_face != 'OFF'" },
        { "prop": "target", "when": "type == 'SHRINKWRAP'" },
        { "prop": "auxiliary_target", "when": "type == 'SHRINKWRAP' and wrap_method == 'PROJECT'" },
        { "prop": "offset", "when": "type == 'SHRINKWRAP'" },
        { "prop": "vertex_group", "when": "type == 'SHRINKWRAP'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'SHRINKWRAP'", "active": "vertex_group" },
        { "prop": "object", "when": "type == 'ARMATURE'" },
        { "prop": "vertex_group", "when": "type == 'ARMATURE'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'ARMATURE'", "active": "vertex_group" },
        { "prop": "use_deform_preserve_volume", "when": "type == 'ARMATURE'" },
        { "prop": "use_multi_modifier", "when": "type == 'ARMATURE'" },
        { "prop": "use_vertex_groups", "text": "Vertex Groups", "heading": "Bind To", "when": "type == 'ARMATURE'" },
        { "prop": "use_bone_envelopes", "text": "Bone Envelopes", "when": "type == 'ARMATURE'" },
        { "prop": "texture", "new": "texture.new", "when": "type == 'DISPLACE'" },
        { "prop": "texture_coords", "text": "Coordinates", "when": "type == 'DISPLACE'", "active": "texture" },
        { "prop": "texture_coords_object", "text": "Object", "when": "type == 'DISPLACE' and texture_coords == 'OBJECT'", "active": "texture" },
        { "prop": "texture_coords_bone", "text": "Bone", "when": "type == 'DISPLACE' and texture_coords == 'OBJECT' and texture_coords_object.type == 'ARMATURE'", "active": "texture" },
        { "prop": "uv_layer", "when": "type == 'DISPLACE' and texture_coords == 'UV' and object.type == 'MESH'", "active": "texture" },
        { "prop": "direction", "when": "type == 'DISPLACE'" },
        { "prop": "space", "when": "type == 'DISPLACE' and direction in {'X', 'Y', 'Z', 'RGB_TO_XYZ'}" },
        { "prop": "strength", "when": "type == 'DISPLACE'" },
        { "prop": "mid_level", "when": "type == 'DISPLACE'" },
        { "prop": "vertex_group", "when": "type == 'DISPLACE'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'DISPLACE'", "active": "vertex_group" },
        { "prop": "use_x", "with": ["use_y", "use_z"], "labels": ["X", "Y", "Z"], "text": "Axis", "when": "type == 'SMOOTH'" },
        { "prop": "factor", "when": "type == 'SMOOTH'" },
        { "prop": "iterations", "when": "type == 'SMOOTH'" },
        { "prop": "vertex_group", "when": "type == 'SMOOTH'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'SMOOTH'", "active": "vertex_group" },
        { "prop": "mode", "when": "type == 'WELD'" },
        { "prop": "merge_threshold", "text": "Distance", "when": "type == 'WELD'" },
        { "prop": "loose_edges", "when": "type == 'WELD' and mode == 'CONNECTED'" },
        { "prop": "vertex_group", "when": "type == 'WELD'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'WELD'", "active": "vertex_group" },
        { "prop": "mode", "when": "type == 'WEIGHTED_NORMAL'" },
        { "prop": "weight", "text": "Weight", "when": "type == 'WEIGHTED_NORMAL'" },
        { "prop": "thresh", "text": "Threshold", "when": "type == 'WEIGHTED_NORMAL'" },
        { "prop": "keep_sharp", "when": "type == 'WEIGHTED_NORMAL'" },
        { "prop": "use_face_influence", "when": "type == 'WEIGHTED_NORMAL'" },
        { "prop": "vertex_group", "when": "type == 'WEIGHTED_NORMAL'" },
        { "prop": "invert_vertex_group", "text": "Invert", "when": "type == 'WEIGHTED_NORMAL'", "active": "vertex_group" },
        { "prop": "object", "when": "type == 'HOOK'" },
        { "prop": "subtarget", "text": "Bone", "when": "type == 'HOOK' and object" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'HOOK'" },
        { "prop": "strength", "slider": true, "when": "type == 'HOOK'" },
        { "buttons": [{ "operator": "object.hook_reset", "text": "Reset" }, { "operator": "object.hook_recenter", "text": "Recenter" }], "when": "type == 'HOOK' and object.mode == 'EDIT'" },
        { "buttons": [{ "operator": "object.hook_select", "text": "Select" }, { "operator": "object.hook_assign", "text": "Assign" }], "when": "type == 'HOOK' and object.mode == 'EDIT'" },
        { "prop": "object", "when": "type == 'LATTICE'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'LATTICE'" },
        { "prop": "strength", "slider": true, "when": "type == 'LATTICE'" },
        { "prop": "object", "text": "Curve Object", "when": "type == 'CURVE'" },
        { "prop": "deform_axis", "when": "type == 'CURVE'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'CURVE'" },
        { "prop": "cast_type", "when": "type == 'CAST'" },
        { "prop": "use_x", "with": ["use_y", "use_z"], "labels": ["X", "Y", "Z"], "text": "Axis", "when": "type == 'CAST'" },
        { "prop": "factor", "when": "type == 'CAST'" },
        { "prop": "radius", "when": "type == 'CAST'" },
        { "prop": "size", "when": "type == 'CAST'" },
        { "prop": "use_radius_as_size", "when": "type == 'CAST'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'CAST'" },
        { "prop": "object", "when": "type == 'CAST'" },
        { "prop": "use_transform", "when": "type == 'CAST' and object" },
        { "prop": "use_x", "with": ["use_y"], "labels": ["X", "Y"], "text": "Motion", "when": "type == 'WAVE'" },
        { "prop": "use_cyclic", "when": "type == 'WAVE'" },
        { "prop": "use_normal_x", "with": ["use_normal_y", "use_normal_z"], "labels": ["X", "Y", "Z"], "text": "Along Normals", "leading": "use_normal", "when": "type == 'WAVE'" },
        { "prop": "falloff_radius", "text": "Falloff", "when": "type == 'WAVE'" },
        { "prop": "height", "slider": true, "when": "type == 'WAVE'" },
        { "prop": "width", "slider": true, "when": "type == 'WAVE'" },
        { "prop": "narrowness", "slider": true, "when": "type == 'WAVE'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'WAVE'" },
        { "prop": "angle", "when": "type == 'SCREW'" },
        { "prop": "screw_offset", "when": "type == 'SCREW'", "active": "not object or not use_object_screw_offset" },
        { "prop": "iterations", "when": "type == 'SCREW'" },
        { "separator": true, "when": "type == 'SCREW'" },
        { "prop": "axis", "expand": true, "when": "type == 'SCREW'" },
        { "prop": "object", "text": "Axis Object", "when": "type == 'SCREW'" },
        { "prop": "use_object_screw_offset", "when": "type == 'SCREW'", "active": "object" },
        { "separator": true, "when": "type == 'SCREW'" },
        { "prop": "steps", "text": "Steps Viewport", "when": "type == 'SCREW'" },
        { "prop": "render_steps", "text": "Render", "when": "type == 'SCREW'" },
        { "separator": true, "when": "type == 'SCREW'" },
        { "prop": "merge_threshold", "text": "Merge", "leading": "use_merge_vertices", "when": "type == 'SCREW'" },
        { "separator": true, "when": "type == 'SCREW'" },
        { "prop": "use_stretch_u", "with": ["use_stretch_v"], "labels": ["U", "V"], "text": "Stretch UVs", "when": "type == 'SCREW'" },
        { "prop": "branch_smoothing", "when": "type == 'SKIN'" },
        { "prop": "use_x_symmetry", "with": ["use_y_symmetry", "use_z_symmetry"], "labels": ["X", "Y", "Z"], "text": "Symmetry", "when": "type == 'SKIN'" },
        { "prop": "use_smooth_shade", "when": "type == 'SKIN'" },
        { "buttons": [{ "operator": "object.skin_armature_create", "text": "Create Armature" }, { "operator": "mesh.customdata_skin_add", "text": "Add Skin Data" }], "when": "type == 'SKIN'" },
        { "buttons": [{ "operator": "object.skin_loose_mark_clear", "text": "Mark Loose", "props": {"action": "MARK"} }, { "operator": "object.skin_loose_mark_clear", "text": "Clear Loose", "props": {"action": "CLEAR"} }], "when": "type == 'SKIN'" },
        { "operator": "object.skin_root_mark", "text": "Mark Root", "when": "type == 'SKIN'" },
        { "operator": "object.skin_radii_equalize", "text": "Equalize Radii", "when": "type == 'SKIN'" },
        { "prop": "thickness", "text": "Thickness", "when": "type == 'WIREFRAME'" },
        { "prop": "offset", "when": "type == 'WIREFRAME'" },
        { "prop": "use_boundary", "text": "Boundary", "when": "type == 'WIREFRAME'" },
        { "prop": "use_replace", "text": "Replace Original", "when": "type == 'WIREFRAME'" },
        { "prop": "use_even_offset", "text": "Even", "heading": "Thickness", "when": "type == 'WIREFRAME'" },
        { "prop": "use_relative_offset", "text": "Relative", "when": "type == 'WIREFRAME'" },
        { "prop": "crease_weight", "text": "Crease Edges", "slider": true, "leading": "use_crease", "when": "type == 'WIREFRAME'" },
        { "prop": "material_offset", "text": "Material Offset", "when": "type == 'WIREFRAME'" },
        { "prop": "object", "text": "Source", "trailing": [{"prop": "use_object_transform", "icon_on": "ORIENTATION_GLOBAL", "icon_off": "ORIENTATION_GLOBAL"}], "when": "type == 'DATA_TRANSFER'" },
        { "prop": "mix_mode", "when": "type == 'DATA_TRANSFER'" },
        { "prop": "mix_factor", "when": "type == 'DATA_TRANSFER'", "active": "mix_mode not in {'ABOVE_THRESHOLD', 'BELOW_THRESHOLD'}" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'DATA_TRANSFER'" },
        { "operator": "object.datalayout_transfer", "text": "Generate Data Layers", "when": "type == 'DATA_TRANSFER'" },
        { "prop": "iterations", "when": "type == 'LAPLACIANSMOOTH'" },
        { "prop": "use_x", "with": ["use_y", "use_z"], "labels": ["X", "Y", "Z"], "text": "Axis", "when": "type == 'LAPLACIANSMOOTH'" },
        { "prop": "lambda_factor", "when": "type == 'LAPLACIANSMOOTH'" },
        { "prop": "lambda_border", "when": "type == 'LAPLACIANSMOOTH'" },
        { "prop": "use_volume_preserve", "when": "type == 'LAPLACIANSMOOTH'" },
        { "prop": "use_normalized", "when": "type == 'LAPLACIANSMOOTH'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'LAPLACIANSMOOTH'" },
        { "prop": "factor", "text": "Factor", "when": "type == 'CORRECTIVE_SMOOTH'" },
        { "prop": "iterations", "when": "type == 'CORRECTIVE_SMOOTH'" },
        { "prop": "scale", "when": "type == 'CORRECTIVE_SMOOTH'" },
        { "prop": "smooth_type", "when": "type == 'CORRECTIVE_SMOOTH'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'CORRECTIVE_SMOOTH'" },
        { "prop": "use_only_smooth", "when": "type == 'CORRECTIVE_SMOOTH'" },
        { "prop": "use_pin_boundary", "when": "type == 'CORRECTIVE_SMOOTH'" },
        { "prop": "rest_source", "when": "type == 'CORRECTIVE_SMOOTH'" },
        { "operator": "object.correctivesmooth_bind", "text": "Unbind", "when": "type == 'CORRECTIVE_SMOOTH' and rest_source == 'BIND' and is_bind" },
        { "operator": "object.correctivesmooth_bind", "text": "Bind", "when": "type == 'CORRECTIVE_SMOOTH' and rest_source == 'BIND' and not is_bind" },
        { "prop": "target", "when": "type == 'SURFACE_DEFORM'", "active": "not is_bound" },
        { "prop": "falloff", "when": "type == 'SURFACE_DEFORM'", "active": "not is_bound" },
        { "prop": "strength", "when": "type == 'SURFACE_DEFORM'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'SURFACE_DEFORM'" },
        { "prop": "use_sparse_bind", "when": "type == 'SURFACE_DEFORM'", "active": "not is_bound and vertex_group", "enabled": "not is_bound" },
        { "separator": true, "when": "type == 'SURFACE_DEFORM'" },
        { "operator": "object.surfacedeform_bind", "text": "Unbind", "when": "type == 'SURFACE_DEFORM' and is_bound" },
        { "operator": "object.surfacedeform_bind", "text": "Bind", "when": "type == 'SURFACE_DEFORM' and not is_bound", "active": "target" },
        { "prop": "object", "when": "type == 'MESH_DEFORM'", "enabled": "not is_bound" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'MESH_DEFORM'" },
        { "prop": "precision", "when": "type == 'MESH_DEFORM'", "enabled": "not is_bound" },
        { "prop": "use_dynamic_bind", "when": "type == 'MESH_DEFORM'", "enabled": "not is_bound" },
        { "operator": "object.meshdeform_bind", "text": "Unbind", "when": "type == 'MESH_DEFORM' and is_bound" },
        { "operator": "object.meshdeform_bind", "text": "Bind", "when": "type == 'MESH_DEFORM' and not is_bound" },
        { "prop": "split_angle", "text": "Edge Angle", "leading": "use_edge_angle", "when": "type == 'EDGE_SPLIT'" },
        { "prop": "use_edge_sharp", "text": "Sharp Edges", "when": "type == 'EDGE_SPLIT'" },
        { "prop": "quad_method", "when": "type == 'TRIANGULATE'" },
        { "prop": "ngon_method", "when": "type == 'TRIANGULATE'" },
        { "prop": "min_vertices", "when": "type == 'TRIANGULATE'" },
        { "prop": "keep_custom_normals", "when": "type == 'TRIANGULATE'" },
        { "prop": "frame_start", "when": "type == 'BUILD'" },
        { "prop": "frame_duration", "when": "type == 'BUILD'" },
        { "prop": "use_reverse", "when": "type == 'BUILD'" },
        { "prop": "uv_layer", "search": "object.data.uv_layers", "when": "type == 'UV_PROJECT'" },
        { "prop": "aspect_x", "when": "type == 'UV_PROJECT'" },
        { "prop": "aspect_y", "text": "Y", "when": "type == 'UV_PROJECT'" },
        { "prop": "scale_x", "when": "type == 'UV_PROJECT'" },
        { "prop": "scale_y", "text": "Y", "when": "type == 'UV_PROJECT'" },
        { "prop": "projector_count", "text": "Projectors", "when": "type == 'UV_PROJECT'" },
        { "prop": "projectors[0].object", "when": "type == 'UV_PROJECT' and projector_count > 0" },
        { "prop": "projectors[1].object", "when": "type == 'UV_PROJECT' and projector_count > 1" },
        { "prop": "projectors[2].object", "when": "type == 'UV_PROJECT' and projector_count > 2" },
        { "prop": "projectors[3].object", "when": "type == 'UV_PROJECT' and projector_count > 3" },
        { "prop": "projectors[4].object", "when": "type == 'UV_PROJECT' and projector_count > 4" },
        { "prop": "projectors[5].object", "when": "type == 'UV_PROJECT' and projector_count > 5" },
        { "prop": "projectors[6].object", "when": "type == 'UV_PROJECT' and projector_count > 6" },
        { "prop": "projectors[7].object", "when": "type == 'UV_PROJECT' and projector_count > 7" },
        { "prop": "projectors[8].object", "when": "type == 'UV_PROJECT' and projector_count > 8" },
        { "prop": "projectors[9].object", "when": "type == 'UV_PROJECT' and projector_count > 9" },
        { "prop": "uv_layer", "search": "object.data.uv_layers", "when": "type == 'UV_WARP'" },
        { "prop": "center", "when": "type == 'UV_WARP'" },
        { "prop": "axis_u", "text": "Axis U", "when": "type == 'UV_WARP'" },
        { "prop": "axis_v", "text": "V", "when": "type == 'UV_WARP'" },
        { "prop": "object_from", "when": "type == 'UV_WARP'" },
        { "prop": "bone_from", "when": "type == 'UV_WARP' and object_from.type == 'ARMATURE'" },
        { "prop": "object_to", "text": "To", "when": "type == 'UV_WARP'" },
        { "prop": "bone_to", "when": "type == 'UV_WARP' and object_to.type == 'ARMATURE'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'UV_WARP'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "when": "type == 'VERTEX_WEIGHT_EDIT'" },
        { "prop": "default_weight", "slider": true, "when": "type == 'VERTEX_WEIGHT_EDIT'" },
        { "prop": "add_threshold", "text": "Group Add", "slider": true, "leading": "use_add", "when": "type == 'VERTEX_WEIGHT_EDIT'" },
        { "prop": "remove_threshold", "text": "Group Remove", "slider": true, "leading": "use_remove", "when": "type == 'VERTEX_WEIGHT_EDIT'" },
        { "prop": "normalize", "when": "type == 'VERTEX_WEIGHT_EDIT'" },
        { "prop": "vertex_group_a", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_a", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "prop": "vertex_group_b", "text": "B", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_b", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "separator": true, "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "prop": "default_weight_a", "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "prop": "default_weight_b", "text": "B", "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "separator": true, "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "prop": "mix_set", "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "prop": "mix_mode", "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "prop": "normalize", "when": "type == 'VERTEX_WEIGHT_MIX'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "when": "type == 'VERTEX_WEIGHT_PROXIMITY'" },
        { "prop": "target", "when": "type == 'VERTEX_WEIGHT_PROXIMITY'" },
        { "separator": true, "when": "type == 'VERTEX_WEIGHT_PROXIMITY'" },
        { "prop": "proximity_mode", "when": "type == 'VERTEX_WEIGHT_PROXIMITY'" },
        { "prop": "proximity_geometry", "text": "Geometry", "expand": true, "when": "type == 'VERTEX_WEIGHT_PROXIMITY' and proximity_mode == 'GEOMETRY'" },
        { "prop": "min_dist", "when": "type == 'VERTEX_WEIGHT_PROXIMITY'" },
        { "prop": "max_dist", "when": "type == 'VERTEX_WEIGHT_PROXIMITY'" },
        { "prop": "normalize", "when": "type == 'VERTEX_WEIGHT_PROXIMITY'" },
        { "prop": "mode", "expand": true, "text": "-", "when": "type == 'NORMAL_EDIT'" },
        { "prop": "target", "when": "type == 'NORMAL_EDIT'" },
        { "prop": "use_direction_parallel", "when": "type == 'NORMAL_EDIT'", "active": "mode == 'DIRECTIONAL'" },
        { "prop": "geometry_mode", "when": "type == 'OCEAN'" },
        { "prop": "repeat_x", "text": "Repeat X", "when": "type == 'OCEAN' and geometry_mode == 'GENERATE'" },
        { "prop": "repeat_y", "text": "Y", "when": "type == 'OCEAN' and geometry_mode == 'GENERATE'" },
        { "prop": "viewport_resolution", "text": "Resolution Viewport", "when": "type == 'OCEAN'" },
        { "prop": "resolution", "text": "Render", "when": "type == 'OCEAN'" },
        { "prop": "time", "when": "type == 'OCEAN'" },
        { "prop": "depth", "when": "type == 'OCEAN'" },
        { "prop": "size", "when": "type == 'OCEAN'" },
        { "prop": "spatial_size", "when": "type == 'OCEAN'" },
        { "prop": "random_seed", "when": "type == 'OCEAN'" },
        { "prop": "use_normals", "when": "type == 'OCEAN'" },
        { "prop": "object", "when": "type == 'PARTICLE_INSTANCE'" },
        { "prop": "particle_system", "text": "Particle System", "when": "type == 'PARTICLE_INSTANCE' and object" },
        { "prop": "particle_system_index", "text": "Particle System", "when": "type == 'PARTICLE_INSTANCE' and not object" },
        { "separator": true, "when": "type == 'PARTICLE_INSTANCE'" },
        { "prop": "use_normal", "with": ["use_children", "use_size"], "text": "Create Instances", "when": "type == 'PARTICLE_INSTANCE'" },
        { "prop": "show_alive", "with": ["show_dead", "show_unborn"], "text": "Show", "when": "type == 'PARTICLE_INSTANCE'" },
        { "prop": "particle_amount", "text": "Amount", "when": "type == 'PARTICLE_INSTANCE'" },
        { "prop": "particle_offset", "text": "Offset", "when": "type == 'PARTICLE_INSTANCE'" },
        { "separator": true, "when": "type == 'PARTICLE_INSTANCE'" },
        { "prop": "space", "text": "Coordinate Space", "when": "type == 'PARTICLE_INSTANCE'" },
        { "prop": "axis", "expand": true, "when": "type == 'PARTICLE_INSTANCE'" },
        { "prop": "particle_uv", "search": "object.data.uv_layers", "when": "type == 'EXPLODE'" },
        { "prop": "show_alive", "with": ["show_dead", "show_unborn"], "text": "Show", "when": "type == 'EXPLODE'" },
        { "prop": "use_edge_cut", "when": "type == 'EXPLODE'" },
        { "prop": "use_size", "when": "type == 'EXPLODE'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'EXPLODE'" },
        { "prop": "protect", "when": "type == 'EXPLODE'", "active": "vertex_group" },
        { "operator": "object.explode_refresh", "text": "Refresh", "when": "type == 'EXPLODE'" },
        { "prop": "iterations", "when": "type == 'LAPLACIANDEFORM'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'LAPLACIANDEFORM'" },
        { "separator": true, "when": "type == 'LAPLACIANDEFORM'" },
        { "operator": "object.laplaciandeform_bind", "text": "Unbind", "when": "type == 'LAPLACIANDEFORM' and is_bind", "enabled": "vertex_group" },
        { "operator": "object.laplaciandeform_bind", "text": "Bind", "when": "type == 'LAPLACIANDEFORM' and not is_bind", "enabled": "vertex_group" },
        { "prop": "mode", "expand": true, "text": "-", "when": "type == 'MASK'" },
        { "prop": "armature", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'MASK' and mode == 'ARMATURE'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'MASK' and mode == 'VERTEX_GROUP'" },
        { "prop": "use_smooth", "when": "type == 'MASK' and mode == 'VERTEX_GROUP'" },
        { "prop": "threshold", "when": "type == 'MASK'" },
        { "prop": "deform_method", "expand": true, "text": "-", "when": "type == 'SIMPLE_DEFORM'" },
        { "prop": "factor", "when": "type == 'SIMPLE_DEFORM' and deform_method in {'TAPER', 'STRETCH'}" },
        { "prop": "angle", "when": "type == 'SIMPLE_DEFORM' and deform_method not in {'TAPER', 'STRETCH'}" },
        { "prop": "origin", "when": "type == 'SIMPLE_DEFORM'" },
        { "prop": "deform_axis", "expand": true, "when": "type == 'SIMPLE_DEFORM'" },
        { "prop": "cache_format", "when": "type == 'MESH_CACHE'" },
        { "prop": "filepath", "when": "type == 'MESH_CACHE'" },
        { "prop": "factor", "slider": true, "when": "type == 'MESH_CACHE'" },
        { "prop": "deform_mode", "when": "type == 'MESH_CACHE'" },
        { "prop": "interpolation", "when": "type == 'MESH_CACHE'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'MESH_CACHE'" },
        { "id_picker": "cache_file", "text": "-", "open": "cachefile.open", "when": "type == 'MESH_SEQUENCE_CACHE'" },
        { "prop": "cache_file.filepath", "when": "type == 'MESH_SEQUENCE_CACHE' and cache_file" },
        { "prop": "object_path", "search": "cache_file.object_paths", "when": "type == 'MESH_SEQUENCE_CACHE' and cache_file" },
        { "prop": "read_data", "expand": true, "when": "type == 'MESH_SEQUENCE_CACHE' and object.type == 'MESH'" },
        { "prop": "use_vertex_interpolation", "when": "type == 'MESH_SEQUENCE_CACHE' and object.type in {'MESH', 'CURVES'}" },
        { "prop": "object", "when": "type == 'VOLUME_TO_MESH'" },
        { "prop": "grid_name", "when": "type == 'VOLUME_TO_MESH'" },
        { "prop": "resolution_mode", "when": "type == 'VOLUME_TO_MESH'" },
        { "prop": "voxel_amount", "when": "type == 'VOLUME_TO_MESH' and resolution_mode == 'VOXEL_AMOUNT'" },
        { "prop": "voxel_size", "when": "type == 'VOLUME_TO_MESH' and resolution_mode == 'VOXEL_SIZE'" },
        { "prop": "threshold", "when": "type == 'VOLUME_TO_MESH'" },
        { "prop": "adaptivity", "when": "type == 'VOLUME_TO_MESH'" },
        { "prop": "use_smooth_shade", "when": "type == 'VOLUME_TO_MESH'" },
        { "prop": "object", "when": "type == 'MESH_TO_VOLUME'" },
        { "prop": "density", "when": "type == 'MESH_TO_VOLUME'" },
        { "prop": "interior_band_width", "when": "type == 'MESH_TO_VOLUME'" },
        { "prop": "resolution_mode", "when": "type == 'MESH_TO_VOLUME'" },
        { "prop": "voxel_amount", "when": "type == 'MESH_TO_VOLUME' and resolution_mode == 'VOXEL_AMOUNT'" },
        { "prop": "voxel_size", "when": "type == 'MESH_TO_VOLUME' and resolution_mode != 'VOXEL_AMOUNT'" },
        { "id_picker": "texture", "text": "-", "new": "texture.new", "when": "type == 'VOLUME_DISPLACE'" },
        { "prop": "texture_map_mode", "text": "Texture Mapping", "when": "type == 'VOLUME_DISPLACE'" },
        { "prop": "texture_map_object", "text": "Object", "when": "type == 'VOLUME_DISPLACE' and texture_map_mode == 'OBJECT'" },
        { "prop": "strength", "when": "type == 'VOLUME_DISPLACE'" },
        { "prop": "texture_sample_radius", "text": "Sample Radius", "when": "type == 'VOLUME_DISPLACE'" },
        { "prop": "texture_mid_level", "text": "Mid Level", "when": "type == 'VOLUME_DISPLACE'" },
        { "prop": "object_from", "when": "type == 'WARP'" },
        { "prop": "bone_from", "text": "Bone", "when": "type == 'WARP' and object_from.type == 'ARMATURE'" },
        { "prop": "object_to", "when": "type == 'WARP'" },
        { "prop": "bone_to", "text": "Bone", "when": "type == 'WARP' and object_to.type == 'ARMATURE'" },
        { "prop": "use_volume_preserve", "when": "type == 'WARP'" },
        { "prop": "strength", "when": "type == 'WARP'" },
        { "prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "type == 'WARP'" },
        { "operator": "wm.properties_context_change", "text": "Particles Settings", "icon": "PARTICLES", "props": {"context": "PARTICLES"}, "when": "type == 'PARTICLE_SYSTEM'" },
        { "operator": "object.duplicates_make_real", "text": "Make Instances Real", "when": "type == 'PARTICLE_SYSTEM' and object.mode != 'PARTICLE_EDIT' and particle_system.settings.render_type in {'COLLECTION', 'OBJECT'}" },
        { "operator": "object.modifier_convert", "text": "Convert to Mesh", "when": "type == 'PARTICLE_SYSTEM' and object.mode != 'PARTICLE_EDIT' and particle_system.settings.render_type == 'PATH'" },
        { "operator": "wm.properties_context_change", "text": "Physics Settings", "icon": "PHYSICS", "props": {"context": "PHYSICS"}, "when": "type == 'CLOTH'" },
        { "operator": "wm.properties_context_change", "text": "Physics Settings", "icon": "PHYSICS", "props": {"context": "PHYSICS"}, "when": "type == 'SOFT_BODY'" },
        { "operator": "wm.properties_context_change", "text": "Physics Settings", "icon": "PHYSICS", "props": {"context": "PHYSICS"}, "when": "type == 'COLLISION'" },
        { "operator": "wm.properties_context_change", "text": "Physics Settings", "icon": "PHYSICS", "props": {"context": "PHYSICS"}, "when": "type == 'FLUID'" },
        { "operator": "wm.properties_context_change", "text": "Physics Settings", "icon": "PHYSICS", "props": {"context": "PHYSICS"}, "when": "type == 'DYNAMIC_PAINT'" },
        { "operator": "wm.properties_context_change", "text": "Physics Settings", "icon": "PHYSICS", "props": {"context": "PHYSICS"}, "when": "type == 'SURFACE'" },
        { "auto": "", "when": "type not in {'NODES', 'ARRAY', 'BEVEL', 'SOLIDIFY', 'MULTIRES', 'SUBSURF', 'MIRROR', 'BOOLEAN', 'DECIMATE', 'REMESH', 'SHRINKWRAP', 'ARMATURE', 'DISPLACE', 'SMOOTH', 'WELD', 'WEIGHTED_NORMAL', 'HOOK', 'LATTICE', 'CURVE', 'CAST', 'WAVE', 'SCREW', 'SKIN', 'WIREFRAME', 'DATA_TRANSFER', 'LAPLACIANSMOOTH', 'CORRECTIVE_SMOOTH', 'SURFACE_DEFORM', 'MESH_DEFORM', 'EDGE_SPLIT', 'TRIANGULATE', 'BUILD', 'UV_PROJECT', 'UV_WARP', 'VERTEX_WEIGHT_EDIT', 'VERTEX_WEIGHT_MIX', 'VERTEX_WEIGHT_PROXIMITY', 'NORMAL_EDIT', 'OCEAN', 'PARTICLE_INSTANCE', 'EXPLODE', 'LAPLACIANDEFORM', 'MASK', 'SIMPLE_DEFORM', 'MESH_CACHE', 'MESH_SEQUENCE_CACHE', 'VOLUME_TO_MESH', 'MESH_TO_VOLUME', 'VOLUME_DISPLACE', 'WARP', 'PARTICLE_SYSTEM', 'CLOTH', 'SOFT_BODY', 'COLLISION', 'FLUID', 'DYNAMIC_PAINT', 'SURFACE'}" }
      ],
      "children": [
        {
          "id": "SHARIT_PT_multires_subdivide", "state_panel": "MOD_PT_Multires_subdivide", "title": "Subdivision", "when": "type == 'MULTIRES'",
          "rows": [
            { "operator": "object.multires_subdivide", "text": "Subdivide",
              "props": { "mode": "CATMULL_CLARK" }, "enabled": "object.mode != 'EDIT'" },
            { "operator": "object.multires_subdivide", "text": "Simple",
              "props": { "mode": "SIMPLE" }, "enabled": "object.mode != 'EDIT'" },
            { "operator": "object.multires_subdivide", "text": "Linear",
              "props": { "mode": "LINEAR" }, "enabled": "object.mode != 'EDIT'" },
            { "separator": true },
            { "operator": "object.multires_unsubdivide", "text": "Unsubdivide", "enabled": "object.mode != 'EDIT'" },
            { "operator": "object.multires_higher_levels_delete", "text": "Delete Higher", "enabled": "object.mode != 'EDIT'" }
          ]
        },
        {
          "id": "SHARIT_PT_multires_shape", "state_panel": "MOD_PT_Multires_shape", "title": "Shape", "closed": true, "when": "type == 'MULTIRES'",
          "rows": [
            { "operator": "object.multires_reshape", "text": "Reshape", "enabled": "object.mode != 'EDIT'" },
            { "operator": "object.multires_base_apply", "text": "Apply Base",
              "props": { "apply_heuristic": true }, "enabled": "object.mode != 'EDIT'" },
            { "operator": "object.multires_base_apply", "text": "Conform Base",
              "props": { "apply_heuristic": false }, "enabled": "object.mode != 'EDIT'" }
          ]
        },
        {
          "id": "SHARIT_PT_multires_generate", "state_panel": "MOD_PT_Multires_generate", "title": "Generate", "closed": true,
          "when": "type == 'MULTIRES'",
          "rows": [
            { "operator": "object.multires_rebuild_subdiv", "text": "Rebuild Subdivisions",
              "when": "total_levels == 0" },
            { "operator": "object.multires_external_save", "text": "Save External...",
              "when": "not is_external" },
            { "operator": "object.multires_external_pack", "text": "Pack External",
              "when": "is_external" },
            { "prop": "filepath", "when": "is_external" }
          ]
        },
        {
          "id": "SHARIT_PT_multires_advanced", "state_panel": "MOD_PT_Multires_advanced", "title": "Advanced", "closed": true,
          "when": "type == 'MULTIRES'",
          "rows": [
            { "prop": "quality", "active": "total_levels == 0" },
            { "prop": "uv_smooth" },
            { "prop": "boundary_smooth" },
            { "prop": "use_creases", "active": "total_levels == 0" },
            { "prop": "use_custom_normals", "active": "total_levels == 0" }
          ]
        },
        {
          "id": "SHARIT_PT_subsurf_advanced", "open_prop": "open_advanced_panel", "title": "Advanced", "closed": true,
          "when": "type == 'SUBSURF'",
          "rows": [
            { "prop": "use_limit_surface" },
            { "prop": "quality", "active": "use_limit_surface or use_adaptive_subdivision" },
            { "prop": "uv_smooth" },
            { "prop": "boundary_smooth" },
            { "prop": "use_creases" },
            { "prop": "use_custom_normals" }
          ]
        },
        {
          "id": "SHARIT_PT_mirror_data", "state_panel": "MOD_PT_Mirror_data", "title": "Data", "closed": true,
          "when": "type == 'MIRROR'",
          "rows": [
            { "prop": "use_mirror_u", "text": "Mirror U" },
            { "prop": "mirror_offset_u", "text": "U Offset", "slider": true, "active": "use_mirror_u" },
            { "prop": "use_mirror_v", "text": "Mirror V" },
            { "prop": "mirror_offset_v", "text": "V Offset", "slider": true, "active": "use_mirror_v" },
            { "prop": "offset_u", "text": "Offset U", "slider": true },
            { "prop": "offset_v", "text": "Offset V", "slider": true },
            { "prop": "use_mirror_vertex_groups", "text": "Vertex Groups" },
            { "prop": "use_mirror_udim", "text": "Flip UDIM" }
          ]
        },
        {
          "id": "SHARIT_PT_boolean_solver", "state_panel": "MOD_PT_Boolean_solver_options", "title": "Solver Options", "closed": true,
          "when": "type == 'BOOLEAN'",
          "rows": [
            { "prop": "material_mode", "text": "Materials", "when": "solver in {'EXACT', 'MANIFOLD'}" },
            { "prop": "use_self", "when": "solver == 'EXACT' and operand_type == 'OBJECT'" },
            { "prop": "use_hole_tolerant", "when": "solver == 'EXACT'" },
            { "prop": "double_threshold", "when": "solver == 'FLOAT'" }
          ]
        },
        {
          "id": "MOD_PT_Hook_falloff", "title": "Falloff", "closed": true, "when": "type == 'HOOK'",
          "rows": [
            {"prop": "falloff_type", "text": "Type"},
            {"prop": "falloff_radius", "active": "falloff_type != 'NONE'"},
            {"prop": "use_falloff_uniform"},
            {"curve": "falloff_curve", "when": "falloff_type == 'CURVE'"}
          ]
        },
        {
          "id": "MOD_PT_Wave_position", "title": "Start Position", "closed": true, "when": "type == 'WAVE'",
          "rows": [
            {"prop": "start_position_object", "text": "Object"},
            {"prop": "start_position_x", "text": "Start Position X"},
            {"prop": "start_position_y", "text": "Y"}
          ]
        },
        {
          "id": "MOD_PT_Wave_time", "title": "Time", "closed": true, "when": "type == 'WAVE'",
          "rows": [
            {"prop": "time_offset", "text": "Offset"},
            {"prop": "lifetime", "text": "Life"},
            {"prop": "damping_time", "text": "Damping"},
            {"prop": "speed", "slider": true}
          ]
        },
        {
          "id": "MOD_PT_Wave_texture", "title": "Texture", "closed": true, "when": "type == 'WAVE'",
          "rows": [
            {"id_picker": "texture", "text": "-", "new": "texture.new"},
            {"prop": "texture_coords", "text": "Coordinates"},
            {"prop": "texture_coords_object", "text": "Object", "when": "texture_coords == 'OBJECT'"},
            {"prop": "texture_coords_bone", "text": "Bone", "when": "texture_coords == 'OBJECT' and texture_coords_object.type == 'ARMATURE'"},
            {"prop": "uv_layer", "search": "object.data.uv_layers", "when": "texture_coords == 'UV' and object.type == 'MESH'"}
          ]
        },
        {
          "id": "MOD_PT_Screw_normals", "title": "Normals", "closed": true, "when": "type == 'SCREW'",
          "rows": [
            {"prop": "use_smooth_shade"},
            {"prop": "use_normal_calculate"},
            {"prop": "use_normal_flip"}
          ]
        },
        {
          "id": "MOD_PT_Wireframe_vertex_group", "title": "Vertex Group", "closed": true, "when": "type == 'WIREFRAME'",
          "rows": [
            {"prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}]},
            {"prop": "thickness_vertex_group", "text": "Factor", "active": "vertex_group"}
          ]
        },
        {
          "id": "MOD_PT_DataTransfer_vertex", "title": "Vertex Data", "closed": true, "when": "type == 'DATA_TRANSFER'", "header_prop": "use_vert_data",
          "rows": [
            {"prop": "data_types_verts", "expand": true, "text": "-", "active": "use_vert_data"},
            {"prop": "vert_mapping", "text": "Mapping", "active": "use_vert_data"}
          ],
          "children": [
            {
              "id": "MOD_PT_DataTransfer_vertex_vertex_vgroup", "title": "Vertex Groups", "closed": true,
              "rows": [
                {"prop": "layers_vgroup_select_src", "text": "Layer Selection", "active": "'VGROUP_WEIGHTS' in data_types_verts"},
                {"prop": "layers_vgroup_select_dst", "text": "Layer Mapping", "active": "'VGROUP_WEIGHTS' in data_types_verts"}
              ]
            },
            {
              "id": "MOD_PT_DataTransfer_vertex_vert_vcol", "title": "Colors", "closed": true,
              "rows": [
                {"prop": "layers_vcol_vert_select_src", "text": "Layer Selection", "active": "'COLOR_VERTEX' in data_types_verts"},
                {"prop": "layers_vcol_vert_select_dst", "text": "Layer Mapping", "active": "'COLOR_VERTEX' in data_types_verts"}
              ]
            }
          ]
        },
        {
          "id": "MOD_PT_DataTransfer_edge", "title": "Edge Data", "closed": true, "when": "type == 'DATA_TRANSFER'", "header_prop": "use_edge_data",
          "rows": [
            {"prop": "data_types_edges", "expand": true, "text": "-", "active": "use_edge_data"},
            {"prop": "edge_mapping", "text": "Mapping", "active": "use_edge_data"}
          ]
        },
        {
          "id": "MOD_PT_DataTransfer_face_corner", "title": "Face Corner Data", "closed": true, "when": "type == 'DATA_TRANSFER'", "header_prop": "use_loop_data",
          "rows": [
            {"prop": "data_types_loops", "expand": true, "text": "-", "active": "use_loop_data"},
            {"prop": "loop_mapping", "text": "Mapping", "active": "use_loop_data"}
          ],
          "children": [
            {
              "id": "MOD_PT_DataTransfer_face_corner_face_corner_vcol", "title": "Colors", "closed": true,
              "rows": [
                {"prop": "layers_vcol_loop_select_src", "text": "Layer Selection", "active": "'COLOR_CORNER' in data_types_loops"},
                {"prop": "layers_vcol_loop_select_dst", "text": "Layer Mapping", "active": "'COLOR_CORNER' in data_types_loops"}
              ]
            },
            {
              "id": "MOD_PT_DataTransfer_face_corner_face_corner_uv", "title": "UVs", "closed": true,
              "rows": [
                {"prop": "layers_uv_select_src", "text": "Layer Selection", "active": "'UV' in data_types_loops"},
                {"prop": "layers_uv_select_dst", "text": "Layer Mapping", "active": "'UV' in data_types_loops"},
                {"prop": "islands_precision", "active": "'UV' in data_types_loops"}
              ]
            }
          ]
        },
        {
          "id": "MOD_PT_DataTransfer_face", "title": "Face Data", "closed": true, "when": "type == 'DATA_TRANSFER'", "header_prop": "use_poly_data",
          "rows": [
            {"prop": "data_types_polys", "expand": true, "text": "-", "active": "use_poly_data"},
            {"prop": "poly_mapping", "text": "Mapping", "active": "use_poly_data"}
          ]
        },
        {
          "id": "MOD_PT_DataTransfer_advanced", "title": "Topology Mapping", "closed": true, "when": "type == 'DATA_TRANSFER'",
          "rows": [
            {"prop": "max_distance", "text": "Max Distance", "leading": "use_max_distance"},
            {"prop": "ray_radius"}
          ]
        },
        {
          "id": "MOD_PT_Build_randomize", "title": "Randomize", "closed": true, "when": "type == 'BUILD'", "header_prop": "use_random_order",
          "rows": [
            {"prop": "seed", "active": "use_random_order"}
          ]
        },
        {
          "id": "MOD_PT_UVWarp_offset", "title": "Transform", "closed": true, "when": "type == 'UV_WARP'",
          "rows": [
            {"prop": "offset"},
            {"prop": "scale"},
            {"prop": "rotation"}
          ]
        },
        {
          "id": "MOD_PT_VertexWeightEdit_falloff", "title": "Falloff", "closed": true, "when": "type == 'VERTEX_WEIGHT_EDIT'",
          "rows": [
            {"prop": "falloff_type", "text": "Type", "trailing": [{"prop": "invert_falloff", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}]},
            {"curve": "map_curve", "when": "falloff_type == 'CURVE'"}
          ]
        },
        {
          "id": "MOD_PT_VertexWeightEdit_influence", "title": "Influence", "closed": true, "when": "type == 'VERTEX_WEIGHT_EDIT'",
          "rows": [
            {"prop": "mask_constant", "text": "Global Influence:", "slider": true},
            {"prop": "mask_vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_mask_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "not mask_texture"},
            {"id_picker": "mask_texture", "text": "Mask Texture", "new": "texture.new", "when": "not mask_vertex_group"},
            {"prop": "mask_tex_use_channel", "text": "Channel", "when": "not mask_vertex_group and mask_texture"},
            {"prop": "mask_tex_mapping", "when": "not mask_vertex_group and mask_texture"},
            {"prop": "mask_tex_map_object", "text": "Object", "when": "not mask_vertex_group and mask_texture and mask_tex_mapping == 'OBJECT'"},
            {"prop": "mask_tex_uv_layer", "search": "object.data.uv_layers", "when": "not mask_vertex_group and mask_texture and mask_tex_mapping == 'UV' and object.type == 'MESH'"}
          ]
        },
        {
          "id": "MOD_PT_VertexWeightMix_influence", "title": "Influence", "closed": true, "when": "type == 'VERTEX_WEIGHT_MIX'",
          "rows": [
            {"prop": "mask_constant", "text": "Global Influence:", "slider": true},
            {"prop": "mask_vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_mask_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "not mask_texture"},
            {"id_picker": "mask_texture", "text": "Mask Texture", "new": "texture.new", "when": "not mask_vertex_group"},
            {"prop": "mask_tex_use_channel", "text": "Channel", "when": "not mask_vertex_group and mask_texture"},
            {"prop": "mask_tex_mapping", "when": "not mask_vertex_group and mask_texture"},
            {"prop": "mask_tex_map_object", "text": "Object", "when": "not mask_vertex_group and mask_texture and mask_tex_mapping == 'OBJECT'"},
            {"prop": "mask_tex_uv_layer", "search": "object.data.uv_layers", "when": "not mask_vertex_group and mask_texture and mask_tex_mapping == 'UV' and object.type == 'MESH'"}
          ]
        },
        {
          "id": "MOD_PT_VertexWeightProximity_falloff", "title": "Falloff", "closed": true, "when": "type == 'VERTEX_WEIGHT_PROXIMITY'",
          "rows": [
            {"prop": "falloff_type", "text": "Type", "trailing": [{"prop": "invert_falloff", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}]},
            {"curve": "map_curve", "when": "falloff_type == 'CURVE'"}
          ]
        },
        {
          "id": "MOD_PT_VertexWeightProximity_influence", "title": "Influence", "closed": true, "when": "type == 'VERTEX_WEIGHT_PROXIMITY'",
          "rows": [
            {"prop": "mask_constant", "text": "Global Influence:", "slider": true},
            {"prop": "mask_vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_mask_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}], "when": "not mask_texture"},
            {"id_picker": "mask_texture", "text": "Mask Texture", "new": "texture.new", "when": "not mask_vertex_group"},
            {"prop": "mask_tex_use_channel", "text": "Channel", "when": "not mask_vertex_group and mask_texture"},
            {"prop": "mask_tex_mapping", "when": "not mask_vertex_group and mask_texture"},
            {"prop": "mask_tex_map_object", "text": "Object", "when": "not mask_vertex_group and mask_texture and mask_tex_mapping == 'OBJECT'"},
            {"prop": "mask_tex_uv_layer", "search": "object.data.uv_layers", "when": "not mask_vertex_group and mask_texture and mask_tex_mapping == 'UV' and object.type == 'MESH'"}
          ]
        },
        {
          "id": "MOD_PT_NormalEdit_mix", "title": "Mix", "closed": true, "when": "type == 'NORMAL_EDIT'",
          "rows": [
            {"prop": "mix_mode"},
            {"prop": "mix_factor"},
            {"prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}]},
            {"prop": "mix_limit", "trailing": [{"prop": "no_polynors_fix", "icon_on": "LOCKED", "icon_off": "UNLOCKED"}]}
          ]
        },
        {
          "id": "MOD_PT_NormalEdit_offset", "title": "Offset", "closed": true, "when": "type == 'NORMAL_EDIT'",
          "rows": [
            {"prop": "offset", "active": "(mode == 'RADIAL' and not target) or (mode == 'DIRECTIONAL' and use_direction_parallel)"}
          ]
        },
        {
          "id": "MOD_PT_Ocean_waves", "title": "Waves", "closed": true, "when": "type == 'OCEAN'",
          "rows": [
            {"prop": "wave_scale", "text": "Scale"},
            {"prop": "wave_scale_min"},
            {"prop": "choppiness"},
            {"prop": "wind_velocity"},
            {"separator": true},
            {"prop": "wave_alignment", "text": "Alignment", "slider": true},
            {"prop": "wave_direction", "text": "Direction", "active": "wave_alignment > 0"},
            {"prop": "damping", "active": "wave_alignment > 0"}
          ]
        },
        {
          "id": "MOD_PT_Ocean_foam", "title": "Foam", "closed": true, "when": "type == 'OCEAN'", "header_prop": "use_foam",
          "rows": [
            {"prop": "foam_layer_name", "text": "Data Layer", "active": "use_foam"},
            {"prop": "foam_coverage", "text": "Coverage", "active": "use_foam"}
          ],
          "children": [
            {
              "id": "MOD_PT_Ocean_foam_spray", "title": "Spray", "closed": true, "header_prop": "use_spray", "header_active": "use_foam",
              "rows": [
                {"prop": "spray_layer_name", "text": "Data Layer", "active": "use_foam and use_spray"},
                {"prop": "invert_spray", "text": "Invert", "active": "use_foam and use_spray"}
              ]
            }
          ]
        },
        {
          "id": "MOD_PT_Ocean_spectrum", "title": "Spectrum", "closed": true, "when": "type == 'OCEAN'",
          "rows": [
            {"prop": "spectrum"},
            {"prop": "sharpen_peak_jonswap", "slider": true, "when": "spectrum in {'TEXEL_MARSEN_ARSLOE', 'JONSWAP'}"},
            {"prop": "fetch_jonswap", "when": "spectrum in {'TEXEL_MARSEN_ARSLOE', 'JONSWAP'}"}
          ]
        },
        {
          "id": "MOD_PT_Ocean_bake", "title": "Bake", "closed": true, "when": "type == 'OCEAN'",
          "rows": [
            {"operator": "object.ocean_bake", "text": "Delete Bake", "props": {"free": true}, "when": "is_cached"},
            {"operator": "object.ocean_bake", "text": "Bake", "props": {"free": false}, "when": "not is_cached"},
            {"prop": "filepath"},
            {"prop": "frame_start", "text": "Frame Start", "enabled": "not is_cached"},
            {"prop": "frame_end", "text": "End", "enabled": "not is_cached"},
            {"prop": "bake_foam_fade", "active": "use_foam"}
          ]
        },
        {
          "id": "MOD_PT_ParticleInstance_paths", "title": "Create Along Paths", "closed": true, "when": "type == 'PARTICLE_INSTANCE'", "header_prop": "use_path",
          "rows": [
            {"prop": "position", "slider": true, "active": "use_path"},
            {"prop": "random_position", "text": "Random", "slider": true, "active": "use_path"},
            {"prop": "rotation", "slider": true, "active": "use_path"},
            {"prop": "random_rotation", "text": "Random", "slider": true, "active": "use_path"},
            {"prop": "use_preserve_shape", "active": "use_path"}
          ]
        },
        {
          "id": "MOD_PT_ParticleInstance_layers", "title": "Layers", "closed": true, "when": "type == 'PARTICLE_INSTANCE'",
          "rows": [
            {"prop": "index_layer_name", "text": "Index", "search": "object.data.vertex_colors"},
            {"prop": "value_layer_name", "text": "Value", "search": "object.data.vertex_colors"}
          ]
        },
        {
          "id": "MOD_PT_SimpleDeform_restrictions", "title": "Restrictions", "closed": true, "when": "type == 'SIMPLE_DEFORM'",
          "rows": [
            {"prop": "limits", "slider": true},
            {"prop": "lock_y", "with": ["lock_z"], "labels": ["Y", "Z"], "text": "Lock", "when": "deform_method in {'TAPER', 'STRETCH', 'TWIST'} and deform_axis == 'X'"},
            {"prop": "lock_x", "with": ["lock_z"], "labels": ["X", "Z"], "text": "Lock", "when": "deform_method in {'TAPER', 'STRETCH', 'TWIST'} and deform_axis == 'Y'"},
            {"prop": "lock_x", "with": ["lock_y"], "labels": ["X", "Y"], "text": "Lock", "when": "deform_method in {'TAPER', 'STRETCH', 'TWIST'} and deform_axis == 'Z'"},
            {"prop": "vertex_group", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}]}
          ]
        },
        {
          "id": "MOD_PT_MeshCache_time_remapping", "title": "Time Remapping", "closed": true, "when": "type == 'MESH_CACHE'",
          "rows": [
            {"prop": "time_mode", "expand": true, "text": "-"},
            {"prop": "play_mode", "expand": true},
            {"prop": "frame_start", "when": "play_mode == 'SCENE'"},
            {"prop": "frame_scale", "when": "play_mode == 'SCENE'"},
            {"prop": "eval_frame", "when": "play_mode == 'CUSTOM' and time_mode == 'FRAME'"},
            {"prop": "eval_time", "when": "play_mode == 'CUSTOM' and time_mode == 'TIME'"},
            {"prop": "eval_factor", "when": "play_mode == 'CUSTOM' and time_mode == 'FACTOR'"}
          ]
        },
        {
          "id": "MOD_PT_MeshCache_axis_mapping", "title": "Axis Mapping", "closed": true, "when": "type == 'MESH_CACHE'",
          "rows": [
            {"prop": "forward_axis"},
            {"prop": "up_axis"},
            {"prop": "flip_axis", "text": "Flip Axis"}
          ]
        },
        {
          "id": "MOD_PT_MeshSequenceCache_time", "title": "Time", "closed": true, "when": "type == 'MESH_SEQUENCE_CACHE'",
          "rows": [
            {"prop": "cache_file.is_sequence", "when": "cache_file"},
            {"prop": "cache_file.frame", "text": "Override Frame", "leading": "cache_file.override_frame", "when": "cache_file"},
            {"prop": "cache_file.frame_offset", "when": "cache_file", "active": "not cache_file.is_sequence"}
          ]
        },
        {
          "id": "MOD_PT_MeshSequenceCache_velocity", "title": "Velocity", "closed": true, "when": "type == 'MESH_SEQUENCE_CACHE'",
          "rows": [
            {"prop": "cache_file.velocity_name", "when": "cache_file"},
            {"prop": "cache_file.velocity_unit", "when": "cache_file"},
            {"prop": "velocity_scale"}
          ]
        },
        {
          "id": "MOD_PT_MeshSequenceCache_override_layers", "title": "Override Layers", "closed": true, "when": "type == 'MESH_SEQUENCE_CACHE'",
          "rows": [
            {"list": "cache_file.layers", "text": "-", "toggles": [{"prop": "hide_layer", "icon_on": "HIDE_ON", "icon_off": "HIDE_OFF", "name": "Hide Layer"}], "when": "cache_file", "active": "cache_file.active_index"}
          ]
        },
        {
          "id": "MOD_PT_Warp_falloff", "title": "Falloff", "closed": true, "when": "type == 'WARP'",
          "rows": [
            {"prop": "falloff_type"},
            {"prop": "falloff_radius", "when": "falloff_type != 'NONE'"},
            {"curve": "falloff_curve", "when": "falloff_type == 'CURVE'"}
          ]
        },
        {
          "id": "MOD_PT_Warp_texture", "title": "Texture", "closed": true, "when": "type == 'WARP'",
          "rows": [
            {"id_picker": "texture", "text": "-", "new": "texture.new"},
            {"prop": "texture_coords", "text": "Coordinates"},
            {"prop": "texture_coords_object", "text": "Object", "when": "texture_coords == 'OBJECT'"},
            {"prop": "texture_coords_bone", "text": "Bone", "when": "texture_coords == 'OBJECT' and texture_coords_object.type == 'ARMATURE'"},
            {"prop": "uv_layer", "search": "object.data.uv_layers", "when": "texture_coords == 'UV' and object.type == 'MESH'"}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** The Object Constraints tab (`properties_constraint.py`): Add Object Constraint (the
 * operator's own menu of types), then a card per constraint with Blender's header (the
 * "constraint" header: fold, icon, name, Enabled, its menu, delete, reorder) and its settings:
 * the type's own (laid out automatically: target, a picker of its bones or vertex groups, ...),
 * the spaces where Blender's panel shows them (`space_template`), the influence and Disable and
 * Keep Transform (`draw_influence`). */
static const char *const k_properties_constraints = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "SHARIT_PT_constraint_add", "hide_header": true,
      "rows": [
        { "operator": "object.constraint_add", "text": "Add Object Constraint", "icon": "ADD" }
      ]
    },
    {
      "id": "SHARIT_PT_constraint", "title": "Constraint",
      "each": "constraints", "each_context": "constraint", "header": "constraint",
      "rows": [
        { "auto": "" },
        { "prop": "target_space", "text": "Target",
          "when": "type in {'COPY_LOCATION', 'COPY_ROTATION', 'COPY_SCALE', 'COPY_TRANSFORMS', 'LIMIT_DISTANCE', 'FLOOR', 'TRACK_TO', 'TRANSFORM', 'ACTION'}" },
        { "prop": "owner_space", "text": "Owner",
          "when": "type in {'COPY_LOCATION', 'COPY_ROTATION', 'COPY_SCALE', 'COPY_TRANSFORMS', 'LIMIT_DISTANCE', 'FLOOR', 'TRACK_TO', 'TRANSFORM', 'LIMIT_LOCATION', 'LIMIT_ROTATION', 'LIMIT_SCALE', 'MAINTAIN_VOLUME'}" },
        { "prop": "space_object",
          "when": "type in {'COPY_LOCATION', 'COPY_ROTATION', 'COPY_SCALE', 'COPY_TRANSFORMS', 'LIMIT_DISTANCE', 'FLOOR', 'TRACK_TO', 'TRANSFORM', 'ACTION', 'LIMIT_LOCATION', 'LIMIT_ROTATION', 'LIMIT_SCALE', 'MAINTAIN_VOLUME'} and (target_space == 'CUSTOM' or owner_space == 'CUSTOM')" },
        { "prop": "space_subtarget", "text": "Bone",
          "when": "type in {'COPY_LOCATION', 'COPY_ROTATION', 'COPY_SCALE', 'COPY_TRANSFORMS', 'LIMIT_DISTANCE', 'FLOOR', 'TRACK_TO', 'TRANSFORM', 'ACTION', 'LIMIT_LOCATION', 'LIMIT_ROTATION', 'LIMIT_SCALE', 'MAINTAIN_VOLUME'} and (target_space == 'CUSTOM' or owner_space == 'CUSTOM') and space_object.type == 'ARMATURE'" },
        { "prop": "space_subtarget", "text": "Vertex Group",
          "when": "type in {'COPY_LOCATION', 'COPY_ROTATION', 'COPY_SCALE', 'COPY_TRANSFORMS', 'LIMIT_DISTANCE', 'FLOOR', 'TRACK_TO', 'TRANSFORM', 'ACTION', 'LIMIT_LOCATION', 'LIMIT_ROTATION', 'LIMIT_SCALE', 'MAINTAIN_VOLUME'} and (target_space == 'CUSTOM' or owner_space == 'CUSTOM') and space_object.type in {'MESH', 'LATTICE'}" },
        { "separator": true },
        { "prop": "influence", "slider": true },
        { "operator": "constraint.disable_keep_transform", "text": "Disable and Keep Transform",
          "icon": "CANCEL", "when": "type not in {'IK', 'SPLINE_IK'}" }
      ]
    }
  ]
}
)JSON";

/** The Data tab of a mesh (`properties_data_mesh.py`), native: the mesh, then its lists as
 * Blender's list panels draw them (Vertex Groups, Shape Keys, UV Maps, Color Attributes,
 * Attributes: the kit's list with Blender's buttons beside it: add, remove, the specials menu, move
 * up and down; a tap makes an item active, a double tap renames it, a drag moves it, the row
 * toggles as Blender's columns), each with the rows Blender draws under it (the Edit Mode
 * assign/select row of Vertex Groups, the active shape key's value, range, vertex group and
 * Relative To), then Texture Space, Remesh, Geometry Data, Animation, Custom Properties. Other
 * object types keep Blender's own Data tab. */
static const char *const k_properties_data_mesh = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "DATA_PT_context_mesh", "hide_header": true,
      "rows": [ { "id_picker": "data", "text": "-" } ]
    },
    {
      "id": "DATA_PT_vertex_groups", "title": "Vertex Groups",
      "rows": [
        { "list": "vertex_groups", "text": "Vertex Groups", "active": "vertex_groups.active_index", "icon": "GROUP_VERTEX",
          "toggles": [ { "prop": "lock_weight", "icon_on": "LOCKED", "icon_off": "UNLOCKED",
                         "name": "Lock" } ],
          "add": "object.vertex_group_add",
          "remove": "object.vertex_group_remove", "remove_props": { "all": false, "all_unlocked": false },
          "menu": "MESH_MT_vertex_group_context_menu",
          "move": "object.vertex_group_move", "move_prop": "direction" },
        { "operator": "object.vertex_group_assign", "text": "Assign", "when": "vertex_groups and (mode == 'EDIT' or (mode == 'WEIGHT_PAINT' and data.use_paint_mask_vertex))" },
        { "operator": "object.vertex_group_remove_from", "text": "Remove", "when": "vertex_groups and (mode == 'EDIT' or (mode == 'WEIGHT_PAINT' and data.use_paint_mask_vertex))" },
        { "operator": "object.vertex_group_select", "text": "Select", "when": "vertex_groups and (mode == 'EDIT' or (mode == 'WEIGHT_PAINT' and data.use_paint_mask_vertex))" },
        { "operator": "object.vertex_group_deselect", "text": "Deselect", "when": "vertex_groups and (mode == 'EDIT' or (mode == 'WEIGHT_PAINT' and data.use_paint_mask_vertex))" },
        { "prop": "scene.tool_settings.vertex_group_weight", "text": "Weight", "when": "vertex_groups and (mode == 'EDIT' or (mode == 'WEIGHT_PAINT' and data.use_paint_mask_vertex))" },
        { "prop": "scene.tool_settings.use_auto_normalize", "text": "Auto Normalize", "when": "vertex_groups and (mode == 'EDIT' or (mode == 'WEIGHT_PAINT' and data.use_paint_mask_vertex))" }
      ]
    },
    {
      "id": "DATA_PT_shape_keys", "title": "Shape Keys",
      "rows": [
        { "list": "data.shape_keys.key_blocks", "text": "Shape Keys", "active": "active_shape_key_index",
          "icon": "SHAPEKEY_DATA", "detail": ["value"], "detail_from": 1,
          "detail_when": "id_data.use_relative", "detail_else": ["frame"],
          "inactive_when": "mute",
          "toggles": [ { "prop": "mute", "icon_on": "CHECKBOX_DEHLT", "icon_off": "CHECKBOX_HLT",
                         "name": "Mute" },
                       { "prop": "lock_shape", "icon_on": "LOCKED", "icon_off": "UNLOCKED",
                         "name": "Lock" } ],
          "add": "object.shape_key_add", "add_props": { "from_mix": false },
          "remove": "object.shape_key_remove", "remove_props": { "all": false },
          "menu": "MESH_MT_shape_key_context_menu",
          "move": "object.shape_key_move", "move_prop": "type" },
        { "prop": "add_rest_position_attribute" },
        { "prop": "data.shape_keys.use_relative", "when": "active_shape_key",
          "enabled": "mode != 'EDIT'" },
        { "prop": "show_only_shape_key", "when": "active_shape_key",
          "active": "mode != 'EDIT' or use_shape_key_edit_mode" },
        { "prop": "use_shape_key_edit_mode", "when": "active_shape_key" },
        { "operator": "object.shape_key_clear", "icon": "X",
          "when": "active_shape_key and data.shape_keys.use_relative" },
        { "operator": "object.shape_key_retime", "icon": "RECOVER_LAST", "when": "active_shape_key and not data.shape_keys.use_relative" },
        { "prop": "active_shape_key.value", "when": "active_shape_key and data.shape_keys.use_relative and active_shape_key_index != 0", "active": "(mode != 'EDIT' or use_shape_key_edit_mode) and not show_only_shape_key" },
        { "prop": "active_shape_key.slider_min", "text": "Range Min", "when": "active_shape_key and data.shape_keys.use_relative and active_shape_key_index != 0", "active": "(mode != 'EDIT' or use_shape_key_edit_mode) and not show_only_shape_key" },
        { "prop": "active_shape_key.slider_max", "text": "Max", "when": "active_shape_key and data.shape_keys.use_relative and active_shape_key_index != 0", "active": "(mode != 'EDIT' or use_shape_key_edit_mode) and not show_only_shape_key" },
        { "prop": "active_shape_key.vertex_group", "text": "Vertex Group",
          "search": "object.vertex_groups", "when": "active_shape_key and data.shape_keys.use_relative and active_shape_key_index != 0" },
        { "prop": "active_shape_key.relative_key", "text": "Relative To",
          "search": "id_data.key_blocks", "when": "active_shape_key and data.shape_keys.use_relative and active_shape_key_index != 0" },
        { "prop": "active_shape_key.interpolation", "when": "active_shape_key and not data.shape_keys.use_relative" },
        { "prop": "data.shape_keys.eval_time", "when": "active_shape_key and not data.shape_keys.use_relative", "active": "(mode != 'EDIT' or use_shape_key_edit_mode) and not show_only_shape_key" }
      ]
    },
    {
      "id": "DATA_PT_uv_texture", "title": "UV Maps", "closed": true,
      "rows": [
        { "list": "data.uv_layers", "text": "UV Maps", "active": "data.uv_layers.active_index", "icon": "GROUP_UVS",
          "rows": 2,
          "toggles": [ { "prop": "active_render", "icon_on": "RESTRICT_RENDER_OFF",
                         "icon_off": "RESTRICT_RENDER_ON", "name": "Active Render" } ],
          "add": "mesh.uv_texture_add", "remove": "mesh.uv_texture_remove" }
      ]
    },
    {
      "id": "DATA_PT_vertex_colors", "title": "Color Attributes", "closed": true,
      "rows": [
        { "list": "data.color_attributes", "text": "Color Attributes", "active": "data.color_attributes.active_color_index",
          "icon": "GROUP_VCOL", "rows": 3, "detail": ["domain", "data_type"],
          "item_when": "domain in {'POINT', 'CORNER'} and data_type in {'FLOAT_COLOR', 'BYTE_COLOR'} and not is_internal",
          "index_toggle": { "prop": "data.color_attributes.render_color_index",
                            "icon_on": "RESTRICT_RENDER_OFF", "icon_off": "RESTRICT_RENDER_ON",
                            "name": "Render" },
          "index_toggle_op": "geometry.color_attribute_render_set",
          "add": "geometry.color_attribute_add", "remove": "geometry.color_attribute_remove",
          "menu": "MESH_MT_color_attribute_context_menu" }
      ]
    },
    {
      "id": "DATA_PT_mesh_attributes", "title": "Attributes", "closed": true,
      "rows": [
        { "list": "data.attributes", "text": "Attributes", "active": "data.attributes.active_index", "rows": 3,
          "detail": ["domain", "data_type"], "item_when": "not is_internal",
          "add": "geometry.attribute_add", "remove": "geometry.attribute_remove",
          "menu": "MESH_MT_attribute_context_menu" }
      ]
    },
    {
      "id": "DATA_PT_texture_space", "title": "Texture Space", "closed": true,
      "rows": [
        { "prop": "data.texture_mesh" },
        { "separator": true },
        { "prop": "data.use_auto_texspace" },
        { "prop": "data.texspace_location", "text": "Location" },
        { "prop": "data.texspace_size", "text": "Size" }
      ]
    },
    {
      "id": "DATA_PT_remesh", "title": "Remesh", "closed": true,
      "rows": [
        { "prop": "data.remesh_mode", "text": "Mode", "expand": true },
        { "prop": "data.remesh_voxel_size", "when": "data.remesh_mode == 'VOXEL'" },
        { "prop": "data.remesh_voxel_adaptivity", "when": "data.remesh_mode == 'VOXEL'" },
        { "prop": "data.use_remesh_fix_poles", "when": "data.remesh_mode == 'VOXEL'" },
        { "prop": "data.use_remesh_preserve_volume", "text": "Volume", "heading": "Preserve",
          "when": "data.remesh_mode == 'VOXEL'" },
        { "prop": "data.use_remesh_preserve_attributes", "text": "Attributes",
          "when": "data.remesh_mode == 'VOXEL'" },
        { "operator": "object.voxel_remesh", "text": "Voxel Remesh",
          "when": "data.remesh_mode == 'VOXEL'" },
        { "operator": "object.quadriflow_remesh", "text": "QuadriFlow Remesh",
          "when": "data.remesh_mode != 'VOXEL'" }
      ]
    },
    {
      "id": "DATA_PT_customdata", "title": "Geometry Data", "closed": true,
      "rows": [
        { "operator": "mesh.customdata_mask_clear", "icon": "X" },
        { "operator": "mesh.customdata_face_sets_clear", "icon": "X" },
        { "operator": "mesh.customdata_skin_clear", "icon": "X" },
        { "operator": "mesh.reorder_vertices_spatial" },
        { "operator": "mesh.customdata_custom_splitnormals_clear", "icon": "X",
          "when": "data.has_custom_normals" },
        { "operator": "mesh.customdata_custom_splitnormals_add", "icon": "ADD",
          "when": "not data.has_custom_normals" }
      ]
    },
    {
      "id": "DATA_PT_mesh_animation", "title": "Animation", "closed": true,
      "rows": [
        { "prop": "data.animation_data.action", "text": "Action", "when": "data.animation_data" },
        { "prop": "data.animation_data.action_slot", "text": "Slot",
          "when": "data.animation_data and data.animation_data.action" },
        { "label": "No animation yet: insert a keyframe to make an Action.",
          "when": "not data.animation_data" }
      ]
    },
    {
      "id": "DATA_PT_custom_props_mesh", "title": "Custom Properties", "closed": true,
      "data": "object.data",
      "rows": [
        { "operator": "wm.properties_add", "text": "New", "icon": "ADD",
          "props": { "data_path": "object.data" } },
        { "auto": "custom" }
      ]
    }
  ]
}
)JSON";

/** The Material tab (`properties_material.py`), native: the object's material slots as Blender's
 * list (add, remove, the specials menu, move; a tap makes a slot active), the slot's material
 * (a picker with Blender's New: a new material, or a copy of the one shown), Assign / Select /
 * Deselect in Edit Mode; then, for EEVEE, the material's Surface, Volume and Displacement as its
 * node view (the shader linked to the output and its inputs, in the node's own panels), Settings
 * (Surface, Volume), Viewport Display, Line Art and Custom Properties. Grease Pencil objects keep
 * Blender's own tab. */
static const char *const k_properties_material = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "EEVEE_MATERIAL_PT_context_material", "hide_header": true,
      "rows": [
        { "list": "material_slots", "text": "Material Slots", "active": "active_material_index",
          "icon": "MATERIAL",
          "toggles": [ { "prop": "link", "enum_on": "OBJECT", "enum_off": "DATA",
                         "icon_on": "OBJECT_DATAMODE", "icon_off": "MESH_DATA",
                         "name": "Link: Object or Data" } ],
          "add": "object.material_slot_add", "remove": "object.material_slot_remove",
          "menu": "MATERIAL_MT_context_menu",
          "move": "object.material_slot_move", "move_prop": "direction" },
        { "id_picker": "active_material", "text": "-", "new": "material.new" },
        { "operator": "object.material_slot_assign", "text": "Assign", "when": "mode == 'EDIT'" },
        { "operator": "object.material_slot_select", "text": "Select",
          "when": "mode == 'EDIT' and type != 'FONT'" },
        { "operator": "object.material_slot_deselect", "text": "Deselect",
          "when": "mode == 'EDIT' and type != 'FONT'" }
      ]
    },
    {
      "id": "EEVEE_MATERIAL_PT_surface", "title": "Surface", "data": "object.active_material",
      "when": "engine == 'BLENDER_EEVEE'",
      "rows": [ { "auto": "node_view:Surface" } ]
    },
    {
      "id": "EEVEE_MATERIAL_PT_volume", "title": "Volume", "closed": true,
      "data": "object.active_material", "when": "engine == 'BLENDER_EEVEE'",
      "rows": [ { "auto": "node_view:Volume" } ]
    },
    {
      "id": "EEVEE_MATERIAL_PT_displacement", "title": "Displacement", "closed": true,
      "data": "object.active_material", "when": "engine == 'BLENDER_EEVEE'",
      "rows": [ { "auto": "node_view:Displacement" } ]
    },
    {
      "id": "EEVEE_MATERIAL_PT_settings", "title": "Settings", "data": "object.active_material",
      "when": "engine == 'BLENDER_EEVEE'",
      "rows": [ { "prop": "pass_index" } ],
      "children": [
        {
          "id": "EEVEE_MATERIAL_PT_settings_surface", "title": "Surface",
          "rows": [
            { "prop": "use_backface_culling", "text": "Camera", "heading": "Backface Culling" },
            { "prop": "use_backface_culling_shadow", "text": "Shadow" },
            { "prop": "use_backface_culling_lightprobe_volume", "text": "Light Probe Volume" },
            { "prop": "displacement_method", "text": "Displacement" },
            { "prop": "max_vertex_displacement", "text": "Max Distance" },
            { "label": "Unsupported displacement method", "icon": "STATUS_ERROR",
              "when": "displacement_method == 'DISPLACEMENT'" },
            { "prop": "use_transparent_shadow" },
            { "prop": "surface_render_method", "text": "Render Method" },
            { "prop": "use_transparency_overlap", "text": "Transparency Overlap",
              "when": "surface_render_method == 'BLENDED'" },
            { "prop": "use_raytrace_refraction", "text": "Raytraced Transmission",
              "when": "surface_render_method == 'DITHERED'" },
            { "prop": "thickness_mode", "text": "Thickness" },
            { "prop": "use_thickness_from_shadow", "text": "From Shadow",
              "when": "surface_render_method == 'DITHERED'" }
          ]
        },
        {
          "id": "EEVEE_MATERIAL_PT_settings_volume", "title": "Volume",
          "rows": [ { "prop": "volume_intersection_method", "text": "Intersection" } ]
        }
      ]
    },
    {
      "id": "MATERIAL_PT_viewport", "title": "Viewport Display", "closed": true,
      "data": "object.active_material",
      "rows": [
        { "prop": "diffuse_color", "text": "Color" },
        { "prop": "metallic" },
        { "prop": "roughness" }
      ]
    },
    {
      "id": "MATERIAL_PT_lineart", "title": "Line Art", "closed": true,
      "data": "object.active_material.lineart",
      "rows": [
        { "prop": "use_material_mask", "text": "Material Mask" },
        { "prop": "use_material_mask_bits", "text": "Masks", "active": "use_material_mask" },
        { "prop": "mat_occlusion", "text": "Levels", "heading": "Custom Occlusion" },
        { "prop": "use_intersection_priority_override", "text": "Intersection Priority" },
        { "prop": "intersection_priority", "text": "Priority",
          "active": "use_intersection_priority_override" }
      ]
    },
    {
      "id": "MATERIAL_PT_custom_props", "title": "Custom Properties", "closed": true,
      "data": "object.active_material",
      "rows": [
        { "operator": "wm.properties_add", "text": "New", "icon": "ADD",
          "props": { "data_path": "object.active_material" } },
        { "auto": "custom" }
      ]
    }
  ]
}
)JSON";

/** The Tool tab in Sculpt Mode with a brush tool (Blender's 3D View sidebar panels of category
 * "Tool" for the sculpt contexts, as `buttons_main_region_layout` draws them in Properties, from
 * `space_view3d_toolbar.py` and `properties_paint_common.py`), native: the active tool, the brush
 * asset (Blender's brush popover and specials menu), Brush Settings with its sub-panels (Color
 * Picker, Color Palette, Advanced with Auto-Masking, Texture, Stroke with Stabilize Stroke, Shape
 * with the falloff preset and curve, Cursor), Dyntopo (its header runs Blender's toggle),
 * Remesh, Symmetry, Options with Gravity, Workspace; unified settings (size, strength, color) as
 * the brush's switch picks them, pressure toggles and their curves; greyed as Blender has them.
 * Other tools and modes keep Blender's own Tool tab. */
static const char *const k_properties_tool_sculpt = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.sculpt",
      "rows": [
        {"label": "Mask", "tool_icon": true, "when": "brush.sculpt_brush_type == 'MASK'"},
        {"label": "Draw Face Sets", "tool_icon": true, "when": "brush.sculpt_brush_type == 'DRAW_FACE_SETS'"},
        {"label": "Paint", "tool_icon": true, "when": "brush.sculpt_brush_type == 'PAINT'"},
        {"label": "Density", "tool_icon": true, "when": "brush.sculpt_brush_type == 'SIMPLIFY'"},
        {"label": "Multires Displacement Eraser", "tool_icon": true, "when": "brush.sculpt_brush_type == 'DISPLACEMENT_ERASER'"},
        {"label": "Multires Displacement Smear", "tool_icon": true, "when": "brush.sculpt_brush_type == 'DISPLACEMENT_SMEAR'"},
        {"label": "Brush", "tool_icon": true, "when": "brush.sculpt_brush_type not in {'MASK', 'DRAW_FACE_SETS', 'PAINT', 'SIMPLIFY', 'DISPLACEMENT_ERASER', 'DISPLACEMENT_SMEAR'}"},
        {"separator": true}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.sculpt", "when": "object.mode == 'SCULPT'",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_sculpt"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_settings", "title": "Brush Settings", "closed": false, "data": "scene.tool_settings.sculpt.brush", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt.brush",
      "rows": [
        {"prop": "size", "text": "Size", "slider": true, "when": "not use_unified_size and use_locked_size != 'SCENE' and not sculpt_capabilities.has_size_pressure", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "size", "text": "Size", "slider": true, "when": "not use_unified_size and use_locked_size != 'SCENE' and sculpt_capabilities.has_size_pressure", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "unprojected_size", "text": "Size", "slider": true, "when": "not use_unified_size and use_locked_size == 'SCENE' and not sculpt_capabilities.has_size_pressure", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "unprojected_size", "text": "Size", "slider": true, "when": "not use_unified_size and use_locked_size == 'SCENE' and sculpt_capabilities.has_size_pressure", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.size", "text": "Size", "slider": true, "when": "use_unified_size and scene.tool_settings.sculpt.unified_paint_settings.use_locked_size != 'SCENE' and not sculpt_capabilities.has_size_pressure", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.size", "text": "Size", "slider": true, "when": "use_unified_size and scene.tool_settings.sculpt.unified_paint_settings.use_locked_size != 'SCENE' and sculpt_capabilities.has_size_pressure", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.unprojected_size", "text": "Size", "slider": true, "when": "use_unified_size and scene.tool_settings.sculpt.unified_paint_settings.use_locked_size == 'SCENE' and not sculpt_capabilities.has_size_pressure", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.unprojected_size", "text": "Size", "slider": true, "when": "use_unified_size and scene.tool_settings.sculpt.unified_paint_settings.use_locked_size == 'SCENE' and sculpt_capabilities.has_size_pressure", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_size", "when": "sculpt_capabilities.has_size_pressure and scene.tool_settings.sculpt.show_size_curve", "active": "use_pressure_size"},
        {"prop": "use_locked_size", "expand": true, "when": "not use_unified_size"},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.use_locked_size", "expand": true, "when": "use_unified_size"},
        {"separator": true},
        {"prop": "strength", "slider": true, "when": "not use_unified_strength and not sculpt_capabilities.has_strength_pressure", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "strength", "slider": true, "when": "not use_unified_strength and sculpt_capabilities.has_strength_pressure", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.strength", "slider": true, "when": "use_unified_strength and not sculpt_capabilities.has_strength_pressure", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.strength", "slider": true, "when": "use_unified_strength and sculpt_capabilities.has_strength_pressure", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_strength", "when": "sculpt_capabilities.has_strength_pressure and scene.tool_settings.sculpt.show_strength_curve", "active": "use_pressure_strength"},
        {"separator": true},
        {"prop": "direction", "expand": true, "when": "sculpt_capabilities.has_direction"},
        {"prop": "normal_radius_factor", "slider": true, "when": "sculpt_capabilities.has_normal_radius"},
        {"prop": "tilt_strength_factor", "slider": true, "when": "sculpt_capabilities.has_tilt"},
        {"prop": "auto_smooth_factor", "slider": true, "when": "sculpt_capabilities.has_auto_smooth and not sculpt_capabilities.has_auto_smooth_pressure"},
        {"prop": "auto_smooth_factor", "slider": true, "when": "sculpt_capabilities.has_auto_smooth and sculpt_capabilities.has_auto_smooth_pressure", "trailing": [{"prop": "use_smooth_pressure", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_auto_smooth_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_auto_smooth", "when": "sculpt_capabilities.has_auto_smooth and sculpt_capabilities.has_auto_smooth_pressure and scene.tool_settings.sculpt.show_auto_smooth_curve", "active": "use_smooth_pressure"},
        {"prop": "topology_rake_factor", "slider": true, "when": "sculpt_capabilities.has_topology_rake and object.use_dynamic_topology_sculpting"},
        {"prop": "normal_weight", "slider": true, "when": "sculpt_capabilities.has_normal_weight"},
        {"prop": "crease_pinch_factor", "text": "Pinch", "slider": true, "when": "sculpt_capabilities.has_pinch_factor and sculpt_brush_type not in {'BLOB', 'SNAKE_HOOK'}"},
        {"prop": "crease_pinch_factor", "text": "Magnify", "slider": true, "when": "sculpt_capabilities.has_pinch_factor and sculpt_brush_type in {'BLOB', 'SNAKE_HOOK'}"},
        {"prop": "rake_factor", "slider": true, "when": "sculpt_capabilities.has_rake_factor"},
        {"separator": true, "when": "sculpt_capabilities.has_plane_offset"},
        {"prop": "plane_offset", "slider": true, "when": "sculpt_capabilities.has_plane_offset", "trailing": [{"prop": "use_offset_pressure", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "plane_trim", "text": "Plane Trim", "leading": "use_plane_trim", "slider": true, "when": "sculpt_capabilities.has_plane_offset and sculpt_brush_type != 'PLANE'"},
        {"separator": true, "when": "sculpt_capabilities.has_plane_offset"},
        {"prop": "height", "text": "Height", "slider": true, "when": "sculpt_capabilities.has_height"},
        {"prop": "plane_height", "text": "Height", "slider": true, "when": "sculpt_capabilities.has_plane_height"},
        {"prop": "plane_depth", "text": "Depth", "slider": true, "when": "sculpt_capabilities.has_plane_depth"},
        {"separator": true, "when": "sculpt_capabilities.has_persistence"},
        {"prop": "use_persistent", "when": "sculpt_capabilities.has_persistence", "enabled": "not object.use_dynamic_topology_sculpting"},
        {"operator": "sculpt.set_persistent_base", "when": "sculpt_capabilities.has_persistence", "enabled": "not object.use_dynamic_topology_sculpting"},
        {"separator": true, "when": "sculpt_capabilities.has_persistence"},
        {"prop": "color", "text": "-", "when": "sculpt_capabilities.has_color and not use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.color", "text": "-", "when": "sculpt_capabilities.has_color and use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "secondary_color", "text": "-", "when": "sculpt_capabilities.has_color and not use_unified_color"},
        {"prop": "scene.tool_settings.sculpt.unified_paint_settings.secondary_color", "text": "-", "when": "sculpt_capabilities.has_color and use_unified_color"},
        {"operator": "paint.brush_colors_flip", "icon": "FILE_REFRESH", "when": "sculpt_capabilities.has_color"},
        {"prop": "blend", "text": "Blend Mode", "when": "sculpt_capabilities.has_color"},
        {"separator": true, "when": "sculpt_brush_type == 'ELASTIC_DEFORM'"},
        {"prop": "elastic_deform_type", "when": "sculpt_brush_type == 'ELASTIC_DEFORM'"},
        {"prop": "elastic_deform_volume_preservation", "slider": true, "when": "sculpt_brush_type == 'ELASTIC_DEFORM'"},
        {"separator": true, "when": "sculpt_brush_type == 'ELASTIC_DEFORM'"},
        {"separator": true, "when": "sculpt_brush_type == 'SNAKE_HOOK'"},
        {"prop": "snake_hook_deform_type", "when": "sculpt_brush_type == 'SNAKE_HOOK'"},
        {"separator": true, "when": "sculpt_brush_type == 'SNAKE_HOOK'"},
        {"separator": true, "when": "sculpt_brush_type == 'POSE'"},
        {"prop": "deform_target", "when": "sculpt_brush_type == 'POSE'"},
        {"separator": true, "when": "sculpt_brush_type == 'POSE'"},
        {"prop": "pose_deform_type", "when": "sculpt_brush_type == 'POSE'"},
        {"prop": "pose_origin_type", "when": "sculpt_brush_type == 'POSE'"},
        {"prop": "pose_offset", "when": "sculpt_brush_type == 'POSE'"},
        {"prop": "pose_smooth_iterations", "when": "sculpt_brush_type == 'POSE'"},
        {"prop": "pose_ik_segments", "when": "sculpt_brush_type == 'POSE' and pose_deform_type == 'ROTATE_TWIST' and pose_origin_type in {'TOPOLOGY', 'FACE_SETS'}"},
        {"prop": "use_pose_lock_rotation", "when": "sculpt_brush_type == 'POSE' and pose_deform_type == 'SCALE_TRANSLATE'"},
        {"prop": "use_pose_ik_anchored", "when": "sculpt_brush_type == 'POSE'"},
        {"prop": "use_connected_only", "when": "sculpt_brush_type == 'POSE'"},
        {"prop": "disconnected_distance_max", "when": "sculpt_brush_type == 'POSE'"},
        {"separator": true, "when": "sculpt_brush_type == 'POSE'"},
        {"separator": true, "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "cloth_simulation_area_type", "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "cloth_sim_limit", "when": "sculpt_brush_type == 'CLOTH' and cloth_simulation_area_type != 'GLOBAL'"},
        {"prop": "cloth_sim_falloff", "when": "sculpt_brush_type == 'CLOTH' and cloth_simulation_area_type != 'GLOBAL'"},
        {"prop": "use_cloth_pin_simulation_boundary", "when": "sculpt_brush_type == 'CLOTH' and cloth_simulation_area_type == 'LOCAL'"},
        {"separator": true, "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "cloth_deform_type", "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "cloth_force_falloff_type", "when": "sculpt_brush_type == 'CLOTH'"},
        {"separator": true, "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "cloth_mass", "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "cloth_damping", "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "cloth_constraint_softbody_strength", "when": "sculpt_brush_type == 'CLOTH'"},
        {"separator": true, "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "use_cloth_collision", "when": "sculpt_brush_type == 'CLOTH'"},
        {"separator": true, "when": "sculpt_brush_type == 'CLOTH'"},
        {"prop": "area_radius_factor", "when": "sculpt_brush_type == 'PLANE'", "trailing": [{"prop": "use_pressure_area_radius", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"separator": true, "when": "sculpt_brush_type == 'PLANE'"},
        {"prop": "plane_inversion_mode", "when": "sculpt_brush_type == 'PLANE'"},
        {"separator": true, "when": "sculpt_brush_type == 'PLANE'"},
        {"prop": "stabilize_normal", "when": "sculpt_brush_type == 'PLANE'"},
        {"prop": "stabilize_plane", "when": "sculpt_brush_type == 'PLANE'"},
        {"prop": "use_grab_active_vertex", "when": "sculpt_brush_type == 'GRAB'"},
        {"prop": "use_grab_silhouette", "when": "sculpt_brush_type == 'GRAB'"},
        {"separator": true, "when": "sculpt_brush_type == 'SCENE_PROJECT'"},
        {"prop": "project_ray_direction_type", "when": "sculpt_brush_type == 'SCENE_PROJECT'"},
        {"prop": "minimum_distance", "when": "sculpt_brush_type == 'SCENE_PROJECT'"},
        {"prop": "use_bidirectional", "when": "sculpt_brush_type == 'SCENE_PROJECT'"},
        {"prop": "flow", "when": "sculpt_brush_type == 'PAINT'", "trailing": [{"prop": "invert_flow_pressure", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}, {"prop": "use_flow_pressure", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "wet_mix", "when": "sculpt_brush_type == 'PAINT'", "trailing": [{"prop": "invert_wet_mix_pressure", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}, {"prop": "use_wet_mix_pressure", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "wet_persistence", "when": "sculpt_brush_type == 'PAINT'", "trailing": [{"prop": "invert_wet_persistence_pressure", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}, {"prop": "use_wet_persistence_pressure", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "wet_paint_radius_factor", "when": "sculpt_brush_type == 'PAINT'"},
        {"prop": "density", "when": "sculpt_brush_type == 'PAINT'", "trailing": [{"prop": "invert_density_pressure", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT"}, {"prop": "use_density_pressure", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "smear_deform_type", "when": "sculpt_brush_type == 'SMEAR'"},
        {"prop": "deform_target", "when": "sculpt_brush_type == 'BOUNDARY'"},
        {"separator": true, "when": "sculpt_brush_type == 'BOUNDARY'"},
        {"prop": "boundary_deform_type", "when": "sculpt_brush_type == 'BOUNDARY'"},
        {"prop": "boundary_falloff_type", "when": "sculpt_brush_type == 'BOUNDARY'"},
        {"prop": "boundary_offset", "when": "sculpt_brush_type == 'BOUNDARY'"},
        {"prop": "slide_deform_type", "when": "sculpt_brush_type == 'TOPOLOGY'"},
        {"prop": "multiplane_scrape_angle", "when": "sculpt_brush_type == 'MULTIPLANE_SCRAPE'"},
        {"prop": "use_multiplane_scrape_dynamic", "when": "sculpt_brush_type == 'MULTIPLANE_SCRAPE'"},
        {"prop": "show_multiplane_scrape_planes_preview", "when": "sculpt_brush_type == 'MULTIPLANE_SCRAPE'"},
        {"prop": "smooth_deform_type", "when": "sculpt_brush_type == 'SMOOTH'"},
        {"prop": "surface_smooth_shape_preservation", "when": "sculpt_brush_type == 'SMOOTH' and smooth_deform_type == 'SURFACE'"},
        {"prop": "surface_smooth_current_vertex", "when": "sculpt_brush_type == 'SMOOTH' and smooth_deform_type == 'SURFACE'"},
        {"prop": "surface_smooth_iterations", "when": "sculpt_brush_type == 'SMOOTH' and smooth_deform_type == 'SURFACE'"},
        {"prop": "smear_deform_type", "when": "sculpt_brush_type == 'DISPLACEMENT_SMEAR'"},
        {"prop": "mask_tool", "expand": true, "when": "sculpt_brush_type == 'MASK'"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_brush_color", "title": "Color Picker", "closed": false, "when": "scene.tool_settings.sculpt.brush.sculpt_capabilities.has_color",
          "rows": [
            {"prop": "color_type", "expand": true, "text": "-"},
            {"prop": "color", "text": "-", "wheel": true, "when": "color_type == 'COLOR' and not use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "scene.tool_settings.sculpt.unified_paint_settings.color", "text": "-", "wheel": true, "when": "color_type == 'COLOR' and use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "secondary_color", "text": "-", "when": "color_type == 'COLOR' and not use_unified_color"},
            {"prop": "scene.tool_settings.sculpt.unified_paint_settings.secondary_color", "text": "-", "when": "color_type == 'COLOR' and use_unified_color"},
            {"operator": "paint.brush_colors_flip", "icon": "FILE_REFRESH", "when": "color_type == 'COLOR'"},
            {"ramp": "gradient", "text": "-", "when": "color_type == 'GRADIENT'"},
            {"prop": "secondary_color", "text": "Background Color", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and not use_unified_color"},
            {"prop": "scene.tool_settings.sculpt.unified_paint_settings.secondary_color", "text": "Background Color", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and use_unified_color"},
            {"prop": "gradient_stroke_mode", "text": "Gradient Mapping", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW'"},
            {"prop": "grad_spacing", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and gradient_stroke_mode in {'SPACING_REPEAT', 'SPACING_CLAMP'}"}
          ],
          "children": [
            {
              "id": "color_jitter_panel", "title": "Randomize Color", "closed": true, "when": "scene.tool_settings.sculpt.brush.color_type == 'COLOR' and not scene.tool_settings.sculpt.brush.use_unified_color", "header_prop": "use_color_jitter",
              "rows": [
                {"prop": "hue_jitter", "text": "Hue", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_hue", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_hue", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "saturation_jitter", "text": "Saturation", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_sat", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_sat", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "value_jitter", "text": "Value", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_val", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_val", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]}
              ]
            },
            {
              "id": "color_jitter_panel_unified", "title": "Randomize Color", "closed": true, "data": "scene.tool_settings.sculpt.unified_paint_settings", "when": "scene.tool_settings.sculpt.brush.color_type == 'COLOR' and scene.tool_settings.sculpt.brush.use_unified_color", "header_prop": "use_color_jitter",
              "rows": [
                {"prop": "hue_jitter", "text": "Hue", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_hue", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_hue", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "saturation_jitter", "text": "Saturation", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_sat", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_sat", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "value_jitter", "text": "Value", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_val", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_val", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_swatches", "title": "Color Palette", "closed": true, "data": "scene.tool_settings.sculpt", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt.brush and scene.tool_settings.sculpt.brush.sculpt_capabilities.has_color",
          "rows": [
            {"id_picker": "palette", "text": "-", "new": "palette.new"},
            {"palette": "palette", "when": "palette"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_settings_advanced", "title": "Advanced", "closed": true, "when": "object.mode == 'SCULPT'",
          "rows": [
            {"prop": "sculpt_brush_type"},
            {"prop": "use_accumulate", "when": "sculpt_capabilities.has_accumulate"},
            {"prop": "use_frontface", "text": "Front Faces Only"},
            {"prop": "sculpt_plane", "when": "sculpt_capabilities.has_sculpt_plane"},
            {"prop": "use_original_normal", "text": "Normal", "heading": "Original", "when": "sculpt_capabilities.has_sculpt_plane and sculpt_brush_type != 'PLANE'"},
            {"prop": "use_original_plane", "text": "Plane", "when": "sculpt_capabilities.has_sculpt_plane and sculpt_brush_type != 'PLANE'"}
          ],
          "children": [
            {
              "id": "auto_masking_panel", "title": "Auto-Masking", "closed": true, "data": "scene.tool_settings.sculpt.brush.mesh_automasking_settings",
              "rows": [
                {"prop": "use_automasking_topology", "text": "Topology"},
                {"prop": "use_automasking_face_sets", "text": "Face Sets"},
                {"separator": true},
                {"prop": "use_automasking_boundary_edges", "text": "Mesh Boundary"},
                {"operator": "sculpt.mask_from_boundary", "text": "Create Mask", "props": {"settings_source": "BRUSH", "boundary_mode": "MESH"}, "when": "use_automasking_boundary_edges"},
                {"prop": "use_automasking_boundary_face_sets", "text": "Face Sets Boundary"},
                {"operator": "sculpt.mask_from_boundary", "text": "Create Mask", "props": {"settings_source": "BRUSH", "boundary_mode": "FACE_SETS"}, "when": "use_automasking_boundary_face_sets"},
                {"prop": "boundary_edges_propagation_steps", "when": "use_automasking_boundary_edges or use_automasking_boundary_face_sets"},
                {"separator": true},
                {"prop": "use_automasking_cavity", "text": "Cavity"},
                {"operator": "sculpt.mask_from_cavity", "text": "Create Mask", "props": {"settings_source": "BRUSH"}, "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"prop": "use_automasking_cavity_inverted", "text": "Cavity (inverted)"},
                {"prop": "cavity_factor", "text": "Factor", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"prop": "cavity_blur_steps", "text": "Blur", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"prop": "use_automasking_custom_cavity_curve", "text": "Custom Curve", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"curve": "cavity_curve", "when": "(use_automasking_cavity or use_automasking_cavity_inverted) and use_automasking_custom_cavity_curve"},
                {"separator": true},
                {"prop": "use_automasking_view_normal", "text": "View Normal"},
                {"prop": "use_automasking_view_occlusion", "text": "Occlusion", "when": "use_automasking_view_normal"},
                {"prop": "view_normal_limit", "text": "Limit", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
                {"prop": "view_normal_falloff", "text": "Falloff", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
                {"prop": "use_automasking_start_normal", "text": "Area Normal"},
                {"prop": "start_normal_limit", "text": "Limit", "when": "use_automasking_start_normal"},
                {"prop": "start_normal_falloff", "text": "Falloff", "when": "use_automasking_start_normal"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_texture", "title": "Texture", "closed": true, "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt.brush",
          "rows": [
            {"id_picker": "texture_slot.texture", "text": "-", "new": "texture.new"},
            {"prop": "texture_slot.map_mode", "text": "Mapping"},
            {"separator": true},
            {"operator": "brush.stencil_fit_image_aspect", "props": {"mask": false}, "when": "texture_slot.map_mode == 'STENCIL' and texture and texture.type == 'IMAGE'"},
            {"operator": "brush.stencil_reset_transform", "props": {"mask": false}, "when": "texture_slot.map_mode == 'STENCIL'"},
            {"prop": "texture_slot.angle", "text": "Angle", "when": "texture_slot.has_texture_angle"},
            {"prop": "texture_slot.use_rake", "text": "Rake", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source"},
            {"prop": "texture_slot.use_random", "text": "Random", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source and brush_capabilities.has_random_texture_angle and texture_slot.has_random_texture_angle and sculpt_capabilities.has_random_texture_angle"},
            {"prop": "texture_slot.random_angle", "text": "Random Angle", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source and brush_capabilities.has_random_texture_angle and texture_slot.has_random_texture_angle and sculpt_capabilities.has_random_texture_angle and texture_slot.use_random"},
            {"prop": "texture_slot.offset"},
            {"prop": "texture_slot.scale"},
            {"prop": "texture_sample_bias", "text": "Sample Bias", "slider": true},
            {"prop": "use_color_as_displacement", "text": "Vector Displacement", "when": "sculpt_brush_type == 'DRAW'", "active": "texture_slot.map_mode == 'AREA_PLANE'"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_stroke", "title": "Stroke", "closed": true, "when": "object.mode == 'SCULPT'",
          "rows": [
            {"prop": "stroke_method"},
            {"separator": true},
            {"prop": "use_edge_to_edge", "text": "Edge to Edge", "when": "stroke_method == 'ANCHORED'"},
            {"prop": "rate", "text": "Rate", "slider": true, "when": "stroke_method == 'AIRBRUSH'"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method == 'SPACE'", "trailing": [{"prop": "use_pressure_spacing", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_spacing_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_spacing", "when": "stroke_method == 'SPACE' and scene.tool_settings.sculpt.show_spacing_curve", "active": "use_pressure_spacing"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method in {'LINE', 'CURVE'}"},
            {"prop": "use_scene_spacing", "text": "Spacing Distance", "expand": true},
            {"prop": "use_space_attenuation", "when": "image_paint_capabilities.has_space_attenuation or sculpt_capabilities.has_space_attenuation"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"id_picker": "paint_curve", "text": "-", "new": "paintcurve.new", "when": "stroke_method == 'CURVE'"},
            {"operator": "paintcurve.draw", "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_ratio", "text": "Dash Ratio", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_samples", "text": "Dash Length", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"separator": true, "when": "sculpt_capabilities.has_jitter"},
            {"prop": "jitter", "slider": true, "when": "sculpt_capabilities.has_jitter and jitter_unit == 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"prop": "jitter_absolute", "when": "sculpt_capabilities.has_jitter and jitter_unit != 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_jitter", "when": "sculpt_capabilities.has_jitter and scene.tool_settings.sculpt.show_jitter_curve", "active": "use_pressure_jitter"},
            {"prop": "jitter_unit", "expand": true, "when": "sculpt_capabilities.has_jitter"},
            {"separator": true},
            {"prop": "input_samples", "slider": true, "when": "not use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "scene.tool_settings.sculpt.unified_paint_settings.input_samples", "slider": true, "when": "use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_tools_brush_stroke_smooth_stroke", "title": "Stabilize Stroke", "closed": true, "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt.brush.brush_capabilities.has_smooth_stroke", "header_prop": "use_smooth_stroke",
              "rows": [
                {"prop": "smooth_stroke_radius", "text": "Radius", "slider": true, "active": "use_smooth_stroke"},
                {"prop": "smooth_stroke_factor", "text": "Factor", "slider": true, "active": "use_smooth_stroke"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_shape", "title": "Shape", "closed": true, "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt.brush and scene.tool_settings.sculpt.brush.curve_distance_falloff",
          "rows": [
            {"prop": "hardness", "slider": true, "when": "sculpt_capabilities.has_hardness and not sculpt_capabilities.has_hardness_pressure"},
            {"prop": "hardness", "slider": true, "when": "sculpt_capabilities.has_hardness and sculpt_capabilities.has_hardness_pressure", "trailing": [{"prop": "use_hardness_pressure", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.sculpt.show_hardness_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_hardness", "when": "sculpt_capabilities.has_hardness and sculpt_capabilities.has_hardness_pressure and scene.tool_settings.sculpt.show_hardness_curve", "active": "use_hardness_pressure"},
            {"separator": true, "when": "sculpt_capabilities.has_hardness"},
            {"prop": "tip_roundness", "when": "sculpt_capabilities.has_tip_roundness"},
            {"prop": "tip_scale_x", "when": "sculpt_capabilities.has_tip_roundness"},
            {"separator": true, "when": "sculpt_capabilities.has_tip_roundness"},
            {"prop": "curve_distance_falloff_preset", "text": "-"},
            {"curve": "curve_distance_falloff", "when": "curve_distance_falloff_preset == 'CUSTOM'"},
            {"separator": true, "when": "sculpt_brush_type != 'POSE'"},
            {"prop": "falloff_shape", "expand": true, "when": "sculpt_brush_type != 'POSE'"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_display", "title": "Cursor", "closed": true, "when": "object.mode == 'SCULPT'", "header_prop": "scene.tool_settings.sculpt.show_brush",
          "rows": [
            {"prop": "cursor_color_add", "text": "Cursor Color", "active": "scene.tool_settings.sculpt.show_brush"},
            {"prop": "cursor_color_subtract", "text": "Inverse Color", "when": "sculpt_capabilities.has_secondary_color", "active": "scene.tool_settings.sculpt.show_brush"},
            {"separator": true},
            {"prop": "cursor_overlay_alpha", "text": "Falloff Opacity", "active": "scene.tool_settings.sculpt.show_brush", "trailing": [{"prop": "use_cursor_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_cursor_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]},
            {"prop": "texture_overlay_alpha", "text": "Texture Opacity", "when": "texture_slot.map_mode != 'STENCIL'", "active": "brush_capabilities.has_overlay and scene.tool_settings.sculpt.show_brush", "trailing": [{"prop": "use_primary_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_primary_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]},
            {"prop": "texture_overlay_alpha", "text": "Texture Opacity", "when": "texture_slot.map_mode == 'STENCIL'", "active": "brush_capabilities.has_overlay and scene.tool_settings.sculpt.show_brush", "trailing": [{"prop": "use_primary_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}]}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_sculpt_dyntopo", "title": "Dyntopo", "closed": true, "data": "scene.tool_settings.sculpt", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt", "header_prop": "object.use_dynamic_topology_sculpting", "header_operator": "sculpt.dynamic_topology_toggle",
      "rows": [
        {"prop": "constant_detail_resolution", "when": "detail_type_method in {'CONSTANT', 'MANUAL'}", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"operator": "sculpt.sample_detail_size", "icon": "EYEDROPPER", "props": {"mode": "DYNTOPO"}, "when": "detail_type_method in {'CONSTANT', 'MANUAL'}", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"prop": "detail_percent", "when": "detail_type_method == 'BRUSH'", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"prop": "detail_size", "when": "detail_type_method not in {'CONSTANT', 'MANUAL', 'BRUSH'}", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"prop": "detail_refine_method", "text": "Refine Method", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"prop": "detail_type_method", "text": "Detailing", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"operator": "sculpt.detail_flood_fill", "when": "detail_type_method in {'CONSTANT', 'MANUAL'}", "active": "object.use_dynamic_topology_sculpting"}
      ]
    },
    {
      "id": "VIEW3D_PT_sculpt_voxel_remesh", "title": "Remesh", "closed": true, "data": "object.data", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
      "rows": [
        {"prop": "remesh_voxel_size"},
        {"operator": "sculpt.sample_detail_size", "icon": "EYEDROPPER", "props": {"mode": "VOXEL"}},
        {"prop": "remesh_voxel_adaptivity"},
        {"prop": "use_remesh_fix_poles"},
        {"prop": "use_remesh_preserve_volume", "text": "Volume", "heading": "Preserve"},
        {"prop": "use_remesh_preserve_attributes", "text": "Attributes"},
        {"operator": "object.voxel_remesh", "text": "Remesh"}
      ]
    },
    {
      "id": "VIEW3D_PT_sculpt_symmetry", "title": "Symmetry", "closed": true, "data": "scene.tool_settings.sculpt", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
      "rows": [
        {"prop": "object.data.use_mirror_x", "with": ["object.data.use_mirror_y", "object.data.use_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"},
        {"prop": "lock_x", "with": ["lock_y", "lock_z"], "labels": ["X", "Y", "Z"], "text": "Lock"},
        {"prop": "tile_x", "with": ["tile_y", "tile_z"], "labels": ["X", "Y", "Z"], "text": "Tiling"},
        {"prop": "use_symmetry_feather", "text": "Feather"},
        {"prop": "object.data.radial_symmetry", "text": "Radial"},
        {"prop": "tile_offset", "text": "Tile Offset"},
        {"separator": true},
        {"label": "Symmetrize"},
        {"prop": "symmetrize_direction"},
        {"operator": "sculpt.symmetrize"}
      ]
    },
    {
      "id": "VIEW3D_PT_sculpt_options", "title": "Options", "closed": true, "data": "scene.tool_settings.sculpt", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
      "rows": [
        {"prop": "scene.tool_settings.use_transform_data_pivot", "text": "Pivot", "heading": "Transform Only"},
        {"separator": true},
        {"prop": "show_low_resolution", "heading": "Display"},
        {"prop": "use_sculpt_delay_updates"},
        {"prop": "use_deform_only"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_sculpt_options_gravity", "title": "Gravity", "closed": false, "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
          "rows": [
            {"prop": "gravity", "text": "Factor", "slider": true, "active": "brush.sculpt_capabilities.has_gravity"},
            {"prop": "gravity_object", "active": "brush.sculpt_capabilities.has_gravity"}
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main", "title": "Workspace", "closed": true, "data": "workspace",
      "rows": [
        {"prop": "use_pin_scene"},
        {"prop": "object_mode", "text": "Mode"},
        {"prop": "sequencer_scene"},
        {"prop": "use_scene_time_sync"}
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons", "title": "Filter Add-ons", "closed": false, "header_prop": "use_filter_by_owner",
          "rows": [

          ]
        },
        {
          "id": "WORKSPACE_PT_custom_props", "title": "Custom Properties", "closed": true, "when": "workspace",
          "rows": [
            {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "workspace"}},
            {"auto": "custom"}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** The Tool tab in the mesh paint modes (Vertex Paint, Weight Paint, Texture Paint) with a brush
 * tool, native, as for Sculpt Mode above (`space_view3d_toolbar.py`, `properties_paint_common.py`
 * for each mode's contexts): the active tool, the brush asset, Brush Settings with the mode's
 * sub-panels (colour, palette, Advanced with Auto-Masking, Texture, Texture Mask, Clone, Stroke,
 * Shape with the falloff curve, Cursor), Symmetry, Options, Workspace; Blender's polls and greyed
 * states. Texture Slots, Masking and Cavity are the 3D View header's popovers, not Tool-tab
 * panels. */
static const char *const k_properties_tool_vertex_paint = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.vertex_paint",
      "rows": [
        {"label": "Blur", "tool_icon": true, "when": "brush.vertex_brush_type == 'BLUR'"},
        {"label": "Average", "tool_icon": true, "when": "brush.vertex_brush_type == 'AVERAGE'"},
        {"label": "Smear", "tool_icon": true, "when": "brush.vertex_brush_type == 'SMEAR'"},
        {"label": "Brush", "tool_icon": true, "when": "brush.vertex_brush_type not in {'BLUR', 'AVERAGE', 'SMEAR'}"},
        {"separator": true}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.vertex_paint", "when": "object.mode == 'VERTEX_PAINT'",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_vertex_paint"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_settings", "title": "Brush Settings", "closed": false, "data": "scene.tool_settings.vertex_paint.brush", "when": "object.mode == 'VERTEX_PAINT' and scene.tool_settings.vertex_paint.brush",
      "rows": [
        {"prop": "blend", "text": "Blend"},
        {"separator": true},
        {"prop": "size", "text": "Size", "slider": true, "when": "not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.vertex_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.vertex_paint.unified_paint_settings.size", "text": "Size", "slider": true, "when": "use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.vertex_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_size", "when": "scene.tool_settings.vertex_paint.show_size_curve", "active": "use_pressure_size"},
        {"prop": "strength", "slider": true, "when": "not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.vertex_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.vertex_paint.unified_paint_settings.strength", "slider": true, "when": "use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.vertex_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_strength", "when": "scene.tool_settings.vertex_paint.show_strength_curve", "active": "use_pressure_strength"},
        {"separator": true}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_brush_color", "title": "Color Picker", "closed": false, "when": "scene.tool_settings.vertex_paint.brush.vertex_paint_capabilities.has_color",
          "rows": [
            {"prop": "color", "text": "-", "wheel": true, "when": "color_type == 'COLOR' and not use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "scene.tool_settings.vertex_paint.unified_paint_settings.color", "text": "-", "wheel": true, "when": "color_type == 'COLOR' and use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "secondary_color", "text": "-", "when": "color_type == 'COLOR' and not use_unified_color"},
            {"prop": "scene.tool_settings.vertex_paint.unified_paint_settings.secondary_color", "text": "-", "when": "color_type == 'COLOR' and use_unified_color"},
            {"operator": "paint.brush_colors_flip", "icon": "FILE_REFRESH", "when": "color_type == 'COLOR'"},
            {"ramp": "gradient", "text": "-", "when": "color_type == 'GRADIENT'"},
            {"prop": "secondary_color", "text": "Background Color", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and not use_unified_color"},
            {"prop": "scene.tool_settings.vertex_paint.unified_paint_settings.secondary_color", "text": "Background Color", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and use_unified_color"},
            {"prop": "gradient_stroke_mode", "text": "Gradient Mapping", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW'"},
            {"prop": "grad_spacing", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and gradient_stroke_mode in {'SPACING_REPEAT', 'SPACING_CLAMP'}"}
          ],
          "children": [
            {
              "id": "color_jitter_panel", "title": "Randomize Color", "closed": true, "when": "scene.tool_settings.vertex_paint.brush.color_type == 'COLOR' and not scene.tool_settings.vertex_paint.brush.use_unified_color", "header_prop": "use_color_jitter",
              "rows": [
                {"prop": "hue_jitter", "text": "Hue", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_hue", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_hue", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "saturation_jitter", "text": "Saturation", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_sat", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_sat", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "value_jitter", "text": "Value", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_val", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_val", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]}
              ]
            },
            {
              "id": "color_jitter_panel_unified", "title": "Randomize Color", "closed": true, "data": "scene.tool_settings.vertex_paint.unified_paint_settings", "when": "scene.tool_settings.vertex_paint.brush.color_type == 'COLOR' and scene.tool_settings.vertex_paint.brush.use_unified_color", "header_prop": "use_color_jitter",
              "rows": [
                {"prop": "hue_jitter", "text": "Hue", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_hue", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_hue", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "saturation_jitter", "text": "Saturation", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_sat", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_sat", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "value_jitter", "text": "Value", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_val", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_val", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_swatches", "title": "Color Palette", "closed": true, "data": "scene.tool_settings.vertex_paint", "when": "object.mode == 'VERTEX_PAINT' and scene.tool_settings.vertex_paint.brush and scene.tool_settings.vertex_paint.brush.vertex_paint_capabilities.has_color",
          "rows": [
            {"id_picker": "palette", "text": "-", "new": "palette.new"},
            {"palette": "palette", "when": "palette"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_settings_advanced", "title": "Advanced", "closed": true, "when": "object.mode == 'VERTEX_PAINT'",
          "rows": [
            {"prop": "vertex_brush_type"},
            {"prop": "use_alpha"},
            {"prop": "use_accumulate", "when": "vertex_brush_type != 'SMEAR'"},
            {"prop": "use_frontface", "text": "Front Faces Only"}
          ],
          "children": [
            {
              "id": "auto_masking_panel", "title": "Auto-Masking", "closed": true, "data": "scene.tool_settings.vertex_paint.brush.mesh_automasking_settings",
              "rows": [
                {"prop": "use_automasking_topology", "text": "Topology"},
                {"separator": true},
                {"prop": "use_automasking_boundary_edges", "text": "Mesh Boundary"},
                {"prop": "boundary_edges_propagation_steps", "when": "use_automasking_boundary_edges or use_automasking_boundary_face_sets"},
                {"separator": true},
                {"prop": "use_automasking_cavity", "text": "Cavity"},
                {"prop": "use_automasking_cavity_inverted", "text": "Cavity (inverted)"},
                {"prop": "cavity_factor", "text": "Factor", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"prop": "cavity_blur_steps", "text": "Blur", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"prop": "use_automasking_custom_cavity_curve", "text": "Custom Curve", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"curve": "cavity_curve", "when": "(use_automasking_cavity or use_automasking_cavity_inverted) and use_automasking_custom_cavity_curve"},
                {"separator": true},
                {"prop": "use_automasking_view_normal", "text": "View Normal"},
                {"prop": "use_automasking_view_occlusion", "text": "Occlusion", "when": "use_automasking_view_normal"},
                {"prop": "view_normal_limit", "text": "Limit", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
                {"prop": "view_normal_falloff", "text": "Falloff", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
                {"prop": "use_automasking_start_normal", "text": "Area Normal"},
                {"prop": "start_normal_limit", "text": "Limit", "when": "use_automasking_start_normal"},
                {"prop": "start_normal_falloff", "text": "Falloff", "when": "use_automasking_start_normal"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_texture", "title": "Texture", "closed": true, "when": "object.mode == 'VERTEX_PAINT' and scene.tool_settings.vertex_paint.brush",
          "rows": [
            {"id_picker": "texture_slot.texture", "text": "-", "new": "texture.new"},
            {"prop": "texture_slot.map_mode", "text": "Mapping"},
            {"separator": true},
            {"operator": "brush.stencil_fit_image_aspect", "props": {"mask": false}, "when": "texture_slot.map_mode == 'STENCIL' and texture and texture.type == 'IMAGE'"},
            {"operator": "brush.stencil_reset_transform", "props": {"mask": false}, "when": "texture_slot.map_mode == 'STENCIL'"},
            {"prop": "texture_slot.angle", "text": "Angle", "when": "texture_slot.has_texture_angle"},
            {"prop": "texture_slot.use_rake", "text": "Rake", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source"},
            {"prop": "texture_slot.use_random", "text": "Random", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source and brush_capabilities.has_random_texture_angle and texture_slot.has_random_texture_angle"},
            {"prop": "texture_slot.random_angle", "text": "Random Angle", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source and brush_capabilities.has_random_texture_angle and texture_slot.has_random_texture_angle and texture_slot.use_random"},
            {"prop": "texture_slot.offset"},
            {"prop": "texture_slot.scale"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_stroke", "title": "Stroke", "closed": true, "when": "object.mode == 'VERTEX_PAINT'",
          "rows": [
            {"prop": "stroke_method"},
            {"separator": true},
            {"prop": "use_edge_to_edge", "text": "Edge to Edge", "when": "stroke_method == 'ANCHORED'"},
            {"prop": "rate", "text": "Rate", "slider": true, "when": "stroke_method == 'AIRBRUSH'"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method == 'SPACE'", "trailing": [{"prop": "use_pressure_spacing", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.vertex_paint.show_spacing_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_spacing", "when": "stroke_method == 'SPACE' and scene.tool_settings.vertex_paint.show_spacing_curve", "active": "use_pressure_spacing"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method in {'LINE', 'CURVE'}"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"id_picker": "paint_curve", "text": "-", "new": "paintcurve.new", "when": "stroke_method == 'CURVE'"},
            {"operator": "paintcurve.draw", "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_ratio", "text": "Dash Ratio", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_samples", "text": "Dash Length", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"separator": true},
            {"prop": "jitter", "slider": true, "when": "jitter_unit == 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.vertex_paint.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"prop": "jitter_absolute", "when": "jitter_unit != 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.vertex_paint.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_jitter", "when": "scene.tool_settings.vertex_paint.show_jitter_curve", "active": "use_pressure_jitter"},
            {"prop": "jitter_unit", "expand": true},
            {"separator": true},
            {"prop": "input_samples", "slider": true, "when": "not use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "scene.tool_settings.vertex_paint.unified_paint_settings.input_samples", "slider": true, "when": "use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_tools_brush_stroke_smooth_stroke", "title": "Stabilize Stroke", "closed": true, "when": "object.mode == 'VERTEX_PAINT' and scene.tool_settings.vertex_paint.brush.brush_capabilities.has_smooth_stroke", "header_prop": "use_smooth_stroke",
              "rows": [
                {"prop": "smooth_stroke_radius", "text": "Radius", "slider": true, "active": "use_smooth_stroke"},
                {"prop": "smooth_stroke_factor", "text": "Factor", "slider": true, "active": "use_smooth_stroke"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_shape", "title": "Shape", "closed": true, "when": "object.mode == 'VERTEX_PAINT' and scene.tool_settings.vertex_paint.brush and scene.tool_settings.vertex_paint.brush.curve_distance_falloff",
          "rows": [
            {"prop": "curve_distance_falloff_preset", "text": "-"},
            {"curve": "curve_distance_falloff", "when": "curve_distance_falloff_preset == 'CUSTOM'"},
            {"separator": true, "when": "sculpt_brush_type != 'POSE'"},
            {"prop": "falloff_shape", "expand": true, "when": "sculpt_brush_type != 'POSE'"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_display", "title": "Cursor", "closed": true, "when": "object.mode == 'VERTEX_PAINT'", "header_prop": "scene.tool_settings.vertex_paint.show_brush",
          "rows": [
            {"prop": "cursor_color_add", "text": "Cursor Color", "active": "scene.tool_settings.vertex_paint.show_brush"},
            {"separator": true},
            {"prop": "cursor_overlay_alpha", "text": "Falloff Opacity", "active": "scene.tool_settings.vertex_paint.show_brush", "trailing": [{"prop": "use_cursor_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_cursor_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]},
            {"prop": "texture_overlay_alpha", "text": "Texture Opacity", "when": "texture_slot.map_mode != 'STENCIL'", "active": "brush_capabilities.has_overlay and scene.tool_settings.vertex_paint.show_brush", "trailing": [{"prop": "use_primary_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_primary_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]},
            {"prop": "texture_overlay_alpha", "text": "Texture Opacity", "when": "texture_slot.map_mode == 'STENCIL'", "active": "brush_capabilities.has_overlay and scene.tool_settings.vertex_paint.show_brush", "trailing": [{"prop": "use_primary_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}]}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_vertexpaint_symmetry", "title": "Symmetry", "closed": true,
      "rows": [
        {"prop": "use_mesh_mirror_x", "with": ["use_mesh_mirror_y", "use_mesh_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"},
        {"prop": "data.radial_symmetry", "text": "Radial"}
      ]
    },
    {
      "id": "WORKSPACE_PT_main", "title": "Workspace", "closed": true, "data": "workspace",
      "rows": [
        {"prop": "use_pin_scene"},
        {"prop": "object_mode", "text": "Mode"},
        {"prop": "sequencer_scene"},
        {"prop": "use_scene_time_sync"}
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons", "title": "Filter Add-ons", "closed": false, "header_prop": "use_filter_by_owner",
          "rows": [

          ]
        },
        {
          "id": "WORKSPACE_PT_custom_props", "title": "Custom Properties", "closed": true, "when": "workspace",
          "rows": [
            {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "workspace"}},
            {"auto": "custom"}
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_weight_paint = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.weight_paint",
      "rows": [
        {"label": "Blur", "tool_icon": true, "when": "brush.weight_brush_type == 'BLUR'"},
        {"label": "Average", "tool_icon": true, "when": "brush.weight_brush_type == 'AVERAGE'"},
        {"label": "Smear", "tool_icon": true, "when": "brush.weight_brush_type == 'SMEAR'"},
        {"label": "Brush", "tool_icon": true, "when": "brush.weight_brush_type not in {'BLUR', 'AVERAGE', 'SMEAR'}"},
        {"separator": true},
        {"value_label": "(lambda ups, brush: '{:.3f}'.format(ups.weight if brush.use_unified_weight else brush.weight) if brush else None)(D.unified_paint_settings, D.brush)", "text": "Weight", "from": "space_toolsystem_toolbar.py:2204", "when": "tool == 'builtin.sample_weight'"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.weight_paint", "when": "object.mode == 'WEIGHT_PAINT'",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_weight_paint"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_settings", "title": "Brush Settings", "closed": false, "data": "scene.tool_settings.weight_paint.brush", "when": "object.mode == 'WEIGHT_PAINT' and scene.tool_settings.weight_paint.brush",
      "rows": [
        {"prop": "blend", "text": "Blend", "when": "weight_brush_type == 'DRAW'"},
        {"separator": true, "when": "weight_brush_type == 'DRAW'"},
        {"prop": "weight", "slider": true, "when": "weight_paint_capabilities.has_weight and not use_unified_weight", "trailing": [{"prop": "use_unified_weight", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "scene.tool_settings.weight_paint.unified_paint_settings.weight", "slider": true, "when": "weight_paint_capabilities.has_weight and use_unified_weight", "trailing": [{"prop": "use_unified_weight", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "size", "text": "Size", "slider": true, "when": "not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.weight_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.weight_paint.unified_paint_settings.size", "text": "Size", "slider": true, "when": "use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.weight_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_size", "when": "scene.tool_settings.weight_paint.show_size_curve", "active": "use_pressure_size"},
        {"prop": "strength", "slider": true, "when": "not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.weight_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.weight_paint.unified_paint_settings.strength", "slider": true, "when": "use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.weight_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_strength", "when": "scene.tool_settings.weight_paint.show_strength_curve", "active": "use_pressure_strength"},
        {"separator": true}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_brush_settings_advanced", "title": "Advanced", "closed": true, "when": "object.mode == 'WEIGHT_PAINT'",
          "rows": [
            {"prop": "weight_brush_type"},
            {"prop": "use_accumulate", "when": "weight_brush_type != 'SMEAR'"},
            {"prop": "use_frontface", "text": "Front Faces Only"}
          ],
          "children": [
            {
              "id": "auto_masking_panel", "title": "Auto-Masking", "closed": true, "data": "scene.tool_settings.weight_paint.brush.mesh_automasking_settings",
              "rows": [
                {"prop": "use_automasking_topology", "text": "Topology"},
                {"separator": true},
                {"prop": "use_automasking_boundary_edges", "text": "Mesh Boundary"},
                {"prop": "boundary_edges_propagation_steps", "when": "use_automasking_boundary_edges or use_automasking_boundary_face_sets"},
                {"separator": true},
                {"prop": "use_automasking_cavity", "text": "Cavity"},
                {"prop": "use_automasking_cavity_inverted", "text": "Cavity (inverted)"},
                {"prop": "cavity_factor", "text": "Factor", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"prop": "cavity_blur_steps", "text": "Blur", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"prop": "use_automasking_custom_cavity_curve", "text": "Custom Curve", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
                {"curve": "cavity_curve", "when": "(use_automasking_cavity or use_automasking_cavity_inverted) and use_automasking_custom_cavity_curve"},
                {"separator": true},
                {"prop": "use_automasking_view_normal", "text": "View Normal"},
                {"prop": "use_automasking_view_occlusion", "text": "Occlusion", "when": "use_automasking_view_normal"},
                {"prop": "view_normal_limit", "text": "Limit", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
                {"prop": "view_normal_falloff", "text": "Falloff", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
                {"prop": "use_automasking_start_normal", "text": "Area Normal"},
                {"prop": "start_normal_limit", "text": "Limit", "when": "use_automasking_start_normal"},
                {"prop": "start_normal_falloff", "text": "Falloff", "when": "use_automasking_start_normal"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_stroke", "title": "Stroke", "closed": true, "when": "object.mode == 'WEIGHT_PAINT'",
          "rows": [
            {"prop": "stroke_method"},
            {"separator": true},
            {"prop": "use_edge_to_edge", "text": "Edge to Edge", "when": "stroke_method == 'ANCHORED'"},
            {"prop": "rate", "text": "Rate", "slider": true, "when": "stroke_method == 'AIRBRUSH'"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method == 'SPACE'", "trailing": [{"prop": "use_pressure_spacing", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.weight_paint.show_spacing_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_spacing", "when": "stroke_method == 'SPACE' and scene.tool_settings.weight_paint.show_spacing_curve", "active": "use_pressure_spacing"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method in {'LINE', 'CURVE'}"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"id_picker": "paint_curve", "text": "-", "new": "paintcurve.new", "when": "stroke_method == 'CURVE'"},
            {"operator": "paintcurve.draw", "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_ratio", "text": "Dash Ratio", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_samples", "text": "Dash Length", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"separator": true},
            {"prop": "jitter", "slider": true, "when": "jitter_unit == 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.weight_paint.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"prop": "jitter_absolute", "when": "jitter_unit != 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.weight_paint.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_jitter", "when": "scene.tool_settings.weight_paint.show_jitter_curve", "active": "use_pressure_jitter"},
            {"prop": "jitter_unit", "expand": true},
            {"separator": true},
            {"prop": "input_samples", "slider": true, "when": "not use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "scene.tool_settings.weight_paint.unified_paint_settings.input_samples", "slider": true, "when": "use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_tools_brush_stroke_smooth_stroke", "title": "Stabilize Stroke", "closed": true, "when": "object.mode == 'WEIGHT_PAINT' and scene.tool_settings.weight_paint.brush.brush_capabilities.has_smooth_stroke", "header_prop": "use_smooth_stroke",
              "rows": [
                {"prop": "smooth_stroke_radius", "text": "Radius", "slider": true, "active": "use_smooth_stroke"},
                {"prop": "smooth_stroke_factor", "text": "Factor", "slider": true, "active": "use_smooth_stroke"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_shape", "title": "Shape", "closed": true, "when": "object.mode == 'WEIGHT_PAINT' and scene.tool_settings.weight_paint.brush and scene.tool_settings.weight_paint.brush.curve_distance_falloff",
          "rows": [
            {"prop": "curve_distance_falloff_preset", "text": "-"},
            {"curve": "curve_distance_falloff", "when": "curve_distance_falloff_preset == 'CUSTOM'"},
            {"separator": true, "when": "sculpt_brush_type != 'POSE'"},
            {"prop": "falloff_shape", "expand": true, "when": "sculpt_brush_type != 'POSE'"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_display", "title": "Cursor", "closed": true, "when": "object.mode == 'WEIGHT_PAINT'", "header_prop": "scene.tool_settings.weight_paint.show_brush",
          "rows": [
            {"prop": "cursor_color_add", "text": "Cursor Color", "active": "scene.tool_settings.weight_paint.show_brush"},
            {"separator": true},
            {"prop": "cursor_overlay_alpha", "text": "Falloff Opacity", "active": "scene.tool_settings.weight_paint.show_brush", "trailing": [{"prop": "use_cursor_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_cursor_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_weightpaint_symmetry", "title": "Symmetry", "closed": true,
      "rows": [
        {"prop": "data.use_mirror_vertex_groups"},
        {"prop": "use_mesh_mirror_x", "with": ["use_mesh_mirror_y", "use_mesh_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"},
        {"prop": "data.radial_symmetry", "text": "Radial", "active": "not data.use_mirror_vertex_groups"},
        {"prop": "data.use_mirror_topology", "active": "data.use_mirror_vertex_groups"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_weightpaint_options", "title": "Options", "closed": true, "data": "scene.tool_settings",
      "rows": [
        {"prop": "use_auto_normalize", "text": "Auto Normalize"},
        {"prop": "use_lock_relative", "text": "Lock-Relative"},
        {"prop": "use_multipaint", "text": "Multi-Paint"},
        {"prop": "weight_paint.use_group_restrict"}
      ]
    },
    {
      "id": "WORKSPACE_PT_main", "title": "Workspace", "closed": true, "data": "workspace",
      "rows": [
        {"prop": "use_pin_scene"},
        {"prop": "object_mode", "text": "Mode"},
        {"prop": "sequencer_scene"},
        {"prop": "use_scene_time_sync"}
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons", "title": "Filter Add-ons", "closed": false, "header_prop": "use_filter_by_owner",
          "rows": [

          ]
        },
        {
          "id": "WORKSPACE_PT_custom_props", "title": "Custom Properties", "closed": true, "when": "workspace",
          "rows": [
            {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "workspace"}},
            {"auto": "custom"}
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_texture_paint = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.image_paint",
      "rows": [
        {"label": "Blur", "tool_icon": true, "when": "brush.image_brush_type == 'SOFTEN'"},
        {"label": "Smear", "tool_icon": true, "when": "brush.image_brush_type == 'SMEAR'"},
        {"label": "Clone", "tool_icon": true, "when": "brush.image_brush_type == 'CLONE'"},
        {"label": "Fill", "tool_icon": true, "when": "brush.image_brush_type == 'FILL'"},
        {"label": "Mask", "tool_icon": true, "when": "brush.image_brush_type == 'MASK'"},
        {"label": "Brush", "tool_icon": true, "when": "brush.image_brush_type not in {'SOFTEN', 'SMEAR', 'CLONE', 'FILL', 'MASK'}"},
        {"separator": true}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.image_paint", "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_texture_paint"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_settings", "title": "Brush Settings", "closed": false, "data": "scene.tool_settings.image_paint.brush", "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint.brush",
      "rows": [
        {"prop": "blend", "text": "Blend", "when": "image_paint_capabilities.has_color"},
        {"separator": true, "when": "image_paint_capabilities.has_color"},
        {"prop": "size", "text": "Size", "slider": true, "when": "image_paint_capabilities.has_radius and not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.image_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.image_paint.unified_paint_settings.size", "text": "Size", "slider": true, "when": "image_paint_capabilities.has_radius and use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.image_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_size", "when": "image_paint_capabilities.has_radius and scene.tool_settings.image_paint.show_size_curve", "active": "use_pressure_size"},
        {"prop": "strength", "slider": true, "when": "not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.image_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.image_paint.unified_paint_settings.strength", "slider": true, "when": "use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.image_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_strength", "when": "scene.tool_settings.image_paint.show_strength_curve", "active": "use_pressure_strength"},
        {"separator": true},
        {"prop": "gradient_fill_mode", "expand": true, "when": "image_brush_type == 'FILL' and color_type == 'GRADIENT'"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_brush_color", "title": "Color Picker", "closed": false, "when": "scene.tool_settings.image_paint.brush.image_paint_capabilities.has_color",
          "rows": [
            {"prop": "color_type", "expand": true, "text": "-"},
            {"prop": "color", "text": "-", "wheel": true, "when": "color_type == 'COLOR' and not use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "scene.tool_settings.image_paint.unified_paint_settings.color", "text": "-", "wheel": true, "when": "color_type == 'COLOR' and use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "secondary_color", "text": "-", "when": "color_type == 'COLOR' and not use_unified_color"},
            {"prop": "scene.tool_settings.image_paint.unified_paint_settings.secondary_color", "text": "-", "when": "color_type == 'COLOR' and use_unified_color"},
            {"operator": "paint.brush_colors_flip", "icon": "FILE_REFRESH", "when": "color_type == 'COLOR'"},
            {"ramp": "gradient", "text": "-", "when": "color_type == 'GRADIENT'"},
            {"prop": "secondary_color", "text": "Background Color", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and not use_unified_color"},
            {"prop": "scene.tool_settings.image_paint.unified_paint_settings.secondary_color", "text": "Background Color", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and use_unified_color"},
            {"prop": "gradient_stroke_mode", "text": "Gradient Mapping", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW'"},
            {"prop": "grad_spacing", "when": "color_type == 'GRADIENT' and image_brush_type == 'DRAW' and gradient_stroke_mode in {'SPACING_REPEAT', 'SPACING_CLAMP'}"}
          ],
          "children": [
            {
              "id": "color_jitter_panel", "title": "Randomize Color", "closed": true, "when": "scene.tool_settings.image_paint.brush.color_type == 'COLOR' and not scene.tool_settings.image_paint.brush.use_unified_color", "header_prop": "use_color_jitter",
              "rows": [
                {"prop": "hue_jitter", "text": "Hue", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_hue", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_hue", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "saturation_jitter", "text": "Saturation", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_sat", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_sat", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "value_jitter", "text": "Value", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_val", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_val", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]}
              ]
            },
            {
              "id": "color_jitter_panel_unified", "title": "Randomize Color", "closed": true, "data": "scene.tool_settings.image_paint.unified_paint_settings", "when": "scene.tool_settings.image_paint.brush.color_type == 'COLOR' and scene.tool_settings.image_paint.brush.use_unified_color", "header_prop": "use_color_jitter",
              "rows": [
                {"prop": "hue_jitter", "text": "Hue", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_hue", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_hue", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "saturation_jitter", "text": "Saturation", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_sat", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_sat", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"prop": "value_jitter", "text": "Value", "slider": true, "enabled": "use_color_jitter", "trailing": [{"prop": "use_stroke_random_val", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_val", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_swatches", "title": "Color Palette", "closed": true, "data": "scene.tool_settings.image_paint", "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_paint_capabilities.has_color",
          "rows": [
            {"id_picker": "palette", "text": "-", "new": "palette.new"},
            {"palette": "palette", "when": "palette"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_settings_advanced", "title": "Advanced", "closed": true, "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint",
          "rows": [
            {"prop": "image_brush_type"},
            {"prop": "use_alpha"},
            {"prop": "use_accumulate", "when": "image_paint_capabilities.has_accumulate"},
            {"prop": "direction", "expand": true, "when": "image_brush_type == 'SOFTEN'"},
            {"prop": "sharp_threshold", "when": "image_brush_type == 'SOFTEN'"},
            {"prop": "blur_mode", "when": "image_brush_type == 'SOFTEN'"},
            {"prop": "weight", "text": "Mask Value", "slider": true, "when": "image_brush_type == 'MASK'"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_clone", "title": "Clone from Paint Slot", "closed": true, "data": "scene.tool_settings.image_paint", "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint and scene.tool_settings.image_paint.brush.image_brush_type == 'CLONE'", "header_prop": "use_clone_layer",
          "rows": [
            {"label": "Materials", "when": "mode == 'MATERIAL' and object.material_slots[1]", "active": "use_clone_layer"},
            {"list": "object.material_slots", "text": "Materials", "icon": "MATERIAL", "rows": 2, "when": "mode == 'MATERIAL' and object.material_slots[1]", "active": "object.active_material_index"},
            {"label": "Source Clone Slot", "when": "mode == 'MATERIAL' and object.active_material", "active": "use_clone_layer"},
            {"list": "object.active_material.texture_paint_slots", "text": "Source Clone Slot", "rows": 2, "when": "mode == 'MATERIAL' and object.active_material", "active": "object.active_material.paint_clone_slot"},
            {"label": "Source Clone Image", "when": "mode == 'IMAGE'", "active": "use_clone_layer"},
            {"id_picker": "clone_image", "text": "-", "when": "mode == 'IMAGE'", "active": "use_clone_layer"},
            {"label": "Source Clone UV Map", "when": "mode == 'IMAGE'", "active": "use_clone_layer"},
            {"prop": "object.data.uv_layer_clone", "text": "-", "search": "object.data.uv_layers", "when": "mode == 'IMAGE'", "active": "use_clone_layer"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_texture", "title": "Texture", "closed": true, "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type == 'DRAW'",
          "rows": [
            {"id_picker": "texture_slot.texture", "text": "-", "new": "texture.new"},
            {"prop": "texture_slot.map_mode", "text": "Mapping"},
            {"separator": true},
            {"operator": "brush.stencil_fit_image_aspect", "props": {"mask": false}, "when": "texture_slot.map_mode == 'STENCIL' and texture and texture.type == 'IMAGE'"},
            {"operator": "brush.stencil_reset_transform", "props": {"mask": false}, "when": "texture_slot.map_mode == 'STENCIL'"},
            {"prop": "texture_slot.angle", "text": "Angle", "when": "texture_slot.has_texture_angle"},
            {"prop": "texture_slot.use_rake", "text": "Rake", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source"},
            {"prop": "texture_slot.use_random", "text": "Random", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source and brush_capabilities.has_random_texture_angle and texture_slot.has_random_texture_angle"},
            {"prop": "texture_slot.random_angle", "text": "Random Angle", "when": "texture_slot.has_texture_angle and texture_slot.has_texture_angle_source and brush_capabilities.has_random_texture_angle and texture_slot.has_random_texture_angle and texture_slot.use_random"},
            {"prop": "texture_slot.offset"},
            {"prop": "texture_slot.scale"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_mask_texture", "title": "Texture Mask", "closed": true, "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint.brush",
          "rows": [
            {"id_picker": "mask_texture_slot.texture", "text": "-", "new": "texture.new"},
            {"prop": "mask_texture_slot.mask_map_mode", "text": "Mask Mapping"},
            {"operator": "brush.stencil_fit_image_aspect", "props": {"mask": true}, "when": "mask_texture_slot.map_mode == 'STENCIL' and mask_texture and mask_texture.type == 'IMAGE'"},
            {"operator": "brush.stencil_reset_transform", "props": {"mask": true}, "when": "mask_texture_slot.map_mode == 'STENCIL'"},
            {"prop": "use_pressure_masking", "text": "Pressure Masking"},
            {"prop": "mask_texture_slot.angle", "text": "Angle", "when": "mask_texture_slot.has_texture_angle"},
            {"prop": "mask_texture_slot.use_rake", "text": "Rake", "when": "mask_texture_slot.has_texture_angle and mask_texture_slot.has_texture_angle_source"},
            {"prop": "mask_texture_slot.use_random", "text": "Random", "when": "mask_texture_slot.has_texture_angle and mask_texture_slot.has_texture_angle_source and brush_capabilities.has_random_texture_angle and mask_texture_slot.has_random_texture_angle"},
            {"prop": "mask_texture_slot.random_angle", "text": "Random Angle", "when": "mask_texture_slot.has_texture_angle and mask_texture_slot.has_texture_angle_source and brush_capabilities.has_random_texture_angle and mask_texture_slot.has_random_texture_angle and mask_texture_slot.use_random"},
            {"prop": "mask_texture_slot.offset"},
            {"prop": "mask_texture_slot.scale"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_stroke", "title": "Stroke", "closed": true, "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint",
          "rows": [
            {"prop": "stroke_method"},
            {"separator": true},
            {"prop": "use_edge_to_edge", "text": "Edge to Edge", "when": "stroke_method == 'ANCHORED'"},
            {"prop": "rate", "text": "Rate", "slider": true, "when": "stroke_method == 'AIRBRUSH'"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method == 'SPACE'", "trailing": [{"prop": "use_pressure_spacing", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.image_paint.show_spacing_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_spacing", "when": "stroke_method == 'SPACE' and scene.tool_settings.image_paint.show_spacing_curve", "active": "use_pressure_spacing"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method in {'LINE', 'CURVE'}"},
            {"prop": "use_space_attenuation", "when": "image_paint_capabilities.has_space_attenuation or sculpt_capabilities.has_space_attenuation"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"id_picker": "paint_curve", "text": "-", "new": "paintcurve.new", "when": "stroke_method == 'CURVE'"},
            {"operator": "paintcurve.draw", "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_ratio", "text": "Dash Ratio", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_samples", "text": "Dash Length", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"separator": true},
            {"prop": "jitter", "slider": true, "when": "jitter_unit == 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.image_paint.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"prop": "jitter_absolute", "when": "jitter_unit != 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.image_paint.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_jitter", "when": "scene.tool_settings.image_paint.show_jitter_curve", "active": "use_pressure_jitter"},
            {"prop": "jitter_unit", "expand": true},
            {"separator": true},
            {"prop": "input_samples", "slider": true, "when": "not use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "scene.tool_settings.image_paint.unified_paint_settings.input_samples", "slider": true, "when": "use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_tools_brush_stroke_smooth_stroke", "title": "Stabilize Stroke", "closed": true, "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint and scene.tool_settings.image_paint.brush.brush_capabilities.has_smooth_stroke", "header_prop": "use_smooth_stroke",
              "rows": [
                {"prop": "smooth_stroke_radius", "text": "Radius", "slider": true, "active": "use_smooth_stroke"},
                {"prop": "smooth_stroke_factor", "text": "Factor", "slider": true, "active": "use_smooth_stroke"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_shape", "title": "Shape", "closed": true, "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.curve_distance_falloff",
          "rows": [
            {"prop": "curve_distance_falloff_preset", "text": "-"},
            {"curve": "curve_distance_falloff", "when": "curve_distance_falloff_preset == 'CUSTOM'"}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_tools_brush_falloff_normal", "title": "Normal Falloff", "closed": true, "data": "scene.tool_settings.image_paint", "when": "object.mode == 'TEXTURE_PAINT'", "header_prop": "use_normal_falloff",
              "rows": [
                {"prop": "normal_angle", "text": "Angle", "active": "use_normal_falloff"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_display", "title": "Cursor", "closed": true, "when": "object.mode == 'TEXTURE_PAINT' and scene.tool_settings.image_paint", "header_prop": "scene.tool_settings.image_paint.show_brush",
          "rows": [
            {"prop": "cursor_color_add", "text": "Cursor Color", "active": "scene.tool_settings.image_paint.show_brush"},
            {"separator": true},
            {"prop": "cursor_overlay_alpha", "text": "Falloff Opacity", "active": "scene.tool_settings.image_paint.show_brush", "trailing": [{"prop": "use_cursor_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_cursor_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]},
            {"prop": "texture_overlay_alpha", "text": "Texture Opacity", "when": "texture_slot.map_mode != 'STENCIL'", "active": "brush_capabilities.has_overlay and scene.tool_settings.image_paint.show_brush", "trailing": [{"prop": "use_primary_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_primary_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]},
            {"prop": "texture_overlay_alpha", "text": "Texture Opacity", "when": "texture_slot.map_mode == 'STENCIL'", "active": "brush_capabilities.has_overlay and scene.tool_settings.image_paint.show_brush", "trailing": [{"prop": "use_primary_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}]},
            {"prop": "mask_overlay_alpha", "text": "Mask Texture Opacity", "when": "mask_texture_slot.map_mode != 'STENCIL'", "active": "brush_capabilities.has_overlay and scene.tool_settings.image_paint.show_brush", "trailing": [{"prop": "use_secondary_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_secondary_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]},
            {"prop": "mask_overlay_alpha", "text": "Mask Texture Opacity", "when": "mask_texture_slot.map_mode == 'STENCIL'", "active": "brush_capabilities.has_overlay and scene.tool_settings.image_paint.show_brush", "trailing": [{"prop": "use_secondary_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}]}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_imagepaint_symmetry", "title": "Symmetry", "closed": true,
      "rows": [
        {"prop": "data.use_mirror_x", "with": ["data.use_mirror_y", "data.use_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_imagepaint_options", "title": "Options", "closed": true, "data": "scene.tool_settings.image_paint", "when": "scene.tool_settings.image_paint.brush",
      "rows": [
        {"prop": "seam_bleed"},
        {"prop": "dither", "slider": true},
        {"prop": "use_occlude"},
        {"prop": "use_backface_culling", "text": "Backface Culling"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_imagepaint_options_external", "title": "External", "closed": true,
          "rows": [
            {"prop": "screen_grab_size", "text": "Image Size"},
            {"separator": true},
            {"operator": "image.project_edit", "text": "Quick Edit..."},
            {"buttons": [{"operator": "image.project_apply", "text": "Apply"}, {"operator": "paint.project_image", "text": "Apply Camera Image"}]}
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main", "title": "Workspace", "closed": true, "data": "workspace",
      "rows": [
        {"prop": "use_pin_scene"},
        {"prop": "object_mode", "text": "Mode"},
        {"prop": "sequencer_scene"},
        {"prop": "use_scene_time_sync"}
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons", "title": "Filter Add-ons", "closed": false, "header_prop": "use_filter_by_owner",
          "rows": [

          ]
        },
        {
          "id": "WORKSPACE_PT_custom_props", "title": "Custom Properties", "closed": true, "when": "workspace",
          "rows": [
            {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "workspace"}},
            {"auto": "custom"}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** Texture Paint's header popovers (`space_view3d.py` / `space_view3d_toolbar.py`:
 * `VIEW3D_PT_slots_projectpaint`, `VIEW3D_PT_mask` with Stencil Mask and Cavity Mask), native, in
 * the kit's popover from the top row's buttons: the slot mode, the material slots and the
 * material's texture slots (Blender's lists), Add Texture Paint Slot, the image canvas with New,
 * the UV map, Add Simple UVs, Save All Images; the stencil mask's image, UV layer and display
 * colour; the cavity mask's curve. Their operators run in the 3D view, as from Blender's header. */
static const char *const k_popover_texture_slots = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_slots_projectpaint", "title": "Texture Slots", "closed": false, "hide_header": true, "data": "scene.tool_settings.image_paint", "when": "scene.tool_settings.image_paint.brush and object",
      "rows": [
        {"prop": "mode", "text": "Mode"},
        {"separator": true},
        {"list": "object.material_slots", "text": "Material Slots", "active": "object.active_material_index", "icon": "MATERIAL", "rows": 2, "when": "mode == 'MATERIAL' and object.material_slots[1]"},
        {"list": "object.active_material.texture_paint_slots", "text": "Texture Slots", "active": "object.active_material.paint_active_slot", "rows": 2, "when": "mode == 'MATERIAL' and object.active_material.texture_paint_images"},
        {"label": "No Textures", "when": "mode == 'MATERIAL' and not object.active_material.texture_paint_images"},
        {"operator": "paint.add_texture_paint_slot", "enum_menu": "type", "icon": "ADD", "when": "mode == 'MATERIAL'"},
        {"id_picker": "canvas", "text": "-", "new": "image.new", "when": "mode == 'IMAGE'"},
        {"operator": "paint.add_simple_uvs", "text": "Add UVs", "icon": "ADD", "when": "mode == 'IMAGE' and missing_uvs"},
        {"prop": "object.data.uv_layers.active", "text": "-", "search": "object.data.uv_layers", "when": "mode == 'IMAGE' and not missing_uvs"},
        {"prop": "interpolation", "text": "-", "when": "mode == 'IMAGE'"},
        {"separator": true, "when": "missing_uvs"},
        {"label": "UV Map Needed", "icon": "STATUS_INFO", "when": "missing_uvs"},
        {"operator": "paint.add_simple_uvs", "text": "Add Simple UVs", "icon": "ADD", "when": "missing_uvs"},
        {"separator": true, "when": "not missing_uvs and ((mode == 'MATERIAL' and object.active_material.texture_paint_images and object.active_material.texture_paint_slots) or (mode == 'IMAGE' and canvas))"},
        {"operator": "image.save_all_modified", "text": "Save All Images", "icon": "FILE_TICK", "when": "not missing_uvs and ((mode == 'MATERIAL' and object.active_material.texture_paint_images and object.active_material.texture_paint_slots) or (mode == 'IMAGE' and canvas))"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_texture_masking = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_stencil_projectpaint", "title": "Stencil Mask", "closed": false, "data": "scene.tool_settings.image_paint", "when": "scene.tool_settings.image_paint.brush and object", "header_prop": "use_stencil_layer",
      "rows": [
        {"label": "Stencil Image", "active": "use_stencil_layer"},
        {"id_picker": "stencil_image", "text": "-", "new": "image.new", "active": "use_stencil_layer"},
        {"separator": true},
        {"prop": "object.data.uv_layer_stencil", "text": "UV Layer", "search": "object.data.uv_layers", "active": "use_stencil_layer"},
        {"separator": true},
        {"prop": "stencil_color", "text": "Display Color", "active": "use_stencil_layer", "trailing": [{"prop": "invert_stencil", "icon_on": "IMAGE_ALPHA", "icon_off": "IMAGE_ALPHA"}]}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_imagepaint_options_cavity", "title": "Cavity Mask", "closed": false, "data": "scene.tool_settings.image_paint", "header_prop": "use_cavity",
      "rows": [
        {"curve": "cavity_curve", "active": "use_cavity"}
      ]
    }
  ]
}
)JSON";

/** The 3D view's header popovers (`space_view3d.py`), native, in the kit's popover from the top
 * row's buttons, on the main 3D view (`space`): Viewport Overlays (`VIEW3D_PT_overlay` and its
 * children: Guides, Text, Objects, Geometry, Viewer Node, Motion Tracking, Viewport Debug) with
 * each panel's poll and Blender's greying while overlays are off; the mode's own overlays
 * (Mesh Edit Mode with Shading / Measurement / Normals / Freestyle, Curve and Curves Edit Mode,
 * Sculpt, Curve Sculpt, Weight, Texture and Vertex Paint, Bones, Grease Pencil Options with
 * Canvas). Drafted from Blender's panels and checked against its RNA. */
static const char *const k_popover_overlays = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay", "title": "Overlays", "closed": false, "hide_header": true, "data": "space.overlay",
      "rows": [
        {"label": "Viewport Overlays"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_guides", "title": "Guides", "closed": false, "data": "space.overlay",
      "rows": [
        {"prop": "show_ortho_grid", "text": "Grid", "active": "show_overlays and (space.region_quadviews or (space.region_3d.is_orthographic_side_view and not space.region_3d.is_perspective))"},
        {"prop": "show_floor", "text": "Floor", "active": "show_overlays"},
        {"prop": "show_axis_x", "with": ["show_axis_y", "show_axis_z"], "labels": ["X", "Y", "Z"], "toggle": true, "text": "Axes", "active": "show_overlays"},
        {"prop": "grid_scale", "text": "Scale", "when": "show_floor or show_ortho_grid", "active": "show_overlays and ((show_floor and not space.region_3d.is_orthographic_side_view) or (show_ortho_grid and (space.region_quadviews or (space.region_3d.is_orthographic_side_view and not space.region_3d.is_perspective))))"},
        {"prop": "grid_subdivisions", "text": "Subdivisions", "when": "show_floor or show_ortho_grid", "active": "show_overlays and ((show_floor and not space.region_3d.is_orthographic_side_view) or (show_ortho_grid and (space.region_quadviews or (space.region_3d.is_orthographic_side_view and not space.region_3d.is_perspective)))) and scene.unit_settings.system == 'NONE'"},
        {"prop": "show_cursor", "text": "3D Cursor", "active": "show_overlays"},
        {"prop": "show_annotation", "text": "Annotations", "active": "show_overlays"},
        {"prop": "show_camera_guides", "text": "Camera Guides", "when": "space.region_3d.view_perspective == 'CAMERA'", "active": "show_overlays"},
        {"prop": "show_look_dev", "when": "space.shading.type == 'MATERIAL'", "active": "show_overlays and space.shading.render_pass == 'COMBINED'"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_text", "title": "Text", "closed": false, "data": "space.overlay",
      "rows": [
        {"prop": "show_text", "text": "General Info"},
        {"prop": "show_stats", "text": "Statistics"},
        {"prop": "show_performance", "text": "Performance"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_object", "title": "Objects", "closed": false, "data": "space.overlay",
      "rows": [
        {"prop": "show_extras", "text": "Extras", "active": "show_overlays"},
        {"prop": "show_light_colors", "active": "show_overlays and show_extras"},
        {"prop": "show_relationship_lines", "active": "show_overlays"},
        {"prop": "show_outline_selected", "active": "show_overlays"},
        {"prop": "show_bones", "text": "Bones", "active": "show_overlays"},
        {"prop": "show_motion_paths", "active": "show_overlays"},
        {"prop": "show_object_origins", "text": "Origins", "active": "show_overlays and object.mode not in {'TEXTURE_PAINT', 'SCULPT', 'VERTEX_PAINT', 'WEIGHT_PAINT', 'SCULPT_CURVES', 'PAINT_GREASE_PENCIL', 'VERTEX_GREASE_PENCIL', 'WEIGHT_GREASE_PENCIL', 'SCULPT_GREASE_PENCIL'}"},
        {"prop": "show_object_origins_all", "text": "Origins (All)", "active": "show_overlays and object.mode not in {'TEXTURE_PAINT', 'SCULPT', 'VERTEX_PAINT', 'WEIGHT_PAINT', 'SCULPT_CURVES', 'PAINT_GREASE_PENCIL', 'VERTEX_GREASE_PENCIL', 'WEIGHT_GREASE_PENCIL', 'SCULPT_GREASE_PENCIL'} and show_object_origins"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_geometry", "title": "Geometry", "closed": false, "data": "space.overlay",
      "rows": [
        {"prop": "wireframe_threshold", "text": "Wireframe", "leading": "show_wireframes", "slider": true, "when": "space.shading.type != 'WIREFRAME'", "active": "show_overlays"},
        {"prop": "wireframe_threshold", "text": "Wireframe", "slider": true, "when": "space.shading.type == 'WIREFRAME'", "active": "show_overlays and (show_wireframes or space.shading.type == 'WIREFRAME')"},
        {"prop": "wireframe_opacity", "text": "Opacity", "slider": true, "active": "show_overlays and (show_wireframes or space.shading.type == 'WIREFRAME')"},
        {"prop": "fade_inactive_alpha", "text": "Fade Inactive Geometry", "leading": "show_fade_inactive", "slider": true, "when": "object and object.mode != 'OBJECT'", "active": "show_overlays"},
        {"prop": "show_face_orientation", "active": "show_overlays"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_viewer_node", "title": "Viewer Node", "closed": false, "data": "space.overlay",
      "rows": [
        {"prop": "viewer_attribute_opacity", "text": "Color Opacity", "leading": "show_viewer_attribute", "slider": true, "active": "show_overlays and space.show_viewer"},
        {"prop": "show_viewer_text", "text": "Attribute Text", "active": "show_overlays and space.show_viewer and show_text"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_motion_tracking", "title": "Motion Tracking", "closed": true, "data": "space", "header_prop": "show_reconstruction", "header_active": "overlay.show_overlays",
      "rows": [
        {"prop": "show_camera_path", "text": "Camera Path", "active": "overlay.show_overlays and show_reconstruction"},
        {"prop": "show_bundle_names", "text": "Marker Names", "active": "overlay.show_overlays and show_reconstruction"},
        {"label": "Tracks", "active": "overlay.show_overlays and show_reconstruction"},
        {"prop": "tracks_display_type", "text": "-", "active": "overlay.show_overlays and show_reconstruction"},
        {"prop": "tracks_display_size", "text": "Size", "active": "overlay.show_overlays and show_reconstruction"}
      ]
    },
    {
      "id": "VIEW3D_PT_viewport_debug", "title": "Viewport Debug", "closed": false, "data": "space.overlay", "when": "preferences.experimental.use_viewport_debug",
      "rows": [
        {"prop": "use_debug_freeze_view_culling"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_edit_mesh = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_edit_mesh", "title": "Mesh Edit Mode", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'EDIT' and object.type == 'MESH'",
      "rows": [
        {"label": "Mesh Edit Mode Overlays"},
        {"prop": "show_edge_bevel_weight", "with": ["show_edge_crease", "show_edge_seams", "show_edge_sharp"], "labels": ["Bevel", "Crease", "Seam", "Sharp"], "icons": ["EDGE_BEVEL", "EDGE_CREASE", "EDGE_SEAM", "EDGE_SHARP"], "toggle": true, "text": "-", "active": "show_overlays"},
        {"separator": true},
        {"prop": "show_faces", "text": "Faces", "active": "show_overlays"},
        {"prop": "show_face_center", "text": "Center", "active": "show_overlays and not (space.shading.show_xray or space.shading.type == 'WIREFRAME')"},
        {"prop": "show_extra_indices", "text": "Indices", "active": "show_overlays"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_edit_mesh_shading", "title": "Shading", "closed": false, "data": "space.overlay", "when": "object.mode == 'EDIT' and object.type == 'MESH'",
      "rows": [
        {"prop": "retopology_offset", "text": "Retopology", "leading": "show_retopology", "active": "show_overlays"},
        {"prop": "show_weight", "text": "Vertex Group Weights", "active": "show_overlays"},
        {"prop": "scene.tool_settings.vertex_group_user", "text": "Zero Weights", "expand": true, "when": "show_weight", "active": "show_overlays"},
        {"prop": "show_statvis", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.type", "text": "Type", "when": "show_statvis", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.overhang_min", "text": "Minimum", "when": "show_statvis and scene.tool_settings.statvis.type == 'OVERHANG'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.overhang_max", "text": "Maximum", "when": "show_statvis and scene.tool_settings.statvis.type == 'OVERHANG'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.overhang_axis", "text": "-", "expand": true, "when": "show_statvis and scene.tool_settings.statvis.type == 'OVERHANG'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.thickness_min", "text": "Minimum", "when": "show_statvis and scene.tool_settings.statvis.type == 'THICKNESS'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.thickness_max", "text": "Maximum", "when": "show_statvis and scene.tool_settings.statvis.type == 'THICKNESS'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.thickness_samples", "when": "show_statvis and scene.tool_settings.statvis.type == 'THICKNESS'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.distort_min", "text": "Minimum", "when": "show_statvis and scene.tool_settings.statvis.type == 'DISTORT'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.distort_max", "text": "Maximum", "when": "show_statvis and scene.tool_settings.statvis.type == 'DISTORT'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.sharp_min", "text": "Minimum", "when": "show_statvis and scene.tool_settings.statvis.type == 'SHARP'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"},
        {"prop": "scene.tool_settings.statvis.sharp_max", "text": "Maximum", "when": "show_statvis and scene.tool_settings.statvis.type == 'SHARP'", "active": "show_overlays and not ((space.shading.type == 'WIREFRAME' and space.shading.show_xray_wireframe and space.shading.xray_alpha_wireframe < 1.0) or (space.shading.type == 'SOLID' and space.shading.show_xray and space.shading.xray_alpha < 1.0))"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_edit_mesh_measurement", "title": "Measurement", "closed": false, "data": "space.overlay", "when": "object.mode == 'EDIT' and object.type == 'MESH'",
      "rows": [
        {"prop": "show_extra_edge_length", "text": "Edge Length", "active": "show_overlays"},
        {"prop": "show_extra_edge_angle", "text": "Edge Angle", "active": "show_overlays"},
        {"prop": "show_extra_face_area", "text": "Face Area", "active": "show_overlays"},
        {"prop": "show_extra_face_angle", "text": "Face Angle", "active": "show_overlays"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_edit_mesh_normals", "title": "Normals", "closed": false, "data": "space.overlay", "when": "object.mode == 'EDIT' and object.type == 'MESH'",
      "rows": [
        {"prop": "show_vertex_normals", "with": ["show_split_normals", "show_face_normals"], "labels": ["-", "-", "-"], "icons": ["NORMALS_VERTEX", "NORMALS_VERTEX_FACE", "NORMALS_FACE"], "toggle": true, "text": "-", "active": "show_overlays"},
        {"prop": "normals_constant_screen_size", "text": "Size", "when": "use_normals_constant_screen_size", "active": "show_overlays and (show_vertex_normals or show_face_normals or show_split_normals)", "trailing": [{"prop": "use_normals_constant_screen_size", "icon_on": "FIXED_SIZE", "icon_off": "FIXED_SIZE"}]},
        {"prop": "normals_length", "text": "Size", "slider": true, "when": "not use_normals_constant_screen_size", "active": "show_overlays and (show_vertex_normals or show_face_normals or show_split_normals)", "trailing": [{"prop": "use_normals_constant_screen_size", "icon_on": "FIXED_SIZE", "icon_off": "FIXED_SIZE"}]}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_edit_mesh_freestyle", "title": "Freestyle", "closed": false, "data": "space.overlay", "when": "object.mode == 'EDIT' and object.type == 'MESH'",
      "rows": [
        {"prop": "show_freestyle_edge_marks", "text": "Edge Marks", "active": "show_overlays"},
        {"prop": "show_freestyle_face_marks", "text": "Face Marks", "active": "show_overlays"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_sculpt = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_sculpt", "title": "Sculpt", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'SCULPT'",
      "rows": [
        {"label": "Sculpt Mode Overlays"},
        {"prop": "sculpt_mode_mask_opacity", "text": "Mask", "leading": "show_sculpt_mask", "slider": true},
        {"prop": "sculpt_mode_face_sets_opacity", "text": "Face Sets", "leading": "show_sculpt_face_sets", "leading_dims": false, "slider": true},
        {"prop": "scene.tool_settings.sculpt.show_bvh_nodes", "when": "preferences.experimental.use_paint_debug and preferences.view.show_developer_ui"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_weight_paint = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_weight_paint", "title": "Weight Paint", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'WEIGHT_PAINT'",
      "rows": [
        {"label": "Weight Paint Overlays"},
        {"prop": "weight_paint_mode_opacity", "text": "Opacity", "slider": true, "active": "show_overlays"},
        {"prop": "scene.tool_settings.vertex_group_user", "text": "Zero Weights", "expand": true, "active": "show_overlays"},
        {"prop": "show_wpaint_contours", "active": "show_overlays"},
        {"prop": "show_paint_wire", "active": "show_overlays"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_bones", "title": "Bones", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'WEIGHT_PAINT' and pose_object",
      "rows": [
        {"separator": true},
        {"label": "Armature Overlays"},
        {"prop": "show_xray_bone", "active": "show_overlays"},
        {"prop": "bone_wire_alpha", "slider": true, "active": "show_overlays and space.shading.type == 'WIREFRAME'"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_texture_paint = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_texture_paint", "title": "Texture Paint", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'TEXTURE_PAINT'",
      "rows": [
        {"label": "Texture Paint Overlays"},
        {"prop": "texture_paint_mode_opacity", "slider": true, "active": "show_overlays"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_vertex_paint = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_vertex_paint", "title": "Vertex Paint", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'VERTEX_PAINT'",
      "rows": [
        {"label": "Vertex Paint Overlays"},
        {"prop": "vertex_paint_mode_opacity", "slider": true, "active": "show_overlays"},
        {"prop": "show_paint_wire", "active": "show_overlays"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_bones = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_bones", "title": "Bones", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'POSE' or (object.mode == 'WEIGHT_PAINT' and pose_object) or (object.mode == 'EDIT' and object.type == 'ARMATURE' and object.display_type == 'WIRE')",
      "rows": [
        {"label": "Armature Overlays"},
        {"prop": "xray_alpha_bone", "text": "Fade Geometry", "leading": "show_xray_bone", "slider": true, "when": "object.mode == 'POSE'", "active": "show_overlays"},
        {"prop": "show_xray_bone", "when": "object.mode == 'WEIGHT_PAINT'", "active": "show_overlays"},
        {"prop": "bone_wire_alpha", "slider": true, "when": "object.mode == 'WEIGHT_PAINT'", "active": "show_overlays and space.shading.type == 'WIREFRAME'"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_edit_curve = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_edit_curve", "title": "Curve Edit Mode", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'EDIT' and object.type == 'CURVE'",
      "rows": [
        {"label": "Curve Edit Mode Overlays"},
        {"prop": "display_handle", "text": "Handles", "active": "show_overlays"},
        {"prop": "normals_length", "text": "Normals", "leading": "show_curve_normals", "slider": true, "active": "show_overlays"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_edit_curves = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_edit_curves", "title": "Curves Edit Mode", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'EDIT' and object.type == 'CURVES'",
      "rows": [
        {"label": "Curves Edit Mode Overlays"},
        {"prop": "display_handle", "text": "Handles", "active": "show_overlays"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_overlay_sculpt_curves = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_sculpt_curves", "title": "Sculpt", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object.mode == 'SCULPT_CURVES'",
      "rows": [
        {"label": "Curve Sculpt Overlays"},
        {"prop": "sculpt_mode_mask_opacity", "text": "Selection Opacity", "slider": true, "active": "show_overlays"},
        {"prop": "sculpt_curves_cage_opacity", "text": "Cage Opacity", "leading": "show_sculpt_curves_cage", "slider": true, "active": "show_overlays"}
      ]
    }
  ]
}
)JSON";

/** Grease Pencil Options (`VIEW3D_PT_overlay_grease_pencil_options`) and its Canvas child: the
 * heading names the mode as Blender's does (one label per mode), then the mode's own rows. */
static const char *const k_popover_overlay_grease_pencil = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_overlay_grease_pencil_options", "title": "Grease Pencil Options", "closed": false, "hide_header": true, "data": "space.overlay", "when": "object and object.type == 'GREASEPENCIL'",
      "rows": [
        {"label": "Draw Grease Pencil", "when": "object.mode == 'PAINT_GREASE_PENCIL'"},
        {"label": "Edit Grease Pencil", "when": "object.mode == 'EDIT'"},
        {"label": "Weight Grease Pencil", "when": "object.mode == 'WEIGHT_GREASE_PENCIL'"},
        {"label": "Grease Pencil", "when": "object.mode == 'OBJECT'"},
        {"label": "Sculpt Grease Pencil", "when": "object.mode == 'SCULPT_GREASE_PENCIL'"},
        {"label": "Vertex Grease Pencil", "when": "object.mode == 'VERTEX_GREASE_PENCIL'"},
        {"prop": "use_gpencil_onion_skin", "text": "Onion Skin"},
        {"prop": "use_gpencil_onion_skin_active_object", "active": "use_gpencil_onion_skin"},
        {"prop": "gpencil_fade_layer", "text": "Fade Inactive Layers", "leading": "use_gpencil_fade_layers", "slider": true},
        {"prop": "gpencil_fade_objects", "text": "Fade Inactive Objects", "leading": "use_gpencil_fade_objects", "slider": true, "trailing": [{"prop": "use_gpencil_fade_gp_objects", "icon_on": "OUTLINER_OB_GREASEPENCIL", "icon_off": "OUTLINER_OB_GREASEPENCIL"}]},
        {"prop": "use_gpencil_edit_lines", "text": "Edit Lines", "when": "object.mode in {'EDIT', 'SCULPT_GREASE_PENCIL', 'WEIGHT_GREASE_PENCIL', 'VERTEX_GREASE_PENCIL'}"},
        {"prop": "use_gpencil_multiedit_line_only", "text": "Only in Multiframe", "when": "object.mode in {'EDIT', 'SCULPT_GREASE_PENCIL', 'WEIGHT_GREASE_PENCIL', 'VERTEX_GREASE_PENCIL'}"},
        {"prop": "display_handle", "text": "Handles", "when": "object.mode in {'EDIT', 'SCULPT_GREASE_PENCIL', 'WEIGHT_GREASE_PENCIL', 'VERTEX_GREASE_PENCIL'}"},
        {"prop": "use_gpencil_show_directions", "when": "object.mode == 'EDIT'"},
        {"prop": "use_gpencil_show_material_name", "text": "Material Name", "when": "object.mode == 'EDIT'"},
        {"label": "Vertex Paint", "when": "object.mode in {'PAINT_GREASE_PENCIL', 'VERTEX_GREASE_PENCIL'}"},
        {"prop": "gpencil_vertex_paint_opacity", "slider": true, "when": "object.mode in {'PAINT_GREASE_PENCIL', 'VERTEX_GREASE_PENCIL'}", "enabled": "space.shading.type not in {'WIREFRAME', 'RENDERED'}"}
      ]
    },
    {
      "id": "VIEW3D_PT_overlay_grease_pencil_canvas_options", "title": "Canvas", "closed": false, "data": "space.overlay", "when": "object and object.type == 'GREASEPENCIL'",
      "rows": [
        {"prop": "gpencil_grid_opacity", "text": "Canvas", "leading": "use_gpencil_grid", "slider": true, "active": "use_gpencil_grid", "trailing": [{"prop": "use_gpencil_canvas_xray", "icon_on": "XRAY", "icon_off": "XRAY"}]},
        {"prop": "gpencil_grid_subdivisions", "active": "use_gpencil_grid"},
        {"prop": "gpencil_grid_color", "text": "-", "active": "use_gpencil_grid"},
        {"prop": "gpencil_grid_scale", "expand": true, "active": "use_gpencil_grid"},
        {"prop": "gpencil_grid_offset", "expand": true, "active": "use_gpencil_grid"}
      ]
    }
  ]
}
)JSON";

/** Viewport Shading (`VIEW3D_PT_shading` and its children in Blender's order: Lighting, Color,
 * Options with Shadow Settings, Cavity with SSAO Settings, Render Pass, Cycles' Lighting / Render
 * Pass / Debug, Compositor), each with its poll for the shading type and engine. */
static const char *const k_popover_shading = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_shading", "title": "Shading", "closed": false, "hide_header": true, "data": "space.shading",
      "rows": [
        {"label": "Viewport Shading"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_shading_lighting", "title": "Lighting", "closed": false, "data": "space.shading", "when": "space.shading.type in {'SOLID', 'MATERIAL'} or (space.shading.type == 'RENDERED' and engine == 'BLENDER_EEVEE')",
          "rows": [
            {"prop": "light", "text": "-", "expand": true, "when": "type == 'SOLID'"},
            {"prop": "studio_light", "text": "-", "icon_view": true, "when": "type == 'SOLID' and light == 'STUDIO' and not preferences.system.use_studio_light_edit"},
            {"prop": "preferences.system.use_studio_light_edit", "text": "Disable Studio Light Edit", "toggle": true, "when": "type == 'SOLID' and light == 'STUDIO' and preferences.system.use_studio_light_edit"},
            {"operator": "screen.userpref_show", "text": "Open Preferences...", "icon": "PREFERENCES", "props": {"section": "LIGHTS"}, "when": "type == 'SOLID' and light == 'STUDIO'"},
            {"prop": "use_world_space_lighting", "icon": "WORLD", "toggle": true, "when": "type == 'SOLID' and light == 'STUDIO'"},
            {"prop": "studiolight_rotate_z", "text": "Rotation", "active": "use_world_space_lighting", "when": "type == 'SOLID' and light == 'STUDIO'"},
            {"prop": "studio_light", "text": "-", "icon_view": true, "when": "type == 'SOLID' and light == 'MATCAP'"},
            {"buttons": [{"operator": "screen.userpref_show", "text": "-", "icon": "PREFERENCES", "props": {"section": "LIGHTS"}}, {"operator": "view3d.toggle_matcap_flip", "text": "-", "icon": "ARROW_LEFTRIGHT"}], "when": "type == 'SOLID' and light == 'MATCAP'"},
            {"prop": "use_scene_lights", "when": "type == 'MATERIAL'"},
            {"prop": "use_scene_world", "when": "type == 'MATERIAL'"},
            {"prop": "studio_light", "text": "-", "icon_view": true, "when": "type == 'MATERIAL' and not use_scene_world"},
            {"operator": "screen.userpref_show", "text": "Open Preferences...", "icon": "PREFERENCES", "props": {"section": "LIGHTS"}, "when": "type == 'MATERIAL' and not use_scene_world"},
            {"prop": "use_studiolight_view_rotation", "icon": "WORLD", "toggle": true, "when": "type == 'MATERIAL' and not use_scene_world"},
            {"prop": "studiolight_rotate_z", "text": "Rotation", "when": "type == 'MATERIAL' and not use_scene_world"},
            {"prop": "studiolight_intensity", "when": "type == 'MATERIAL' and not use_scene_world"},
            {"prop": "studiolight_background_alpha", "when": "type == 'MATERIAL' and not use_scene_world"},
            {"prop": "studiolight_background_blur", "when": "type == 'MATERIAL' and not use_scene_world"},
            {"prop": "use_scene_lights_render", "when": "type == 'RENDERED'"},
            {"prop": "use_scene_world_render", "when": "type == 'RENDERED'"},
            {"prop": "studio_light", "text": "-", "icon_view": true, "when": "type == 'RENDERED' and not use_scene_world_render"},
            {"operator": "screen.userpref_show", "text": "Open Preferences...", "icon": "PREFERENCES", "props": {"section": "LIGHTS"}, "when": "type == 'RENDERED' and not use_scene_world_render"},
            {"prop": "studiolight_rotate_z", "text": "Rotation", "when": "type == 'RENDERED' and not use_scene_world_render"},
            {"prop": "studiolight_intensity", "when": "type == 'RENDERED' and not use_scene_world_render"},
            {"prop": "studiolight_background_alpha", "when": "type == 'RENDERED' and not use_scene_world_render"},
            {"prop": "studiolight_background_blur", "when": "type == 'RENDERED' and not use_scene_world_render"}
          ]
        },
        {
          "id": "VIEW3D_PT_shading_color", "title": "Color", "closed": false, "data": "space.shading",
          "rows": [
            {"label": "Wireframe"},
            {"prop": "wireframe_color_type", "text": "-", "expand": true},
            {"separator": true},
            {"label": "Object", "when": "type == 'SOLID'"},
            {"prop": "color_type", "text": "-", "expand": true, "when": "type == 'SOLID'"},
            {"prop": "single_color", "text": "-", "when": "type == 'SOLID' and color_type == 'SINGLE'"},
            {"separator": true, "when": "type == 'SOLID'"},
            {"label": "Background", "when": "type in {'SOLID', 'WIREFRAME'}"},
            {"prop": "background_type", "text": "-", "expand": true, "when": "type in {'SOLID', 'WIREFRAME'}"},
            {"prop": "background_color", "text": "-", "when": "type in {'SOLID', 'WIREFRAME'} and background_type == 'VIEWPORT'"}
          ]
        },
        {
          "id": "VIEW3D_PT_shading_options", "title": "Options", "closed": false, "data": "space.shading", "when": "space.shading.type in {'WIREFRAME', 'SOLID'}",
          "rows": [
            {"prop": "show_backface_culling", "when": "type == 'SOLID'"},
            {"prop": "object_outline_color", "text": "Outline", "leading": "show_object_outline"},
            {"prop": "show_specular_highlight", "text": "Specular Lighting", "when": "type == 'SOLID' and light in {'STUDIO', 'MATCAP'}", "active": "selected_studio_light and selected_studio_light.has_specular_highlight_pass"},
            {"prop": "xray_alpha_wireframe", "text": "X-Ray", "leading": "show_xray_wireframe", "when": "type == 'WIREFRAME'"},
            {"prop": "xray_alpha", "text": "X-Ray", "leading": "show_xray", "when": "type == 'SOLID'"},
            {"prop": "shadow_intensity", "text": "Shadow", "leading": "show_shadows", "active": "not (show_xray and xray_alpha != 1)", "when": "type == 'SOLID'"},
            {"prop": "use_dof", "text": "Depth of Field", "active": "not (show_xray and xray_alpha != 1)", "when": "type == 'SOLID'"}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_shading_options_shadow", "title": "Shadow Settings", "closed": true, "data": "scene.display", "when": "space.shading.type == 'SOLID'",
              "rows": [
                {"prop": "light_direction", "text": "Direction"},
                {"prop": "shadow_shift", "text": "Offset"},
                {"prop": "shadow_focus", "text": "Focus"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_shading_cavity", "title": "Cavity", "closed": true, "data": "space.shading", "header_prop": "show_cavity", "header_active": "not (show_xray and xray_alpha != 1)", "when": "space.shading.type == 'SOLID'",
          "rows": [
            {"prop": "cavity_type", "text": "Type", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
            {"label": "World Space", "when": "cavity_type in {'WORLD', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
            {"prop": "cavity_ridge_factor", "text": "Ridge", "when": "cavity_type in {'WORLD', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
            {"prop": "cavity_valley_factor", "text": "Valley", "when": "cavity_type in {'WORLD', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
            {"label": "Screen Space", "when": "cavity_type in {'SCREEN', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
            {"prop": "curvature_ridge_factor", "text": "Ridge", "when": "cavity_type in {'SCREEN', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
            {"prop": "curvature_valley_factor", "text": "Valley", "when": "cavity_type in {'SCREEN', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_shading_options_ssao", "title": "SSAO Settings", "closed": true, "data": "scene.display", "when": "space.shading.cavity_type in {'WORLD', 'BOTH'}",
              "rows": [
                {"prop": "matcap_ssao_samples"},
                {"prop": "matcap_ssao_distance"},
                {"prop": "matcap_ssao_attenuation"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_shading_render_pass", "title": "Render Pass", "closed": false, "data": "space.shading", "when": "space.shading.type == 'MATERIAL' or (engine == 'BLENDER_EEVEE' and space.shading.type == 'RENDERED')",
          "rows": [
            {"prop": "render_pass", "text": "-"}
          ]
        },
        {
          "id": "CYCLES_VIEW3D_PT_shading_lighting", "title": "Lighting", "closed": false, "data": "space.shading", "when": "engine == 'CYCLES' and space.shading.type == 'RENDERED'",
          "rows": [
            {"prop": "use_scene_lights_render"},
            {"prop": "use_scene_world_render"},
            {"prop": "studio_light", "text": "-", "icon_view": true, "when": "not use_scene_world_render"},
            {"operator": "screen.userpref_show", "text": "Open Preferences...", "icon": "PREFERENCES", "props": {"section": "LIGHTS"}, "when": "not use_scene_world_render"},
            {"prop": "studiolight_rotate_z", "text": "Rotation", "when": "not use_scene_world_render"},
            {"prop": "studiolight_intensity", "when": "not use_scene_world_render"},
            {"prop": "studiolight_background_alpha", "when": "not use_scene_world_render"}
          ]
        },
        {
          "id": "CYCLES_VIEW3D_PT_shading_render_pass", "title": "Render Pass", "closed": false, "data": "space.shading.cycles", "when": "engine == 'CYCLES' and space.shading.type == 'RENDERED'",
          "rows": [
            {"prop": "render_pass", "text": "-"}
          ]
        },
        {
          "id": "CYCLES_VIEW3D_PT_shading_debug", "title": "Debug", "closed": false, "data": "space.shading.cycles", "when": "engine == 'CYCLES' and preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui and space.shading.type == 'RENDERED'",
          "rows": [
            {"prop": "show_active_pixels", "active": "scene.cycles.use_preview_adaptive_sampling"}
          ]
        },
        {
          "id": "VIEW3D_PT_shading_compositor", "title": "Compositor", "closed": false, "data": "space.shading", "when": "space.shading.type in {'MATERIAL', 'RENDERED'}",
          "rows": [
            {"prop": "use_compositor", "text": "-", "expand": true}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** Viewport Gizmos (`VIEW3D_PT_gizmo_display`): Viewport Gizmos, Object Gizmos with the Move
 * orientation, Empty, Light, Camera; greyed as Blender's while gizmos are off. (editors, 12-06:
 * and Touch's "Puck", `preferences.view.show_touch_puck`, after Active Object, not greyed by the
 * gizmos: the user turns the puck off to use a game controller; `space_view3d.py` has it too.) */
static const char *const k_popover_gizmos = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "VIEW3D_PT_gizmo_display", "title": "Gizmos", "closed": false, "hide_header": true, "data": "space",
      "rows": [
        {"label": "Viewport Gizmos", "active": "show_gizmo"},
        {"separator": true},
        {"prop": "show_gizmo_navigate", "text": "Navigate", "active": "show_gizmo"},
        {"prop": "show_gizmo_tool", "text": "Active Tools", "active": "show_gizmo"},
        {"prop": "show_gizmo_modifier", "text": "Active Modifier", "active": "show_gizmo"},
        {"prop": "show_gizmo_context", "text": "Active Object", "active": "show_gizmo"},
        {"separator": true},
        {"label": "Touch"},
        {"prop": "preferences.view.show_touch_puck", "text": "Puck"},
        {"prop": "preferences.view.show_touch_undo_redo", "text": "Undo and Redo"},
        {"separator": true},
        {"label": "Object Gizmos", "active": "show_gizmo and show_gizmo_context"},
        {"prop": "scene.transform_orientation_slots[1].type", "text": "-", "active": "show_gizmo and show_gizmo_context"},
        {"prop": "show_gizmo_object_translate", "text": "Move", "active": "show_gizmo and show_gizmo_context"},
        {"prop": "show_gizmo_object_rotate", "text": "Rotate", "active": "show_gizmo and show_gizmo_context"},
        {"prop": "show_gizmo_object_scale", "text": "Scale", "active": "show_gizmo and show_gizmo_context"},
        {"separator": true},
        {"label": "Empty", "active": "show_gizmo"},
        {"prop": "show_gizmo_empty_image", "text": "Image", "active": "show_gizmo"},
        {"prop": "show_gizmo_empty_force_field", "text": "Force Field", "active": "show_gizmo"},
        {"label": "Light", "active": "show_gizmo"},
        {"prop": "show_gizmo_light_size", "text": "Size", "active": "show_gizmo"},
        {"prop": "show_gizmo_light_look_at", "text": "Look At", "active": "show_gizmo"},
        {"label": "Camera", "active": "show_gizmo"},
        {"prop": "show_gizmo_camera_lens", "text": "Lens", "active": "show_gizmo"},
        {"prop": "show_gizmo_camera_dof_distance", "text": "Focus Distance", "active": "show_gizmo"}
      ]
    }
  ]
}
)JSON";

/** The transform group's and Edit Mode's popovers (`space_view3d.py`, `space_view3d_toolbar.py`):
 * Mesh Options (`VIEW3D_PT_tools_meshedit_options`: Transform with Mirror and Auto Merge, UVs),
 * Snapping (`VIEW3D_PT_snapping`: Snap Base, the Snap Target lists (multi-select), the elements'
 * own options, Target Selection, Affect, Rotation Increment) and Proportional Editing
 * (`VIEW3D_PT_proportional_edit`), with each mode's rows and Blender's greying. */
static const char *const k_popover_mesh_options = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_tools_meshedit_options_transform", "title": "Transform", "closed": false, "data": "scene.tool_settings", "when": "object",
      "rows": [
        {"prop": "use_transform_correct_face_attributes"},
        {"prop": "use_transform_correct_keep_connected", "active": "use_transform_correct_face_attributes"},
        {"separator": true},
        {"prop": "object.data.use_mirror_x", "with": ["object.data.use_mirror_y", "object.data.use_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"},
        {"prop": "object.data.use_mirror_topology", "active": "object.data.use_mirror_x or object.data.use_mirror_y or object.data.use_mirror_z"},
        {"separator": true},
        {"prop": "use_mesh_automerge", "text": "Auto Merge"},
        {"prop": "use_mesh_automerge_and_split", "active": "use_mesh_automerge"},
        {"prop": "double_threshold", "text": "Threshold", "active": "use_mesh_automerge"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_meshedit_options_uvs", "title": "UVs", "closed": false, "data": "scene.tool_settings",
      "rows": [
        {"prop": "use_edge_path_live_unwrap"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_snapping = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_snapping", "title": "Snapping", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "Snap Base"},
        {"prop": "snap_target", "text": "-", "expand": true},
        {"label": "Snap Target"},
        {"prop": "snap_elements_base", "text": "-", "expand": true},
        {"label": "Snap Target for Individual Elements"},
        {"prop": "snap_elements_individual", "text": "-", "expand": true},
        {"separator": true},
        {"prop": "use_snap_grid_absolute", "when": "'INCREMENT' in snap_elements"},
        {"prop": "use_snap_peel_object", "when": "'VOLUME' in snap_elements"},
        {"prop": "use_snap_to_same_target", "when": "'FACE_NEAREST' in snap_elements"},
        {"prop": "snap_face_nearest_steps", "when": "'FACE_NEAREST' in snap_elements and object.mode == 'EDIT'"},
        {"separator": true},
        {"prop": "use_snap_align_rotation"},
        {"prop": "use_snap_backface_culling"},
        {"separator": true},
        {"label": "Target Selection", "when": "object"},
        {"prop": "use_snap_self", "text": "Include Active", "icon": "EDITMODE_HLT", "toggle": true, "when": "object and object.mode == 'EDIT' and object.type not in {'LATTICE', 'META', 'FONT'}"},
        {"prop": "use_snap_edit", "text": "Include Edited", "icon": "OUTLINER_DATA_MESH", "toggle": true, "when": "object and object.mode == 'EDIT' and object.type not in {'LATTICE', 'META', 'FONT'}"},
        {"prop": "use_snap_nonedit", "text": "Include Non-Edited", "icon": "OUTLINER_OB_MESH", "toggle": true, "when": "object and object.mode == 'EDIT' and object.type not in {'LATTICE', 'META', 'FONT'}"},
        {"prop": "use_snap_selectable", "text": "Exclude Non-Selectable", "icon": "RESTRICT_SELECT_OFF", "toggle": true, "when": "object"},
        {"label": "Affect"},
        {"prop": "use_snap_translate", "with": ["use_snap_rotate", "use_snap_scale"], "labels": ["Move", "Rotate", "Scale"], "text": "-"},
        {"label": "Rotation Increment"},
        {"prop": "snap_angle_increment_3d", "text": "-"},
        {"prop": "snap_angle_increment_3d_precision", "text": "-"}
      ]
    }
  ]
}
)JSON";

/** -=S=- (12-06, the user: "the preference window still looks like blender in touch mode";
 * decision 40): Preferences' sections as native rows, Blender's panels in its order
 * (`space_userpref.py`, `USERPREF_PT_interface_*`, `USERPREF_PT_viewport_*`), shown by the native
 * Preferences sheet (`sharit_preferences.mm`). */
static const char *const k_prefs_interface = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_interface_style", "title": "Interface Style", "closed": false, "data": "preferences.view",
      "rows": [
        {"prop": "interface_style", "text": "-", "expand": true},
        {"prop": "startup_interface", "text": "Startup Interface", "expand": true}
      ]
    },
    {
      "id": "USERPREF_PT_interface_display", "title": "Display", "closed": false, "data": "preferences.view",
      "rows": [
        {"prop": "ui_scale", "text": "Resolution Scale"},
        {"prop": "ui_line_width", "text": "Line Width"},
        {"prop": "show_splash", "text": "Splash Screen"},
        {"prop": "show_developer_ui"},
        {"separator": true},
        {"prop": "show_tooltips", "text": "User Tooltips", "heading": "Tooltips"},
        {"prop": "show_tooltips_python", "active": "show_tooltips"},
        {"separator": true},
        {"prop": "preferences.use_recent_searches", "text": "Sort by Most Recent", "heading": "Search"},
        {"prop": "preferences.show_hidden_ids", "text": "Show Hidden"}
      ]
    },
    {
      "id": "USERPREF_PT_interface_editors", "title": "Editors", "closed": false, "data": "preferences.view",
      "rows": [
        {"prop": "preferences.system.use_region_overlap"},
        {"prop": "show_area_handle", "heading": "Show"},
        {"prop": "show_number_arrows", "text": "Numeric Input Arrows"},
        {"prop": "show_navigate_ui"},
        {"prop": "border_width"},
        {"prop": "color_picker_type"},
        {"prop": "header_align"},
        {"prop": "factor_display_type"}
      ],
      "children": [
        {
          "id": "USERPREF_PT_interface_temporary_windows", "title": "Temporary Editors", "closed": true, "data": "preferences.view",
          "rows": [
            {"prop": "render_display_type", "text": "Render In"},
            {"prop": "filebrowser_display_type", "text": "File Browser"},
            {"prop": "preferences_display_type", "text": "Preferences"}
          ]
        },
        {
          "id": "USERPREF_PT_interface_statusbar", "title": "Status Bar", "closed": true, "data": "preferences.view",
          "rows": [
            {"prop": "show_statusbar_stats", "text": "Scene Statistics", "heading": "Show"},
            {"prop": "show_statusbar_scene_duration", "text": "Scene Duration"},
            {"prop": "show_statusbar_memory", "text": "System Memory"},
            {"prop": "show_statusbar_vram", "text": "Video Memory"},
            {"prop": "show_extensions_updates", "text": "Extensions Updates"},
            {"prop": "show_statusbar_version", "text": "Blender Version"}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_interface_translation", "title": "Language", "closed": false, "data": "preferences.view",
      "rows": [
        {"prop": "language"},
        {"prop": "use_translate_tooltips", "text": "Tooltips", "heading": "Translate"},
        {"prop": "use_translate_interface", "text": "Interface"},
        {"prop": "use_translate_reports", "text": "Reports"},
        {"prop": "use_translate_new_dataname", "text": "New Data"},
        {"prop": "date_format"},
        {"prop": "time_format", "text": "Time"}
      ]
    },
    {
      "id": "USERPREF_PT_interface_accessibility", "title": "Accessibility", "closed": true, "data": "preferences.view",
      "rows": [
        {"prop": "use_reduce_motion"}
      ]
    },
    {
      "id": "USERPREF_PT_interface_text", "title": "Text Rendering", "closed": true, "data": "preferences.view",
      "rows": [
        {"prop": "use_text_antialiasing", "text": "Anti-Aliasing"},
        {"prop": "use_text_render_subpixelaa", "text": "Subpixel Anti-Aliasing", "active": "use_text_antialiasing"},
        {"prop": "text_hinting", "text": "Hinting", "active": "use_text_antialiasing"},
        {"prop": "font_path_ui"},
        {"prop": "font_path_ui_mono"}
      ]
    },
    {
      "id": "USERPREF_PT_interface_menus", "title": "Menus", "closed": true, "data": "preferences.view",
      "rows": [
        {"prop": "menu_close_leave"}
      ],
      "children": [
        {
          "id": "USERPREF_PT_interface_menus_mouse_over", "title": "Open on Mouse Over", "closed": false, "data": "preferences.view", "header_prop": "use_mouse_over_open",
          "rows": [
            {"prop": "open_toplevel_delay", "text": "Top Level", "active": "use_mouse_over_open"},
            {"prop": "open_sublevel_delay", "text": "Sub Level", "active": "use_mouse_over_open"}
          ]
        },
        {
          "id": "USERPREF_PT_interface_menus_pie", "title": "Pie Menus", "closed": false, "data": "preferences.view",
          "rows": [
            {"prop": "pie_animation_timeout"},
            {"prop": "pie_tap_timeout"},
            {"prop": "pie_initial_timeout"},
            {"prop": "pie_menu_radius"},
            {"prop": "pie_menu_threshold"},
            {"prop": "pie_menu_confirm"}
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_prefs_viewport = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_viewport_display", "title": "Display", "closed": false, "data": "preferences.view",
      "rows": [
        {"prop": "show_object_info", "text": "Object Info", "heading": "Text Info Overlay"},
        {"prop": "show_view_name", "text": "View Name"},
        {"prop": "show_playback_fps", "text": "Playback Frame Rate (FPS)"},
        {"prop": "playback_fps_samples", "text": "Samples", "active": "show_playback_fps"},
        {"separator": true},
        {"prop": "gizmo_size"},
        {"prop": "lookdev_sphere_size"},
        {"separator": true},
        {"prop": "mini_axis_type", "text": "3D Viewport Axes"},
        {"prop": "mini_axis_size", "text": "Size", "when": "mini_axis_type == 'MINIMAL'"},
        {"prop": "mini_axis_brightness", "text": "Brightness", "when": "mini_axis_type == 'MINIMAL'"},
        {"prop": "gizmo_size_navigate_v3d", "text": "Size", "when": "mini_axis_type == 'GIZMO'"},
        {"separator": true},
        {"prop": "use_fresnel_edit", "heading": "Fresnel"}
      ]
    },
    {
      "id": "USERPREF_PT_viewport_quality", "title": "Quality", "closed": false, "data": "preferences.system",
      "rows": [
        {"prop": "viewport_aa"},
        {"prop": "use_overlay_smooth_wire", "text": "Overlay", "heading": "Smooth Wires"},
        {"prop": "use_edit_mode_smooth_wire", "text": "Edit Mode"},
        {"prop": "use_rt_shadows", "text": "Hardware Raytracing", "heading": "Shadows"}
      ]
    },
    {
      "id": "USERPREF_PT_viewport_textures", "title": "Textures", "closed": false, "data": "preferences.system",
      "rows": [
        {"prop": "gl_texture_limit", "text": "Limit Size"},
        {"prop": "anisotropic_filter"},
        {"prop": "gl_clip_alpha", "slider": true}
      ]
    },
    {
      "id": "USERPREF_PT_viewport_subdivision", "title": "Subdivision", "closed": true, "data": "preferences.system",
      "rows": [
        {"prop": "use_gpu_subdivision"}
      ]
    }
  ]
}
)JSON";

static const char *const k_prefs_editing = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_edit_objects", "title": "Objects", "closed": false, "data": "preferences.edit",
      "rows": [],
      "children": [
        {
          "id": "USERPREF_PT_edit_objects_new", "title": "New Objects", "closed": false, "data": "preferences.edit",
          "rows": [
            {"prop": "material_link", "text": "Link Materials To"},
            {"prop": "object_align", "text": "Align To"},
            {"prop": "use_enter_edit_mode", "text": "Enter Edit Mode"},
            {"prop": "collection_instance_empty_size", "text": "Instance Empty Size"}
          ]
        },
        {
          "id": "USERPREF_PT_edit_objects_duplicate_data", "title": "Copy on Duplicate", "closed": true, "data": "preferences.edit",
          "rows": [
            {"prop": "use_duplicate_action", "text": "Action", "icon": "ACTION"},
            {"prop": "use_duplicate_armature", "text": "Armature", "icon": "OUTLINER_DATA_ARMATURE"},
            {"prop": "use_duplicate_camera", "text": "Camera", "icon": "OUTLINER_DATA_CAMERA"},
            {"prop": "use_duplicate_curve", "text": "Curve", "icon": "OUTLINER_DATA_CURVE"},
            {"prop": "use_duplicate_curves", "text": "Curves", "icon": "OUTLINER_DATA_CURVES"},
            {"prop": "use_duplicate_grease_pencil", "text": "Grease Pencil", "icon": "OUTLINER_OB_GREASEPENCIL"},
            {"prop": "use_duplicate_lattice", "text": "Lattice", "icon": "OUTLINER_DATA_LATTICE"},
            {"prop": "use_duplicate_light", "text": "Light", "icon": "OUTLINER_DATA_LIGHT"},
            {"prop": "use_duplicate_lightprobe", "text": "Light Probe", "icon": "OUTLINER_DATA_LIGHTPROBE"},
            {"prop": "use_duplicate_material", "text": "Material", "icon": "MATERIAL_DATA"},
            {"prop": "use_duplicate_mesh", "text": "Mesh", "icon": "OUTLINER_DATA_MESH"},
            {"prop": "use_duplicate_metaball", "text": "Metaball", "icon": "OUTLINER_DATA_META"},
            {"prop": "use_duplicate_node_tree", "text": "Node Tree", "icon": "NODETREE"},
            {"prop": "use_duplicate_particle", "text": "Particle", "icon": "PARTICLES"},
            {"prop": "use_duplicate_pointcloud", "text": "Point Cloud", "icon": "OUTLINER_DATA_POINTCLOUD"},
            {"prop": "use_duplicate_speaker", "text": "Speaker", "icon": "OUTLINER_DATA_SPEAKER"},
            {"prop": "use_duplicate_surface", "text": "Surface", "icon": "OUTLINER_DATA_SURFACE"},
            {"prop": "use_duplicate_text", "text": "Text", "icon": "OUTLINER_DATA_FONT"},
            {"prop": "use_duplicate_volume", "text": "Volume", "icon": "OUTLINER_DATA_VOLUME"}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_edit_cursor", "title": "3D Cursor", "closed": false, "data": "preferences.edit",
      "rows": [
        {"prop": "use_mouse_depth_cursor", "text": "Surface Project", "heading": "Cursor"},
        {"prop": "use_cursor_lock_adjust", "text": "Lock Adjust"}
      ]
    },
    {
      "id": "USERPREF_PT_edit_annotations", "title": "Annotations", "closed": false, "data": "preferences.edit",
      "rows": [
        {"prop": "grease_pencil_default_color", "text": "Default Color"},
        {"prop": "grease_pencil_eraser_radius", "text": "Eraser Radius"}
      ]
    },
    {
      "id": "USERPREF_PT_edit_weight_paint", "title": "Weight Paint", "closed": true, "data": "preferences.view",
      "rows": [
        {"prop": "use_weight_color_range", "text": "Custom Gradient"},
        {"ramp": "weight_color_range", "text": "-", "active": "use_weight_color_range"}
      ]
    },
    {
      "id": "USERPREF_PT_edit_gpencil", "title": "Grease Pencil", "closed": true, "data": "preferences.edit",
      "rows": [
        {"prop": "grease_pencil_manhattan_distance", "text": "Manhattan", "heading": "Distance"},
        {"prop": "grease_pencil_euclidean_distance", "text": "Euclidean"}
      ]
    },
    {
      "id": "USERPREF_PT_edit_text_editor", "title": "Text Editor", "closed": true, "data": "preferences.edit",
      "rows": [
        {"prop": "use_text_edit_auto_close"}
      ]
    },
    {
      "id": "USERPREF_PT_edit_node_editor", "title": "Node Editor", "closed": true, "data": "preferences.edit",
      "rows": [
        {"prop": "node_use_insert_offset", "text": "Auto-Offset"},
        {"prop": "node_margin", "text": "Margin", "active": "node_use_insert_offset"},
        {"prop": "node_preview_resolution", "text": "Preview Resolution"}
      ]
    },
    {
      "id": "USERPREF_PT_edit_sequence_editor", "title": "Video Sequencer", "closed": true, "data": "preferences.edit",
      "rows": [
        {"prop": "clamp_strips_by_default"}
      ],
      "children": [
        {
          "id": "USERPREF_PT_edit_sequence_editor_new_strips", "title": "New Strips", "closed": false, "data": "preferences.edit",
          "rows": [
            {"prop": "default_strip_length", "text": "Strip Length"},
            {"prop": "connect_strips_by_default", "text": "Connect Movie Strips"}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_edit_misc", "title": "Miscellaneous", "closed": true, "data": "preferences.edit",
      "rows": [
        {"prop": "sculpt_paint_overlay_color", "text": "Sculpt Overlay Color"}
      ]
    }
  ]
}
)JSON";

static const char *const k_prefs_animation = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_animation_timeline", "title": "Timeline", "closed": false, "data": "preferences.view",
      "rows": [
        {"prop": "view2d_grid_spacing_min", "text": "Minimum Grid Spacing"},
        {"prop": "timecode_style"},
        {"prop": "view_frame_type"},
        {"prop": "view_frame_seconds", "when": "view_frame_type == 'SECONDS'"},
        {"prop": "view_frame_keyframes", "when": "view_frame_type == 'KEYFRAMES'"}
      ],
      "children": [
        {
          "id": "USERPREF_PT_animation_timeline_advanced", "title": "Advanced", "closed": true, "data": "preferences.edit",
          "rows": [
            {"prop": "use_negative_frames"},
            {"label": "Negative frames can cause issues with audio playback and exporters.", "icon": "STATUS_WARNING_FILLED", "active": "use_negative_frames"}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_animation_keyframes", "title": "Keyframes", "closed": false, "data": "preferences.edit",
      "rows": [
        {"prop": "key_insert_channels", "expand": true},
        {"prop": "use_keyframe_insert_needed", "with": ["use_auto_keyframe_insert_needed"], "labels": ["Manual", "Auto"], "text": "Only Insert Needed"},
        {"prop": "use_visual_keying", "heading": "Keyframing"},
        {"prop": "use_auto_keying", "text": "Enable in New Scenes", "heading": "Auto-Keyframing"},
        {"prop": "use_auto_keying_warning", "text": "Show Warning"},
        {"prop": "use_keyframe_insert_available", "text": "Only Insert Available"}
      ]
    },
    {
      "id": "USERPREF_PT_animation_fcurves", "title": "F-Curves", "closed": false, "data": "preferences.edit",
      "rows": [
        {"prop": "fcurve_unselected_alpha", "text": "Unselected Opacity"},
        {"prop": "fcurve_new_auto_smoothing", "text": "Default Smoothing Mode"},
        {"prop": "keyframe_new_interpolation_type", "text": "Default Interpolation"},
        {"prop": "keyframe_new_handle_type", "text": "Default Handles"},
        {"prop": "use_insertkey_xyz_to_rgb", "text": "XYZ to RGB"},
        {"prop": "use_anim_channel_group_colors"},
        {"prop": "show_only_selected_curve_keyframes"},
        {"prop": "use_fcurve_high_quality_drawing"}
      ]
    }
  ]
}
)JSON";

static const char *const k_prefs_input = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_input_touch", "title": "Touch", "closed": false, "data": "preferences.inputs",
      "rows": [
        {"prop": "work_with", "text": "Work With", "expand": true}
      ]
    },
    {
      "id": "USERPREF_PT_input_keyboard", "title": "Keyboard", "closed": false, "data": "preferences.inputs",
      "rows": [
        {"prop": "use_emulate_numpad"},
        {"prop": "use_numeric_input_advanced"}
      ]
    },
    {
      "id": "USERPREF_PT_input_mouse", "title": "Mouse", "closed": false, "data": "preferences.inputs",
      "rows": [
        {"prop": "use_mouse_emulate_3_button", "text": "Emulate 3 Button Mouse"},
        {"prop": "mouse_emulate_3_button_modifier", "text": "Modifier", "active": "use_mouse_emulate_3_button"},
        {"prop": "use_mouse_continuous"},
        {"prop": "use_drag_immediately"},
        {"prop": "mouse_double_click_time", "text": "Double Click Speed"},
        {"prop": "drag_threshold_mouse"},
        {"prop": "drag_threshold_tablet"},
        {"prop": "drag_threshold"},
        {"prop": "move_threshold"}
      ]
    },
    {
      "id": "USERPREF_PT_input_tablet", "title": "Tablet", "closed": false, "data": "preferences.inputs",
      "rows": [
        {"prop": "pressure_threshold_max"},
        {"prop": "pressure_softness"},
        {"prop": "show_tablet_debug_values", "when": "preferences.experimental.use_paint_debug and preferences.view.show_developer_ui"}
      ]
    }
  ]
}
)JSON";

static const char *const k_prefs_system = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_system_network", "title": "Network", "closed": false, "data": "preferences.system",
      "rows": [
        {"prop": "use_online_access", "text": "Allow Online Access"},
        {"prop": "network_timeout", "text": "Time Out"},
        {"prop": "network_connection_limit", "text": "Connection Limit"}
      ]
    },
    {
      "id": "USERPREF_PT_system_memory", "title": "Memory & Limits", "closed": false, "data": "preferences.system",
      "rows": [
        {"prop": "preferences.edit.undo_steps", "text": "Undo Steps"},
        {"prop": "preferences.edit.undo_memory_limit", "text": "Undo Memory Limit"},
        {"prop": "preferences.edit.use_global_undo"},
        {"separator": true},
        {"prop": "scrollback", "text": "Console Scrollback Lines"},
        {"separator": true},
        {"prop": "texture_time_out", "text": "Texture Time Out"},
        {"prop": "texture_collection_rate", "text": "Garbage Collection Rate"},
        {"separator": true},
        {"prop": "vbo_time_out", "text": "VBO Time Out"},
        {"prop": "vbo_collection_rate", "text": "Garbage Collection Rate"},
        {"separator": true},
        {"prop": "nodes_stack_limit"}
      ]
    },
    {
      "id": "USERPREF_PT_system_video_sequencer", "title": "Video Sequencer", "closed": false, "data": "preferences.system",
      "rows": [
        {"prop": "memory_cache_limit"},
        {"separator": true},
        {"prop": "sequencer_proxy_setup"},
        {"separator": true},
        {"prop": "use_hardware_video_decoding"}
      ]
    },
    {
      "id": "USERPREF_PT_system_sound", "title": "Sound", "closed": true, "data": "preferences.system",
      "rows": [
        {"prop": "audio_device"},
        {"prop": "audio_channels", "text": "Channels", "active": "audio_device not in {'SOUND_NONE', 'NONE', 'None', ''}"},
        {"prop": "audio_mixing_buffer", "text": "Mixing Buffer", "active": "audio_device not in {'SOUND_NONE', 'NONE', 'None', ''}"},
        {"prop": "audio_sample_rate", "text": "Sample Rate", "active": "audio_device not in {'SOUND_NONE', 'NONE', 'None', ''}"},
        {"prop": "audio_sample_format", "text": "Sample Format", "active": "audio_device not in {'SOUND_NONE', 'NONE', 'None', ''}"}
      ]
    }
  ]
}
)JSON";

static const char *const k_prefs_save_load = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_saveload_blend", "title": "Blend Files", "closed": false, "data": "preferences.filepaths",
      "rows": [
        {"prop": "preferences.view.use_save_prompt", "heading": "Save"},
        {"prop": "save_modified_images"},
        {"prop": "save_version"},
        {"prop": "recent_files"},
        {"separator": true},
        {"prop": "use_auto_save_temporary_files", "text": "Auto-Save"},
        {"prop": "auto_save_time", "text": "Timer (Minutes)", "active": "use_auto_save_temporary_files"},
        {"separator": true},
        {"prop": "file_preview_type"},
        {"separator": true},
        {"prop": "use_relative_paths", "heading": "Default To"},
        {"prop": "use_file_compression"},
        {"prop": "use_load_ui"},
        {"prop": "preferences.use_project_remember", "heading": "Startup"},
        {"prop": "use_tabs_as_spaces", "heading": "Text Files"}
      ]
    },
    {
      "id": "USERPREF_PT_saveload_file_browser", "title": "File Browser", "closed": false, "data": "preferences.filepaths",
      "rows": [
        {"prop": "show_recent_locations", "text": "Recent", "heading": "Show Locations"},
        {"prop": "show_system_bookmarks", "text": "System"},
        {"prop": "use_filter_files", "heading": "Defaults"},
        {"prop": "show_hidden_files_datablocks"}
      ]
    }
  ]
}
)JSON";

/** Preferences > File Paths (`space_userpref.py`, the `USERPREF_PT_file_paths_*` panels): every
 * path a path row (the field and the system picker's folder button). Script Directories: one
 * item per directory, its Remove by the item's place (Blender's `.index = i`). Development only
 * with Developer Extras, as its poll. */
static const char *const k_prefs_file_paths = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_file_paths_data", "title": "Data", "closed": false, "data": "preferences.filepaths",
      "rows": [
        {"prop": "font_directory", "text": "Fonts"},
        {"prop": "texture_directory", "text": "Textures"},
        {"prop": "sound_directory", "text": "Sounds"},
        {"prop": "temporary_directory", "text": "Temporary Files"}
      ],
      "children": [
        {
          "id": "USERPREF_PT_file_paths_render", "title": "Render", "closed": false,
          "rows": [
            {"prop": "texture_cache_directory", "text": "Texture Cache"},
            {"prop": "render_output_directory", "text": "Render Output"},
            {"prop": "render_cache_directory", "text": "Render Cache"}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_file_paths_script_directories", "title": "Script Directories", "closed": false, "data": "preferences.filepaths",
      "rows": [
        {"operator": "preferences.script_directory_add", "text": "Add", "icon": "ADD"}
      ],
      "children": [
        {
          "id": "SHARIT_PT_script_directory", "title": "Script Directory",
          "each": "script_directories",
          "rows": [
            {"prop": "name", "text": "Name"},
            {"prop": "directory", "text": "Path"},
            {"operator": "preferences.script_directory_remove", "text": "Remove", "icon": "X", "props": {"index": "@each_index"}}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_file_paths_applications", "title": "Applications", "closed": true, "data": "preferences.filepaths",
      "rows": [
        {"prop": "image_editor", "text": "Image Editor"},
        {"prop": "animation_player_preset", "text": "Animation Player"},
        {"prop": "animation_player", "text": "Player", "when": "animation_player_preset == 'CUSTOM'"}
      ],
      "children": [
        {
          "id": "USERPREF_PT_text_editor", "title": "Text Editor", "closed": false,
          "header_preset": {"subdir": "text_editor", "menu": "USERPREF_PT_text_editor_presets", "add": "text_editor.preset_add"},
          "rows": [
            {"prop": "text_editor", "text": "Program"},
            {"prop": "text_editor_args", "text": "Arguments"}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_file_paths_development", "title": "Development", "closed": true, "data": "preferences.filepaths",
      "when": "preferences.view.show_developer_ui",
      "rows": [
        {"prop": "i18n_branches_directory", "text": "I18n Branches"}
      ]
    }
  ]
}
)JSON";

/** Preferences > Lights (`space_userpref.py`, `StudioLightPanelMixin` and its panels): MatCaps,
 * HDRIs and Studio Lights, each with Blender's Install... and the user's own lights of its kind
 * (`is_user_defined`), each by its name with its Remove (and Studio's Copy Settings); then the
 * Studio Lights Editor (`USERPREF_PT_studiolight_light_editor`). (The lights' preview pictures
 * and the "No custom ... configured" lines are not shown: names only.) */
static const char *const k_prefs_lights = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_studiolight_matcaps", "title": "MatCaps", "closed": false, "data": "preferences",
      "rows": [
        {"operator": "preferences.studiolight_install", "text": "Install...", "icon": "IMPORT", "props": {"type": "MATCAP"}}
      ],
      "children": [
        {
          "id": "SHARIT_PT_studiolight_matcap", "title": "MatCap", "each": "studio_lights",
          "when": "is_user_defined and type == 'MATCAP'",
          "rows": [
            {"operator": "preferences.studiolight_uninstall", "text": "Remove", "icon": "REMOVE", "props": {"index": "@data:index"}}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_studiolight_world", "title": "HDRIs", "closed": false, "data": "preferences",
      "rows": [
        {"operator": "preferences.studiolight_install", "text": "Install...", "icon": "IMPORT", "props": {"type": "WORLD"}}
      ],
      "children": [
        {
          "id": "SHARIT_PT_studiolight_world", "title": "HDRI", "each": "studio_lights",
          "when": "is_user_defined and type == 'WORLD'",
          "rows": [
            {"operator": "preferences.studiolight_uninstall", "text": "Remove", "icon": "REMOVE", "props": {"index": "@data:index"}}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_studiolight_lights", "title": "Studio Lights", "closed": false, "data": "preferences",
      "rows": [
        {"operator": "preferences.studiolight_install", "text": "Install...", "icon": "IMPORT", "props": {"type": "STUDIO", "filter_glob": ".sl"}}
      ],
      "children": [
        {
          "id": "SHARIT_PT_studiolight_studio", "title": "Studio Light", "each": "studio_lights",
          "when": "is_user_defined and type == 'STUDIO'",
          "rows": [
            {"operator": "preferences.studiolight_uninstall", "text": "Remove", "icon": "REMOVE", "props": {"index": "@data:index"}},
            {"operator": "preferences.studiolight_copy_settings", "text": "Copy Settings", "icon": "IMPORT", "props": {"index": "@data:index"}}
          ]
        },
        {
          "id": "USERPREF_PT_studiolight_light_editor", "title": "Editor", "closed": true, "data": "preferences.system",
          "rows": [
            {"prop": "use_studio_light_edit"},
            {"operator": "preferences.studiolight_new", "text": "Save as Studio light", "icon": "FILE_TICK"},
            {"prop": "light_ambient"}
          ],
          "children": [
            {
              "id": "SHARIT_PT_studiolight_solid_light", "title": "Light", "each": "solid_lights",
              "rows": [
                {"prop": "use", "text": "Use Light"},
                {"prop": "diffuse_color", "text": "Diffuse", "active": "use"},
                {"prop": "specular_color", "text": "Specular", "active": "use"},
                {"prop": "smooth", "active": "use"},
                {"prop": "direction", "active": "use"}
              ]
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

/** Preferences > Buy Me Coffee (`space_userpref.py`, `USERPREF_PT_donate`): its sentence, the
 * button (`wm.sharit_support_open`: the link, greyed out while there is none; its name is the
 * section's, `BLI_sharit_support.hh`) and the Apple Pay way (`sharit.donate_apple_pay`, in a build
 * with it; greyed out while it can't pay). */
static const char *const k_prefs_donate = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_donate", "title": "Support -=S=-", "closed": false, "data": "preferences",
      "rows": [
        {"label": "-=S=- is free and open source. If it helps your work, you can support its development."},
        {"operator": "wm.sharit_support_open", "icon": "FUND"},
        {"operator": "sharit.donate_apple_pay"}
      ]
    }
  ]
}
)JSON";

/** Preferences > Navigation (`space_userpref.py`, `USERPREF_PT_navigation_*`): Orbit & Pan,
 * Zoom, Fly & Walk (Walk and Gravity while Walk), and Gamepad (its switch in the header, the
 * controller and its battery live, its settings, and what the controller does in Touch: since
 * 12-07 the right side mirrors the left). */
static const char *const k_prefs_navigation = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_navigation_orbit", "title": "Orbit & Pan", "closed": false, "data": "preferences.inputs",
      "rows": [
        {"prop": "view_rotate_method", "expand": true, "text": "-"},
        {"prop": "view_rotate_sensitivity_turntable", "when": "view_rotate_method == 'TURNTABLE'"},
        {"prop": "view_rotate_sensitivity_trackball", "when": "view_rotate_method != 'TURNTABLE'"},
        {"prop": "use_rotate_around_active"},
        {"separator": true},
        {"prop": "use_auto_perspective", "text": "Perspective", "heading": "Auto"},
        {"prop": "use_mouse_depth_navigate", "text": "Depth"},
        {"prop": "preferences.view.smooth_view"},
        {"prop": "preferences.view.rotation_angle"}
      ]
    },
    {
      "id": "USERPREF_PT_navigation_zoom", "title": "Zoom", "closed": false, "data": "preferences.inputs",
      "rows": [
        {"prop": "view_zoom_method", "text": "Zoom Method"},
        {"prop": "view_zoom_axis", "when": "view_zoom_method in {'DOLLY', 'CONTINUE'}"},
        {"prop": "use_zoom_to_mouse"},
        {"prop": "invert_mouse_zoom", "text": "Mouse", "heading": "Invert Zoom Direction", "when": "view_zoom_method in {'DOLLY', 'CONTINUE'}"},
        {"prop": "invert_zoom_wheel", "text": "Wheel", "when": "view_zoom_method in {'DOLLY', 'CONTINUE'}"},
        {"prop": "invert_zoom_wheel", "text": "Invert Wheel Zoom Direction", "when": "view_zoom_method not in {'DOLLY', 'CONTINUE'}"}
      ]
    },
    {
      "id": "USERPREF_PT_navigation_fly_walk", "title": "Fly & Walk", "closed": false, "data": "preferences.inputs",
      "rows": [
        {"prop": "navigation_mode", "expand": true, "text": "-"}
      ],
      "children": [
        {
          "id": "USERPREF_PT_navigation_fly_walk_navigation", "title": "Walk", "closed": true, "data": "preferences.inputs.walk_navigation",
          "when": "preferences.inputs.navigation_mode == 'WALK'",
          "rows": [
            {"prop": "use_mouse_reverse"},
            {"prop": "mouse_speed"},
            {"prop": "teleport_time"},
            {"prop": "walk_speed"},
            {"prop": "walk_speed_factor"}
          ]
        },
        {
          "id": "USERPREF_PT_navigation_fly_walk_gravity", "title": "Gravity", "closed": true, "data": "preferences.inputs.walk_navigation",
          "when": "preferences.inputs.navigation_mode == 'WALK'", "header_prop": "use_gravity",
          "rows": [
            {"prop": "view_height", "active": "use_gravity"},
            {"prop": "jump_height", "active": "use_gravity"}
          ]
        }
      ]
    },
    {
      "id": "USERPREF_PT_navigation_gamepad", "title": "Gamepad", "closed": false, "data": "preferences.inputs.gamepad_navigation",
      "header_prop": "use_gamepad",
      "rows": [
        {"auto": "gamepad_status"},
        {"prop": "orbit_speed", "active": "use_gamepad"},
        {"prop": "deadzone", "active": "use_gamepad"},
        {"prop": "use_orbit_selection", "text": "Around Selection", "heading": "Orbit", "active": "use_gamepad"},
        {"prop": "invert_x", "active": "use_gamepad"},
        {"prop": "invert_y", "active": "use_gamepad"},
        {"label": "Left Stick: Orbit"},
        {"label": "Select (-): Frame Selected"},
        {"label": "D-Pad Up: Shift (Smooth)"},
        {"label": "D-Pad Right: Ctrl (Invert)"},
        {"label": "D-Pad Down: Alt"},
        {"label": "D-Pad Left: Quick Menu (hold: the mode's pie)"},
        {"label": "Hold L1 / L2 / both + left stick: Size / Falloff / Strength"},
        {"label": "Stick Click: commit the tool, or open the pie"},
        {"label": "Pie: Left Stick points, Bottom Button picks, Right Button back"},
        {"label": "Pie: L1 / L2 next / previous palette"},
        {"label": "The right side mirrors the left: R1, R2, R3, the right stick, and the face buttons by position as the D-pad"}
      ]
    }
  ]
}
)JSON";

/** Preferences > Asset Libraries (`space_userpref.py` `USERPREF_PT_assets`, and
 * `userpref_asset_libraries_list.cc` with `draw_active_library_settings`): Blender's "Internet
 * Access Required" notice, the built-in Essentials (Include Online Essentials), Add, and each
 * library by its name with Blender's settings for it (Enabled, Name, Path or URL, Import Method,
 * Relative Path, Remove; a project's library greyed with Open Project Settings). Remote
 * libraries only with Blender's experimental flag, as Blender lists them. (Blender's tree groups
 * an extension's libraries under its repository; here they are listed by name. The
 * authentication secret and Regenerate UUID stay in Blender's own page.) */
static const char *const k_prefs_assets = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_assets", "title": "Internet Access Required", "closed": false, "data": "preferences",
      "when": "not preferences.system.use_online_access and not preferences.extensions.use_online_access_handled and preferences.asset_libraries.use_online_essentials",
      "rows": [
        {"label": "Internet access is required to browse and download online assets."},
        {"label": "You can adjust this later from \"System\" preferences."},
        {"operator": "wm.context_set_boolean", "text": "Continue Offline", "icon": "X", "props": {"data_path": "preferences.extensions.use_online_access_handled", "value": true}},
        {"operator": "extensions.userpref_allow_online", "text": "Allow Online Access", "icon": "CHECKMARK"}
      ]
    },
    {
      "id": "USERPREF_PT_file_paths_asset_libraries", "title": "Asset Libraries", "closed": false, "data": "preferences.filepaths",
      "rows": [
        {"operator": "preferences.asset_library_add", "text": "Add Local Asset Library", "icon": "DISK_DRIVE", "props": {"type": "LOCAL"}},
        {"operator": "preferences.asset_library_add", "text": "Add Remote Asset Library", "icon": "INTERNET", "props": {"type": "REMOTE"}, "when": "preferences.experimental.use_remote_asset_libraries"}
      ],
      "children": [
        {
          "id": "SHARIT_PT_asset_library_essentials", "title": "Essentials", "closed": true, "data": "preferences.asset_libraries",
          "rows": [
            {"label": "Built-In"},
            {"prop": "use_online_essentials", "text": "Include Online Essentials"}
          ]
        },
        {
          "id": "SHARIT_PT_asset_library", "title": "Asset Library", "closed": true,
          "each": "asset_libraries",
          "when": "not use_remote_url or preferences.experimental.use_remote_asset_libraries",
          "rows": [
            {"prop": "enabled", "text": "Enabled", "enabled": "not is_project_defined"},
            {"label": "Edit Project asset libraries in Project Settings.", "when": "is_project_defined"},
            {"operator": "screen.project_settings_show", "text": "Open Project Settings", "icon": "PROJECT", "props": {"section": "Asset Libraries"}, "when": "is_project_defined"},
            {"prop": "name", "text": "Name", "enabled": "not is_project_defined"},
            {"prop": "path", "text": "Path", "when": "not use_remote_url", "enabled": "not is_project_defined"},
            {"prop": "remote_url", "text": "Repository URL", "when": "use_remote_url", "enabled": "not is_project_defined and not extension_id"},
            {"prop": "import_method", "text": "Import Method", "enabled": "not is_project_defined"},
            {"prop": "use_relative_path", "when": "not use_remote_url", "enabled": "not is_project_defined"},
            {"operator": "preferences.asset_library_remove", "text": "Remove", "icon": "REMOVE", "props": {"index": "@each_index"}, "when": "not is_project_defined and not extension_id"}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** Preferences > Add-ons (the extensions add-on's `addons_panel_draw`, `bl_pkg`): Blender's
 * search (`window_manager.addon_search`), Enabled Only, its settings menu's Refresh Local and
 * Install from Disk... (`USERPREF_MT_addons_settings`), its Tags popover (`USERPREF_PT_addons_tags`:
 * All, None, each tag's switch) and the add-ons themselves ("addons": `sharit_addons`, by touch:
 * each add-on's switch, details, Uninstall; its own Preferences box in Blender's page). */
static const char *const k_prefs_addons = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_addons", "title": "Add-ons", "closed": false, "data": "preferences",
      "rows": [
        {"prop": "window_manager.addon_search", "text": "Search", "icon": "VIEWZOOM"},
        {"prop": "view.show_addons_enabled_only", "text": "Enabled Only"},
        {"operator": "extensions.repo_refresh_all", "text": "Refresh Local", "icon": "FILE_REFRESH"},
        {"operator": "extensions.package_install_files", "text": "Install from Disk...", "icon": "IMPORT"}
      ],
      "children": [
        {
          "id": "USERPREF_PT_addons_tags", "title": "Tags", "closed": true, "data": "window_manager",
          "rows": [
            {"operator": "extensions.userpref_tags_set", "text": "All", "props": {"value": true, "data_path": "addon_tags"}},
            {"operator": "extensions.userpref_tags_set", "text": "None", "props": {"value": false, "data_path": "addon_tags"}},
            {"auto": "addon_tags"}
          ]
        }
      ]
    },
    {
      "id": "SHARIT_PT_addons_list", "title": "Add-ons List", "hide_header": true, "data": "preferences",
      "rows": [
        {"auto": "addons"}
      ]
    }
  ]
}
)JSON";

/** Preferences > Get Extensions (the extensions add-on's `extensions_panel_draw`, `bl_pkg`):
 * Blender's search and type, its settings menu (`USERPREF_MT_extensions_settings`: Visit
 * Extensions Platform, Refresh Remote, Refresh Local, Install Available Updates, Install from
 * Disk...), its Filter popover (`USERPREF_PT_extensions_filter`: Filter Extensions, the
 * repository, the tags) and Repositories popover (`USERPREF_PT_extensions_repos`, each repository
 * by its name with its enabled switch and settings; Add Remote/Local, Remove, Remove & Files), then
 * the extensions themselves ("extensions": `sharit_addons.extensions_json`). (A repository's
 * access token and its own Sync stay in Blender's popover.) */
static const char *const k_prefs_extensions = R"JSON(
{
  "root": "preferences",
  "sections": [
    {
      "id": "USERPREF_PT_extensions", "title": "Get Extensions", "closed": false, "data": "preferences",
      "rows": [
        {"prop": "window_manager.extension_search", "text": "Search", "icon": "VIEWZOOM"},
        {"prop": "window_manager.extension_type", "text": "Type"},
        {"operator": "wm.url_open_preset", "text": "Visit Extensions Platform", "icon": "URL", "props": {"type": "EXTENSIONS"}},
        {"operator": "extensions.repo_sync_all", "text": "Refresh Remote", "icon": "FILE_REFRESH"},
        {"operator": "extensions.repo_refresh_all", "text": "Refresh Local"},
        {"operator": "extensions.package_upgrade_all", "text": "Install Available Updates", "icon": "IMPORT"},
        {"operator": "extensions.package_install_files", "text": "Install from Disk..."}
      ],
      "children": [
        {
          "id": "USERPREF_PT_extensions_filter", "title": "Filter", "closed": true, "data": "window_manager",
          "header_prop": "extension_use_filter",
          "rows": [
            {"prop": "extension_repo_filter", "text": "Repository", "active": "extension_use_filter"},
            {"operator": "extensions.userpref_tags_set", "text": "All", "props": {"value": true, "data_path": "extension_tags"}},
            {"operator": "extensions.userpref_tags_set", "text": "None", "props": {"value": false, "data_path": "extension_tags"}},
            {"auto": "extension_tags"}
          ]
        },
        {
          "id": "USERPREF_PT_extensions_repos", "title": "Repositories", "closed": true, "data": "preferences.extensions",
          "rows": [
            {"operator": "preferences.extension_repo_add", "text": "Add Remote Repository", "icon": "INTERNET", "props": {"type": "REMOTE"}},
            {"operator": "preferences.extension_repo_add", "text": "Add Local Repository", "icon": "DISK_DRIVE", "props": {"type": "LOCAL"}}
          ],
          "children": [
            {
              "id": "SHARIT_PT_extension_repo", "title": "Repository", "closed": true,
              "each": "repos", "header_prop": "enabled",
              "rows": [
                {"prop": "name", "text": "Name"},
                {"prop": "remote_url", "text": "Repository URL", "when": "use_remote_url"},
                {"prop": "use_sync_on_startup", "text": "Check for Updates on Startup", "when": "use_remote_url"},
                {"prop": "use_custom_directory", "text": "Custom Directory"},
                {"prop": "custom_directory", "text": "Directory", "when": "use_custom_directory"},
                {"prop": "directory", "text": "Directory", "when": "not use_custom_directory", "enabled": "False"},
                {"prop": "use_access_token", "text": "Requires Access Token", "when": "use_remote_url"},
                {"prop": "use_cache", "text": "Clean Files After Install", "when": "use_remote_url"},
                {"prop": "source", "text": "Source", "when": "not use_remote_url"},
                {"prop": "module", "text": "Module"},
                {"operator": "preferences.extension_repo_remove", "text": "Remove Repository", "icon": "REMOVE", "props": {"index": "@each_index"}},
                {"operator": "preferences.extension_repo_remove", "text": "Remove Repository & Files", "icon": "REMOVE", "props": {"index": "@each_index", "remove_files": true}, "when": "use_remote_url or source != 'SYSTEM'"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "SHARIT_PT_extensions_list", "title": "Extensions", "hide_header": true, "data": "preferences",
      "rows": [
        {"auto": "extensions"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_proportional = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_proportional_edit", "title": "Proportional Editing", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"prop": "use_proportional_connected", "when": "object and object.mode != 'OBJECT'", "active": "use_proportional_edit"},
        {"prop": "use_proportional_projected", "when": "object and object.mode != 'OBJECT'", "active": "use_proportional_edit and not use_proportional_connected"},
        {"separator": true, "when": "object and object.mode != 'OBJECT'"},
        {"prop": "proportional_edit_falloff", "text": "-", "expand": true, "active": "((not object or object.mode == 'OBJECT') and use_proportional_edit_objects) or (object and object.mode != 'OBJECT' and use_proportional_edit)"},
        {"prop": "proportional_distance", "active": "((not object or object.mode == 'OBJECT') and use_proportional_edit_objects) or (object and object.mode != 'OBJECT' and use_proportional_edit)"}
      ]
    }
  ]
}
)JSON";

/** Sculpt Mode's and the paint modes' header popovers (`space_view3d.py`): Auto-Masking
 * (`VIEW3D_PT_mesh_paint_automasking`: the scene's auto-masking of Sculpt, Vertex Paint or Weight
 * Paint, by the mode), Sculpt Snapping (`VIEW3D_PT_sculpt_snapping`: the rotation increment),
 * Symmetry (`VIEW3D_PT_sculpt_symmetry_for_topbar`: Mirror / Lock / Tiling X Y Z, Feather,
 * Radial, Tile Offset, Symmetrize) and Dyntopo (`VIEW3D_PT_sculpt_dyntopo`: its header switch runs
 * Blender's toggle; Resolution / Detail, Refine Method, Detailing, Detail Flood Fill). */
static const char *const k_popover_automasking = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_mesh_paint_automasking", "title": "Auto-Masking", "closed": false, "hide_header": true, "data": "scene.tool_settings.sculpt.mesh_automasking_settings", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
      "rows": [
        {"label": "Auto-Masking"},
        {"prop": "use_automasking_topology", "text": "Topology"},
        {"prop": "use_automasking_face_sets", "text": "Face Sets"},
        {"separator": true},
        {"prop": "use_automasking_boundary_edges", "text": "Mesh Boundary"},
        {"operator": "sculpt.mask_from_boundary", "text": "Create Mask", "props": {"settings_source": "BRUSH", "boundary_mode": "MESH"}, "when": "use_automasking_boundary_edges"},
        {"prop": "use_automasking_boundary_face_sets", "text": "Face Sets Boundary"},
        {"operator": "sculpt.mask_from_boundary", "text": "Create Mask", "props": {"settings_source": "BRUSH", "boundary_mode": "FACE_SETS"}, "when": "use_automasking_boundary_face_sets"},
        {"prop": "boundary_edges_propagation_steps", "when": "use_automasking_boundary_edges or use_automasking_boundary_face_sets"},
        {"separator": true},
        {"prop": "use_automasking_cavity", "text": "Cavity"},
        {"operator": "sculpt.mask_from_cavity", "text": "Create Mask", "props": {"settings_source": "BRUSH"}, "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"prop": "use_automasking_cavity_inverted", "text": "Cavity (inverted)"},
        {"prop": "cavity_factor", "text": "Factor", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"prop": "cavity_blur_steps", "text": "Blur", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"prop": "use_automasking_custom_cavity_curve", "text": "Custom Curve", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"curve": "cavity_curve", "when": "(use_automasking_cavity or use_automasking_cavity_inverted) and use_automasking_custom_cavity_curve"},
        {"separator": true},
        {"prop": "use_automasking_view_normal", "text": "View Normal"},
        {"prop": "use_automasking_view_occlusion", "text": "Occlusion", "when": "use_automasking_view_normal"},
        {"prop": "view_normal_limit", "text": "Limit", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
        {"prop": "view_normal_falloff", "text": "Falloff", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
        {"prop": "use_automasking_start_normal", "text": "Area Normal"},
        {"prop": "start_normal_limit", "text": "Limit", "when": "use_automasking_start_normal"},
        {"prop": "start_normal_falloff", "text": "Falloff", "when": "use_automasking_start_normal"}
      ]
    },
    {
      "id": "VIEW3D_PT_mesh_paint_automasking_vertex_paint", "title": "Auto-Masking", "closed": false, "hide_header": true, "data": "scene.tool_settings.vertex_paint.mesh_automasking_settings", "when": "object.mode == 'VERTEX_PAINT' and scene.tool_settings.vertex_paint",
      "rows": [
        {"label": "Auto-Masking"},
        {"prop": "use_automasking_topology", "text": "Topology"},
        {"separator": true},
        {"prop": "use_automasking_boundary_edges", "text": "Mesh Boundary"},
        {"prop": "boundary_edges_propagation_steps", "when": "use_automasking_boundary_edges or use_automasking_boundary_face_sets"},
        {"separator": true},
        {"prop": "use_automasking_cavity", "text": "Cavity"},
        {"prop": "use_automasking_cavity_inverted", "text": "Cavity (inverted)"},
        {"prop": "cavity_factor", "text": "Factor", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"prop": "cavity_blur_steps", "text": "Blur", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"prop": "use_automasking_custom_cavity_curve", "text": "Custom Curve", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"curve": "cavity_curve", "when": "(use_automasking_cavity or use_automasking_cavity_inverted) and use_automasking_custom_cavity_curve"},
        {"separator": true},
        {"prop": "use_automasking_view_normal", "text": "View Normal"},
        {"prop": "use_automasking_view_occlusion", "text": "Occlusion", "when": "use_automasking_view_normal"},
        {"prop": "view_normal_limit", "text": "Limit", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
        {"prop": "view_normal_falloff", "text": "Falloff", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
        {"prop": "use_automasking_start_normal", "text": "Area Normal"},
        {"prop": "start_normal_limit", "text": "Limit", "when": "use_automasking_start_normal"},
        {"prop": "start_normal_falloff", "text": "Falloff", "when": "use_automasking_start_normal"}
      ]
    },
    {
      "id": "VIEW3D_PT_mesh_paint_automasking_weight_paint", "title": "Auto-Masking", "closed": false, "hide_header": true, "data": "scene.tool_settings.weight_paint.mesh_automasking_settings", "when": "object.mode == 'WEIGHT_PAINT' and scene.tool_settings.weight_paint",
      "rows": [
        {"label": "Auto-Masking"},
        {"prop": "use_automasking_topology", "text": "Topology"},
        {"separator": true},
        {"prop": "use_automasking_boundary_edges", "text": "Mesh Boundary"},
        {"prop": "boundary_edges_propagation_steps", "when": "use_automasking_boundary_edges or use_automasking_boundary_face_sets"},
        {"separator": true},
        {"prop": "use_automasking_cavity", "text": "Cavity"},
        {"prop": "use_automasking_cavity_inverted", "text": "Cavity (inverted)"},
        {"prop": "cavity_factor", "text": "Factor", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"prop": "cavity_blur_steps", "text": "Blur", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"prop": "use_automasking_custom_cavity_curve", "text": "Custom Curve", "when": "use_automasking_cavity or use_automasking_cavity_inverted"},
        {"curve": "cavity_curve", "when": "(use_automasking_cavity or use_automasking_cavity_inverted) and use_automasking_custom_cavity_curve"},
        {"separator": true},
        {"prop": "use_automasking_view_normal", "text": "View Normal"},
        {"prop": "use_automasking_view_occlusion", "text": "Occlusion", "when": "use_automasking_view_normal"},
        {"prop": "view_normal_limit", "text": "Limit", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
        {"prop": "view_normal_falloff", "text": "Falloff", "when": "use_automasking_view_normal", "active": "not use_automasking_view_occlusion"},
        {"prop": "use_automasking_start_normal", "text": "Area Normal"},
        {"prop": "start_normal_limit", "text": "Limit", "when": "use_automasking_start_normal"},
        {"prop": "start_normal_falloff", "text": "Falloff", "when": "use_automasking_start_normal"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_sculpt_snapping = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_sculpt_snapping", "title": "Snapping", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "Rotation Increment"},
        {"prop": "snap_angle_increment_3d", "text": "-"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_sculpt_symmetry = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_sculpt_symmetry_for_topbar", "title": "Symmetry", "closed": false, "hide_header": true, "data": "scene.tool_settings.sculpt",
      "rows": [
        {"prop": "object.data.use_mirror_x", "with": ["object.data.use_mirror_y", "object.data.use_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"},
        {"prop": "lock_x", "with": ["lock_y", "lock_z"], "labels": ["X", "Y", "Z"], "text": "Lock"},
        {"prop": "tile_x", "with": ["tile_y", "tile_z"], "labels": ["X", "Y", "Z"], "text": "Tiling"},
        {"prop": "use_symmetry_feather", "text": "Feather"},
        {"prop": "object.data.radial_symmetry", "text": "Radial"},
        {"prop": "tile_offset", "text": "Tile Offset"},
        {"separator": true},
        {"label": "Symmetrize"},
        {"prop": "symmetrize_direction"},
        {"operator": "sculpt.symmetrize"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_sculpt_dyntopo = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_sculpt_dyntopo", "title": "Dyntopo", "closed": false, "data": "scene.tool_settings.sculpt", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt", "header_prop": "object.use_dynamic_topology_sculpting", "header_operator": "sculpt.dynamic_topology_toggle",
      "rows": [
        {"prop": "constant_detail_resolution", "when": "detail_type_method in {'CONSTANT', 'MANUAL'}", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"operator": "sculpt.sample_detail_size", "icon": "EYEDROPPER", "props": {"mode": "DYNTOPO"}, "when": "detail_type_method in {'CONSTANT', 'MANUAL'}", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"prop": "detail_percent", "when": "detail_type_method == 'BRUSH'", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"prop": "detail_size", "when": "detail_type_method not in {'CONSTANT', 'MANUAL', 'BRUSH'}", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"prop": "detail_refine_method", "text": "Refine Method", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"prop": "detail_type_method", "text": "Detailing", "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"},
        {"operator": "sculpt.detail_flood_fill", "when": "detail_type_method in {'CONSTANT', 'MANUAL'}", "active": "object.use_dynamic_topology_sculpting"}
      ]
    }
  ]
}
)JSON";

/** Sculpt's tool-header popovers Remesh (`VIEW3D_PT_sculpt_voxel_remesh`) and Options
 * (`VIEW3D_PT_sculpt_options` with Gravity), and the paint modes' Symmetry popovers
 * (`VIEW3D_PT_tools_*_symmetry_for_topbar`, which draw as their Tool-tab panels): the Tool tab's
 * sections, open, without their header. */
static const char *const k_popover_sculpt_remesh = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_sculpt_voxel_remesh", "title": "Remesh", "closed": false, "data": "object.data", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt", "hide_header": true,
      "rows": [
        {"prop": "remesh_voxel_size"},
        {"operator": "sculpt.sample_detail_size", "icon": "EYEDROPPER", "props": {"mode": "VOXEL"}},
        {"prop": "remesh_voxel_adaptivity"},
        {"prop": "use_remesh_fix_poles"},
        {"prop": "use_remesh_preserve_volume", "text": "Volume", "heading": "Preserve"},
        {"prop": "use_remesh_preserve_attributes", "text": "Attributes"},
        {"operator": "object.voxel_remesh", "text": "Remesh"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_sculpt_options = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_sculpt_options", "title": "Options", "closed": false, "data": "scene.tool_settings.sculpt", "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt", "hide_header": true,
      "rows": [
        {"prop": "scene.tool_settings.use_transform_data_pivot", "text": "Pivot", "heading": "Transform Only"},
        {"separator": true},
        {"prop": "show_low_resolution", "heading": "Display"},
        {"prop": "use_sculpt_delay_updates"},
        {"prop": "use_deform_only"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_sculpt_options_gravity", "title": "Gravity", "closed": false, "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
          "rows": [
            {"prop": "gravity", "text": "Factor", "slider": true, "active": "brush.sculpt_capabilities.has_gravity"},
            {"prop": "gravity_object", "active": "brush.sculpt_capabilities.has_gravity"}
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_vertex_symmetry = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_tools_vertexpaint_symmetry", "title": "Symmetry", "closed": false, "hide_header": true,
      "rows": [
        {"prop": "use_mesh_mirror_x", "with": ["use_mesh_mirror_y", "use_mesh_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"},
        {"prop": "data.radial_symmetry", "text": "Radial"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_weight_symmetry = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_tools_weightpaint_symmetry", "title": "Symmetry", "closed": false, "hide_header": true,
      "rows": [
        {"prop": "data.use_mirror_vertex_groups"},
        {"prop": "use_mesh_mirror_x", "with": ["use_mesh_mirror_y", "use_mesh_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"},
        {"prop": "data.radial_symmetry", "text": "Radial", "active": "not data.use_mirror_vertex_groups"},
        {"prop": "data.use_mirror_topology", "active": "data.use_mirror_vertex_groups"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_texture_symmetry = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_tools_imagepaint_symmetry", "title": "Symmetry", "closed": false, "hide_header": true,
      "rows": [
        {"prop": "data.use_mirror_x", "with": ["data.use_mirror_y", "data.use_mirror_z"], "labels": ["X", "Y", "Z"], "text": "Mirror"}
      ]
    }
  ]
}
)JSON";

/** Weight Paint's and Texture Paint's tool-header Options popovers
 * (`VIEW3D_PT_tools_weightpaint_options`, `VIEW3D_PT_tools_imagepaint_options` with External):
 * the Tool tab's sections, open, without their header. */
static const char *const k_popover_weight_options = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_tools_weightpaint_options", "title": "Options", "closed": false, "data": "scene.tool_settings", "hide_header": true,
      "rows": [
        {"prop": "use_auto_normalize", "text": "Auto Normalize"},
        {"prop": "use_lock_relative", "text": "Lock-Relative"},
        {"prop": "use_multipaint", "text": "Multi-Paint"},
        {"prop": "weight_paint.use_group_restrict"}
      ]
    }
  ]
}
)JSON";

static const char *const k_popover_texture_options = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_tools_imagepaint_options", "title": "Options", "closed": false, "data": "scene.tool_settings.image_paint", "when": "scene.tool_settings.image_paint.brush", "hide_header": true,
      "rows": [
        {"prop": "seam_bleed"},
        {"prop": "dither", "slider": true},
        {"prop": "use_occlude"},
        {"prop": "use_backface_culling", "text": "Backface Culling"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_imagepaint_options_external", "title": "External", "closed": true,
          "rows": [
            {"prop": "screen_grab_size", "text": "Image Size"},
            {"separator": true},
            {"operator": "image.project_edit", "text": "Quick Edit..."},
            {"buttons": [{"operator": "image.project_apply", "text": "Apply"}, {"operator": "paint.project_image", "text": "Apply Camera Image"}]}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** The Render tab (`properties_render.py`, Cycles' `ui.py`), native: every Render-tab panel of
 * EEVEE, Workbench and Cycles in Blender's order (as Blender registers them), each with its
 * engine test and its own poll; the engine and Cycles' device at the top. */
static const char *const k_properties_render = R"JSON(
{
  "root": "scene",
  "sections": [
    {
      "id": "RENDER_PT_context", "title": "", "hide_header": true, "data": "scene.render",
      "rows": [
        {"prop": "engine", "text": "Render Engine", "when": "has_multiple_engines"},
        {"prop": "scene.cycles.device", "when": "engine == 'CYCLES'"}
      ]
    },
    {
      "id": "RENDER_PT_eevee_sampling", "title": "Sampling", "data": "scene.eevee", "when": "engine == 'BLENDER_EEVEE'",
      "rows": [
      ],
      "children": [
        {
          "id": "RENDER_PT_eevee_sampling_viewport", "title": "Viewport", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "taa_samples", "text": "Samples"},
            {"prop": "use_taa_reprojection", "text": "Temporal Reprojection"},
            {"prop": "use_shadow_jitter_viewport", "text": "Jittered Shadows"}
          ]
        },
        {
          "id": "RENDER_PT_eevee_sampling_render", "title": "Render", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "taa_render_samples", "text": "Samples"},
            {"prop": "time_limit"}
          ]
        },
        {
          "id": "RENDER_PT_eevee_sampling_shadows", "title": "Shadows", "closed": true, "when": "engine == 'BLENDER_EEVEE'", "header_prop": "use_shadows",
          "rows": [
            {"prop": "shadow_ray_count", "text": "Rays", "heading": "Tracing", "active": "use_shadows"},
            {"prop": "shadow_step_count", "text": "Steps", "active": "use_shadows"},
            {"prop": "volumetric_shadow_samples", "text": "Steps", "heading": "Volume Shadows", "leading": "use_volumetric_shadows", "active": "use_shadows"},
            {"prop": "shadow_resolution_scale", "slider": true, "text": "Resolution", "active": "use_shadows"}
          ]
        },
        {
          "id": "RENDER_PT_eevee_sampling_advanced", "title": "Advanced", "closed": true, "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "light_threshold"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_eevee_light_paths", "title": "Light Paths", "closed": true, "data": "scene.eevee", "when": "engine == 'BLENDER_EEVEE'",
      "rows": [
      ],
      "children": [
        {
          "id": "RENDER_PT_eevee_clamping", "title": "Clamping", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
          ],
          "children": [
            {
              "id": "RENDER_PT_eevee_clamping_surface", "title": "Surface", "when": "engine == 'BLENDER_EEVEE'",
              "rows": [
                {"prop": "clamp_surface_direct", "text": "Direct Light"},
                {"prop": "clamp_surface_indirect", "text": "Indirect Light"}
              ]
            },
            {
              "id": "RENDER_PT_eevee_clamping_volume", "title": "Volume", "when": "engine == 'BLENDER_EEVEE'",
              "rows": [
                {"prop": "clamp_volume_direct", "text": "Direct Light"},
                {"prop": "clamp_volume_indirect", "text": "Indirect Light"}
              ]
            }
          ]
        },
        {
          "id": "RENDER_PT_eevee_light_paths_intensity", "title": "Intensity", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "direct_light_intensity", "text": "Direct Light"},
            {"prop": "indirect_light_intensity", "text": "Indirect Light"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_eevee_raytracing", "title": "Raytracing", "closed": true, "data": "scene.eevee", "when": "engine == 'BLENDER_EEVEE'", "header_prop": "use_raytracing", "header_preset": {"subdir": "eevee/raytracing", "menu": "RENDER_PT_eevee_raytracing_presets", "add": "render.eevee_raytracing_preset_add"},
      "rows": [
        {"prop": "ray_tracing_method", "text": "Method", "active": "use_raytracing"},
        {"prop": "ray_tracing_options.resolution_scale", "active": "use_raytracing"}
      ],
      "children": [
        {
          "id": "RENDER_PT_eevee_screen_trace", "title": "Screen Tracing", "closed": true, "data": "scene.eevee.ray_tracing_options", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "screen_trace_quality", "slider": true, "text": "Precision", "active": "scene.eevee.use_raytracing and scene.eevee.ray_tracing_method == 'SCREEN'"},
            {"prop": "screen_trace_thickness", "text": "Thickness", "active": "scene.eevee.use_raytracing and scene.eevee.ray_tracing_method == 'SCREEN'"},
            {"prop": "backface_radiance_scale", "slider": true, "text": "-", "heading": "Backface", "leading": "use_backface_hit", "active": "scene.eevee.use_raytracing and (scene.eevee.ray_tracing_method == 'SCREEN' or scene.eevee.use_fast_gi)"}
          ]
        },
        {
          "id": "RENDER_PT_eevee_denoise", "title": "Denoising", "closed": true, "data": "scene.eevee.ray_tracing_options", "when": "engine == 'BLENDER_EEVEE'", "header_prop": "use_denoise", "header_active": "scene.eevee.use_raytracing",
          "rows": [
            {"prop": "denoise_spatial", "active": "scene.eevee.use_raytracing and use_denoise"},
            {"prop": "denoise_temporal", "active": "scene.eevee.use_raytracing and use_denoise and denoise_spatial"},
            {"prop": "denoise_bilateral", "active": "scene.eevee.use_raytracing and use_denoise and denoise_spatial and denoise_temporal"}
          ]
        },
        {
          "id": "RENDER_PT_eevee_gi_approximation", "title": "Fast GI Approximation", "closed": true, "when": "engine == 'BLENDER_EEVEE'", "header_prop": "use_fast_gi", "header_active": "use_raytracing",
          "rows": [
            {"prop": "ray_tracing_options.trace_max_roughness", "slider": true, "text": "Threshold", "active": "use_raytracing and use_fast_gi"},
            {"prop": "fast_gi_method", "active": "use_raytracing and use_fast_gi and ray_tracing_options.trace_max_roughness < 1"},
            {"prop": "fast_gi_resolution", "text": "Resolution", "active": "use_raytracing and use_fast_gi and ray_tracing_options.trace_max_roughness < 1"},
            {"prop": "fast_gi_ray_count", "text": "Rays", "active": "use_raytracing and use_fast_gi and ray_tracing_options.trace_max_roughness < 1"},
            {"prop": "fast_gi_step_count", "text": "Steps", "active": "use_raytracing and use_fast_gi and ray_tracing_options.trace_max_roughness < 1"},
            {"prop": "fast_gi_quality", "slider": true, "text": "Precision", "active": "use_raytracing and use_fast_gi and ray_tracing_options.trace_max_roughness < 1"},
            {"prop": "fast_gi_distance", "active": "use_raytracing and use_fast_gi and ray_tracing_options.trace_max_roughness < 1"},
            {"prop": "fast_gi_thickness_near", "active": "use_raytracing and use_fast_gi and ray_tracing_options.trace_max_roughness < 1"},
            {"prop": "fast_gi_bias", "slider": true, "text": "Bias", "active": "use_raytracing and use_fast_gi and ray_tracing_options.trace_max_roughness < 1"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_eevee_volumes", "title": "Volumes", "closed": true, "data": "scene.eevee", "when": "engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "volumetric_tile_size", "text": "Resolution"},
        {"prop": "volumetric_samples", "text": "Steps"},
        {"prop": "volumetric_sample_distribution", "slider": true, "text": "Distribution"},
        {"prop": "volumetric_ray_depth", "text": "Max Depth"}
      ],
      "children": [
        {
          "id": "RENDER_PT_eevee_volumes_range", "title": "Custom Range", "closed": true, "when": "engine == 'BLENDER_EEVEE'", "header_prop": "use_volume_custom_range",
          "rows": [
            {"prop": "volumetric_start", "active": "use_volume_custom_range"},
            {"prop": "volumetric_end", "active": "use_volume_custom_range"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_eevee_hair", "title": "Curves", "closed": true, "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH'}",
      "rows": [
        {"prop": "hair_type", "text": "Shape", "expand": true},
        {"prop": "hair_subdiv"}
      ]
    },
    {
      "id": "RENDER_PT_simplify", "title": "Simplify", "closed": true, "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH'}", "header_prop": "use_simplify",
      "rows": [
      ],
      "children": [
        {
          "id": "RENDER_PT_simplify_viewport", "title": "Viewport", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "simplify_subdivision", "text": "Max Subdivision", "active": "use_simplify"},
            {"prop": "simplify_child_particles", "slider": true, "text": "Max Child Particles", "active": "use_simplify"},
            {"prop": "simplify_volumes", "slider": true, "text": "Volume Resolution", "active": "use_simplify"},
            {"prop": "use_simplify_normals", "text": "Normals", "active": "use_simplify"}
          ]
        },
        {
          "id": "RENDER_PT_simplify_render", "title": "Render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "simplify_subdivision_render", "text": "Max Subdivision", "active": "use_simplify"},
            {"prop": "simplify_child_particles_render", "slider": true, "text": "Max Child Particles", "active": "use_simplify"}
          ]
        },
        {
          "id": "RENDER_PT_simplify_greasepencil", "title": "Grease Pencil", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "simplify_gpencil",
          "rows": [
            {"prop": "simplify_gpencil_onplay", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_view_fill", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_modifier", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_shader_fx", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_tint", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_antialiasing", "active": "use_simplify and simplify_gpencil"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_eevee_depth_of_field", "title": "Depth of Field", "closed": true, "data": "scene.eevee", "when": "engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "bokeh_max_size"},
        {"prop": "bokeh_threshold", "slider": true},
        {"prop": "bokeh_neighbor_max", "slider": true},
        {"prop": "bokeh_overblur", "slider": true, "heading": "Jitter Camera", "leading": "use_bokeh_jittered"}
      ]
    },
    {
      "id": "RENDER_PT_eevee_motion_blur", "title": "Motion Blur", "closed": true, "data": "scene.render", "when": "engine == 'BLENDER_EEVEE'", "header_prop": "use_motion_blur",
      "rows": [
        {"prop": "motion_blur_position", "text": "Position", "active": "use_motion_blur"},
        {"prop": "motion_blur_shutter", "slider": true, "active": "use_motion_blur"},
        {"separator": true},
        {"prop": "scene.eevee.motion_blur_depth_scale", "active": "use_motion_blur"},
        {"prop": "scene.eevee.motion_blur_max", "active": "use_motion_blur"},
        {"prop": "scene.eevee.motion_blur_steps", "text": "Steps", "active": "use_motion_blur"}
      ],
      "children": [
        {
          "id": "RENDER_PT_eevee_motion_blur_curve", "title": "Shutter Curve", "closed": true, "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"curve": "motion_blur_shutter_curve", "active": "use_motion_blur"},
            {"buttons": [{"operator": "render.shutter_curve_preset", "text": "-", "icon": "SMOOTHCURVE", "props": {"shape": "SMOOTH"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "SPHERECURVE", "props": {"shape": "ROUND"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "ROOTCURVE", "props": {"shape": "ROOT"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "SHARPCURVE", "props": {"shape": "SHARP"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "LINCURVE", "props": {"shape": "LINE"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "NOCURVE", "props": {"shape": "MAX"}, "active": "use_motion_blur"}]}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_eevee_film", "title": "Film", "closed": true, "data": "scene.render", "when": "engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "filter_size"},
        {"prop": "film_transparent", "text": "Transparent"},
        {"prop": "scene.eevee.overscan_size", "slider": true, "text": "-", "heading": "Overscan", "leading": "scene.eevee.use_overscan"}
      ]
    },
    {
      "id": "RENDER_PT_eevee_performance", "title": "Performance", "closed": true, "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH'}",
      "rows": [
        {"prop": "use_high_quality_normals"},
        {"prop": "anisotropic_filter"}
      ],
      "children": [
        {
          "id": "RENDER_PT_eevee_performance_memory", "title": "Memory", "closed": true, "data": "scene.eevee", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "shadow_pool_size", "text": "Shadow Pool"},
            {"prop": "gi_irradiance_pool_size", "text": "Light Probes Volume Pool"}
          ]
        },
        {
          "id": "RENDER_PT_eevee_performance_viewport", "title": "Viewport", "closed": true, "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "preview_pixel_size", "text": "Pixel Size"}
          ]
        },
        {
          "id": "RENDER_PT_eevee_performance_compositor", "title": "Compositor", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH'}",
          "rows": [
            {"prop": "compositor_device", "text": "Device", "expand": true},
            {"prop": "compositor_precision", "text": "Precision", "when": "compositor_device == 'GPU'"}
          ],
          "children": [
            {
              "id": "RENDER_PT_eevee_performance_compositor_denoise_settings", "title": "Denoise Nodes", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH'}",
              "rows": [
                {"prop": "compositor_denoise_device", "text": "Denoising Device", "expand": true},
                {"prop": "compositor_denoise_preview_quality", "text": "Preview Quality"},
                {"prop": "compositor_denoise_final_quality", "text": "Final Quality"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_opengl_sampling", "title": "Sampling", "data": "scene.display", "when": "engine == 'BLENDER_WORKBENCH'",
      "rows": [
        {"prop": "render_aa", "text": "Render"},
        {"prop": "viewport_aa", "text": "Viewport"}
      ]
    },
    {
      "id": "RENDER_PT_opengl_lighting", "title": "Lighting", "data": "scene.display.shading", "when": "engine == 'BLENDER_WORKBENCH'",
      "rows": [
        {"prop": "light", "text": "-", "expand": true, "when": "type == 'SOLID'"},
        {"prop": "studio_light", "text": "-", "icon_view": true, "when": "type == 'SOLID' and light == 'STUDIO' and not preferences.system.use_studio_light_edit"},
        {"prop": "preferences.system.use_studio_light_edit", "text": "Disable Studio Light Edit", "toggle": true, "when": "type == 'SOLID' and light == 'STUDIO' and preferences.system.use_studio_light_edit"},
        {"operator": "screen.userpref_show", "text": "-", "icon": "PREFERENCES", "props": {"section": "LIGHTS"}, "when": "type == 'SOLID' and light == 'STUDIO'"},
        {"prop": "studiolight_rotate_z", "text": "Rotation", "leading": "use_world_space_lighting", "when": "type == 'SOLID' and light == 'STUDIO'"},
        {"prop": "studio_light", "text": "-", "icon_view": true, "when": "type == 'SOLID' and light == 'MATCAP'"},
        {"buttons": [{"operator": "screen.userpref_show", "text": "-", "icon": "PREFERENCES", "props": {"section": "LIGHTS"}}, {"operator": "view3d.toggle_matcap_flip", "text": "-", "icon": "ARROW_LEFTRIGHT"}], "when": "type == 'SOLID' and light == 'MATCAP'"},
        {"prop": "use_scene_lights_render", "when": "type == 'RENDERED'"},
        {"prop": "use_scene_world_render", "when": "type == 'RENDERED'"},
        {"prop": "studio_light", "text": "-", "icon_view": true, "when": "type == 'RENDERED' and not use_scene_world_render"},
        {"operator": "screen.userpref_show", "text": "-", "icon": "PREFERENCES", "props": {"section": "LIGHTS"}, "when": "type == 'RENDERED' and not use_scene_world_render"},
        {"prop": "studiolight_rotate_z", "text": "Rotation", "when": "type == 'RENDERED' and not use_scene_world_render"},
        {"prop": "studiolight_intensity", "slider": true, "when": "type == 'RENDERED' and not use_scene_world_render"},
        {"prop": "studiolight_background_alpha", "slider": true, "when": "type == 'RENDERED' and not use_scene_world_render"},
        {"prop": "studiolight_background_blur", "slider": true, "when": "type == 'RENDERED' and not use_scene_world_render"}
      ]
    },
    {
      "id": "RENDER_PT_opengl_color", "title": "Object Color", "data": "scene.display.shading", "when": "engine == 'BLENDER_WORKBENCH'",
      "rows": [
        {"prop": "color_type", "text": "-", "expand": true},
        {"prop": "single_color", "text": "-", "when": "color_type == 'SINGLE'"}
      ]
    },
    {
      "id": "RENDER_PT_opengl_options", "title": "Options", "data": "scene.display.shading", "when": "engine == 'BLENDER_WORKBENCH'",
      "rows": [
        {"prop": "show_backface_culling", "when": "type == 'SOLID'"},
        {"prop": "object_outline_color", "text": "Outline", "leading": "show_object_outline", "when": "type in {'WIREFRAME', 'SOLID'}"},
        {"prop": "show_specular_highlight", "text": "Specular Lighting", "when": "type == 'SOLID' and light in {'STUDIO', 'MATCAP'}", "active": "selected_studio_light and selected_studio_light.has_specular_highlight_pass"},
        {"prop": "xray_alpha_wireframe", "slider": true, "text": "X-Ray", "leading": "show_xray_wireframe", "when": "type == 'WIREFRAME'"},
        {"prop": "xray_alpha", "slider": true, "text": "X-Ray", "leading": "show_xray", "when": "type == 'SOLID'"},
        {"prop": "shadow_intensity", "slider": true, "text": "Shadow", "leading": "show_shadows", "active": "not (show_xray and xray_alpha != 1)", "when": "type == 'SOLID'"},
        {"prop": "use_dof", "text": "Depth of Field", "active": "not (show_xray and xray_alpha != 1)", "when": "type == 'SOLID'"},
        {"prop": "show_cavity", "active": "not (show_xray and xray_alpha != 1)"},
        {"prop": "cavity_type", "text": "Type", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
        {"label": "World Space", "when": "cavity_type in {'WORLD', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
        {"prop": "cavity_ridge_factor", "slider": true, "text": "Ridge", "when": "cavity_type in {'WORLD', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
        {"prop": "cavity_valley_factor", "slider": true, "text": "Valley", "when": "cavity_type in {'WORLD', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
        {"label": "Screen Space", "when": "cavity_type in {'SCREEN', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
        {"prop": "curvature_ridge_factor", "slider": true, "text": "Ridge", "when": "cavity_type in {'SCREEN', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"},
        {"prop": "curvature_valley_factor", "slider": true, "text": "Valley", "when": "cavity_type in {'SCREEN', 'BOTH'}", "active": "not (show_xray and xray_alpha != 1) and show_cavity"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_shading_options_shadow", "title": "Shadow Settings", "closed": true, "data": "scene.display", "when": "engine == 'BLENDER_WORKBENCH' and scene.display.shading.type == 'SOLID'",
          "rows": [
            {"prop": "light_direction", "text": "Direction"},
            {"prop": "shadow_shift", "text": "Offset"},
            {"prop": "shadow_focus", "slider": true, "text": "Focus"}
          ]
        },
        {
          "id": "VIEW3D_PT_shading_options_ssao", "title": "SSAO Settings", "closed": true, "data": "scene.display", "when": "engine == 'BLENDER_WORKBENCH' and scene.display.shading.cavity_type in {'WORLD', 'BOTH'}",
          "rows": [
            {"prop": "matcap_ssao_samples"},
            {"prop": "matcap_ssao_distance"},
            {"prop": "matcap_ssao_attenuation"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_opengl_film", "title": "Film", "closed": true, "data": "scene.render", "when": "engine == 'BLENDER_WORKBENCH'",
      "rows": [
        {"prop": "film_transparent", "text": "Transparent"}
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_sampling", "title": "Sampling", "data": "scene.cycles", "when": "engine == 'CYCLES'",
      "rows": [
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_sampling_viewport", "title": "Viewport", "when": "engine == 'CYCLES'", "header_preset": {"subdir": "cycles/viewport_sampling", "menu": "CYCLES_PT_viewport_sampling_presets", "add": "render.cycles_viewport_sampling_preset_add"},
          "rows": [
            {"prop": "preview_adaptive_threshold", "text": "-", "heading": "Noise Threshold", "leading": "use_preview_adaptive_sampling"},
            {"prop": "preview_samples", "text": "Max Samples", "when": "use_preview_adaptive_sampling"},
            {"prop": "preview_adaptive_min_samples", "text": "Min Samples", "when": "use_preview_adaptive_sampling"},
            {"prop": "preview_samples", "text": "Samples", "when": "not use_preview_adaptive_sampling"}
          ],
          "children": [
            {
              "id": "CYCLES_RENDER_PT_sampling_viewport_denoise", "title": "Denoise", "closed": true, "when": "engine == 'CYCLES'", "header_prop": "use_preview_denoising",
              "rows": [
                {"prop": "preview_denoiser", "text": "Denoiser", "active": "use_preview_denoising and preview_denoiser != 'OPTIX'"},
                {"prop": "preview_denoising_input_passes", "text": "Passes", "active": "use_preview_denoising"},
                {"prop": "preview_denoising_prefilter", "text": "Prefilter", "active": "use_preview_denoising", "when": "preview_denoiser in {'AUTO', 'OPENIMAGEDENOISE'}"},
                {"prop": "preview_denoising_quality", "text": "Quality", "active": "use_preview_denoising", "when": "preview_denoiser in {'AUTO', 'OPENIMAGEDENOISE'}"},
                {"prop": "preview_denoising_start_sample", "text": "Start Sample", "active": "use_preview_denoising"},
                {"prop": "preview_denoising_use_gpu", "text": "Use GPU", "active": "use_preview_denoising", "when": "preview_denoiser in {'AUTO', 'OPENIMAGEDENOISE'}"}
              ]
            }
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_sampling_render", "title": "Render", "when": "engine == 'CYCLES'", "header_preset": {"subdir": "cycles/sampling", "menu": "CYCLES_PT_sampling_presets", "add": "render.cycles_sampling_preset_add"},
          "rows": [
            {"prop": "adaptive_threshold", "text": "-", "heading": "Noise Threshold", "leading": "use_adaptive_sampling"},
            {"prop": "samples", "text": "Max Samples", "when": "use_adaptive_sampling"},
            {"prop": "adaptive_min_samples", "text": "Min Samples", "when": "use_adaptive_sampling"},
            {"prop": "samples", "text": "Samples", "when": "not use_adaptive_sampling"},
            {"prop": "time_limit"}
          ],
          "children": [
            {
              "id": "CYCLES_RENDER_PT_sampling_render_denoise", "title": "Denoise", "closed": true, "when": "engine == 'CYCLES'", "header_prop": "use_denoising",
              "rows": [
                {"prop": "denoiser", "text": "Denoiser", "active": "use_denoising and denoiser != 'OPTIX'"},
                {"prop": "denoising_input_passes", "text": "Passes", "active": "use_denoising"},
                {"prop": "denoising_prefilter", "text": "Prefilter", "active": "use_denoising", "when": "denoiser == 'OPENIMAGEDENOISE'"},
                {"prop": "denoising_quality", "text": "Quality", "active": "use_denoising", "when": "denoiser == 'OPENIMAGEDENOISE'"},
                {"prop": "denoising_use_gpu", "text": "Use GPU", "active": "use_denoising", "when": "denoiser == 'OPENIMAGEDENOISE'"}
              ]
            }
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_sampling_path_guiding", "title": "Path Guiding", "closed": true, "when": "engine == 'CYCLES' and scene.cycles.device == 'CPU'", "header_prop": "use_guiding",
          "rows": [
            {"prop": "guiding_training_samples", "active": "use_guiding"},
            {"prop": "use_surface_guiding", "text": "Surface", "active": "use_guiding"},
            {"prop": "use_volume_guiding", "text": "Volume", "active": "use_guiding"},
            {"value_label": "(lambda cs, r: (lambda ts, sx, sy: 'May work poorly with render tiling' if sx * sy > ts ** 2 and sx <= 8192 and sy <= 8192 else None)(cs.tile_size if cs.tile_size < 128 else min((cs.tile_size + 128 - 1) & ~(128 - 1), 8192), int(r.resolution_x * (r.resolution_percentage / 100.0)), int(r.resolution_y * (r.resolution_percentage / 100.0))))(C.scene.cycles, C.scene.render)", "text": "", "from": "intern/cycles/blender/addon/ui.py:420", "when": "use_guiding"}
          ],
          "children": [
            {
              "id": "CYCLES_RENDER_PT_sampling_path_guiding_debug", "title": "Debug", "closed": true, "when": "engine == 'CYCLES' and preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui",
              "rows": [
                {"prop": "guiding_distribution_type", "text": "Distribution Type", "active": "use_guiding"},
                {"prop": "guiding_roughness_threshold", "active": "use_guiding"},
                {"prop": "guiding_directional_sampling_type", "text": "Directional Sampling Type", "active": "use_guiding"},
                {"prop": "surface_guiding_probability", "active": "use_guiding"},
                {"prop": "volume_guiding_probability", "active": "use_guiding"},
                {"prop": "use_deterministic_guiding", "active": "use_guiding"},
                {"prop": "use_guiding_direct_light", "active": "use_guiding"},
                {"prop": "use_guiding_mis_weights", "active": "use_guiding"}
              ]
            }
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_sampling_lights", "title": "Lights", "closed": true, "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "use_light_tree"},
            {"prop": "light_sampling_threshold", "text": "Light Threshold", "active": "not use_light_tree"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_sampling_advanced", "title": "Advanced", "closed": true, "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "sampling_pattern", "text": "Pattern"},
            {"prop": "seed", "trailing": [{"prop": "use_animated_seed", "icon_on": "TIME", "icon_off": "TIME", "name": "Use Animated Seed"}]},
            {"separator": true},
            {"prop": "use_pixel_jitter", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"separator": true, "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "auto_scrambling_distance", "text": "Automatic", "heading": "Scrambling Distance", "when": "sampling_pattern == 'TABULATED_SOBOL'"},
            {"prop": "preview_scrambling_distance", "text": "Viewport", "when": "sampling_pattern == 'TABULATED_SOBOL'"},
            {"prop": "scrambling_distance", "text": "Multiplier", "when": "sampling_pattern == 'TABULATED_SOBOL'"},
            {"separator": true, "when": "sampling_pattern == 'TABULATED_SOBOL'"},
            {"prop": "min_light_bounces"},
            {"prop": "min_transparent_bounces"}
          ],
          "children": [
            {
              "id": "CYCLES_RENDER_PT_sampling_advanced_layer_samples", "title": "", "hide_header": true, "data": "py:C.scene.cycles if any(view_layer.samples > 0 for view_layer in C.scene.view_layers) else None", "data_type": "CyclesRenderSettings", "from": "ui.py:499",
              "rows": [
                {"separator": true},
                {"prop": "use_layer_samples"}
              ]
            },
            {
              "id": "CYCLES_RENDER_PT_sampling_advanced_sample_subset", "title": "Sample Subset", "closed": true, "when": "engine == 'CYCLES'", "header_prop": "use_sample_subset",
              "rows": [
                {"prop": "sample_offset", "text": "Offset", "active": "use_sample_subset"},
                {"prop": "sample_subset_length", "text": "Length", "active": "use_sample_subset"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_light_paths", "title": "Light Paths", "closed": true, "data": "scene.cycles", "when": "engine == 'CYCLES'", "header_preset": {"subdir": "cycles/integrator", "menu": "CYCLES_PT_integrator_presets", "add": "render.cycles_integrator_preset_add"},
      "rows": [
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_light_paths_max_bounces", "title": "Max Bounces", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "max_bounces", "text": "Total"},
            {"prop": "diffuse_bounces", "text": "Diffuse"},
            {"prop": "glossy_bounces", "text": "Glossy"},
            {"prop": "transmission_bounces", "text": "Transmission"},
            {"prop": "volume_bounces", "text": "Volume"},
            {"prop": "transparent_max_bounces", "text": "Transparent"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_light_paths_clamping", "title": "Clamping", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "sample_clamp_direct", "text": "Direct Light"},
            {"prop": "sample_clamp_indirect", "text": "Indirect Light"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_light_paths_caustics", "title": "Caustics", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "blur_glossy"},
            {"prop": "caustics_reflective", "text": "Reflective", "heading": "Caustics"},
            {"prop": "caustics_refractive", "text": "Refractive"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_light_paths_fast_gi", "title": "Fast GI Approximation", "closed": true, "when": "engine == 'CYCLES'", "header_prop": "use_fast_gi",
          "rows": [
            {"prop": "fast_gi_method", "text": "Method", "active": "use_fast_gi"},
            {"prop": "scene.world.light_settings.ao_factor", "slider": true, "text": "AO Factor", "active": "use_fast_gi", "when": "scene.world"},
            {"prop": "scene.world.light_settings.distance", "text": "AO Distance", "active": "use_fast_gi", "when": "scene.world"},
            {"prop": "ao_bounces", "text": "Viewport Bounces", "active": "use_fast_gi", "when": "fast_gi_method == 'REPLACE'"},
            {"prop": "ao_bounces_render", "text": "Render Bounces", "active": "use_fast_gi", "when": "fast_gi_method == 'REPLACE'"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_volumes", "title": "Volumes", "closed": true, "data": "scene.cycles", "when": "engine == 'CYCLES'",
      "rows": [
        {"prop": "volume_biased", "text": "Biased"},
        {"prop": "volume_step_rate", "text": "Step Rate Render", "when": "volume_biased"},
        {"prop": "volume_preview_step_rate", "text": "Viewport", "when": "volume_biased"},
        {"prop": "volume_max_steps", "text": "Max Steps", "when": "volume_biased"}
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_subdivision", "title": "Subdivision", "closed": true, "data": "scene.cycles", "when": "engine == 'CYCLES'",
      "rows": [
        {"prop": "dicing_rate", "text": "Dicing Rate Render"},
        {"prop": "preview_dicing_rate", "text": "Viewport"},
        {"separator": true},
        {"prop": "offscreen_dicing_scale", "text": "Offscreen Scale"},
        {"prop": "max_subdivisions"},
        {"prop": "dicing_camera"}
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_curves", "title": "Curves", "closed": true, "data": "scene.cycles_curves", "when": "engine == 'CYCLES'",
      "rows": [
        {"prop": "shape", "text": "Shape"},
        {"prop": "subdivisions", "text": "Curve Subdivisions", "when": "shape == 'RIBBONS'"}
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_curves_viewport_display", "title": "Viewport Display", "closed": true, "data": "scene.render", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "hair_type", "text": "Shape", "expand": true},
            {"prop": "hair_subdiv"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_simplify", "title": "Simplify", "closed": true, "data": "scene.render", "when": "engine == 'CYCLES'", "header_prop": "use_simplify",
      "rows": [
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_simplify_viewport", "title": "Viewport", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "simplify_subdivision", "text": "Max Subdivision", "active": "use_simplify"},
            {"prop": "simplify_child_particles", "slider": true, "text": "Child Particles", "active": "use_simplify"},
            {"prop": "use_simplify_normals", "text": "Normals", "active": "use_simplify"},
            {"prop": "simplify_volumes", "slider": true, "text": "Volume Resolution", "active": "use_simplify"},
            {"separator": true},
            {"prop": "scene.cycles.texture_resolution", "slider": true, "text": "Texture Resolution", "active": "use_simplify"},
            {"prop": "scene.cycles.texture_limit", "text": "Texture Size Limit", "active": "use_simplify"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_simplify_render", "title": "Render", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "simplify_subdivision_render", "text": "Max Subdivision", "active": "use_simplify"},
            {"prop": "simplify_child_particles_render", "slider": true, "text": "Child Particles", "active": "use_simplify"},
            {"separator": true},
            {"prop": "scene.cycles.texture_resolution_render", "slider": true, "text": "Texture Resolution", "active": "use_simplify"},
            {"prop": "scene.cycles.texture_limit_render", "text": "Texture Size Limit", "active": "use_simplify"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_simplify_culling", "title": "Culling", "closed": true, "data": "scene.cycles", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "camera_cull_margin", "slider": true, "text": "-", "heading": "Camera Culling", "leading": "use_camera_cull", "active": "scene.render.use_simplify"},
            {"prop": "distance_cull_margin", "text": "-", "heading": "Distance Culling", "leading": "use_distance_cull", "active": "scene.render.use_simplify"}
          ]
        },
        {
          "id": "CYCLES_VIEW3D_PT_simplify_greasepencil", "title": "Grease Pencil", "closed": true, "when": "engine == 'CYCLES'", "header_prop": "simplify_gpencil",
          "rows": [
            {"prop": "simplify_gpencil_onplay", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_view_fill", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_modifier", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_shader_fx", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_tint", "active": "use_simplify and simplify_gpencil"},
            {"prop": "simplify_gpencil_antialiasing", "active": "use_simplify and simplify_gpencil"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_motion_blur", "title": "Motion Blur", "closed": true, "data": "scene.render", "when": "engine == 'CYCLES'", "header_prop": "use_motion_blur",
      "rows": [
        {"prop": "motion_blur_position", "text": "Position", "active": "use_motion_blur"},
        {"prop": "motion_blur_shutter", "slider": true, "active": "use_motion_blur"},
        {"separator": true},
        {"prop": "scene.cycles.rolling_shutter_type", "text": "Rolling Shutter", "active": "use_motion_blur"},
        {"prop": "scene.cycles.rolling_shutter_duration", "slider": true, "active": "use_motion_blur and scene.cycles.rolling_shutter_type != 'NONE'"}
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_motion_blur_curve", "title": "Shutter Curve", "closed": true, "when": "engine == 'CYCLES'",
          "rows": [
            {"curve": "motion_blur_shutter_curve", "active": "use_motion_blur"},
            {"buttons": [{"operator": "render.shutter_curve_preset", "text": "-", "icon": "SMOOTHCURVE", "props": {"shape": "SMOOTH"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "SPHERECURVE", "props": {"shape": "ROUND"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "ROOTCURVE", "props": {"shape": "ROOT"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "SHARPCURVE", "props": {"shape": "SHARP"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "LINCURVE", "props": {"shape": "LINE"}, "active": "use_motion_blur"}, {"operator": "render.shutter_curve_preset", "text": "-", "icon": "NOCURVE", "props": {"shape": "MAX"}, "active": "use_motion_blur"}]}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_film", "title": "Film", "closed": true, "data": "scene.cycles", "when": "engine == 'CYCLES'",
      "rows": [
        {"prop": "film_exposure"}
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_film_pixel_filter", "title": "Pixel Filter", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "pixel_filter_type", "text": "Type"},
            {"prop": "filter_width", "text": "Width", "when": "pixel_filter_type != 'BOX'"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_film_transparency", "title": "Transparent", "data": "scene.render", "when": "engine == 'CYCLES'", "header_prop": "film_transparent",
          "rows": [
            {"prop": "scene.cycles.film_transparent_glass", "text": "Transparent Glass", "active": "film_transparent"},
            {"prop": "scene.cycles.film_transparent_roughness", "text": "Roughness Threshold", "active": "film_transparent and scene.cycles.film_transparent_glass"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_performance", "title": "Performance", "closed": true, "data": "scene.render", "when": "engine == 'CYCLES'", "header_preset": {"subdir": "cycles/performance", "menu": "CYCLES_PT_performance_presets", "add": "render.cycles_performance_preset_add"},
      "rows": [
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_performance_compositor", "title": "Compositor", "closed": true, "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "compositor_device", "text": "Device", "expand": true},
            {"prop": "compositor_precision", "text": "Precision", "when": "compositor_device == 'GPU'"}
          ],
          "children": [
            {
              "id": "CYCLES_RENDER_PT_performance_compositor_denoise_settings", "title": "Denoise Nodes", "closed": true, "when": "engine == 'CYCLES'",
              "rows": [
                {"prop": "compositor_denoise_device", "text": "Denoising Device", "expand": true},
                {"prop": "compositor_denoise_preview_quality", "text": "Preview Quality"},
                {"prop": "compositor_denoise_final_quality", "text": "Final Quality"}
              ]
            }
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_performance_threads", "title": "Threads", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "threads_mode"},
            {"prop": "threads", "enabled": "threads_mode == 'FIXED'"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_performance_memory", "title": "Memory", "data": "scene.cycles", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "tile_size"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_performance_texture_cache", "title": "Texture Cache", "when": "engine == 'CYCLES'", "header_prop": "use_texture_cache",
          "rows": [
            {"prop": "use_auto_generate_texture_cache", "text": "Auto Generate", "active": "use_texture_cache"},
            {"operator": "render.generate_texture_cache", "text": "Generate", "active": "use_texture_cache"},
            {"operator": "render.clear_texture_cache", "text": "Clear", "active": "use_texture_cache"},
            {"prop": "scene.cycles.debug_use_texture_cache_eviction", "heading": "Debug", "active": "use_texture_cache", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "scene.cycles.debug_texture_cache_preserve_unused", "active": "use_texture_cache and scene.cycles.debug_use_texture_cache_eviction", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_performance_acceleration_structure", "title": "Acceleration Structure", "data": "scene.cycles", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "debug_use_spatial_splits"},
            {"prop": "debug_use_compact_bvh", "when": "device == 'CPU'"},
            {"prop": "debug_bvh_time_steps", "active": "not debug_use_spatial_splits", "when": "device != 'CPU'"},
            {"prop": "debug_use_hair_bvh", "when": "device != 'CPU'"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_performance_final_render", "title": "Final Render", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "use_persistent_data", "text": "Persistent Data"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_performance_viewport", "title": "Viewport", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "preview_pixel_size", "text": "Pixel Size"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_bake", "title": "Bake", "closed": true, "data": "scene.render.bake", "when": "engine == 'CYCLES'",
      "rows": [
        {"operator": "object.bake_image", "icon": "RENDER_STILL", "when": "use_multires"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "COMBINED"}, "when": "not use_multires and scene.cycles.bake_type == 'COMBINED'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "AO"}, "when": "not use_multires and scene.cycles.bake_type == 'AO'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "SHADOW"}, "when": "not use_multires and scene.cycles.bake_type == 'SHADOW'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "POSITION"}, "when": "not use_multires and scene.cycles.bake_type == 'POSITION'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "NORMAL"}, "when": "not use_multires and scene.cycles.bake_type == 'NORMAL'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "UV"}, "when": "not use_multires and scene.cycles.bake_type == 'UV'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "ROUGHNESS"}, "when": "not use_multires and scene.cycles.bake_type == 'ROUGHNESS'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "EMIT"}, "when": "not use_multires and scene.cycles.bake_type == 'EMIT'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "ENVIRONMENT"}, "when": "not use_multires and scene.cycles.bake_type == 'ENVIRONMENT'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "DIFFUSE"}, "when": "not use_multires and scene.cycles.bake_type == 'DIFFUSE'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "GLOSSY"}, "when": "not use_multires and scene.cycles.bake_type == 'GLOSSY'"},
        {"operator": "object.bake", "icon": "RENDER_STILL", "props": {"type": "TRANSMISSION"}, "when": "not use_multires and scene.cycles.bake_type == 'TRANSMISSION'"},
        {"prop": "use_multires"},
        {"prop": "type", "when": "use_multires"},
        {"prop": "scene.cycles.bake_type", "when": "not use_multires"},
        {"prop": "view_from", "active": "scene.camera", "when": "not use_multires and scene.cycles.bake_type not in {'AO', 'POSITION', 'NORMAL', 'UV', 'ROUGHNESS', 'ENVIRONMENT'}"}
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_bake_influence", "title": "Influence", "when": "engine == 'CYCLES' and not use_multires and scene.cycles.bake_type in {'NORMAL', 'COMBINED', 'DIFFUSE', 'GLOSSY', 'TRANSMISSION'}",
          "rows": [
            {"prop": "normal_space", "text": "Space", "when": "scene.cycles.bake_type == 'NORMAL'"},
            {"prop": "normal_r", "text": "Swizzle R", "when": "scene.cycles.bake_type == 'NORMAL'"},
            {"prop": "normal_g", "text": "G", "when": "scene.cycles.bake_type == 'NORMAL'"},
            {"prop": "normal_b", "text": "B", "when": "scene.cycles.bake_type == 'NORMAL'"},
            {"prop": "use_pass_direct", "heading": "Lighting", "when": "scene.cycles.bake_type == 'COMBINED'"},
            {"prop": "use_pass_indirect", "when": "scene.cycles.bake_type == 'COMBINED'"},
            {"prop": "use_pass_diffuse", "heading": "Contributions", "active": "use_pass_direct or use_pass_indirect", "when": "scene.cycles.bake_type == 'COMBINED'"},
            {"prop": "use_pass_glossy", "active": "use_pass_direct or use_pass_indirect", "when": "scene.cycles.bake_type == 'COMBINED'"},
            {"prop": "use_pass_transmission", "active": "use_pass_direct or use_pass_indirect", "when": "scene.cycles.bake_type == 'COMBINED'"},
            {"prop": "use_pass_emit", "active": "use_pass_direct or use_pass_indirect", "when": "scene.cycles.bake_type == 'COMBINED'"},
            {"prop": "use_pass_direct", "heading": "Contributions", "when": "scene.cycles.bake_type in {'DIFFUSE', 'GLOSSY', 'TRANSMISSION'}"},
            {"prop": "use_pass_indirect", "when": "scene.cycles.bake_type in {'DIFFUSE', 'GLOSSY', 'TRANSMISSION'}"},
            {"prop": "use_pass_color", "when": "scene.cycles.bake_type in {'DIFFUSE', 'GLOSSY', 'TRANSMISSION'}"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_bake_selected_to_active", "title": "Selected to Active", "closed": true, "when": "engine == 'CYCLES' and not use_multires", "header_prop": "use_selected_to_active",
          "rows": [
            {"prop": "use_cage", "text": "Cage", "active": "use_selected_to_active"},
            {"prop": "cage_object", "active": "use_selected_to_active", "when": "use_cage"},
            {"prop": "cage_extrusion", "active": "use_selected_to_active and not cage_object", "when": "use_cage"},
            {"prop": "cage_extrusion", "text": "Extrusion", "active": "use_selected_to_active", "when": "not use_cage"},
            {"prop": "max_ray_distance", "active": "use_selected_to_active"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_bake_output", "title": "Output", "when": "engine == 'CYCLES'",
          "rows": [
            {"prop": "use_clear", "text": "Clear Image", "when": "use_multires"},
            {"prop": "use_lores_mesh", "when": "use_multires and type in {'DISPLACEMENT', 'VECTOR_DISPLACEMENT'}"},
            {"prop": "displacement_space", "text": "Space", "when": "use_multires and type == 'VECTOR_DISPLACEMENT'"},
            {"prop": "target", "when": "not use_multires"},
            {"prop": "use_clear", "text": "Clear Image", "when": "not use_multires and target == 'IMAGE_TEXTURES'"}
          ],
          "children": [
            {
              "id": "CYCLES_RENDER_PT_bake_output_margin", "title": "Margin", "when": "engine == 'CYCLES' and target == 'IMAGE_TEXTURES'",
              "rows": [
                {"prop": "margin_type", "text": "Type", "when": "not ((scene.cycles.bake_type == 'NORMAL' and normal_space == 'TANGENT') or scene.cycles.bake_type == 'UV')"},
                {"prop": "margin", "text": "Size"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_debug", "title": "Debug", "closed": true, "data": "scene.cycles", "when": "engine == 'CYCLES' and preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui",
      "rows": [
        {"prop": "debug_use_cpu_sse42", "heading": "CPU", "toggle": true, "with": ["debug_use_cpu_avx2"]},
        {"prop": "debug_bvh_layout", "text": "BVH"},
        {"separator": true},
        {"prop": "debug_use_metal_adaptive_compile", "heading": "Metal"},
        {"separator": true},
        {"prop": "debug_bvh_type", "text": "Viewport BVH"},
        {"separator": true}
      ]
    },
    {
      "id": "RENDER_PT_gpencil", "title": "Grease Pencil", "closed": true, "data": "scene.grease_pencil_settings", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
      ],
      "children": [
        {
          "id": "RENDER_PT_grease_pencil_viewport", "title": "Viewport", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "antialias_threshold", "text": "SMAA Threshold"}
          ]
        },
        {
          "id": "RENDER_PT_grease_pencil_render", "title": "Render", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "antialias_threshold_render", "text": "SMAA Threshold"},
            {"prop": "aa_samples", "text": "SSAA Samples"},
            {"prop": "motion_blur_steps", "active": "scene.render.use_motion_blur"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_freestyle", "title": "Freestyle", "closed": true, "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "use_freestyle",
      "rows": [
        {"prop": "line_thickness_mode", "text": "Line Thickness Mode", "expand": true, "active": "use_freestyle"},
        {"prop": "line_thickness", "active": "use_freestyle", "when": "line_thickness_mode == 'ABSOLUTE'"}
      ]
    },
    {
      "id": "RENDER_PT_color_management", "title": "Color Management", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "display_settings.display_device"},
        {"separator": true},
        {"prop": "view_settings.view_transform"},
        {"prop": "view_settings.look"},
        {"prop": "view_settings.exposure", "slider": true},
        {"prop": "view_settings.gamma", "slider": true}
      ],
      "children": [
        {
          "id": "RENDER_PT_color_management_curves", "title": "Curves", "closed": true, "data": "scene.view_settings", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "use_curve_mapping",
          "rows": [
            {"curve": "curve_mapping", "active": "use_curve_mapping"}
          ]
        },
        {
          "id": "RENDER_PT_color_management_white_balance", "title": "White Balance", "closed": true, "data": "scene.view_settings", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "use_white_balance", "header_preset": {"subdir": "color_management/white_balance", "menu": "RENDER_PT_color_management_white_balance_presets", "add": "render.color_management_white_balance_preset_add"},
          "rows": [
            {"prop": "white_balance_temperature", "active": "use_white_balance"},
            {"prop": "white_balance_tint", "slider": true, "active": "use_white_balance"}
          ]
        },
        {
          "id": "RENDER_PT_color_management_working_space", "title": "Working Space", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"operator": "wm.set_working_color_space", "enum_menu": "working_space", "text": "File"},
            {"prop": "sequencer_colorspace_settings.name", "text": "Sequencer"}
          ]
        },
        {
          "id": "RENDER_PT_color_management_advanced", "title": "Advanced", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "display_settings.emulation", "active": "view_settings.support_emulation"},
            {"value_label": "C.blend_data.colorspace.bl_rna.properties['ocio_config_source'].enum_items[C.blend_data.colorspace.ocio_config_source].name", "text": "OpenColorIO Config", "from": "properties_render.py:165", "active": "False"},
            {"value_label": "C.blend_data.colorspace.ocio_config_path if C.blend_data.colorspace.ocio_config_source != 'BLENDER' and C.blend_data.colorspace.ocio_config_path else None", "text": "", "from": "properties_render.py:167", "active": "False"}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** The World tab (`properties_world.py`, Cycles' and EEVEE's world panels), native: the world
 * picker with New, Surface and Volume as the node view (the world output's shader, Cycles' output
 * under Cycles), Mist Pass, Settings (Light Probe, Sun, Shadow), Ray Visibility, Viewport
 * Display, Animation, Custom Properties, by engine. */
/** The Compositor tab (`properties_compositor.py`, `SCENE_PT_compositor_effects`, and the scene
 * effects' instanced panels of `interface_template_scene_compositor_effects.cc`): Add Scene
 * Effect, then one card per effect: its header (#sk_compositorEffectHeader), the node group's
 * picker while its selector shows (New, or Duplicate once it has one, as Blender's), and the
 * group's inputs. (Left out, as not settings: the node warnings panel.) */
static const char *const k_properties_compositor = R"JSON(
{
  "root": "scene",
  "sections": [
    {
      "id": "SCENE_PT_compositor_effects", "title": "Scene Effects", "hide_header": true, "data": "scene",
      "rows": [
        {"operator": "wm.call_menu", "text": "Add Scene Effect", "icon": "ADD", "props": {"name": "SCENE_MT_add_compositor_effect"}}
      ]
    },
    {
      "id": "SCENE_COMPOSITOR_EFFECT_PT", "title": "Scene Effect", "data": "scene", "each": "compositor_effects", "each_context": "effect", "header": "compositor_effect",
      "rows": [
        {"id_picker": "node_group", "new": "scene.new_compositor_effect_node_group", "when": "show_node_group_selector and not node_group"},
        {"id_picker": "node_group", "new": "scene.duplicate_compositor_effect_node_group", "when": "show_node_group_selector and node_group"},
        {"auto": "compositor_inputs", "when": "node_group"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_world = R"JSON(
{
  "root": "scene",
  "sections": [
    {
      "id": "WORLD_PT_context_world", "hide_header": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"id_picker": "world", "text": "-", "new": "world.new"}
      ]
    },
    {
      "id": "EEVEE_WORLD_PT_surface", "title": "Surface", "data": "scene.world", "when": "scene.world and engine == 'BLENDER_EEVEE'",
      "rows": [
        {"separator": true},
        {"auto": "node_view:Surface"}
      ]
    },
    {
      "id": "EEVEE_WORLD_PT_volume", "title": "Volume", "closed": true, "data": "scene.world", "when": "scene.world and engine == 'BLENDER_EEVEE'",
      "rows": [
        {"operator": "world.convert_volume_to_mesh", "text": "Convert Volume", "icon": "WORLD", "when": "use_eevee_finite_volume"},
        {"auto": "node_view:Volume"}
      ]
    },
    {
      "id": "EEVEE_WORLD_PT_mist", "title": "Mist Pass", "closed": true, "data": "scene.world", "when": "scene.world and engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "mist_settings.start"},
        {"prop": "mist_settings.depth"},
        {"prop": "mist_settings.falloff"}
      ]
    },
    {
      "id": "EEVEE_WORLD_PT_settings", "title": "Settings", "closed": true, "data": "scene.world", "when": "scene.world and engine == 'BLENDER_EEVEE'",
      "rows": [
      ],
      "children": [
        {
          "id": "EEVEE_WORLD_PT_lightprobe", "title": "Light Probe",
          "rows": [
            {"prop": "probe_resolution", "text": "Resolution"}
          ]
        },
        {
          "id": "EEVEE_WORLD_PT_sun", "title": "Sun",
          "rows": [
            {"prop": "sun_threshold", "text": "Threshold"},
            {"prop": "sun_angle", "text": "Angle"}
          ],
          "children": [
            {
              "id": "EEVEE_WORLD_PT_sun_shadow", "title": "Shadow", "closed": true, "header_prop": "use_sun_shadow",
              "rows": [
                {"prop": "sun_shadow_jitter_overblur", "text": "Overblur", "heading": "Jitter", "leading": "use_sun_shadow_jitter", "slider": true},
                {"separator": true},
                {"prop": "sun_shadow_filter_radius", "text": "Filter"},
                {"prop": "sun_shadow_maximum_resolution", "text": "Resolution Limit"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "CYCLES_WORLD_PT_surface", "title": "Surface", "data": "scene.world", "when": "scene.world and engine == 'CYCLES'",
      "rows": [
        {"auto": "node_view:Surface", "when": "node_tree"},
        {"prop": "color", "when": "not node_tree"}
      ]
    },
    {
      "id": "CYCLES_WORLD_PT_volume", "title": "Volume", "closed": true, "data": "scene.world", "when": "scene.world and scene.world.node_tree and engine == 'CYCLES'",
      "rows": [
        {"auto": "node_view:Volume"}
      ]
    },
    {
      "id": "CYCLES_WORLD_PT_mist", "title": "Mist Pass", "closed": true, "data": "py:C.world.mist_settings if C.world and any(view_layer.use_pass_mist for view_layer in C.scene.view_layers) else None", "data_type": "WorldMistSettings", "from": "ui.py:1812", "when": "engine == 'CYCLES'",
      "rows": [
        {"prop": "start"},
        {"prop": "depth"},
        {"prop": "falloff"}
      ]
    },
    {
      "id": "CYCLES_WORLD_PT_ray_visibility", "title": "Ray Visibility", "closed": true, "data": "scene.world", "when": "scene.world and engine == 'CYCLES'",
      "rows": [
        {"prop": "cycles_visibility.camera"},
        {"prop": "cycles_visibility.diffuse"},
        {"prop": "cycles_visibility.glossy"},
        {"prop": "cycles_visibility.transmission"},
        {"prop": "cycles_visibility.scatter"}
      ]
    },
    {
      "id": "CYCLES_WORLD_PT_settings", "title": "Settings", "closed": true, "data": "scene.world", "when": "scene.world and engine == 'CYCLES'",
      "rows": [
      ],
      "children": [
        {
          "id": "CYCLES_WORLD_PT_settings_surface", "title": "Surface",
          "rows": [
            {"prop": "cycles.sampling_method", "text": "Sampling"},
            {"prop": "cycles.sample_map_resolution", "active": "cycles.sampling_method != 'NONE' and cycles.sampling_method == 'MANUAL'"},
            {"prop": "cycles.max_bounces", "active": "cycles.sampling_method != 'NONE'"},
            {"prop": "cycles.is_caustics_light", "text": "Shadow Caustics", "active": "cycles.sampling_method != 'NONE'"},
            {"prop": "cycles.use_shadows", "text": "Cast Shadow", "active": "cycles.sampling_method != 'NONE'"}
          ]
        },
        {
          "id": "CYCLES_WORLD_PT_settings_volume", "title": "Volume",
          "rows": [
            {"prop": "cycles.volume_sampling", "text": "Sampling"},
            {"prop": "cycles.volume_interpolation", "text": "Interpolation"},
            {"prop": "cycles.volume_step_size", "when": "scene.cycles.volume_biased"}
          ]
        },
        {
          "id": "CYCLES_WORLD_PT_settings_light_group", "title": "Light Group",
          "rows": [
            {"prop": "lightgroup", "text": "Light Group", "search": "view_layer.lightgroups"}
          ]
        }
      ]
    },
    {
      "id": "WORLD_PT_viewport_display", "title": "Viewport Display", "closed": true, "data": "scene.world", "when": "scene.world",
      "rows": [
        {"prop": "color"}
      ]
    },
    {
      "id": "WORLD_PT_animation", "title": "Animation", "closed": true, "data": "scene.world", "when": "scene.world and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"label": "World"},
        {"prop": "animation_data.action", "text": "Action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"},
        {"label": "Shader Node Tree", "when": "node_tree"},
        {"prop": "node_tree.animation_data.action", "text": "Action", "when": "node_tree and node_tree.animation_data"},
        {"prop": "node_tree.animation_data.action_slot", "text": "Slot", "when": "node_tree and node_tree.animation_data and node_tree.animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "node_tree and not node_tree.animation_data"}
      ]
    },
    {
      "id": "WORLD_PT_custom_props", "title": "Custom Properties", "closed": true, "data": "scene.world", "when": "scene.world and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "scene.world"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

/** The Data tab of cameras, lights, curves (surfaces and text too) and armatures
 * (`properties_data_camera.py`, `_light.py`, `_curve.py`, `_armature.py`, Cycles' and EEVEE's
 * panels), native, each panel with Blender's poll and the engine's. Bone Collections is a flat
 * list (Blender's is a tree). */
static const char *const k_properties_data_camera = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "DATA_PT_context_camera", "hide_header": true, "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_lens", "title": "Lens", "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "type"},
        {"separator": true},
        {"prop": "lens", "when": "(type == 'PERSP' or (type == 'PANO' and engine == 'BLENDER_WORKBENCH')) and lens_unit == 'MILLIMETERS'"},
        {"prop": "angle", "when": "(type == 'PERSP' or (type == 'PANO' and engine == 'BLENDER_WORKBENCH')) and lens_unit == 'FOV'"},
        {"prop": "lens_unit", "when": "type == 'PERSP' or (type == 'PANO' and engine == 'BLENDER_WORKBENCH')"},
        {"prop": "ortho_scale", "when": "type == 'ORTHO'"},
        {"prop": "panorama_type", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'}"},
        {"prop": "fisheye_lens", "text": "Lens", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'FISHEYE_EQUISOLID'"},
        {"prop": "fisheye_fov", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type in {'FISHEYE_EQUIDISTANT', 'FISHEYE_EQUISOLID', 'FISHEYE_LENS_POLYNOMIAL'}"},
        {"prop": "latitude_min", "text": "Latitude Min", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'EQUIRECTANGULAR'"},
        {"prop": "latitude_max", "text": "Max", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'EQUIRECTANGULAR'"},
        {"prop": "longitude_min", "text": "Longitude Min", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'EQUIRECTANGULAR'"},
        {"prop": "longitude_max", "text": "Max", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'EQUIRECTANGULAR'"},
        {"prop": "fisheye_polynomial_k0", "text": "K0", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'FISHEYE_LENS_POLYNOMIAL'"},
        {"prop": "fisheye_polynomial_k1", "text": "K1", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'FISHEYE_LENS_POLYNOMIAL'"},
        {"prop": "fisheye_polynomial_k2", "text": "K2", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'FISHEYE_LENS_POLYNOMIAL'"},
        {"prop": "fisheye_polynomial_k3", "text": "K3", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'FISHEYE_LENS_POLYNOMIAL'"},
        {"prop": "fisheye_polynomial_k4", "text": "K4", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'FISHEYE_LENS_POLYNOMIAL'"},
        {"prop": "central_cylindrical_range_v_min", "text": "Height Min", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'CENTRAL_CYLINDRICAL'"},
        {"prop": "central_cylindrical_range_v_max", "text": "Max", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'CENTRAL_CYLINDRICAL'"},
        {"prop": "central_cylindrical_range_u_min", "text": "Longitude Min", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'CENTRAL_CYLINDRICAL'"},
        {"prop": "central_cylindrical_range_u_max", "text": "Max", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'CENTRAL_CYLINDRICAL'"},
        {"prop": "central_cylindrical_radius", "text": "Cylinder Radius", "when": "type == 'PANO' and engine in {'CYCLES', 'BLENDER_EEVEE'} and panorama_type == 'CENTRAL_CYLINDRICAL'"},
        {"prop": "custom_mode", "text": " ", "expand": true, "when": "type == 'CUSTOM' and engine == 'CYCLES'"},
        {"prop": "custom_filepath", "text": " ", "when": "type == 'CUSTOM' and engine == 'CYCLES' and custom_mode == 'EXTERNAL'"},
        {"prop": "custom_shader", "text": " ", "when": "type == 'CUSTOM' and engine == 'CYCLES' and custom_mode != 'EXTERNAL'"},
        {"operator": "object.camera_custom_update", "icon": "FILE_REFRESH", "when": "type == 'CUSTOM' and engine == 'CYCLES'"},
        {"separator": true},
        {"prop": "shift_x", "text": "Shift X"},
        {"prop": "shift_y", "text": "Y"},
        {"separator": true},
        {"prop": "clip_start", "text": "Clip Start"},
        {"prop": "clip_end", "text": "End"}
      ],
      "children": [
        {
          "id": "CYCLES_CAMERA_PT_lens_custom_parameters", "title": "Parameters", "data": "py:C.camera.cycles_custom if C.camera and C.camera.type == 'CUSTOM' and len(C.camera.cycles_custom.keys()) > 0 else None", "data_type": "CyclesCustomCameraSettings", "from": "ui.py:1280", "when": "engine == 'CYCLES'",
          "rows": [
            {"auto": "custom"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_camera_dof", "title": "Depth of Field", "closed": true, "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH'}", "header_prop": "dof.use_dof", "header_enabled": "not (engine == 'BLENDER_EEVEE' and type == 'PANO')",
      "rows": [
        {"label": "Panoramic Depth of Field is not supported yet", "icon": "ERROR", "when": "engine == 'BLENDER_EEVEE' and type == 'PANO'"},
        {"prop": "dof.focus_object", "text": "Focus on Object", "active": "dof.use_dof and not (engine == 'BLENDER_EEVEE' and type == 'PANO')"},
        {"prop": "dof.focus_subtarget", "text": "Focus on Bone", "search": "dof.focus_object.data.bones", "when": "dof.focus_object and dof.focus_object.type == 'ARMATURE'", "active": "dof.use_dof and not (engine == 'BLENDER_EEVEE' and type == 'PANO')"},
        {"prop": "dof.focus_distance", "text": "Focus Distance", "active": "dof.use_dof and not (engine == 'BLENDER_EEVEE' and type == 'PANO') and not dof.focus_object"}
      ],
      "children": [
        {
          "id": "DATA_PT_camera_dof_aperture", "title": "Aperture",
          "rows": [
            {"prop": "dof.aperture_fstop", "active": "dof.use_dof and not (engine == 'BLENDER_EEVEE' and type == 'PANO')"},
            {"prop": "dof.aperture_blades", "active": "dof.use_dof and not (engine == 'BLENDER_EEVEE' and type == 'PANO')"},
            {"prop": "dof.aperture_rotation", "active": "dof.use_dof and not (engine == 'BLENDER_EEVEE' and type == 'PANO')"},
            {"prop": "dof.aperture_ratio", "active": "dof.use_dof and not (engine == 'BLENDER_EEVEE' and type == 'PANO')"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_camera", "title": "Camera", "closed": true, "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_preset": {"subdir": "camera", "menu": "CAMERA_PT_presets", "add": "camera.preset_add"},
      "rows": [
        {"prop": "sensor_fit"},
        {"prop": "sensor_width", "text": "Size", "when": "sensor_fit == 'AUTO'"},
        {"prop": "sensor_width", "text": "Width", "when": "sensor_fit != 'AUTO'", "active": "sensor_fit == 'HORIZONTAL'"},
        {"prop": "sensor_height", "text": "Height", "when": "sensor_fit != 'AUTO'", "active": "sensor_fit == 'VERTICAL'"}
      ]
    },
    {
      "id": "DATA_PT_camera_stereoscopy", "title": "Stereoscopy", "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and scene.render.use_multiview and scene.render.views_format == 'STEREO_3D'",
      "rows": [
        {"prop": "stereo.convergence_mode"},
        {"prop": "stereo.convergence_distance", "active": "stereo.convergence_mode != 'PARALLEL'"},
        {"prop": "stereo.interocular_distance"},
        {"separator": true, "when": "type != 'ORTHO' and scene.render.use_spherical_stereo"},
        {"prop": "stereo.use_spherical_stereo", "when": "type != 'ORTHO' and scene.render.use_spherical_stereo"},
        {"prop": "stereo.use_pole_merge", "when": "type != 'ORTHO' and scene.render.use_spherical_stereo", "active": "stereo.use_spherical_stereo"},
        {"prop": "stereo.pole_merge_angle_from", "text": "Pole Merge Angle Start", "when": "type != 'ORTHO' and scene.render.use_spherical_stereo", "active": "stereo.use_pole_merge"},
        {"prop": "stereo.pole_merge_angle_to", "text": "End", "when": "type != 'ORTHO' and scene.render.use_spherical_stereo", "active": "stereo.use_pole_merge"},
        {"separator": true},
        {"prop": "stereo.pivot", "active": "not (type != 'ORTHO' and scene.render.use_spherical_stereo and stereo.use_spherical_stereo)"}
      ]
    },
    {
      "id": "DATA_PT_camera_safe_areas", "title": "Safe Areas", "closed": true, "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "show_safe_areas", "header_preset": {"subdir": "safe_areas", "menu": "CAMERA_PT_safe_areas_presets", "add": "camera.safe_areas_preset_add"},
      "rows": [
        {"prop": "scene.safe_areas.title", "slider": true, "active": "show_safe_areas"},
        {"prop": "scene.safe_areas.action", "slider": true, "active": "show_safe_areas"}
      ],
      "children": [
        {
          "id": "DATA_PT_camera_safe_areas_center_cut", "title": "Center-Cut Safe Areas", "closed": true, "header_prop": "show_safe_center", "header_active": "show_safe_areas",
          "rows": [
            {"prop": "scene.safe_areas.title_center", "slider": true, "active": "show_safe_areas and show_safe_center"},
            {"prop": "scene.safe_areas.action_center", "slider": true, "active": "show_safe_areas and show_safe_center"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_camera_background_image", "title": "Background Images", "closed": true, "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "show_background_images",
      "rows": [
        {"operator": "view3d.camera_background_image_add", "text": "Add Image"}
      ],
      "children": [
        {
          "id": "SHARIT_PT_camera_background_image_item", "title": "Background Image", "each": "background_images", "header_prop": "show_background_image", "open_prop": "show_expanded",
          "rows": [
            {"prop": "source", "expand": true, "active": "object.data.show_background_images"},
            {"id_picker": "image", "text": "-", "open": "image.open", "when": "source == 'IMAGE'", "active": "object.data.show_background_images"},
            {"prop": "image.use_multiview", "when": "source == 'IMAGE' and image and scene.render.use_multiview", "active": "object.data.show_background_images"},
            {"label": "Views Format:", "when": "source == 'IMAGE' and image and scene.render.use_multiview"},
            {"prop": "image.views_format", "expand": true, "when": "source == 'IMAGE' and image and scene.render.use_multiview", "active": "object.data.show_background_images and image.use_multiview"},
            {"prop": "use_camera_clip", "text": "Active Clip", "when": "source == 'MOVIE_CLIP'", "active": "object.data.show_background_images"},
            {"id_picker": "clip", "text": "-", "open": "clip.open", "when": "source == 'MOVIE_CLIP'", "active": "object.data.show_background_images and not use_camera_clip"},
            {"prop": "clip_user.use_render_undistorted", "when": "source == 'MOVIE_CLIP'", "active": "object.data.show_background_images and (use_camera_clip or clip)"},
            {"prop": "clip_user.proxy_render_size", "when": "source == 'MOVIE_CLIP'", "active": "object.data.show_background_images and (use_camera_clip or clip)"},
            {"prop": "image.use_view_as_render", "when": "((source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))) and image", "active": "object.data.show_background_images"},
            {"prop": "alpha", "slider": true, "when": "(source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))", "active": "object.data.show_background_images"},
            {"prop": "display_depth", "expand": true, "when": "(source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))", "active": "object.data.show_background_images"},
            {"prop": "frame_method", "expand": true, "when": "(source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))", "active": "object.data.show_background_images"},
            {"prop": "offset", "when": "(source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))", "active": "object.data.show_background_images"},
            {"prop": "rotation", "when": "(source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))", "active": "object.data.show_background_images"},
            {"prop": "scale", "when": "(source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))", "active": "object.data.show_background_images"},
            {"prop": "use_flip_x", "text": "X", "heading": "Flip", "when": "(source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))", "active": "object.data.show_background_images"},
            {"prop": "use_flip_y", "text": "Y", "when": "(source == 'IMAGE' and image) or (source == 'MOVIE_CLIP' and (use_camera_clip or clip))", "active": "object.data.show_background_images"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_camera_display", "title": "Viewport Display", "closed": true, "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "display_size", "text": "Size"},
        {"prop": "show_limits", "text": "Limits", "heading": "Show"},
        {"prop": "show_mist", "text": "Mist"},
        {"prop": "show_sensor", "text": "Sensor"},
        {"prop": "show_name", "text": "Name"},
        {"prop": "passepartout_alpha", "text": "Passepartout", "leading": "show_passepartout", "slider": true}
      ],
      "children": [
        {
          "id": "DATA_PT_camera_display_composition_guides", "title": "Composition Guides", "closed": true,
          "rows": [
            {"prop": "show_composition_thirds"},
            {"prop": "show_composition_center", "heading": "Center"},
            {"prop": "show_composition_center_diagonal", "text": "Diagonal"},
            {"prop": "show_composition_golden", "text": "Ratio", "heading": "Golden"},
            {"prop": "show_composition_golden_tria_a", "text": "Triangle A"},
            {"prop": "show_composition_golden_tria_b", "text": "Triangle B"},
            {"prop": "show_composition_harmony_tri_a", "text": "Triangle A", "heading": "Harmony"},
            {"prop": "show_composition_harmony_tri_b", "text": "Triangle B"},
            {"prop": "composition_guide_color", "text": "Color"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_CAMERA_PT_dof", "title": "Depth of Field", "data": "object.data", "when": "object.type == 'CAMERA' and engine == 'CYCLES'", "header_prop": "dof.use_dof",
      "rows": [
        {"prop": "dof.focus_object", "text": "Focus on Object", "active": "dof.use_dof"},
        {"prop": "dof.focus_subtarget", "text": "Focus Bone", "search": "dof.focus_object.data.bones", "when": "dof.focus_object and dof.focus_object.type == 'ARMATURE'", "active": "dof.use_dof"},
        {"prop": "dof.focus_distance", "text": "Focus Distance", "active": "dof.use_dof and not dof.focus_object"}
      ],
      "children": [
        {
          "id": "CYCLES_CAMERA_PT_dof_aperture", "title": "Aperture",
          "rows": [
            {"prop": "dof.aperture_fstop", "active": "dof.use_dof"},
            {"prop": "dof.aperture_blades", "active": "dof.use_dof"},
            {"prop": "dof.aperture_rotation", "active": "dof.use_dof"},
            {"prop": "dof.aperture_ratio", "active": "dof.use_dof"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_camera_animation", "title": "Animation", "closed": true, "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "animation_data.action", "text": "Action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_camera", "title": "Custom Properties", "closed": true, "data": "object.data", "when": "object.type == 'CAMERA' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_light = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "DATA_PT_context_light", "hide_header": true, "when": "object.type == 'LIGHT' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_light", "title": "Light", "data": "object.data", "when": "object.type == 'LIGHT' and engine == 'BLENDER_WORKBENCH'",
      "rows": [
        {"prop": "type", "text": "-", "expand": true}
      ]
    },
    {
      "id": "DATA_PT_EEVEE_light", "title": "Light", "data": "object.data", "when": "object.type == 'LIGHT' and engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "type", "text": "-", "expand": true},
        {"prop": "temperature", "text": "Temperature", "leading": "use_temperature"},
        {"prop": "color", "text": "Tint", "when": "use_temperature"},
        {"prop": "color", "text": "Color", "when": "not use_temperature"},
        {"separator": true},
        {"prop": "energy"},
        {"prop": "exposure", "slider": true},
        {"prop": "normalize"},
        {"separator": true},
        {"prop": "shadow_soft_size", "text": "Radius", "when": "type in {'POINT', 'SPOT'}"},
        {"prop": "use_soft_falloff", "when": "type in {'POINT', 'SPOT'}"},
        {"prop": "angle", "when": "type == 'SUN'"},
        {"prop": "shape", "when": "type == 'AREA'"},
        {"prop": "size", "when": "type == 'AREA' and shape in {'SQUARE', 'DISK'}"},
        {"prop": "size", "text": "Size X", "when": "type == 'AREA' and shape in {'RECTANGLE', 'ELLIPSE'}"},
        {"prop": "size_y", "text": "Y", "when": "type == 'AREA' and shape in {'RECTANGLE', 'ELLIPSE'}"}
      ],
      "children": [
        {
          "id": "DATA_PT_spot", "title": "Beam Shape", "when": "type == 'SPOT'",
          "rows": [
            {"prop": "spot_size", "text": "Angle"},
            {"prop": "spot_blend", "text": "Blend", "slider": true},
            {"prop": "show_cone"}
          ]
        },
        {
          "id": "DATA_PT_EEVEE_light_shadow", "title": "Shadow", "closed": true, "header_prop": "use_shadow",
          "rows": [
            {"prop": "shadow_jitter_overblur", "text": "Overblur", "heading": "Jitter", "leading": "use_shadow_jitter", "slider": true, "active": "scene.eevee.use_shadows and use_shadow"},
            {"prop": "shadow_filter_radius", "text": "Filter", "active": "scene.eevee.use_shadows and use_shadow"},
            {"prop": "shadow_maximum_resolution", "text": "Resolution Limit", "when": "type != 'SUN'", "active": "scene.eevee.use_shadows and use_shadow", "trailing": [{"prop": "use_absolute_resolution", "icon_on": "DRIVER_DISTANCE", "icon_off": "DRIVER_DISTANCE", "name": "Absolute Resolution Limit"}]},
            {"prop": "shadow_maximum_resolution", "text": "Resolution Limit", "when": "type == 'SUN'", "active": "scene.eevee.use_shadows and use_shadow"}
          ]
        },
        {
          "id": "DATA_PT_EEVEE_light_influence", "title": "Influence", "closed": true,
          "rows": [
            {"prop": "diffuse_factor", "text": "Diffuse", "slider": true, "active": "object.visible_diffuse"},
            {"prop": "specular_factor", "text": "Glossy", "slider": true, "active": "object.visible_glossy"},
            {"prop": "transmission_factor", "text": "Transmission", "slider": true, "active": "object.visible_transmission"},
            {"prop": "volume_factor", "text": "Volume Scatter", "slider": true, "active": "object.visible_volume_scatter"}
          ]
        },
        {
          "id": "DATA_PT_EEVEE_light_distance", "title": "Custom Distance", "closed": true, "when": "type != 'SUN'", "header_prop": "use_custom_distance",
          "rows": [
            {"prop": "cutoff_distance", "text": "Distance", "active": "use_custom_distance"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_LIGHT_PT_light", "title": "Light", "data": "object.data", "when": "object.type == 'LIGHT' and engine == 'CYCLES'",
      "rows": [
        {"prop": "type", "text": "-", "expand": true},
        {"prop": "temperature", "text": "Temperature", "leading": "use_temperature"},
        {"prop": "color", "text": "Tint", "when": "use_temperature"},
        {"prop": "color", "text": "Color", "when": "not use_temperature"},
        {"separator": true},
        {"prop": "energy"},
        {"prop": "exposure", "slider": true},
        {"prop": "normalize"},
        {"separator": true},
        {"prop": "shadow_soft_size", "text": "Radius", "when": "type in {'POINT', 'SPOT'}"},
        {"prop": "use_soft_falloff", "when": "type in {'POINT', 'SPOT'}"},
        {"prop": "angle", "when": "type == 'SUN'"},
        {"prop": "shape", "text": "Shape", "when": "type == 'AREA'"},
        {"prop": "size", "when": "type == 'AREA' and shape in {'SQUARE', 'DISK'}"},
        {"prop": "size", "text": "Size X", "when": "type == 'AREA' and shape in {'RECTANGLE', 'ELLIPSE'}"},
        {"prop": "size_y", "text": "Y", "when": "type == 'AREA' and shape in {'RECTANGLE', 'ELLIPSE'}"}
      ],
      "children": [
        {
          "id": "CYCLES_LIGHT_PT_beam_shape", "title": "Beam Shape", "when": "type in {'SPOT', 'AREA'}",
          "rows": [
            {"prop": "spot_size", "text": "Angle", "when": "type == 'SPOT'"},
            {"prop": "spot_blend", "text": "Blend", "slider": true, "when": "type == 'SPOT'"},
            {"prop": "show_cone", "when": "type == 'SPOT'"},
            {"prop": "spread", "text": "Spread", "when": "type == 'AREA'"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_LIGHT_PT_settings", "title": "Settings", "closed": true, "data": "object.data", "when": "object.type == 'LIGHT' and engine == 'CYCLES'",
      "rows": [
        {"separator": true, "when": "not (type == 'AREA' and cycles.is_portal)"},
        {"prop": "cycles.max_bounces", "when": "not (type == 'AREA' and cycles.is_portal)"},
        {"prop": "use_shadow", "text": "Cast Shadow", "active": "not (type == 'AREA' and cycles.is_portal)"},
        {"prop": "cycles.use_multiple_importance_sampling", "text": "Multiple Importance", "active": "not (type == 'AREA' and cycles.is_portal)"},
        {"prop": "cycles.is_caustics_light", "text": "Shadow Caustics", "active": "not (type == 'AREA' and cycles.is_portal)"},
        {"prop": "cycles.is_portal", "text": "Portal", "when": "type == 'AREA'"}
      ]
    },
    {
      "id": "CYCLES_LIGHT_PT_nodes", "title": "Nodes", "data": "object.data", "when": "object.type == 'LIGHT' and engine == 'CYCLES' and not (object.data.type == 'AREA' and object.data.cycles.is_portal)",
      "rows": [
        {"auto": "node_view:Surface", "when": "node_tree"}
      ]
    },
    {
      "id": "DATA_PT_light_animation", "title": "Animation", "closed": true, "data": "object.data", "when": "object.type == 'LIGHT' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"label": "Light"},
        {"prop": "animation_data.action", "text": "Action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"},
        {"label": "Shader Node Tree", "when": "node_tree"},
        {"prop": "node_tree.animation_data.action", "text": "Action", "when": "node_tree and node_tree.animation_data"},
        {"prop": "node_tree.animation_data.action_slot", "text": "Slot", "when": "node_tree and node_tree.animation_data and node_tree.animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "node_tree and not node_tree.animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_light", "title": "Custom Properties", "closed": true, "data": "object.data", "when": "object.type == 'LIGHT' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_curve = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "DATA_PT_context_curve", "hide_header": true, "when": "object.type in {'CURVE', 'SURFACE', 'FONT'}",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_shape_curve", "title": "Shape", "data": "object.data", "when": "object.type in {'CURVE', 'SURFACE', 'FONT'}",
      "rows": [
        {"prop": "dimensions", "text": "-", "expand": true, "when": "object.type == 'CURVE'"},
        {"prop": "resolution_u", "text": "Resolution Preview U"},
        {"prop": "resolution_v", "text": "V", "when": "object.type == 'SURFACE'"},
        {"prop": "render_resolution_u", "text": "Render U"},
        {"prop": "render_resolution_v", "text": "V", "when": "object.type == 'SURFACE'"},
        {"separator": true},
        {"prop": "twist_mode", "when": "object.type == 'CURVE'"},
        {"prop": "twist_smooth", "text": "Smooth", "when": "object.type == 'CURVE'"},
        {"prop": "use_fast_edit", "text": "Fast Editing", "when": "object.type == 'FONT'"},
        {"separator": true, "when": "object.type in {'CURVE', 'FONT'}"},
        {"prop": "fill_mode", "when": "object.type in {'CURVE', 'FONT'}", "active": "dimensions == '2D' or (bevel_mode != 'OBJECT' and dimensions == '3D')"},
        {"prop": "fill_solver", "when": "object.type in {'CURVE', 'FONT'}", "active": "dimensions == '2D' or (bevel_mode != 'OBJECT' and dimensions == '3D')"},
        {"prop": "fill_rule", "when": "object.type in {'CURVE', 'FONT'}", "active": "(dimensions == '2D' or (bevel_mode != 'OBJECT' and dimensions == '3D')) and fill_solver == 'CDT'"},
        {"separator": true, "when": "object.type == 'CURVE'"},
        {"prop": "use_radius", "heading": "Curve Deform", "when": "object.type == 'CURVE'"},
        {"prop": "use_stretch", "when": "object.type == 'CURVE'"},
        {"prop": "use_deform_bounds", "when": "object.type == 'CURVE'"}
      ]
    },
    {
      "id": "DATA_PT_curve_texture_space", "title": "Texture Space", "closed": true, "data": "object.data", "when": "object.type in {'CURVE', 'SURFACE', 'FONT'}",
      "rows": [
        {"prop": "use_auto_texspace"},
        {"prop": "texspace_location"},
        {"prop": "texspace_size"},
        {"operator": "curve.match_texture_space"}
      ]
    },
    {
      "id": "DATA_PT_geometry_curve", "title": "Geometry", "closed": true, "data": "object.data", "when": "object.type in {'CURVE', 'FONT'}",
      "rows": [
        {"prop": "offset"},
        {"prop": "extrude", "active": "bevel_mode != 'OBJECT'"},
        {"prop": "taper_object"},
        {"prop": "taper_radius_mode"},
        {"prop": "use_map_taper", "when": "object.type != 'FONT'", "active": "taper_object"}
      ],
      "children": [
        {
          "id": "DATA_PT_geometry_curve_bevel", "title": "Bevel",
          "rows": [
            {"prop": "bevel_mode", "text": "-", "expand": true},
            {"prop": "bevel_object", "text": "Object", "when": "bevel_mode == 'OBJECT'"},
            {"prop": "bevel_depth", "text": "Depth", "when": "bevel_mode != 'OBJECT'"},
            {"prop": "bevel_resolution", "text": "Resolution", "when": "bevel_mode != 'OBJECT'"},
            {"prop": "use_fill_caps"},
            {"curve": "bevel_profile", "when": "bevel_mode == 'PROFILE'"}
          ]
        },
        {
          "id": "DATA_PT_geometry_curve_start_end", "title": "Start & End Mapping", "closed": true, "when": "object.type == 'CURVE'",
          "rows": [
            {"prop": "bevel_factor_start", "text": "Factor Start", "slider": true, "active": "(bevel_depth > 0.0 or extrude > 0.0) or (bevel_mode == 'OBJECT' and bevel_object)"},
            {"prop": "bevel_factor_end", "text": "End", "slider": true, "active": "(bevel_depth > 0.0 or extrude > 0.0) or (bevel_mode == 'OBJECT' and bevel_object)"},
            {"prop": "bevel_factor_mapping_start", "text": "Mapping Start", "active": "(bevel_depth > 0.0 or extrude > 0.0) or (bevel_mode == 'OBJECT' and bevel_object)"},
            {"prop": "bevel_factor_mapping_end", "text": "End", "active": "(bevel_depth > 0.0 or extrude > 0.0) or (bevel_mode == 'OBJECT' and bevel_object)"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_pathanim", "title": "Path Animation", "closed": true, "data": "object.data", "when": "object.type == 'CURVE'", "header_prop": "use_path",
      "rows": [
        {"prop": "path_duration", "text": "Frames", "active": "use_path"},
        {"prop": "eval_time", "active": "use_path"},
        {"separator": true},
        {"prop": "use_path_clamp", "active": "use_path"},
        {"prop": "use_path_follow", "active": "use_path"}
      ]
    },
    {
      "id": "DATA_PT_font", "title": "Font", "closed": true, "data": "object.data", "when": "object.type == 'FONT'",
      "rows": [
        {"id_picker": "font", "open": "font.open", "unlink": "font.unlink", "text": "Regular"},
        {"id_picker": "font_bold", "open": "font.open", "unlink": "font.unlink", "text": "Bold"},
        {"id_picker": "font_italic", "open": "font.open", "unlink": "font.unlink", "text": "Italic"},
        {"id_picker": "font_bold_italic", "open": "font.open", "unlink": "font.unlink", "text": "Bold & Italic"},
        {"separator": true, "when": "object.mode == 'EDIT'"},
        {"prop": "edit_format.use_bold", "toggle": true, "with": ["edit_format.use_italic", "edit_format.use_underline", "edit_format.use_small_caps"], "when": "object.mode == 'EDIT' and not has_selection"},
        {"operator": "font.style_toggle", "text": "Bold", "icon": "BOLD", "props": {"style": "BOLD"}, "when": "object.mode == 'EDIT' and has_selection"},
        {"operator": "font.style_toggle", "text": "Italic", "icon": "ITALIC", "props": {"style": "ITALIC"}, "when": "object.mode == 'EDIT' and has_selection"},
        {"operator": "font.style_toggle", "text": "Underline", "icon": "UNDERLINE", "props": {"style": "UNDERLINE"}, "when": "object.mode == 'EDIT' and has_selection"},
        {"operator": "font.style_toggle", "text": "Small Caps", "icon": "SMALL_CAPS", "props": {"style": "SMALL_CAPS"}, "when": "object.mode == 'EDIT' and has_selection"}
      ],
      "children": [
        {
          "id": "DATA_PT_font_transform", "title": "Transform",
          "rows": [
            {"separator": true},
            {"prop": "size", "text": "Size"},
            {"prop": "shear"},
            {"separator": true},
            {"prop": "family"},
            {"prop": "follow_curve"},
            {"separator": true},
            {"prop": "underline_position", "text": "Underline Position"},
            {"prop": "underline_height", "text": "Underline Thickness"},
            {"prop": "small_caps_scale", "text": "Small Caps Scale"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_paragraph", "title": "Paragraph", "data": "object.data", "when": "object.type == 'FONT'",
      "rows": [
      ],
      "children": [
        {
          "id": "DATA_PT_paragraph_alignment", "title": "Alignment",
          "rows": [
            {"prop": "align_x", "text": "Horizontal"},
            {"prop": "align_y", "text": "Vertical"}
          ]
        },
        {
          "id": "DATA_PT_paragraph_spacing", "title": "Spacing",
          "rows": [
            {"prop": "space_character", "text": "Character Spacing"},
            {"prop": "space_word", "text": "Word Spacing"},
            {"prop": "space_line", "text": "Line Spacing"},
            {"separator": true},
            {"prop": "offset_x", "text": "Offset X"},
            {"prop": "offset_y", "text": "Y"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_text_boxes", "title": "Text Boxes", "closed": true, "data": "object.data", "when": "object.type == 'FONT'",
      "rows": [
        {"operator": "font.textbox_add", "icon": "ADD"},
        {"prop": "overflow", "text": "Overflow"}
      ],
      "children": [
        {
          "id": "SHARIT_PT_text_box_item", "title": "Text Box", "each": "text_boxes",
          "rows": [
            {"prop": "width", "text": "Size X"},
            {"prop": "height", "text": "Y"},
            {"prop": "x", "text": "Offset X"},
            {"prop": "y", "text": "Y"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_curve_animation", "title": "Animation", "closed": true, "data": "object.data", "when": "object.type in {'CURVE', 'SURFACE', 'FONT'}",
      "rows": [
        {"label": "Curve", "when": "object.type == 'CURVE'"},
        {"label": "Surface Curve", "when": "object.type == 'SURFACE'"},
        {"label": "Text Curve", "when": "object.type == 'FONT'"},
        {"prop": "animation_data.action", "text": "Action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"},
        {"label": "Shape Keys", "when": "shape_keys"},
        {"prop": "shape_keys.animation_data.action", "text": "Action", "when": "shape_keys and shape_keys.animation_data"},
        {"prop": "shape_keys.animation_data.action_slot", "text": "Slot", "when": "shape_keys and shape_keys.animation_data and shape_keys.animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "shape_keys and not shape_keys.animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_curve", "title": "Custom Properties", "closed": true, "data": "object.data", "when": "object.type in {'CURVE', 'SURFACE', 'FONT'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_armature = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "DATA_PT_context_arm", "hide_header": true, "when": "object.type == 'ARMATURE'",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_pose", "title": "Pose", "data": "object.data", "when": "object.type == 'ARMATURE'",
      "rows": [
        {"prop": "pose_position", "text": "-", "expand": true}
      ]
    },
    {
      "id": "DATA_PT_bone_collections", "title": "Bone Collections", "data": "object.data", "when": "object.type == 'ARMATURE'",
      "rows": [
        {"list": "collections", "text": "Bone Collections", "children": "children", "expanded": "is_expanded", "active_ptr": ["collections.active"], "icon": "GROUP_BONE", "rows": 5, "toggles": [{"prop": "is_visible", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON", "name": "Visible"}, {"prop": "is_solo", "icon_on": "SOLO_ON", "icon_off": "SOLO_OFF", "name": "Solo"}], "add": "armature.collection_add", "remove": "armature.collection_remove", "menu": "ARMATURE_MT_collection_context_menu", "move": "armature.collection_move", "move_prop": "direction"},
        {"operator": "armature.collection_assign", "text": "Assign", "when": "object.mode in {'POSE', 'EDIT', 'WEIGHT_PAINT'}"},
        {"operator": "armature.collection_unassign", "text": "Remove", "when": "object.mode in {'POSE', 'EDIT', 'WEIGHT_PAINT'}"},
        {"operator": "armature.collection_select", "text": "Select", "when": "object.mode in {'POSE', 'EDIT', 'WEIGHT_PAINT'}"},
        {"operator": "armature.collection_deselect", "text": "Deselect", "when": "object.mode in {'POSE', 'EDIT', 'WEIGHT_PAINT'}"}
      ],
      "children": [
        {
          "id": "DATA_PT_custom_props_bcoll", "title": "Custom Properties", "closed": true, "data": "object.data.collections.active", "when": "object.data.collections.active and not (object.data.override_library and object.data.override_library.reference)",
          "rows": [
            {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data.collections.active"}},
            {"auto": "custom"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_motion_paths", "title": "Motion Paths", "closed": true, "data": "object.pose.animation_visualization.motion_path", "when": "object.type == 'ARMATURE'",
      "rows": [
        {"prop": "type"},
        {"prop": "range", "text": "Calculation Range"},
        {"prop": "frame_before", "text": "Frame Range Before", "when": "type == 'CURRENT_FRAME'"},
        {"prop": "frame_after", "text": "After", "when": "type == 'CURRENT_FRAME'"},
        {"prop": "frame_step", "text": "Step", "when": "type == 'CURRENT_FRAME'"},
        {"prop": "frame_start", "text": "Frame Range Start", "active": "range == 'MANUAL'"},
        {"prop": "frame_end", "text": "End", "active": "range == 'MANUAL'"},
        {"prop": "frame_step", "text": "Step"},
        {"prop": "use_camera_space_bake", "text": "Bake to Active Camera"},
        {"prop": "pose_bone.motion_path.frame_start", "text": "Cached Range", "when": "pose_bone.motion_path", "enabled": "False"},
        {"prop": "pose_bone.motion_path.frame_end", "text": "-", "when": "pose_bone.motion_path", "enabled": "False"},
        {"operator": "pose.paths_update", "text": "Update Path", "icon": "BONE_DATA", "when": "pose_bone.motion_path"},
        {"operator": "pose.paths_clear", "text": "Clear", "icon": "X", "props": {"only_selected": true}, "when": "pose_bone.motion_path"},
        {"label": "Nothing to show yet...", "icon": "STATUS_ERROR", "when": "not pose_bone.motion_path"},
        {"operator": "pose.paths_calculate", "text": "Calculate...", "icon": "BONE_DATA", "when": "not pose_bone.motion_path"},
        {"operator": "object.paths_update_visible", "text": "Update All Paths", "icon": "WORLD"},
        {"operator": "pose.paths_clear", "text": "Clear All", "icon": "X", "props": {"only_selected": false}}
      ],
      "children": [
        {
          "id": "DATA_PT_motion_paths_display", "title": "Display", "closed": true,
          "rows": [
            {"prop": "show_frame_numbers", "text": "Frame Numbers"},
            {"prop": "show_keyframe_highlight", "text": "Keyframes"},
            {"prop": "show_keyframe_action_all", "text": "+ Non-Grouped Keyframes", "enabled": "show_keyframe_highlight"},
            {"prop": "show_keyframe_numbers", "text": "Keyframe Numbers", "enabled": "show_keyframe_highlight"},
            {"prop": "pose_bone.motion_path.lines", "text": "Lines", "when": "pose_bone.motion_path"},
            {"prop": "pose_bone.motion_path.line_thickness", "text": "Thickness", "when": "pose_bone.motion_path"},
            {"prop": "pose_bone.motion_path.use_custom_color", "text": "Custom Color", "when": "pose_bone.motion_path"},
            {"prop": "pose_bone.motion_path.color", "text": "Before", "when": "pose_bone.motion_path", "enabled": "pose_bone.motion_path.use_custom_color"},
            {"prop": "pose_bone.motion_path.color_post", "text": "After", "when": "pose_bone.motion_path", "enabled": "pose_bone.motion_path.use_custom_color"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_display", "title": "Viewport Display", "closed": true, "data": "object.data", "when": "object.type == 'ARMATURE'",
      "rows": [
        {"prop": "display_type", "text": "Display As"},
        {"prop": "show_names", "text": "Names", "heading": "Show"},
        {"prop": "show_bone_custom_shapes", "text": "Shapes"},
        {"prop": "show_bone_colors", "text": "Bone Colors"},
        {"prop": "object.show_in_front", "text": "In Front"},
        {"prop": "axes_position", "text": "Position", "heading": "Axes", "leading": "show_axes", "slider": true},
        {"prop": "relation_line_position", "text": "Relations", "expand": true}
      ]
    },
    {
      "id": "DATA_PT_iksolver_itasc", "title": "Inverse Kinematics", "closed": true, "data": "object.pose", "when": "object.type == 'ARMATURE' and object.pose",
      "rows": [
        {"prop": "ik_solver"},
        {"prop": "ik_param.mode", "when": "ik_param"},
        {"prop": "ik_param.translate_root_bones", "when": "ik_param"},
        {"prop": "ik_param.reiteration_method", "when": "ik_param and ik_param.mode == 'SIMULATION'"},
        {"prop": "ik_param.precision", "when": "ik_param", "active": "ik_param.mode != 'SIMULATION' or ik_param.reiteration_method != 'NEVER'"},
        {"prop": "ik_param.iterations", "when": "ik_param", "active": "ik_param.mode != 'SIMULATION' or ik_param.reiteration_method != 'NEVER'"},
        {"prop": "ik_param.use_auto_step", "when": "ik_param and ik_param.mode == 'SIMULATION'", "active": "ik_param.mode != 'SIMULATION' or ik_param.reiteration_method != 'NEVER'"},
        {"prop": "ik_param.solver", "when": "ik_param", "active": "ik_param.mode != 'SIMULATION' or ik_param.reiteration_method != 'NEVER'"},
        {"prop": "ik_param.feedback", "when": "ik_param and ik_param.mode == 'SIMULATION'", "active": "ik_param.mode != 'SIMULATION' or ik_param.reiteration_method != 'NEVER'"},
        {"prop": "ik_param.velocity_max", "when": "ik_param and ik_param.mode == 'SIMULATION'", "active": "ik_param.mode != 'SIMULATION' or ik_param.reiteration_method != 'NEVER'"},
        {"separator": true, "when": "ik_param and ik_param.solver == 'DLS'"},
        {"prop": "ik_param.damping_max", "text": "Damping Max", "slider": true, "when": "ik_param and ik_param.solver == 'DLS'", "active": "ik_param.mode != 'SIMULATION' or ik_param.reiteration_method != 'NEVER'"},
        {"prop": "ik_param.damping_epsilon", "text": "Damping Epsilon", "slider": true, "when": "ik_param and ik_param.solver == 'DLS'", "active": "ik_param.mode != 'SIMULATION' or ik_param.reiteration_method != 'NEVER'"},
        {"prop": "ik_param.step_min", "text": "Steps Min", "slider": true, "when": "ik_param and ik_param.mode == 'SIMULATION' and ik_param.use_auto_step"},
        {"prop": "ik_param.step_max", "text": "Max", "slider": true, "when": "ik_param and ik_param.mode == 'SIMULATION' and ik_param.use_auto_step"},
        {"prop": "ik_param.step_count", "text": "Steps", "when": "ik_param and ik_param.mode == 'SIMULATION' and not ik_param.use_auto_step"}
      ]
    },
    {
      "id": "POSE_PT_selection_sets", "title": "Selection Sets", "closed": true, "when": "object.type == 'ARMATURE' and object.pose",
      "rows": [
        {"list": "selection_sets", "text": "Selection Sets", "active": "active_selection_set", "rows": 4, "enabled": "object.mode == 'POSE'", "toggles": [{"prop": "is_selected", "icon_on": "CHECKBOX_HLT", "icon_off": "CHECKBOX_DEHLT", "name": "Selected"}], "add": "pose.selection_set_add", "remove": "pose.selection_set_remove", "menu": "POSE_MT_selection_sets_context_menu", "move": "pose.selection_set_move", "move_prop": "direction"},
        {"operator": "pose.selection_set_assign", "text": "Assign"},
        {"operator": "pose.selection_set_unassign", "text": "Remove"},
        {"operator": "pose.selection_set_select", "text": "Select", "props": {"selection_set_index": -1}},
        {"operator": "pose.selection_set_deselect", "text": "Deselect"}
      ]
    },
    {
      "id": "DATA_PT_armature_animation", "title": "Animation", "closed": true, "data": "object.data", "when": "object.type == 'ARMATURE'",
      "rows": [
        {"prop": "animation_data.action", "text": "Action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_arm", "title": "Custom Properties", "closed": true, "data": "object.data", "when": "object.type == 'ARMATURE'",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

/** The Physics tab (`properties_physics_*.py`), native: the add and remove buttons, then Cloth,
 * Dynamic Paint, Force Fields, Collision, Simulation Nodes, Rigid Body, Rigid Body Constraint,
 * Fluid and Soft Body, in Blender's order, each with its sub-panels, point cache and field
 * weights; the physics modifiers through the roots `cloth_modifier`... (Blender's context
 * pointers). */
static const char *const k_properties_physics = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "PHYSICS_PT_add", "title": "", "hide_header": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "object.forcefield_toggle", "text": "Force Field", "icon": "FORCE_FORCE", "when": "not field or field.type == 'NONE'"},
        {"operator": "object.forcefield_toggle", "text": "Force Field", "icon": "X", "when": "field and field.type != 'NONE'"},
        {"operator": "object.modifier_add", "text": "Collision", "icon": "MOD_PHYSICS", "props": {"type": "COLLISION"}, "when": "type == 'MESH' and not collision_modifier"}
      ],
      "children": [
        {
          "id": "SHARIT_PT_physics_remove_collision", "hide_header": true, "data": "collision_modifier", "each_context": "modifier", "when": "object.type == 'MESH'",
          "rows": [
            {"operator": "object.modifier_remove", "text": "Collision", "icon": "X"},
            {"prop": "object.collision.use", "text": "-", "toggle": true, "icon": "HIDE_OFF", "when": "object.collision"}
          ]
        },
        {
          "id": "SHARIT_PT_physics_add_cloth", "hide_header": true, "when": "type == 'MESH' and not cloth_modifier",
          "rows": [
            {"operator": "object.modifier_add", "text": "Cloth", "icon": "MOD_CLOTH", "props": {"type": "CLOTH"}}
          ]
        },
        {
          "id": "SHARIT_PT_physics_remove_cloth", "hide_header": true, "data": "cloth_modifier", "each_context": "modifier", "when": "object.type == 'MESH'",
          "rows": [
            {"operator": "object.modifier_remove", "text": "Cloth", "icon": "X"},
            {"prop": "show_viewport", "with": ["show_render"], "labels": ["-", "-"], "icons": ["RESTRICT_VIEW_OFF", "RESTRICT_RENDER_OFF"], "text": "-"}
          ]
        },
        {
          "id": "SHARIT_PT_physics_add_dynamic_paint", "hide_header": true, "when": "type == 'MESH' and not dynamic_paint_modifier",
          "rows": [
            {"operator": "object.modifier_add", "text": "Dynamic Paint", "icon": "MOD_DYNAMICPAINT", "props": {"type": "DYNAMIC_PAINT"}}
          ]
        },
        {
          "id": "SHARIT_PT_physics_remove_dynamic_paint", "hide_header": true, "data": "dynamic_paint_modifier", "each_context": "modifier", "when": "object.type == 'MESH'",
          "rows": [
            {"operator": "object.modifier_remove", "text": "Dynamic Paint", "icon": "X"},
            {"prop": "show_viewport", "with": ["show_render"], "labels": ["-", "-"], "icons": ["RESTRICT_VIEW_OFF", "RESTRICT_RENDER_OFF"], "text": "-"}
          ]
        },
        {
          "id": "SHARIT_PT_physics_add_soft_body", "hide_header": true, "when": "type in {'MESH', 'LATTICE', 'CURVE', 'SURFACE', 'FONT'} and not soft_body_modifier",
          "rows": [
            {"operator": "object.modifier_add", "text": "Soft Body", "icon": "MOD_SOFT", "props": {"type": "SOFT_BODY"}}
          ]
        },
        {
          "id": "SHARIT_PT_physics_remove_soft_body", "hide_header": true, "data": "soft_body_modifier", "each_context": "modifier", "when": "object.type in {'MESH', 'LATTICE', 'CURVE', 'SURFACE', 'FONT'}",
          "rows": [
            {"operator": "object.modifier_remove", "text": "Soft Body", "icon": "X"},
            {"prop": "show_viewport", "with": ["show_render"], "labels": ["-", "-"], "icons": ["RESTRICT_VIEW_OFF", "RESTRICT_RENDER_OFF"], "text": "-"}
          ]
        },
        {
          "id": "SHARIT_PT_physics_add_fluid", "hide_header": true, "when": "type == 'MESH' and not fluid_modifier",
          "rows": [
            {"operator": "object.modifier_add", "text": "Fluid", "icon": "MOD_FLUIDSIM", "props": {"type": "FLUID"}}
          ]
        },
        {
          "id": "SHARIT_PT_physics_remove_fluid", "hide_header": true, "data": "fluid_modifier", "each_context": "modifier", "when": "object.type == 'MESH'",
          "rows": [
            {"operator": "object.modifier_remove", "text": "Fluid", "icon": "X"},
            {"prop": "show_viewport", "with": ["show_render"], "labels": ["-", "-"], "icons": ["RESTRICT_VIEW_OFF", "RESTRICT_RENDER_OFF"], "text": "-"}
          ]
        },
        {
          "id": "SHARIT_PT_physics_add_rigid_body", "hide_header": true,
          "rows": [
            {"operator": "rigidbody.object_add", "text": "Rigid Body", "icon": "RIGID_BODY", "when": "type == 'MESH' and not rigid_body"},
            {"operator": "rigidbody.object_remove", "text": "Rigid Body", "icon": "X", "when": "type == 'MESH' and rigid_body"},
            {"operator": "rigidbody.constraint_add", "text": "Rigid Body Constraint", "icon": "RIGID_BODY_CONSTRAINT", "when": "not rigid_body_constraint"},
            {"operator": "rigidbody.constraint_remove", "text": "Rigid Body Constraint", "icon": "X", "when": "rigid_body_constraint"}
          ]
        }
      ]
    },
    {
      "id": "PHYSICS_PT_cloth", "title": "Cloth", "data": "cloth_modifier", "when": "object.type == 'MESH' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_preset": {"subdir": "cloth", "menu": "CLOTH_PT_presets", "add": "cloth.preset_add"},
      "rows": [
        {"prop": "settings.quality", "text": "Quality Steps", "active": "not point_cache.is_baked"},
        {"prop": "settings.time_scale", "text": "Speed Multiplier", "active": "not point_cache.is_baked"}
      ],
      "children": [
        {
          "id": "PHYSICS_PT_cloth_physical_properties", "title": "Physical Properties", "data": "cloth_modifier.settings",
          "rows": [
            {"prop": "mass", "text": "Vertex Mass", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "air_damping", "text": "Air Viscosity", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "bending_model", "active": "not cloth_modifier.point_cache.is_baked"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_cloth_stiffness", "title": "Stiffness",
              "rows": [
                {"prop": "tension_stiffness", "text": "Tension", "when": "bending_model == 'ANGULAR'", "active": "not cloth_modifier.point_cache.is_baked"},
                {"prop": "compression_stiffness", "text": "Compression", "when": "bending_model == 'ANGULAR'", "active": "not cloth_modifier.point_cache.is_baked"},
                {"prop": "tension_stiffness", "text": "Structural", "when": "bending_model != 'ANGULAR'", "active": "not cloth_modifier.point_cache.is_baked"},
                {"prop": "shear_stiffness", "text": "Shear", "active": "not cloth_modifier.point_cache.is_baked"},
                {"prop": "bending_stiffness", "text": "Bending", "active": "not cloth_modifier.point_cache.is_baked"}
              ]
            },
            {
              "id": "PHYSICS_PT_cloth_damping", "title": "Damping",
              "rows": [
                {"prop": "tension_damping", "text": "Tension", "when": "bending_model == 'ANGULAR'", "active": "not cloth_modifier.point_cache.is_baked"},
                {"prop": "compression_damping", "text": "Compression", "when": "bending_model == 'ANGULAR'", "active": "not cloth_modifier.point_cache.is_baked"},
                {"prop": "tension_damping", "text": "Structural", "when": "bending_model != 'ANGULAR'", "active": "not cloth_modifier.point_cache.is_baked"},
                {"prop": "shear_damping", "text": "Shear", "active": "not cloth_modifier.point_cache.is_baked"},
                {"prop": "bending_damping", "text": "Bending", "active": "not cloth_modifier.point_cache.is_baked"}
              ]
            },
            {
              "id": "PHYSICS_PT_cloth_internal_springs", "title": "Internal Springs", "header_prop": "use_internal_springs", "header_active": "not cloth_modifier.point_cache.is_baked",
              "rows": [
                {"prop": "internal_spring_max_length", "text": "Max Spring Creation Length", "active": "use_internal_springs and not cloth_modifier.point_cache.is_baked"},
                {"prop": "internal_spring_max_diversion", "text": "Max Creation Diversion", "active": "use_internal_springs and not cloth_modifier.point_cache.is_baked"},
                {"prop": "internal_spring_normal_check", "text": "Check Surface Normals", "active": "use_internal_springs and not cloth_modifier.point_cache.is_baked"},
                {"prop": "internal_tension_stiffness", "text": "Tension", "active": "use_internal_springs and not cloth_modifier.point_cache.is_baked"},
                {"prop": "internal_compression_stiffness", "text": "Compression", "active": "use_internal_springs and not cloth_modifier.point_cache.is_baked"},
                {"prop": "vertex_group_intern", "text": "Vertex Group", "search": "object.vertex_groups", "active": "use_internal_springs and not cloth_modifier.point_cache.is_baked"},
                {"prop": "internal_tension_stiffness_max", "text": "Max Tension", "active": "use_internal_springs and not cloth_modifier.point_cache.is_baked"},
                {"prop": "internal_compression_stiffness_max", "text": "Max Compression", "active": "use_internal_springs and not cloth_modifier.point_cache.is_baked"}
              ]
            },
            {
              "id": "PHYSICS_PT_cloth_pressure", "title": "Pressure", "header_prop": "use_pressure", "header_active": "not cloth_modifier.point_cache.is_baked",
              "rows": [
                {"prop": "uniform_pressure_force", "active": "use_pressure and not cloth_modifier.point_cache.is_baked"},
                {"prop": "use_pressure_volume", "text": "Custom Volume", "active": "use_pressure and not cloth_modifier.point_cache.is_baked"},
                {"prop": "target_volume", "active": "use_pressure and not cloth_modifier.point_cache.is_baked and use_pressure_volume"},
                {"prop": "pressure_factor", "active": "use_pressure and not cloth_modifier.point_cache.is_baked"},
                {"prop": "fluid_density", "active": "use_pressure and not cloth_modifier.point_cache.is_baked"},
                {"prop": "vertex_group_pressure", "text": "Vertex Group", "search": "object.vertex_groups", "active": "use_pressure and not cloth_modifier.point_cache.is_baked"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_cloth_cache", "title": "Cache", "closed": true, "data": "cloth_modifier.point_cache", "each_context": "point_cache",
          "rows": [
            {"list": "point_caches", "active": "point_caches.active_index", "rows": 1, "add": "ptcache.add", "remove": "ptcache.remove"},
            {"prop": "index", "text": "Index", "when": "use_external"},
            {"prop": "filepath", "text": "Path", "when": "use_external"},
            {"prop": "info", "text": "-", "when": "use_external and info"},
            {"prop": "frame_start", "text": "Simulation Start", "when": "not use_external", "enabled": "not is_baked"},
            {"prop": "frame_end", "when": "not use_external", "enabled": "not is_baked"},
            {"prop": "info", "text": "-", "when": "not use_external and info"},
            {"label": "Options are disabled until the file is saved", "when": "not use_external and not is_saved"},
            {"prop": "use_disk_cache", "when": "not use_external", "enabled": "not is_baked and is_saved"},
            {"prop": "use_library_path", "text": "Use Library Path", "when": "not use_external", "enabled": "not is_baked and is_saved", "active": "use_disk_cache"},
            {"separator": true, "when": "not use_external and object.library and not use_disk_cache"},
            {"label": "Linked object baking requires Disk Cache to be enabled", "when": "not use_external and object.library and not use_disk_cache"},
            {"operator": "ptcache.bake", "text": "Bake (Disk Cache mandatory)", "icon": "STATUS_ERROR", "when": "not use_external and object.override_library and not use_disk_cache", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.free_bake", "text": "Delete Bake", "when": "not use_external and not (object.override_library and not use_disk_cache) and is_baked", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.bake", "text": "Bake", "props": {"bake": true}, "when": "not use_external and not (object.override_library and not use_disk_cache) and not is_baked", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.bake", "text": "Calculate to Frame", "props": {"bake": false}, "when": "not use_external", "enabled": "not is_baked", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.bake_from_cache", "text": "Current Cache to Bake", "when": "not use_external", "enabled": "not is_baked", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.bake_all", "text": "Bake All Physics", "props": {"bake": true}, "when": "not use_external"},
            {"operator": "ptcache.free_bake_all", "text": "Delete All Bakes", "when": "not use_external"},
            {"operator": "ptcache.bake_all", "text": "Update All to Frame", "props": {"bake": false}, "when": "not use_external"}
          ]
        },
        {
          "id": "PHYSICS_PT_cloth_shape", "title": "Shape", "closed": true, "data": "cloth_modifier.settings",
          "rows": [
            {"prop": "vertex_group_mass", "text": "Pin Group", "search": "object.vertex_groups", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "pin_stiffness", "text": "Stiffness", "active": "not cloth_modifier.point_cache.is_baked and vertex_group_mass != ''"},
            {"separator": true},
            {"prop": "use_sewing_springs", "text": "Sewing", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "sewing_force_max", "text": "Max Sewing Force", "active": "not cloth_modifier.point_cache.is_baked and use_sewing_springs"},
            {"separator": true},
            {"prop": "shrink_min", "text": "Shrinking Factor", "slider": true, "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "use_dynamic_mesh", "text": "Dynamic Mesh", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "rest_shape_key", "text": "Rest Shape Key", "search": "object.data.shape_keys.key_blocks", "when": "object.data.shape_keys", "active": "not cloth_modifier.point_cache.is_baked and not use_dynamic_mesh"}
          ]
        },
        {
          "id": "PHYSICS_PT_cloth_collision", "title": "Collisions", "closed": true, "data": "cloth_modifier.collision_settings",
          "rows": [
            {"prop": "collision_quality", "text": "Quality", "active": "((use_collision or use_self_collision) and not cloth_modifier.point_cache.is_baked)"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_cloth_object_collision", "title": "Object Collisions", "header_prop": "use_collision", "header_active": "not cloth_modifier.point_cache.is_baked",
              "rows": [
                {"prop": "distance_min", "text": "Distance", "slider": true, "active": "use_collision and not cloth_modifier.point_cache.is_baked"},
                {"prop": "impulse_clamp", "active": "use_collision and not cloth_modifier.point_cache.is_baked"},
                {"prop": "vertex_group_object_collisions", "text": "Vertex Group", "search": "object.vertex_groups", "active": "use_collision and not cloth_modifier.point_cache.is_baked"},
                {"prop": "collection", "active": "use_collision and not cloth_modifier.point_cache.is_baked"}
              ]
            },
            {
              "id": "PHYSICS_PT_cloth_self_collision", "title": "Self Collisions", "header_prop": "use_self_collision", "header_active": "not cloth_modifier.point_cache.is_baked",
              "rows": [
                {"prop": "self_friction", "text": "Friction", "active": "use_self_collision and not cloth_modifier.point_cache.is_baked"},
                {"prop": "self_distance_min", "text": "Distance", "slider": true, "active": "use_self_collision and not cloth_modifier.point_cache.is_baked"},
                {"prop": "self_impulse_clamp", "active": "use_self_collision and not cloth_modifier.point_cache.is_baked"},
                {"prop": "vertex_group_self_collisions", "text": "Vertex Group", "search": "object.vertex_groups", "active": "use_self_collision and not cloth_modifier.point_cache.is_baked"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_cloth_property_weights", "title": "Property Weights", "closed": true, "data": "cloth_modifier.settings",
          "rows": [
            {"prop": "vertex_group_structural_stiffness", "text": "Structural Group", "search": "object.vertex_groups", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "tension_stiffness_max", "text": "Max Tension", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "compression_stiffness_max", "text": "Max Compression", "active": "not cloth_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "vertex_group_shear_stiffness", "text": "Shear Group", "search": "object.vertex_groups", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "shear_stiffness_max", "text": "Max Shearing", "active": "not cloth_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "vertex_group_bending", "text": "Bending Group", "search": "object.vertex_groups", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "bending_stiffness_max", "text": "Max Bending", "active": "not cloth_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "vertex_group_shrink", "text": "Shrinking Group", "search": "object.vertex_groups", "active": "not cloth_modifier.point_cache.is_baked"},
            {"prop": "shrink_max", "text": "Max Shrinking", "slider": true, "active": "not cloth_modifier.point_cache.is_baked"}
          ]
        },
        {
          "id": "PHYSICS_PT_cloth_field_weights", "title": "Field Weights", "closed": true, "data": "cloth_modifier.settings.effector_weights",
          "rows": [
            {"prop": "collection"},
            {"prop": "gravity", "slider": true},
            {"prop": "all", "slider": true},
            {"prop": "force", "slider": true},
            {"prop": "vortex", "slider": true},
            {"prop": "magnetic", "slider": true},
            {"prop": "harmonic", "slider": true},
            {"prop": "charge", "slider": true},
            {"prop": "lennardjones", "slider": true},
            {"prop": "wind", "slider": true},
            {"prop": "curve_guide", "slider": true},
            {"prop": "texture", "slider": true},
            {"prop": "smokeflow", "slider": true},
            {"prop": "turbulence", "slider": true},
            {"prop": "drag", "slider": true},
            {"prop": "boid", "slider": true}
          ]
        }
      ]
    },
    {
      "id": "PHYSICS_PT_dynamic_paint", "title": "Dynamic Paint", "data": "dynamic_paint_modifier", "when": "object.type == 'MESH' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "ui_type"}
      ],
      "children": [
        {
          "id": "PHYSICS_PT_dynamic_paint_settings", "title": "Settings",
          "rows": [
            {"operator": "dpaint.type_toggle", "text": "Add Canvas", "props": {"type": "CANVAS"}, "when": "ui_type == 'CANVAS' and not canvas_settings"},
            {"operator": "dpaint.type_toggle", "text": "Remove Canvas", "icon": "X", "props": {"type": "CANVAS"}, "when": "ui_type == 'CANVAS' and canvas_settings"},
            {"list": "canvas_settings.canvas_surfaces", "active": "canvas_settings.canvas_surfaces.active_index", "rows": 1, "toggles": [{"prop": "is_active", "icon_on": "CHECKBOX_HLT", "icon_off": "CHECKBOX_DEHLT"}], "add": "dpaint.surface_slot_add", "remove": "dpaint.surface_slot_remove", "when": "ui_type == 'CANVAS' and canvas_settings"},
            {"separator": true, "when": "ui_type == 'CANVAS' and canvas_settings"},
            {"prop": "canvas_settings.canvas_surfaces.active.surface_format", "when": "ui_type == 'CANVAS' and canvas_settings.canvas_surfaces.active"},
            {"prop": "canvas_settings.canvas_surfaces.active.image_resolution", "when": "ui_type == 'CANVAS' and canvas_settings.canvas_surfaces.active and canvas_settings.canvas_surfaces.active.surface_format != 'VERTEX'"},
            {"prop": "canvas_settings.canvas_surfaces.active.use_antialiasing", "when": "ui_type == 'CANVAS' and canvas_settings.canvas_surfaces.active"},
            {"prop": "canvas_settings.canvas_surfaces.active.frame_start", "text": "Frame Start", "when": "ui_type == 'CANVAS' and canvas_settings.canvas_surfaces.active"},
            {"prop": "canvas_settings.canvas_surfaces.active.frame_end", "text": "End", "when": "ui_type == 'CANVAS' and canvas_settings.canvas_surfaces.active"},
            {"prop": "canvas_settings.canvas_surfaces.active.frame_substeps", "when": "ui_type == 'CANVAS' and canvas_settings.canvas_surfaces.active"},
            {"operator": "dpaint.type_toggle", "text": "Add Brush", "props": {"type": "BRUSH"}, "when": "ui_type == 'BRUSH' and not brush_settings"},
            {"operator": "dpaint.type_toggle", "text": "Remove Brush", "icon": "X", "props": {"type": "BRUSH"}, "when": "ui_type == 'BRUSH' and brush_settings"},
            {"prop": "brush_settings.paint_color", "when": "ui_type == 'BRUSH' and brush_settings"},
            {"prop": "brush_settings.paint_alpha", "text": "Alpha", "slider": true, "when": "ui_type == 'BRUSH' and brush_settings"},
            {"prop": "brush_settings.paint_wetness", "text": "Wetness", "slider": true, "when": "ui_type == 'BRUSH' and brush_settings"},
            {"prop": "brush_settings.use_absolute_alpha", "when": "ui_type == 'BRUSH' and brush_settings"},
            {"prop": "brush_settings.use_paint_erase", "when": "ui_type == 'BRUSH' and brush_settings"}
          ]
        },
        {
          "id": "PHYSICS_PT_dp_surface_canvas", "title": "Surface", "data": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active", "when": "dynamic_paint_modifier.ui_type == 'CANVAS'",
          "rows": [
            {"prop": "surface_type"},
            {"separator": true},
            {"prop": "depth_clamp", "when": "surface_type == 'DISPLACE' and surface_format == 'VERTEX'"},
            {"prop": "displace_factor", "when": "surface_type == 'DISPLACE' and surface_format == 'VERTEX'"},
            {"prop": "use_incremental_displace", "when": "surface_type == 'DISPLACE'"},
            {"separator": true, "when": "surface_type == 'DISPLACE'"},
            {"prop": "use_wave_open_border", "when": "surface_type == 'WAVE'"},
            {"prop": "wave_timescale", "when": "surface_type == 'WAVE'"},
            {"prop": "wave_speed", "when": "surface_type == 'WAVE'"},
            {"separator": true, "when": "surface_type == 'WAVE'"},
            {"prop": "wave_damping", "when": "surface_type == 'WAVE'"},
            {"prop": "wave_spring", "when": "surface_type == 'WAVE'"},
            {"prop": "wave_smoothness", "when": "surface_type == 'WAVE'"},
            {"separator": true, "when": "surface_type == 'WAVE'"},
            {"prop": "brush_collection"},
            {"prop": "brush_influence_scale", "text": "Scale Influence", "slider": true},
            {"prop": "brush_radius_scale", "text": "Radius", "slider": true}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_dp_surface_canvas_paint_dissolve", "title": "Dissolve", "closed": true, "when": "surface_type != 'WAVE'", "header_prop": "use_dissolve",
              "rows": [
                {"prop": "dissolve_speed", "text": "Time", "active": "use_dissolve"},
                {"prop": "use_dissolve_log", "text": "Slow", "active": "use_dissolve"}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_surface_canvas_paint_dry", "title": "Dry", "closed": true, "when": "surface_type == 'PAINT'", "header_prop": "use_drying",
              "rows": [
                {"prop": "dry_speed", "text": "Time", "active": "use_drying"},
                {"prop": "color_dry_threshold", "text": "Color", "slider": true, "active": "use_drying"},
                {"prop": "use_dry_log", "text": "Slow", "active": "use_drying"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_dp_cache", "title": "Cache", "closed": true, "data": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.point_cache", "each_context": "point_cache", "when": "dynamic_paint_modifier.ui_type == 'CANVAS' and dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.is_cache_user",
          "rows": [
            {"list": "point_caches", "active": "point_caches.active_index", "rows": 1, "add": "ptcache.add", "remove": "ptcache.remove"},
            {"prop": "index", "text": "Index", "when": "use_external", "enabled": "(use_external or is_saved)"},
            {"prop": "filepath", "text": "Path", "when": "use_external", "enabled": "(use_external or is_saved)"},
            {"prop": "info", "text": "-", "when": "use_external and info", "enabled": "(use_external or is_saved)"},
            {"label": "Cache is disabled until the file is saved", "when": "not use_external and not is_saved"},
            {"prop": "info", "text": "-", "when": "not use_external and info", "enabled": "(use_external or is_saved)"},
            {"separator": true, "when": "not use_external"},
            {"operator": "ptcache.bake", "text": "Bake (Disk Cache mandatory)", "icon": "STATUS_ERROR", "when": "not use_external and object.override_library and not use_disk_cache", "enabled": "(use_external or is_saved)"},
            {"operator": "ptcache.free_bake", "text": "Delete Bake", "when": "not use_external and not (object.override_library and not use_disk_cache) and is_baked", "enabled": "(use_external or is_saved)"},
            {"operator": "ptcache.bake", "text": "Bake", "props": {"bake": true}, "when": "not use_external and not (object.override_library and not use_disk_cache) and not is_baked", "enabled": "(use_external or is_saved)"},
            {"operator": "ptcache.bake", "text": "Calculate to Frame", "props": {"bake": false}, "when": "not use_external", "enabled": "(use_external or is_saved) and not is_baked"},
            {"operator": "ptcache.bake_from_cache", "text": "Current Cache to Bake", "when": "not use_external", "enabled": "(use_external or is_saved) and not is_baked"},
            {"operator": "ptcache.bake_all", "text": "Bake All Physics", "props": {"bake": true}, "when": "not use_external", "enabled": "(use_external or is_saved)"},
            {"operator": "ptcache.free_bake_all", "text": "Delete All Bakes", "when": "not use_external", "enabled": "(use_external or is_saved)"},
            {"operator": "ptcache.bake_all", "text": "Update All to Frame", "props": {"bake": false}, "when": "not use_external", "enabled": "(use_external or is_saved)"}
          ]
        },
        {
          "id": "PHYSICS_PT_dp_effects", "title": "Effects", "closed": true, "data": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active", "when": "dynamic_paint_modifier.ui_type == 'CANVAS' and surface_type == 'PAINT'",
          "rows": [
          ],
          "children": [
            {
              "id": "PHYSICS_PT_dp_effects_spread", "title": "Spread", "closed": true, "header_prop": "use_spread",
              "rows": [
                {"prop": "spread_speed", "text": "Speed", "active": "use_spread"},
                {"prop": "color_spread_speed", "text": "Color", "active": "use_spread"}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_effects_drip", "title": "Drip", "closed": true, "header_prop": "use_drip",
              "rows": [
                {"prop": "drip_velocity", "slider": true, "active": "use_drip"},
                {"prop": "drip_acceleration", "slider": true, "active": "use_drip"}
              ],
              "children": [
                {
                  "id": "PHYSICS_PT_dp_effects_drip_weights", "title": "Weights", "closed": true, "data": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.effector_weights",
                  "rows": [
                    {"prop": "collection", "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "gravity", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "all", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "force", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "vortex", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "magnetic", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "harmonic", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "charge", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "lennardjones", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "wind", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "curve_guide", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "texture", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "smokeflow", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "turbulence", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "drag", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"},
                    {"prop": "boid", "slider": true, "active": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active.use_drip"}
                  ]
                }
              ]
            },
            {
              "id": "PHYSICS_PT_dp_effects_shrink", "title": "Shrink", "closed": true, "header_prop": "use_shrink",
              "rows": [
                {"prop": "shrink_speed", "text": "Speed", "active": "use_shrink"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_dp_canvas_initial_color", "title": "Initial Color", "closed": true, "data": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active", "when": "dynamic_paint_modifier.ui_type == 'CANVAS' and surface_type == 'PAINT'",
          "rows": [
            {"prop": "init_color_type", "text": "Type"},
            {"separator": true, "when": "init_color_type != 'NONE'"},
            {"prop": "init_color", "when": "init_color_type == 'COLOR'"},
            {"prop": "init_texture", "when": "init_color_type == 'TEXTURE'"},
            {"prop": "init_layername", "text": "UV Map", "search": "object.data.uv_layers", "when": "init_color_type == 'TEXTURE'"},
            {"prop": "init_layername", "text": "Color Layer", "search": "object.data.vertex_colors", "when": "init_color_type == 'VERTEX_COLOR'"}
          ]
        },
        {
          "id": "PHYSICS_PT_dp_brush_source", "title": "Source", "data": "dynamic_paint_modifier.brush_settings", "when": "dynamic_paint_modifier.ui_type == 'BRUSH'",
          "rows": [
            {"prop": "paint_source", "text": "Paint"},
            {"separator": true, "when": "paint_source == 'PARTICLE_SYSTEM'"},
            {"prop": "particle_system", "search": "object.particle_systems", "when": "paint_source == 'PARTICLE_SYSTEM'"},
            {"prop": "solid_radius", "text": "Effect Solid Radius", "active": "not use_particle_radius", "when": "paint_source == 'PARTICLE_SYSTEM' and particle_system"},
            {"prop": "use_particle_radius", "text": "Use Particle's Radius", "when": "paint_source == 'PARTICLE_SYSTEM' and particle_system"},
            {"prop": "smooth_radius", "text": "Smooth Radius", "when": "paint_source == 'PARTICLE_SYSTEM' and particle_system"},
            {"separator": true, "when": "paint_source in {'DISTANCE', 'VOLUME_DISTANCE', 'POINT'}"},
            {"prop": "paint_distance", "text": "Distance", "when": "paint_source in {'DISTANCE', 'VOLUME_DISTANCE', 'POINT'}"},
            {"prop": "proximity_falloff", "when": "paint_source in {'DISTANCE', 'VOLUME_DISTANCE', 'POINT'}"},
            {"prop": "invert_proximity", "when": "paint_source == 'VOLUME_DISTANCE'"},
            {"prop": "use_negative_volume", "when": "paint_source == 'VOLUME_DISTANCE'"},
            {"prop": "use_proximity_project", "when": "paint_source in {'DISTANCE', 'VOLUME_DISTANCE'}"},
            {"prop": "ray_direction", "active": "use_proximity_project", "when": "paint_source in {'DISTANCE', 'VOLUME_DISTANCE'}"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_dp_brush_source_color_ramp", "title": "Falloff Ramp", "when": "paint_source in {'DISTANCE', 'VOLUME_DISTANCE', 'POINT'} and proximity_falloff == 'RAMP'",
              "rows": [
                {"prop": "use_proximity_ramp_alpha", "text": "Only Use Alpha"},
                {"ramp": "paint_ramp"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_dp_brush_velocity", "title": "Velocity", "closed": true, "data": "dynamic_paint_modifier.brush_settings", "when": "dynamic_paint_modifier.ui_type == 'BRUSH'",
          "rows": [
            {"prop": "use_velocity_alpha"},
            {"prop": "use_velocity_color"},
            {"prop": "use_velocity_depth"},
            {"prop": "velocity_max", "active": "use_velocity_alpha or use_velocity_color or use_velocity_depth"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_dp_brush_velocity_color_ramp", "title": "Ramp", "closed": true,
              "rows": [
                {"ramp": "velocity_ramp"}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_brush_velocity_smudge", "title": "Smudge", "closed": true, "header_prop": "use_smudge",
              "rows": [
                {"prop": "smudge_strength", "text": "Strength", "slider": true, "active": "use_smudge"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_dp_brush_wave", "title": "Waves", "closed": true, "data": "dynamic_paint_modifier.brush_settings", "when": "dynamic_paint_modifier.ui_type == 'BRUSH'",
          "rows": [
            {"prop": "wave_type", "text": "Type"},
            {"prop": "wave_factor", "when": "wave_type != 'REFLECT'"},
            {"prop": "wave_clamp", "when": "wave_type != 'REFLECT'"}
          ]
        },
        {
          "id": "PHYSICS_PT_dp_canvas_output", "title": "Output", "closed": true, "data": "dynamic_paint_modifier.canvas_settings.canvas_surfaces.active", "when": "dynamic_paint_modifier.ui_type == 'CANVAS' and not (surface_format == 'VERTEX' and surface_type in {'DISPLACE', 'WAVE'})",
          "rows": [
            {"prop": "output_name_a", "text": "Paintmap Layer", "search": "object.data.vertex_colors", "when": "surface_format == 'VERTEX' and surface_type == 'PAINT'"},
            {"prop": "output_name_a", "text": "Vertex Group", "search": "object.vertex_groups", "when": "surface_format == 'VERTEX' and surface_type == 'WEIGHT'"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_dp_canvas_output_a_remove", "title": "", "hide_header": true, "data": "py:(lambda surface: surface if surface and surface.output_exists(object=C.object, index=0) else None)(C.dynamic_paint.canvas_settings.canvas_surfaces.active) if C.dynamic_paint and C.dynamic_paint.canvas_settings else None", "data_type": "DynamicPaintSurface", "from": "properties_physics_dynamicpaint.py:374", "when": "surface_format == 'VERTEX' and surface_type in {'PAINT', 'WEIGHT'}",
              "rows": [
                {"operator": "dpaint.output_toggle", "text": "-", "icon": "REMOVE", "props": {"output": "A"}}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_canvas_output_a_add", "title": "", "hide_header": true, "data": "py:(lambda surface: surface if surface and not surface.output_exists(object=C.object, index=0) else None)(C.dynamic_paint.canvas_settings.canvas_surfaces.active) if C.dynamic_paint and C.dynamic_paint.canvas_settings else None", "data_type": "DynamicPaintSurface", "from": "properties_physics_dynamicpaint.py:374", "when": "surface_format == 'VERTEX' and surface_type in {'PAINT', 'WEIGHT'}",
              "rows": [
                {"operator": "dpaint.output_toggle", "text": "-", "icon": "ADD", "props": {"output": "A"}}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_canvas_output_wetmap", "title": "", "hide_header": true, "when": "surface_format == 'VERTEX' and surface_type == 'PAINT'",
              "rows": [
                {"prop": "output_name_b", "text": "Wetmap Layer", "search": "object.data.vertex_colors"}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_canvas_output_b_remove", "title": "", "hide_header": true, "data": "py:(lambda surface: surface if surface and surface.output_exists(object=C.object, index=1) else None)(C.dynamic_paint.canvas_settings.canvas_surfaces.active) if C.dynamic_paint and C.dynamic_paint.canvas_settings else None", "data_type": "DynamicPaintSurface", "from": "properties_physics_dynamicpaint.py:381", "when": "surface_format == 'VERTEX' and surface_type == 'PAINT'",
              "rows": [
                {"operator": "dpaint.output_toggle", "text": "-", "icon": "REMOVE", "props": {"output": "B"}}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_canvas_output_b_add", "title": "", "hide_header": true, "data": "py:(lambda surface: surface if surface and not surface.output_exists(object=C.object, index=1) else None)(C.dynamic_paint.canvas_settings.canvas_surfaces.active) if C.dynamic_paint and C.dynamic_paint.canvas_settings else None", "data_type": "DynamicPaintSurface", "from": "properties_physics_dynamicpaint.py:381", "when": "surface_format == 'VERTEX' and surface_type == 'PAINT'",
              "rows": [
                {"operator": "dpaint.output_toggle", "text": "-", "icon": "ADD", "props": {"output": "B"}}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_canvas_output_image", "title": "", "hide_header": true, "when": "surface_format == 'IMAGE'",
              "rows": [
                {"operator": "dpaint.bake", "text": "Bake Image Sequence", "icon": "MOD_DYNAMICPAINT"},
                {"prop": "image_output_path", "text": "Cache Path"},
                {"prop": "uv_layer", "text": "UV Map", "search": "object.data.uv_layers"},
                {"prop": "image_fileformat"},
                {"prop": "use_premultiply", "text": "Premultiply Alpha"},
                {"prop": "output_name_a", "text": "Filename", "when": "surface_type != 'PAINT'"},
                {"prop": "displace_type", "text": "Displace Type", "when": "surface_type == 'DISPLACE'"},
                {"prop": "depth_clamp", "when": "surface_type == 'DISPLACE'"},
                {"prop": "depth_clamp", "text": "Wave Clamp", "when": "surface_type == 'WAVE'"}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_canvas_output_paintmaps", "title": "Paintmaps", "closed": true, "when": "surface_format == 'IMAGE' and surface_type == 'PAINT'", "header_prop": "use_output_a",
              "rows": [
                {"prop": "output_name_a", "text": "Name", "active": "use_output_a"}
              ]
            },
            {
              "id": "PHYSICS_PT_dp_canvas_output_wetmaps", "title": "Wetmaps", "closed": true, "when": "surface_format == 'IMAGE' and surface_type == 'PAINT'", "header_prop": "use_output_b",
              "rows": [
                {"prop": "output_name_b", "text": "Name", "active": "use_output_b"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "PHYSICS_PT_field", "title": "Force Fields", "data": "object.field", "when": "type != 'NONE' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "type"}
      ],
      "children": [
        {
          "id": "PHYSICS_PT_field_settings", "title": "Settings",
          "rows": [
            {"prop": "shape", "text": "Shape", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE'}"},
            {"prop": "guide_free", "when": "type == 'GUIDE'"},
            {"prop": "falloff_power", "when": "type == 'GUIDE'"},
            {"prop": "use_guide_path_add", "when": "type == 'GUIDE'"},
            {"prop": "use_guide_path_weight", "when": "type == 'GUIDE'"},
            {"separator": true, "when": "type == 'GUIDE'"},
            {"prop": "guide_clump_amount", "text": "Clumping Amount", "when": "type == 'GUIDE'"},
            {"prop": "guide_clump_shape", "when": "type == 'GUIDE'"},
            {"separator": true, "when": "type == 'GUIDE'"},
            {"prop": "guide_minimum", "text": "Min Distance", "when": "type == 'GUIDE'"},
            {"prop": "distance_max", "text": "Max Distance", "leading": "use_max_distance", "when": "type == 'GUIDE'"},
            {"prop": "texture_mode", "when": "type == 'TEXTURE'"},
            {"separator": true, "when": "type == 'TEXTURE'"},
            {"prop": "strength", "when": "type == 'TEXTURE'"},
            {"prop": "apply_to_location", "text": "Location", "heading": "Affect", "when": "type == 'TEXTURE'"},
            {"prop": "texture_nabla", "when": "type == 'TEXTURE'"},
            {"prop": "use_object_coords", "when": "type == 'TEXTURE'"},
            {"prop": "use_2d_force", "when": "type == 'TEXTURE'"},
            {"prop": "strength", "when": "type == 'FLUID_FLOW'"},
            {"prop": "flow", "when": "type == 'FLUID_FLOW'"},
            {"prop": "apply_to_location", "text": "Location", "heading": "Affect", "when": "type == 'FLUID_FLOW'"},
            {"prop": "apply_to_rotation", "text": "Rotation", "when": "type == 'FLUID_FLOW'"},
            {"prop": "source_object", "when": "type == 'FLUID_FLOW'"},
            {"prop": "use_smoke_density", "when": "type == 'FLUID_FLOW'"},
            {"prop": "linear_drag", "text": "Linear", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'} and type == 'DRAG'"},
            {"prop": "strength", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'} and type != 'DRAG'"},
            {"prop": "size", "when": "type == 'TURBULENCE'"},
            {"prop": "flow", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'} and type not in {'HARMONIC', 'DRAG'} and not (type == 'VORTEX' and shape != 'POINT')"},
            {"prop": "harmonic_damping", "text": "Damping", "when": "type == 'HARMONIC'"},
            {"prop": "rest_length", "when": "type == 'HARMONIC'"},
            {"prop": "inflow", "when": "type == 'VORTEX' and shape != 'POINT'"},
            {"prop": "quadratic_drag", "text": "Quadratic", "when": "type == 'DRAG'"},
            {"prop": "apply_to_location", "text": "Location", "heading": "Affect", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'}"},
            {"prop": "apply_to_rotation", "text": "Rotation", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'}"},
            {"prop": "noise", "text": "Noise Amount", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'}"},
            {"prop": "seed", "text": "Seed", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'}"},
            {"prop": "use_global_coords", "text": "Global", "when": "type == 'TURBULENCE'"},
            {"prop": "use_multiple_springs", "when": "type == 'HARMONIC'"},
            {"prop": "use_gravity_falloff", "text": "Gravitation", "when": "type == 'FORCE'"},
            {"prop": "use_absorption", "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'}"},
            {"prop": "wind_factor", "slider": true, "when": "type not in {'NONE', 'GUIDE', 'TEXTURE', 'FLUID_FLOW'}"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_field_settings_kink", "title": "Kink", "when": "type == 'GUIDE'",
              "rows": [
                {"prop": "guide_kink_type", "text": "Type"},
                {"prop": "guide_kink_axis", "when": "guide_kink_type != 'NONE'"},
                {"prop": "guide_kink_frequency", "when": "guide_kink_type != 'NONE'"},
                {"prop": "guide_kink_shape", "when": "guide_kink_type != 'NONE'"},
                {"prop": "guide_kink_amplitude", "when": "guide_kink_type != 'NONE'"}
              ]
            },
            {
              "id": "PHYSICS_PT_field_settings_texture_select", "title": "Texture", "when": "type == 'TEXTURE'",
              "rows": [
                {"id_picker": "texture", "new": "texture.new", "text": "-"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_field_falloff", "title": "Falloff", "when": "type not in {'NONE', 'GUIDE'}",
          "rows": [
            {"prop": "falloff_type", "text": "Shape"},
            {"prop": "z_direction"},
            {"prop": "falloff_power", "text": "Power"},
            {"prop": "distance_min", "text": "Min Distance", "leading": "use_min_distance"},
            {"prop": "distance_max", "text": "Max Distance", "leading": "use_max_distance"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_field_falloff_angular", "title": "Angular", "when": "falloff_type == 'CONE'",
              "rows": [
                {"prop": "radial_falloff", "text": "Power"},
                {"prop": "use_radial_min", "text": "Use Min Angle"},
                {"prop": "radial_min", "text": "Min Angle", "active": "use_radial_min"},
                {"prop": "use_radial_max", "text": "Use Max Angle"},
                {"prop": "radial_max", "text": "Max Angle", "active": "use_radial_max"}
              ]
            },
            {
              "id": "PHYSICS_PT_field_falloff_radial", "title": "Radial", "when": "falloff_type == 'TUBE'",
              "rows": [
                {"prop": "radial_falloff", "text": "Power"},
                {"prop": "use_radial_min", "text": "Use Minimum"},
                {"prop": "radial_min", "text": "Min Distance", "active": "use_radial_min"},
                {"prop": "use_radial_max", "text": "Use Maximum"},
                {"prop": "radial_max", "text": "Max Distance", "active": "use_radial_max"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "PHYSICS_PT_collision", "title": "Collision", "data": "collision_modifier", "when": "object.type == 'MESH' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"label": "No collision settings available", "when": "not settings"},
        {"prop": "settings.absorption", "text": "Field Absorption", "slider": true, "active": "settings.use"}
      ],
      "children": [
        {
          "id": "PHYSICS_PT_collision_particle", "title": "Particle",
          "rows": [
            {"label": "No collision settings available", "when": "not settings"},
            {"prop": "settings.permeability", "slider": true, "active": "settings.use"},
            {"prop": "settings.stickiness", "active": "settings.use"},
            {"prop": "settings.use_particle_kill", "active": "settings.use"},
            {"prop": "settings.damping_factor", "text": "Damping", "slider": true, "active": "settings.use"},
            {"prop": "settings.damping_random", "text": "Randomize", "slider": true, "active": "settings.use"},
            {"prop": "settings.friction_factor", "text": "Friction", "slider": true, "active": "settings.use"},
            {"prop": "settings.friction_random", "text": "Randomize", "slider": true, "active": "settings.use"}
          ]
        },
        {
          "id": "PHYSICS_PT_collision_softbody", "title": "Softbody & Cloth",
          "rows": [
            {"label": "No collision settings available", "when": "not settings"},
            {"prop": "settings.damping", "text": "Damping", "slider": true, "active": "settings.use"},
            {"prop": "settings.thickness_outer", "text": "Thickness Outer", "slider": true, "active": "settings.use"},
            {"prop": "settings.thickness_inner", "text": "Inner", "slider": true, "active": "settings.use"},
            {"prop": "settings.cloth_friction", "active": "settings.use"},
            {"prop": "settings.use_culling", "active": "settings.use"},
            {"prop": "settings.use_normal", "active": "settings.use"}
          ]
        }
      ]
    },
    {
      "id": "PHYSICS_PT_geometry_nodes", "title": "Simulation Nodes", "closed": true, "when": "nodes_modifier",
      "rows": [
        {"operator": "object.simulation_nodes_cache_calculate_to_frame", "text": "Calculate to Frame", "props": {"selected": true}},
        {"operator": "object.simulation_nodes_cache_bake", "text": "Bake", "props": {"selected": true}},
        {"operator": "object.simulation_nodes_cache_delete", "icon": "TRASH", "props": {"selected": true}},
        {"prop": "use_simulation_cache", "text": "Cache"}
      ]
    },
    {
      "id": "PHYSICS_PT_rigid_body", "title": "Rigid Body", "data": "object.rigid_body", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"label": "This object is part of a compound shape", "icon": "STATUS_INFO", "when": "object.parent.rigid_body and object.parent.rigid_body.collision_shape == 'COMPOUND'"},
        {"label": "Rigid Body cannot be child of a non compound Rigid Body", "icon": "STATUS_ERROR", "when": "object.parent.rigid_body and object.parent.rigid_body.collision_shape != 'COMPOUND'"},
        {"prop": "type", "text": "Type", "when": "not object.parent.rigid_body"}
      ],
      "children": [
        {
          "id": "PHYSICS_PT_rigid_body_settings", "title": "Settings", "when": "not object.parent.rigid_body",
          "rows": [
            {"prop": "mass", "when": "type == 'ACTIVE'"},
            {"prop": "enabled", "text": "Dynamic", "when": "type == 'ACTIVE'"},
            {"prop": "kinematic", "text": "Animated"}
          ]
        },
        {
          "id": "PHYSICS_PT_rigid_body_collisions", "title": "Collisions", "when": "not (object.parent.rigid_body and object.parent.rigid_body.collision_shape != 'COMPOUND')",
          "rows": [
            {"prop": "collision_shape", "text": "Shape"},
            {"label": "Sub compound shapes are not allowed", "icon": "STATUS_ERROR", "when": "collision_shape == 'COMPOUND' and object.parent.rigid_body and object.parent.rigid_body.collision_shape == 'COMPOUND'"},
            {"value_label": "None if any(child.rigid_body is not None for child in C.object.children) else 'There are no child rigid bodies'", "text": "", "from": "properties_physics_rigidbody.py:140", "when": "collision_shape == 'COMPOUND' and not (object.parent.rigid_body and object.parent.rigid_body.collision_shape == 'COMPOUND')"},
            {"prop": "mesh_source", "text": "Source", "when": "collision_shape in {'MESH', 'CONVEX_HULL'}"},
            {"prop": "use_deform", "text": "Deforming", "when": "collision_shape == 'MESH' and mesh_source == 'DEFORM'"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_rigid_body_collisions_surface", "title": "Surface Response", "closed": true, "when": "not object.parent.rigid_body",
              "rows": [
                {"prop": "friction", "slider": true},
                {"prop": "restitution", "text": "Bounciness", "slider": true}
              ]
            },
            {
              "id": "PHYSICS_PT_rigid_body_collisions_sensitivity", "title": "Sensitivity", "closed": true, "when": "not (object.parent.rigid_body and object.parent.rigid_body.collision_shape != 'COMPOUND')",
              "rows": [
                {"prop": "collision_margin", "text": "Margin", "when": "collision_shape in {'MESH', 'CONE'}"},
                {"prop": "use_margin", "when": "collision_shape not in {'MESH', 'CONE'}"},
                {"prop": "collision_margin", "text": "Margin", "active": "use_margin", "when": "collision_shape not in {'MESH', 'CONE'}"}
              ]
            },
            {
              "id": "PHYSICS_PT_rigid_body_collisions_collections", "title": "Collections", "closed": true, "when": "not object.parent.rigid_body",
              "rows": [
                {"prop": "collision_collections", "text": "-"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_rigid_body_dynamics", "title": "Dynamics", "closed": true, "when": "not object.parent.rigid_body and type == 'ACTIVE'",
          "rows": [
            {"prop": "linear_damping", "text": "Damping Translation", "slider": true},
            {"prop": "angular_damping", "text": "Rotation", "slider": true}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_rigid_body_dynamics_deactivation", "title": "Deactivation", "closed": true, "when": "type == 'ACTIVE'", "header_prop": "use_deactivation",
              "rows": [
                {"prop": "use_start_deactivated", "active": "use_deactivation"},
                {"prop": "deactivate_linear_velocity", "text": "Velocity Linear", "active": "use_deactivation"},
                {"prop": "deactivate_angular_velocity", "text": "Angular", "active": "use_deactivation"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "PHYSICS_PT_rigid_body_constraint", "title": "Rigid Body Constraint", "data": "object.rigid_body_constraint", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "type"}
      ],
      "children": [
        {
          "id": "PHYSICS_PT_rigid_body_constraint_settings", "title": "Settings",
          "rows": [
            {"prop": "enabled"},
            {"prop": "disable_collisions"},
            {"prop": "use_breaking", "when": "type != 'MOTOR'"},
            {"prop": "breaking_threshold", "text": "Threshold", "active": "use_breaking", "when": "type != 'MOTOR'"}
          ]
        },
        {
          "id": "PHYSICS_PT_rigid_body_constraint_limits", "title": "Limits", "when": "type in {'GENERIC', 'GENERIC_SPRING', 'HINGE', 'SLIDER', 'PISTON'}",
          "rows": [
          ],
          "children": [
            {
              "id": "PHYSICS_PT_rigid_body_constraint_limits_angular", "title": "Angular", "when": "type in {'GENERIC', 'GENERIC_SPRING', 'HINGE', 'PISTON'}",
              "rows": [
                {"prop": "use_limit_ang_x", "when": "type == 'PISTON' or type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_ang_x_lower", "text": "X Lower", "active": "use_limit_ang_x", "when": "type == 'PISTON' or type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_ang_x_upper", "text": "Upper", "active": "use_limit_ang_x", "when": "type == 'PISTON' or type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "use_limit_ang_y", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_ang_y_lower", "text": "Y Lower", "active": "use_limit_ang_y", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_ang_y_upper", "text": "Upper", "active": "use_limit_ang_y", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "use_limit_ang_z", "when": "type == 'HINGE' or type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_ang_z_lower", "text": "Z Lower", "active": "use_limit_ang_z", "when": "type == 'HINGE' or type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_ang_z_upper", "text": "Upper", "active": "use_limit_ang_z", "when": "type == 'HINGE' or type in {'GENERIC', 'GENERIC_SPRING'}"}
              ]
            },
            {
              "id": "PHYSICS_PT_rigid_body_constraint_limits_linear", "title": "Linear", "when": "type in {'GENERIC', 'GENERIC_SPRING', 'SLIDER', 'PISTON'}",
              "rows": [
                {"prop": "use_limit_lin_x", "when": "type in {'PISTON', 'SLIDER'} or type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_lin_x_lower", "text": "X Lower", "active": "use_limit_lin_x", "when": "type in {'PISTON', 'SLIDER'} or type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_lin_x_upper", "text": "Upper", "active": "use_limit_lin_x", "when": "type in {'PISTON', 'SLIDER'} or type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "use_limit_lin_y", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_lin_y_lower", "text": "Y Lower", "active": "use_limit_lin_y", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_lin_y_upper", "text": "Upper", "active": "use_limit_lin_y", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "use_limit_lin_z", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_lin_z_lower", "text": "Z Lower", "active": "use_limit_lin_z", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"},
                {"prop": "limit_lin_z_upper", "text": "Upper", "active": "use_limit_lin_z", "when": "type in {'GENERIC', 'GENERIC_SPRING'}"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_rigid_body_constraint_motor", "title": "Motor", "when": "type == 'MOTOR'",
          "rows": [
          ],
          "children": [
            {
              "id": "PHYSICS_PT_rigid_body_constraint_motor_angular", "title": "Angular", "header_prop": "use_motor_ang",
              "rows": [
                {"prop": "motor_ang_target_velocity", "text": "Target Velocity", "active": "use_motor_ang"},
                {"prop": "motor_ang_max_impulse", "text": "Max Impulse", "active": "use_motor_ang"}
              ]
            },
            {
              "id": "PHYSICS_PT_rigid_body_constraint_motor_linear", "title": "Linear", "header_prop": "use_motor_lin",
              "rows": [
                {"prop": "motor_lin_target_velocity", "text": "Target Velocity", "active": "use_motor_lin"},
                {"prop": "motor_lin_max_impulse", "text": "Max Impulse", "active": "use_motor_lin"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_rigid_body_constraint_objects", "title": "Objects",
          "rows": [
            {"prop": "object1", "text": "First"},
            {"prop": "object2", "text": "Second"}
          ]
        },
        {
          "id": "PHYSICS_PT_rigid_body_constraint_override_iterations", "title": "Override Iterations", "header_prop": "use_override_solver_iterations",
          "rows": [
            {"prop": "solver_iterations", "text": "Iterations", "active": "use_override_solver_iterations"}
          ]
        },
        {
          "id": "PHYSICS_PT_rigid_body_constraint_springs", "title": "Springs", "when": "type == 'GENERIC_SPRING'",
          "rows": [
            {"prop": "spring_type", "text": "Type"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_rigid_body_constraint_springs_angular", "title": "Angular",
              "rows": [
                {"prop": "use_spring_ang_x", "text": "X Angle"},
                {"prop": "spring_stiffness_ang_x", "text": "X Stiffness", "active": "use_spring_ang_x"},
                {"prop": "spring_damping_ang_x", "text": "Damping", "active": "use_spring_ang_x"},
                {"prop": "use_spring_ang_y", "text": "Y Angle"},
                {"prop": "spring_stiffness_ang_y", "text": "Y Stiffness", "active": "use_spring_ang_y"},
                {"prop": "spring_damping_ang_y", "text": "Damping", "active": "use_spring_ang_y"},
                {"prop": "use_spring_ang_z", "text": "Z Angle"},
                {"prop": "spring_stiffness_ang_z", "text": "Z Stiffness", "active": "use_spring_ang_z"},
                {"prop": "spring_damping_ang_z", "text": "Damping", "active": "use_spring_ang_z"}
              ]
            },
            {
              "id": "PHYSICS_PT_rigid_body_constraint_springs_linear", "title": "Linear",
              "rows": [
                {"prop": "use_spring_x", "text": "X Axis"},
                {"prop": "spring_stiffness_x", "text": "X Stiffness", "active": "use_spring_x"},
                {"prop": "spring_damping_x", "text": "Damping", "active": "use_spring_x"},
                {"prop": "use_spring_y", "text": "Y Axis"},
                {"prop": "spring_stiffness_y", "text": "Stiffness", "active": "use_spring_y"},
                {"prop": "spring_damping_y", "text": "Damping", "active": "use_spring_y"},
                {"prop": "use_spring_z", "text": "Z Axis"},
                {"prop": "spring_stiffness_z", "text": "Stiffness", "active": "use_spring_z"},
                {"prop": "spring_damping_z", "text": "Damping", "active": "use_spring_z"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "PHYSICS_PT_fluid", "title": "Fluid", "data": "fluid_modifier", "when": "object.type == 'MESH' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"value_label": "None if bpy.app.build_options.fluid else 'Built without Fluid modifier'", "text": "", "from": "properties_physics_fluid.py:120"},
        {"prop": "fluid_type"}
      ],
      "children": [
        {
          "id": "PHYSICS_PT_settings", "title": "Settings", "data": "fluid_modifier", "when": "fluid_type != 'NONE'",
          "rows": [
            {"prop": "domain_settings.domain_type", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data", "when": "fluid_type == 'DOMAIN'"},
            {"prop": "domain_settings.resolution_max", "text": "Resolution Divisions", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data and not domain_settings.has_cache_baked_guide", "when": "fluid_type == 'DOMAIN'"},
            {"prop": "domain_settings.time_scale", "text": "Time Scale", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data and not domain_settings.has_cache_baked_guide", "when": "fluid_type == 'DOMAIN'"},
            {"prop": "domain_settings.use_adaptive_timesteps", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data", "when": "fluid_type == 'DOMAIN'"},
            {"prop": "domain_settings.cfl_condition", "text": "CFL Number", "active": "domain_settings.use_adaptive_timesteps", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data", "when": "fluid_type == 'DOMAIN'"},
            {"prop": "domain_settings.timesteps_max", "text": "Timesteps Maximum", "active": "domain_settings.use_adaptive_timesteps", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data", "when": "fluid_type == 'DOMAIN'"},
            {"prop": "domain_settings.timesteps_min", "text": "Minimum", "active": "domain_settings.use_adaptive_timesteps", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data", "when": "fluid_type == 'DOMAIN'"},
            {"separator": true, "when": "fluid_type == 'DOMAIN'"},
            {"prop": "domain_settings.gravity", "text": "Scene Gravity", "icon": "SCENE_DATA", "when": "fluid_type == 'DOMAIN' and scene.use_gravity", "enabled": "False"},
            {"prop": "domain_settings.gravity", "text": "Gravity", "when": "fluid_type == 'DOMAIN' and not scene.use_gravity", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data"},
            {"prop": "domain_settings.clipping", "text": "Empty Space", "when": "fluid_type == 'DOMAIN' and domain_settings.domain_type == 'GAS'", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data"},
            {"prop": "domain_settings.delete_in_obstacle", "text": "Delete in Obstacle", "enabled": "not domain_settings.is_cache_baking_any and not domain_settings.has_cache_baked_data", "when": "fluid_type == 'DOMAIN'"},
            {"separator": true, "when": "fluid_type == 'DOMAIN' and domain_settings.cache_type == 'MODULAR'"},
            {"label": "Unbaked Guides: Bake Guides or disable them", "icon": "STATUS_INFO", "when": "fluid_type == 'DOMAIN' and (domain_settings.cache_type == 'MODULAR' and (domain_settings.use_guide and not domain_settings.has_cache_baked_guide and (domain_settings.guide_source == 'EFFECTOR' or (domain_settings.guide_source == 'DOMAIN' and not domain_settings.guide_parent))))"},
            {"label": "Non Resumable Cache: Baking mesh or particles will not be possible", "icon": "STATUS_INFO", "when": "fluid_type == 'DOMAIN' and (domain_settings.cache_type == 'MODULAR' and (not (domain_settings.use_guide and not domain_settings.has_cache_baked_guide and (domain_settings.guide_source == 'EFFECTOR' or (domain_settings.guide_source == 'DOMAIN' and not domain_settings.guide_parent)))) and not domain_settings.cache_resumable and domain_settings.domain_type == 'LIQUID')"},
            {"label": "Non Resumable Cache: Baking noise will not be possible", "icon": "STATUS_INFO", "when": "fluid_type == 'DOMAIN' and (domain_settings.cache_type == 'MODULAR' and (not (domain_settings.use_guide and not domain_settings.has_cache_baked_guide and (domain_settings.guide_source == 'EFFECTOR' or (domain_settings.guide_source == 'DOMAIN' and not domain_settings.guide_parent)))) and not domain_settings.cache_resumable and domain_settings.domain_type == 'GAS')"},
            {"operator": "fluid.bake_data", "text": "Resume", "when": "fluid_type == 'DOMAIN' and domain_settings.cache_type == 'MODULAR' and domain_settings.cache_resumable and domain_settings.has_cache_baked_data and not domain_settings.is_cache_baking_data and domain_settings.cache_frame_pause_data < domain_settings.cache_frame_end", "enabled": "(not (domain_settings.use_guide and not domain_settings.has_cache_baked_guide and (domain_settings.guide_source == 'EFFECTOR' or (domain_settings.guide_source == 'DOMAIN' and not domain_settings.guide_parent)))) and object.mode == 'OBJECT'"},
            {"operator": "fluid.free_data", "text": "Free", "when": "fluid_type == 'DOMAIN' and domain_settings.cache_type == 'MODULAR' and domain_settings.cache_resumable and domain_settings.has_cache_baked_data and not domain_settings.is_cache_baking_data and domain_settings.cache_frame_pause_data < domain_settings.cache_frame_end", "enabled": "(not (domain_settings.use_guide and not domain_settings.has_cache_baked_guide and (domain_settings.guide_source == 'EFFECTOR' or (domain_settings.guide_source == 'DOMAIN' and not domain_settings.guide_parent)))) and object.mode == 'OBJECT'"},
            {"operator": "fluid.pause_bake", "text": "Baking Data - ESC to pause", "when": "fluid_type == 'DOMAIN' and domain_settings.cache_type == 'MODULAR' and domain_settings.is_cache_baking_data and not domain_settings.has_cache_baked_data", "enabled": "False"},
            {"operator": "fluid.bake_data", "text": "Bake Data", "when": "fluid_type == 'DOMAIN' and domain_settings.cache_type == 'MODULAR' and not domain_settings.has_cache_baked_data and not domain_settings.is_cache_baking_data", "enabled": "(not (domain_settings.use_guide and not domain_settings.has_cache_baked_guide and (domain_settings.guide_source == 'EFFECTOR' or (domain_settings.guide_source == 'DOMAIN' and not domain_settings.guide_parent)))) and object.mode == 'OBJECT'"},
            {"operator": "fluid.free_data", "text": "Free Data", "when": "fluid_type == 'DOMAIN' and domain_settings.cache_type == 'MODULAR' and not (domain_settings.cache_resumable and domain_settings.has_cache_baked_data and not domain_settings.is_cache_baking_data and domain_settings.cache_frame_pause_data < domain_settings.cache_frame_end) and not (domain_settings.is_cache_baking_data and not domain_settings.has_cache_baked_data) and not (not domain_settings.has_cache_baked_data and not domain_settings.is_cache_baking_data)", "enabled": "(not (domain_settings.use_guide and not domain_settings.has_cache_baked_guide and (domain_settings.guide_source == 'EFFECTOR' or (domain_settings.guide_source == 'DOMAIN' and not domain_settings.guide_parent)))) and object.mode == 'OBJECT'"},
            {"prop": "flow_settings.flow_type", "when": "fluid_type == 'FLOW'"},
            {"prop": "flow_settings.flow_behavior", "when": "fluid_type == 'FLOW'"},
            {"prop": "flow_settings.use_inflow", "when": "fluid_type == 'FLOW' and flow_settings.flow_behavior in {'INFLOW', 'OUTFLOW'}"},
            {"prop": "flow_settings.subframes", "text": "Sampling Substeps", "when": "fluid_type == 'FLOW'"},
            {"prop": "flow_settings.smoke_color", "text": "Smoke Color", "when": "fluid_type == 'FLOW' and flow_settings.flow_behavior != 'OUTFLOW' and flow_settings.flow_type in {'SMOKE', 'BOTH', 'FIRE'} and flow_settings.flow_type in {'SMOKE', 'BOTH'}"},
            {"prop": "flow_settings.use_absolute", "text": "Absolute Density", "when": "fluid_type == 'FLOW' and flow_settings.flow_behavior != 'OUTFLOW' and flow_settings.flow_type in {'SMOKE', 'BOTH', 'FIRE'}"},
            {"prop": "flow_settings.temperature", "text": "Initial Temperature", "when": "fluid_type == 'FLOW' and flow_settings.flow_behavior != 'OUTFLOW' and flow_settings.flow_type in {'SMOKE', 'BOTH', 'FIRE'} and flow_settings.flow_type in {'SMOKE', 'BOTH'}"},
            {"prop": "flow_settings.density", "text": "Density", "slider": true, "when": "fluid_type == 'FLOW' and flow_settings.flow_behavior != 'OUTFLOW' and flow_settings.flow_type in {'SMOKE', 'BOTH', 'FIRE'} and flow_settings.flow_type in {'SMOKE', 'BOTH'}"},
            {"prop": "flow_settings.fuel_amount", "text": "Fuel", "when": "fluid_type == 'FLOW' and flow_settings.flow_behavior != 'OUTFLOW' and flow_settings.flow_type in {'SMOKE', 'BOTH', 'FIRE'} and flow_settings.flow_type in {'FIRE', 'BOTH'}"},
            {"separator": true, "when": "fluid_type == 'FLOW' and flow_settings.flow_behavior != 'OUTFLOW' and flow_settings.flow_type in {'SMOKE', 'BOTH', 'FIRE'}"},
            {"prop": "flow_settings.density_vertex_group", "text": "Vertex Group", "search": "object.vertex_groups", "when": "fluid_type == 'FLOW' and flow_settings.flow_behavior != 'OUTFLOW' and flow_settings.flow_type in {'SMOKE', 'BOTH', 'FIRE'}"},
            {"prop": "effector_settings.effector_type", "when": "fluid_type == 'EFFECTOR'"},
            {"prop": "effector_settings.subframes", "text": "Sampling Substeps", "when": "fluid_type == 'EFFECTOR'"},
            {"prop": "effector_settings.surface_distance", "text": "Surface Thickness", "when": "fluid_type == 'EFFECTOR'"},
            {"prop": "effector_settings.use_effector", "text": "Use Effector", "when": "fluid_type == 'EFFECTOR'"},
            {"prop": "effector_settings.use_plane_init", "text": "Is Planar", "when": "fluid_type == 'EFFECTOR'"},
            {"prop": "effector_settings.velocity_factor", "text": "Velocity Factor", "when": "fluid_type == 'EFFECTOR' and effector_settings.effector_type == 'GUIDE'"},
            {"prop": "effector_settings.guide_mode", "text": "Guide Mode", "when": "fluid_type == 'EFFECTOR' and effector_settings.effector_type == 'GUIDE'"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_borders", "title": "Border Collisions", "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN'",
              "rows": [
                {"prop": "use_collision_border_front", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "use_collision_border_back", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "use_collision_border_right", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "use_collision_border_left", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "use_collision_border_top", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "use_collision_border_bottom", "enabled": "not is_cache_baking_any and not has_cache_baked_data"}
              ]
            },
            {
              "id": "PHYSICS_PT_adaptive_domain", "title": "Adaptive Domain", "closed": true, "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN' and domain_type == 'GAS' and not (use_guide and guide_source == 'EFFECTOR')", "header_prop": "use_adaptive_domain", "header_enabled": "not is_cache_baking_any and not has_cache_baked_any",
              "rows": [
                {"prop": "additional_res", "text": "Add Resolution", "active": "use_adaptive_domain", "enabled": "not is_cache_baking_any and not has_cache_baked_any"},
                {"prop": "adapt_margin", "active": "use_adaptive_domain", "enabled": "not is_cache_baking_any and not has_cache_baked_any"},
                {"separator": true},
                {"prop": "adapt_threshold", "text": "Threshold", "active": "use_adaptive_domain", "enabled": "not is_cache_baking_any and not has_cache_baked_any"}
              ]
            },
            {
              "id": "PHYSICS_PT_flow_source", "title": "Flow Source", "closed": true, "data": "fluid_modifier.flow_settings", "when": "fluid_modifier.fluid_type == 'FLOW'",
              "rows": [
                {"prop": "flow_source", "text": "Flow Source"},
                {"prop": "particle_system", "text": "Particle System", "search": "object.particle_systems", "when": "flow_source == 'PARTICLES'"},
                {"prop": "use_plane_init", "text": "Is Planar", "when": "flow_source == 'MESH'"},
                {"prop": "surface_distance", "text": "Surface Emission", "when": "flow_source == 'MESH'"},
                {"prop": "volume_density", "text": "Volume Emission", "when": "flow_source == 'MESH' and flow_type in {'SMOKE', 'BOTH', 'FIRE'}"},
                {"prop": "use_particle_size", "text": "Set Size", "when": "flow_source == 'PARTICLES'"},
                {"prop": "particle_size", "active": "use_particle_size", "when": "flow_source == 'PARTICLES'"}
              ]
            },
            {
              "id": "PHYSICS_PT_flow_initial_velocity", "title": "Initial Velocity", "data": "fluid_modifier.flow_settings", "when": "fluid_modifier.fluid_type == 'FLOW' and flow_behavior != 'OUTFLOW'", "header_prop": "use_initial_velocity",
              "rows": [
                {"prop": "velocity_factor", "active": "use_initial_velocity"},
                {"prop": "velocity_normal", "when": "flow_source == 'MESH'", "active": "use_initial_velocity"},
                {"prop": "velocity_coord", "when": "flow_source == 'MESH'", "active": "use_initial_velocity"}
              ]
            },
            {
              "id": "PHYSICS_PT_flow_texture", "title": "Texture", "closed": true, "data": "fluid_modifier.flow_settings", "when": "fluid_modifier.fluid_type == 'FLOW' and flow_behavior != 'OUTFLOW' and flow_type != 'LIQUID'", "header_prop": "use_texture",
              "rows": [
                {"prop": "noise_texture", "active": "use_texture"},
                {"prop": "texture_map_type", "text": "Mapping", "active": "use_texture"},
                {"prop": "uv_layer", "search": "object.data.uv_layers", "when": "texture_map_type == 'UV'", "active": "use_texture"},
                {"prop": "texture_size", "when": "texture_map_type == 'AUTO'", "active": "use_texture"},
                {"prop": "texture_offset", "active": "use_texture"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_smoke", "title": "Gas", "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN' and domain_type == 'GAS'",
          "rows": [
            {"prop": "alpha", "text": "Buoyancy Density", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "beta", "text": "Heat", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "vorticity", "enabled": "not is_cache_baking_any and not has_cache_baked_data"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_smoke_dissolve", "title": "Dissolve", "closed": true, "header_prop": "use_dissolve_smoke", "header_enabled": "not is_cache_baking_any",
              "rows": [
                {"prop": "dissolve_speed", "text": "Time", "active": "use_dissolve_smoke", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "use_dissolve_smoke_log", "text": "Slow", "active": "use_dissolve_smoke", "enabled": "not is_cache_baking_any and not has_cache_baked_data"}
              ]
            },
            {
              "id": "PHYSICS_PT_noise", "title": "Noise", "closed": true, "header_prop": "use_noise", "header_enabled": "not is_cache_baking_any",
              "rows": [
                {"prop": "noise_scale", "text": "Upres Factor", "enabled": "not is_cache_baking_any and not has_cache_baked_noise", "active": "use_noise"},
                {"prop": "noise_strength", "text": "Strength", "enabled": "not is_cache_baking_any and not has_cache_baked_noise", "active": "use_noise"},
                {"prop": "noise_pos_scale", "text": "Scale", "enabled": "not is_cache_baking_any and not has_cache_baked_noise", "active": "use_noise"},
                {"prop": "noise_time_anim", "text": "Time", "enabled": "not is_cache_baking_any and not has_cache_baked_noise", "active": "use_noise"},
                {"separator": true, "when": "cache_type == 'MODULAR'"},
                {"label": "Non Resumable Cache: Enable resumable option first", "icon": "STATUS_INFO", "when": "cache_type == 'MODULAR' and use_noise and not cache_resumable"},
                {"label": "Unbaked Data: Bake Data first", "icon": "STATUS_INFO", "when": "cache_type == 'MODULAR' and use_noise and cache_resumable and not has_cache_baked_data"},
                {"operator": "fluid.bake_noise", "text": "Resume", "when": "cache_type == 'MODULAR' and has_cache_baked_noise and not is_cache_baking_noise and cache_frame_pause_noise < cache_frame_end", "enabled": "(has_cache_baked_data and (not (use_noise and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT')", "active": "use_noise"},
                {"operator": "fluid.free_noise", "text": "Free", "when": "cache_type == 'MODULAR' and has_cache_baked_noise and not is_cache_baking_noise and cache_frame_pause_noise < cache_frame_end", "enabled": "(has_cache_baked_data and (not (use_noise and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT')", "active": "use_noise"},
                {"operator": "fluid.pause_bake", "text": "Baking Noise - ESC to pause", "when": "cache_type == 'MODULAR' and not has_cache_baked_noise and is_cache_baking_noise", "enabled": "False", "active": "use_noise"},
                {"operator": "fluid.bake_noise", "text": "Bake Noise", "when": "cache_type == 'MODULAR' and not has_cache_baked_noise and not is_cache_baking_noise", "enabled": "(has_cache_baked_data and (not (use_noise and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT')", "active": "use_noise"},
                {"operator": "fluid.free_noise", "text": "Free Noise", "when": "cache_type == 'MODULAR' and not (has_cache_baked_noise and not is_cache_baking_noise and cache_frame_pause_noise < cache_frame_end) and not (not has_cache_baked_noise and is_cache_baking_noise) and not (not has_cache_baked_noise and not is_cache_baking_noise)", "enabled": "(has_cache_baked_data and (not (use_noise and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT')", "active": "use_noise"}
              ]
            },
            {
              "id": "PHYSICS_PT_fire", "title": "Fire", "closed": true,
              "rows": [
                {"prop": "burning_rate", "text": "Reaction Speed", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "flame_smoke", "text": "Flame Smoke", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "flame_vorticity", "text": "Vorticity", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "flame_max_temp", "text": "Temperature Maximum", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "flame_ignition", "text": "Minimum", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
                {"prop": "flame_smoke_color", "text": "Smoke Color", "enabled": "not is_cache_baking_any and not has_cache_baked_data"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_liquid", "title": "Liquid", "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN' and domain_type == 'LIQUID'", "header_prop": "use_flip_particles", "header_enabled": "not is_cache_baking_any",
          "rows": [
            {"prop": "simulation_method", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "flip_ratio", "text": "FLIP Ratio", "when": "simulation_method == 'FLIP'", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "sys_particle_maximum", "text": "System Maximum", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "particle_radius", "text": "Particle Radius", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "particle_number", "text": "Sampling", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "particle_randomness", "text": "Randomness", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "particle_max", "text": "Particles Maximum", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "particle_min", "text": "Minimum", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"separator": true},
            {"prop": "particle_band_width", "text": "Narrow Band Width", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "use_fractions", "text": "Fractional Obstacles", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "fractions_distance", "text": "Obstacle Distance", "active": "use_fractions", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"prop": "fractions_threshold", "text": "Threshold", "active": "use_fractions", "enabled": "not is_cache_baking_any and not has_cache_baked_data"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_diffusion", "title": "Diffusion", "closed": true, "header_prop": "use_diffusion", "header_enabled": "not is_cache_baking_any and not has_cache_baked_any", "header_preset": {"subdir": "fluid", "menu": "FLUID_PT_presets", "add": "fluid.preset_add"},
              "rows": [
                {"prop": "viscosity_base", "text": "Base", "active": "use_diffusion", "enabled": "not is_cache_baking_any and not has_cache_baked_any and not has_cache_baked_data"},
                {"prop": "viscosity_exponent", "text": "Exponent", "slider": true, "active": "use_diffusion", "enabled": "not is_cache_baking_any and not has_cache_baked_any and not has_cache_baked_data"},
                {"prop": "surface_tension", "text": "Surface Tension", "active": "use_diffusion", "enabled": "not is_cache_baking_any and not has_cache_baked_any and not has_cache_baked_data"}
              ],
              "children": [
                {
                  "id": "PHYSICS_PT_viscosity", "title": "High Viscosity Solver", "closed": true, "header_prop": "use_viscosity", "header_enabled": "not is_cache_baking_any and not has_cache_baked_any",
                  "rows": [
                    {"prop": "viscosity_value", "text": "Strength", "active": "use_viscosity", "enabled": "not is_cache_baking_any and not has_cache_baked_any and not has_cache_baked_data"}
                  ]
                }
              ]
            },
            {
              "id": "PHYSICS_PT_particles", "title": "Particles", "closed": true,
              "rows": [
                {"prop": "use_spray_particles", "text": "-", "with": ["use_foam_particles", "use_bubble_particles"], "labels": ["Spray", "Foam", "Bubbles"], "enabled": "not is_cache_baking_any and sndparticle_combined_export == 'OFF'"},
                {"separator": true},
                {"prop": "sndparticle_combined_export", "enabled": "not is_cache_baking_any"},
                {"prop": "particle_scale", "text": "Upres Factor", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true},
                {"prop": "sndparticle_potential_max_wavecrest", "text": "Wave Crest Potential Maximum", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"prop": "sndparticle_potential_min_wavecrest", "text": "Minimum", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true},
                {"prop": "sndparticle_potential_max_trappedair", "text": "Trapped Air Potential Maximum", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"prop": "sndparticle_potential_min_trappedair", "text": "Minimum", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true},
                {"prop": "sndparticle_potential_max_energy", "text": "Kinetic Energy Potential Maximum", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"prop": "sndparticle_potential_min_energy", "text": "Minimum", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true},
                {"prop": "sndparticle_potential_radius", "text": "Potential Radius", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"prop": "sndparticle_update_radius", "text": "Particle Update Radius", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true},
                {"prop": "sndparticle_sampling_wavecrest", "text": "Wave Crest Particle Sampling", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"prop": "sndparticle_sampling_trappedair", "text": "Trapped Air Particle Sampling", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true},
                {"prop": "sndparticle_life_max", "text": "Particle Life Maximum", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"prop": "sndparticle_life_min", "text": "Minimum", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true},
                {"prop": "sndparticle_bubble_buoyancy", "text": "Bubble Buoyancy", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"prop": "sndparticle_bubble_drag", "text": "Bubble Drag", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true},
                {"prop": "sndparticle_boundary", "text": "Particles in Boundary", "active": "(use_spray_particles or use_foam_particles or use_bubble_particles)", "enabled": "not is_cache_baking_any and not has_cache_baked_particles"},
                {"separator": true, "when": "cache_type == 'MODULAR'"},
                {"label": "Non Resumable Cache: Enable resumable option first", "icon": "STATUS_INFO", "when": "cache_type == 'MODULAR' and (use_spray_particles or use_foam_particles or use_bubble_particles) and not cache_resumable"},
                {"label": "Unbaked Data: Bake Data first", "icon": "STATUS_INFO", "when": "cache_type == 'MODULAR' and (use_spray_particles or use_foam_particles or use_bubble_particles) and cache_resumable and not has_cache_baked_data"},
                {"operator": "fluid.bake_particles", "text": "Resume", "when": "cache_type == 'MODULAR' and has_cache_baked_particles and not is_cache_baking_particles and cache_frame_pause_particles < cache_frame_end", "enabled": "(has_cache_baked_data and (not ((use_spray_particles or use_foam_particles or use_bubble_particles) and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT' and (use_spray_particles or use_bubble_particles or use_foam_particles or use_tracer_particles))"},
                {"operator": "fluid.free_particles", "text": "Free", "when": "cache_type == 'MODULAR' and has_cache_baked_particles and not is_cache_baking_particles and cache_frame_pause_particles < cache_frame_end", "enabled": "(has_cache_baked_data and (not ((use_spray_particles or use_foam_particles or use_bubble_particles) and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT' and (use_spray_particles or use_bubble_particles or use_foam_particles or use_tracer_particles))"},
                {"operator": "fluid.pause_bake", "text": "Baking Particles - ESC to pause", "when": "cache_type == 'MODULAR' and not has_cache_baked_particles and is_cache_baking_particles", "enabled": "False"},
                {"operator": "fluid.bake_particles", "text": "Bake Particles", "when": "cache_type == 'MODULAR' and not has_cache_baked_particles and not is_cache_baking_particles", "enabled": "(has_cache_baked_data and (not ((use_spray_particles or use_foam_particles or use_bubble_particles) and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT' and (use_spray_particles or use_bubble_particles or use_foam_particles or use_tracer_particles))"},
                {"operator": "fluid.free_particles", "text": "Free Particles", "when": "cache_type == 'MODULAR' and not (has_cache_baked_particles and not is_cache_baking_particles and cache_frame_pause_particles < cache_frame_end) and not (not has_cache_baked_particles and is_cache_baking_particles) and not (not has_cache_baked_particles and not is_cache_baking_particles)", "enabled": "(has_cache_baked_data and (not ((use_spray_particles or use_foam_particles or use_bubble_particles) and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT' and (use_spray_particles or use_bubble_particles or use_foam_particles or use_tracer_particles))"}
              ]
            },
            {
              "id": "PHYSICS_PT_mesh", "title": "Mesh", "closed": true, "header_prop": "use_mesh", "header_enabled": "not is_cache_baking_any",
              "rows": [
                {"prop": "mesh_scale", "text": "Upres Factor", "enabled": "not is_cache_baking_any and not has_cache_baked_mesh", "active": "use_mesh"},
                {"prop": "mesh_particle_radius", "text": "Particle Radius", "enabled": "not is_cache_baking_any and not has_cache_baked_mesh", "active": "use_mesh"},
                {"prop": "use_speed_vectors", "text": "Speed Vectors", "enabled": "not is_cache_baking_any and not has_cache_baked_mesh", "active": "use_mesh"},
                {"separator": true},
                {"prop": "mesh_generator", "text": "Mesh Generator", "enabled": "not is_cache_baking_any and not has_cache_baked_mesh", "active": "use_mesh"},
                {"prop": "mesh_smoothen_pos", "text": "Smoothing Positive", "when": "mesh_generator == 'IMPROVED'", "enabled": "not is_cache_baking_any and not has_cache_baked_mesh", "active": "use_mesh"},
                {"prop": "mesh_smoothen_neg", "text": "Negative", "when": "mesh_generator == 'IMPROVED'", "enabled": "not is_cache_baking_any and not has_cache_baked_mesh", "active": "use_mesh"},
                {"prop": "mesh_concave_upper", "text": "Concavity Upper", "when": "mesh_generator == 'IMPROVED'", "enabled": "not is_cache_baking_any and not has_cache_baked_mesh", "active": "use_mesh"},
                {"prop": "mesh_concave_lower", "text": "Lower", "when": "mesh_generator == 'IMPROVED'", "enabled": "not is_cache_baking_any and not has_cache_baked_mesh", "active": "use_mesh"},
                {"separator": true, "when": "cache_type == 'MODULAR'"},
                {"label": "Non Resumable Cache: Enable resumable option first", "icon": "STATUS_INFO", "when": "cache_type == 'MODULAR' and use_mesh and not cache_resumable"},
                {"label": "Unbaked Data: Bake Data first", "icon": "STATUS_INFO", "when": "cache_type == 'MODULAR' and use_mesh and cache_resumable and not has_cache_baked_data"},
                {"operator": "fluid.bake_mesh", "text": "Resume", "when": "cache_type == 'MODULAR' and has_cache_baked_mesh and not is_cache_baking_mesh and cache_frame_pause_mesh < cache_frame_end", "enabled": "(has_cache_baked_data and (not (use_mesh and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT')", "active": "use_mesh"},
                {"operator": "fluid.free_mesh", "text": "Free", "when": "cache_type == 'MODULAR' and has_cache_baked_mesh and not is_cache_baking_mesh and cache_frame_pause_mesh < cache_frame_end", "enabled": "(has_cache_baked_data and (not (use_mesh and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT')", "active": "use_mesh"},
                {"operator": "fluid.pause_bake", "text": "Baking Mesh - ESC to pause", "when": "cache_type == 'MODULAR' and not has_cache_baked_mesh and is_cache_baking_mesh", "enabled": "False", "active": "use_mesh"},
                {"operator": "fluid.bake_mesh", "text": "Bake Mesh", "when": "cache_type == 'MODULAR' and not has_cache_baked_mesh and not is_cache_baking_mesh", "enabled": "(has_cache_baked_data and (not (use_mesh and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT')", "active": "use_mesh"},
                {"operator": "fluid.free_mesh", "text": "Free Mesh", "when": "cache_type == 'MODULAR' and not (has_cache_baked_mesh and not is_cache_baking_mesh and cache_frame_pause_mesh < cache_frame_end) and not (not has_cache_baked_mesh and is_cache_baking_mesh) and not (not has_cache_baked_mesh and not is_cache_baking_mesh)", "enabled": "(has_cache_baked_data and (not (use_mesh and (not cache_resumable or not has_cache_baked_data))) and object.mode == 'OBJECT')", "active": "use_mesh"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_guide", "title": "Guides", "closed": true, "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN'", "header_prop": "use_guide", "header_enabled": "not is_cache_baking_any",
          "rows": [
            {"prop": "guide_alpha", "text": "Weight", "enabled": "not is_cache_baking_any and not has_cache_baked_data", "active": "use_guide"},
            {"prop": "guide_beta", "text": "Size", "enabled": "not is_cache_baking_any and not has_cache_baked_data", "active": "use_guide"},
            {"prop": "guide_vel_factor", "text": "Velocity Factor", "enabled": "not is_cache_baking_any and not has_cache_baked_data", "active": "use_guide"},
            {"prop": "guide_source", "text": "Velocity Source", "enabled": "not is_cache_baking_any and not has_cache_baked_data", "active": "use_guide"},
            {"prop": "guide_parent", "text": "Guide Parent", "when": "guide_source == 'DOMAIN'", "enabled": "not is_cache_baking_any and not has_cache_baked_data", "active": "use_guide"},
            {"separator": true, "when": "cache_type == 'MODULAR'"},
            {"operator": "fluid.bake_guides", "text": "Resume", "when": "cache_type == 'MODULAR' and guide_source == 'EFFECTOR' and has_cache_baked_guide and not is_cache_baking_guide and cache_frame_pause_guide < cache_frame_end", "active": "use_guide"},
            {"operator": "fluid.free_guides", "text": "Free", "when": "cache_type == 'MODULAR' and guide_source == 'EFFECTOR' and has_cache_baked_guide and not is_cache_baking_guide and cache_frame_pause_guide < cache_frame_end", "active": "use_guide"},
            {"operator": "fluid.pause_bake", "text": "Baking Guides - ESC to pause", "when": "cache_type == 'MODULAR' and guide_source == 'EFFECTOR' and not has_cache_baked_guide and is_cache_baking_guide", "enabled": "False", "active": "use_guide"},
            {"operator": "fluid.bake_guides", "text": "Bake Guides", "when": "cache_type == 'MODULAR' and guide_source == 'EFFECTOR' and not has_cache_baked_guide and not is_cache_baking_guide", "active": "use_guide"},
            {"operator": "fluid.free_guides", "text": "Free Guides", "when": "cache_type == 'MODULAR' and guide_source == 'EFFECTOR' and not (has_cache_baked_guide and not is_cache_baking_guide and cache_frame_pause_guide < cache_frame_end) and not (not has_cache_baked_guide and is_cache_baking_guide) and not (not has_cache_baked_guide and not is_cache_baking_guide)", "active": "use_guide"}
          ]
        },
        {
          "id": "PHYSICS_PT_collections", "title": "Collections", "closed": true, "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN'",
          "rows": [
            {"prop": "fluid_group", "text": "Flow"},
            {"prop": "effector_group", "text": "Effector"}
          ]
        },
        {
          "id": "PHYSICS_PT_cache", "title": "Cache", "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN'",
          "rows": [
            {"prop": "cache_directory", "text": "-", "enabled": "not is_cache_baking_any"},
            {"prop": "cache_frame_start", "text": "Frame Start"},
            {"prop": "cache_frame_end", "text": "End"},
            {"prop": "cache_frame_offset", "text": "Offset", "enabled": "cache_type in {'MODULAR', 'ALL'}"},
            {"separator": true},
            {"prop": "cache_type"},
            {"prop": "cache_resumable", "text": "Resumable", "enabled": "not is_cache_baking_any and not has_cache_baked_data"},
            {"separator": true, "when": "cache_type == 'ALL'"},
            {"operator": "fluid.bake_all", "text": "Resume", "when": "cache_type == 'ALL' and cache_resumable and has_cache_baked_data and not is_cache_baking_data and cache_frame_pause_data < cache_frame_end", "enabled": "object.mode == 'OBJECT'"},
            {"operator": "fluid.free_all", "text": "Free", "when": "cache_type == 'ALL' and cache_resumable and has_cache_baked_data and not is_cache_baking_data and cache_frame_pause_data < cache_frame_end", "enabled": "object.mode == 'OBJECT'"},
            {"operator": "fluid.pause_bake", "text": "Baking All - ESC to pause", "when": "cache_type == 'ALL' and is_cache_baking_data and not has_cache_baked_data", "enabled": "False"},
            {"operator": "fluid.bake_all", "text": "Bake All", "when": "cache_type == 'ALL' and not has_cache_baked_data and not is_cache_baking_data", "enabled": "object.mode == 'OBJECT'"},
            {"operator": "fluid.free_all", "text": "Free All", "when": "cache_type == 'ALL' and not (cache_resumable and has_cache_baked_data and not is_cache_baking_data and cache_frame_pause_data < cache_frame_end) and not (is_cache_baking_data and not has_cache_baked_data) and not (not has_cache_baked_data and not is_cache_baking_data)", "enabled": "object.mode == 'OBJECT'"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_export", "title": "Volumetric Data", "closed": true,
              "rows": [
                {"prop": "cache_data_format", "text": "Format", "enabled": "not is_cache_baking_any and not has_cache_baked_any and not has_cache_baked_data"},
                {"prop": "openvdb_cache_compress_type", "text": "Compression", "when": "cache_data_format == 'OPENVDB'", "enabled": "not is_cache_baking_any and not has_cache_baked_any and not has_cache_baked_data"},
                {"prop": "openvdb_data_depth", "text": "Precision", "when": "cache_data_format == 'OPENVDB'", "enabled": "not is_cache_baking_any and not has_cache_baked_any"},
                {"prop": "cache_mesh_format", "text": "Meshes", "when": "domain_type == 'LIQUID' and use_mesh", "enabled": "not is_cache_baking_any and not has_cache_baked_any and not has_cache_baked_mesh"}
              ],
              "children": [
                {
                  "id": "PHYSICS_PT_export_manta", "title": "", "hide_header": true, "data": "py:C.fluid.domain_settings if C.fluid and bpy.app.debug_value == 3001 else None", "data_type": "FluidDomainSettings", "from": "properties_physics_fluid.py:1371",
                  "rows": [
                    {"prop": "export_manta_script", "text": "Export Mantaflow Script", "enabled": "not is_cache_baking_any and not has_cache_baked_any"}
                  ]
                }
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_field_weights", "title": "Field Weights", "closed": true, "data": "fluid_modifier.domain_settings.effector_weights", "when": "fluid_modifier.fluid_type == 'DOMAIN'",
          "rows": [
            {"prop": "collection"},
            {"prop": "gravity", "slider": true},
            {"prop": "all", "slider": true},
            {"prop": "force", "slider": true},
            {"prop": "vortex", "slider": true},
            {"prop": "magnetic", "slider": true},
            {"prop": "harmonic", "slider": true},
            {"prop": "charge", "slider": true},
            {"prop": "lennardjones", "slider": true},
            {"prop": "wind", "slider": true},
            {"prop": "curve_guide", "slider": true},
            {"prop": "texture", "slider": true},
            {"prop": "smokeflow", "slider": true},
            {"prop": "turbulence", "slider": true},
            {"prop": "drag", "slider": true},
            {"prop": "boid", "slider": true}
          ]
        },
        {
          "id": "PHYSICS_PT_viewport_display", "title": "Viewport Display", "closed": true, "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN'",
          "rows": [
            {"prop": "display_thickness"},
            {"prop": "display_interpolation", "enabled": "not (use_color_ramp and color_ramp_field == 'FLAGS')"},
            {"prop": "slice_per_voxel", "active": "not use_slice"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_viewport_display_slicing", "title": "Slice", "closed": true, "header_prop": "use_slice",
              "rows": [
                {"prop": "slice_axis", "active": "use_slice"},
                {"prop": "slice_depth", "slider": true, "active": "use_slice"},
                {"prop": "show_gridlines", "active": "use_slice and (display_interpolation == 'CLOSEST' or color_ramp_field == 'FLAGS')"}
              ]
            },
            {
              "id": "PHYSICS_PT_viewport_display_color", "title": "Grid Display", "closed": true, "header_prop": "use_color_ramp",
              "rows": [
                {"prop": "color_ramp_field", "active": "use_color_ramp"},
                {"prop": "color_ramp_field_scale", "active": "use_color_ramp", "when": "color_ramp_field != 'FLAGS'"},
                {"ramp": "color_ramp", "when": "color_ramp_field not in {'FLAGS', 'PRESSURE', 'PHI', 'PHI_IN', 'PHI_OUT', 'PHI_OBSTACLE'}", "active": "use_color_ramp"}
              ]
            },
            {
              "id": "PHYSICS_PT_viewport_display_debug", "title": "Vector Display", "closed": true, "header_prop": "show_velocity",
              "rows": [
                {"prop": "vector_display_type", "text": "Display As", "active": "show_velocity"},
                {"prop": "vector_show_mac_x", "heading": "MAC Grid", "when": "vector_display_type == 'MAC'", "active": "show_velocity"},
                {"prop": "vector_show_mac_y", "when": "vector_display_type == 'MAC'", "active": "show_velocity"},
                {"prop": "vector_show_mac_z", "when": "vector_display_type == 'MAC'", "active": "show_velocity"},
                {"prop": "vector_scale_with_magnitude", "when": "vector_display_type != 'MAC'", "active": "show_velocity"},
                {"prop": "vector_field", "active": "show_velocity"},
                {"prop": "vector_scale", "active": "show_velocity"},
                {"label": "Enable Guides first! Defaulting to Fluid Velocity", "icon": "STATUS_INFO", "when": "not use_guide and vector_field == 'GUIDE_VELOCITY'"}
              ]
            },
            {
              "id": "PHYSICS_PT_viewport_display_advanced", "title": "Advanced", "closed": true, "when": "use_slice and show_gridlines",
              "rows": [
                {"prop": "gridlines_color_field", "text": "Color Gridlines", "active": "(display_interpolation == 'CLOSEST' or color_ramp_field == 'FLAGS')"},
                {"prop": "gridlines_lower_bound", "when": "gridlines_color_field == 'RANGE' and use_color_ramp and color_ramp_field != 'FLAGS'", "active": "(display_interpolation == 'CLOSEST' or color_ramp_field == 'FLAGS')"},
                {"prop": "gridlines_upper_bound", "when": "gridlines_color_field == 'RANGE' and use_color_ramp and color_ramp_field != 'FLAGS'", "active": "(display_interpolation == 'CLOSEST' or color_ramp_field == 'FLAGS')"},
                {"prop": "gridlines_range_color", "when": "gridlines_color_field == 'RANGE' and use_color_ramp and color_ramp_field != 'FLAGS'", "active": "(display_interpolation == 'CLOSEST' or color_ramp_field == 'FLAGS')"},
                {"prop": "gridlines_cell_filter", "when": "gridlines_color_field == 'RANGE' and use_color_ramp and color_ramp_field != 'FLAGS'", "active": "(display_interpolation == 'CLOSEST' or color_ramp_field == 'FLAGS')"},
                {"label": "Enable Grid Display to use range highlighting!", "icon": "STATUS_INFO", "when": "gridlines_color_field == 'RANGE' and not use_color_ramp"},
                {"label": "Range highlighting for flags is not available!", "icon": "STATUS_INFO", "when": "gridlines_color_field == 'RANGE' and use_color_ramp and color_ramp_field == 'FLAGS'"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_fluid_domain_render", "title": "Render", "closed": true, "data": "fluid_modifier.domain_settings", "when": "fluid_modifier.fluid_type == 'DOMAIN' and domain_type == 'GAS'",
          "rows": [
            {"prop": "velocity_scale"}
          ]
        }
      ]
    },
    {
      "id": "PHYSICS_PT_softbody", "title": "Soft Body", "data": "soft_body_modifier.settings", "when": "object.type in {'MESH', 'LATTICE', 'CURVE', 'SURFACE', 'FONT'} and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "collision_collection"}
      ],
      "children": [
        {
          "id": "PHYSICS_PT_softbody_object", "title": "Object", "closed": true,
          "rows": [
            {"prop": "friction", "enabled": "not soft_body_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "mass", "enabled": "not soft_body_modifier.point_cache.is_baked"},
            {"prop": "vertex_group_mass", "text": "Control Point", "search": "object.vertex_groups", "enabled": "not soft_body_modifier.point_cache.is_baked"}
          ]
        },
        {
          "id": "PHYSICS_PT_softbody_simulation", "title": "Simulation", "closed": true,
          "rows": [
            {"prop": "speed", "enabled": "not soft_body_modifier.point_cache.is_baked"}
          ]
        },
        {
          "id": "PHYSICS_PT_softbody_cache", "title": "Cache", "closed": true, "data": "soft_body_modifier.point_cache", "each_context": "point_cache",
          "rows": [
            {"list": "point_caches", "active": "point_caches.active_index", "rows": 1, "add": "ptcache.add", "remove": "ptcache.remove"},
            {"prop": "index", "text": "Index", "when": "use_external"},
            {"prop": "filepath", "text": "Path", "when": "use_external"},
            {"prop": "info", "text": "-", "when": "use_external and info"},
            {"prop": "frame_start", "text": "Simulation Start", "when": "not use_external", "enabled": "not is_baked"},
            {"prop": "frame_end", "when": "not use_external", "enabled": "not is_baked"},
            {"prop": "frame_step", "when": "not use_external", "enabled": "not is_baked"},
            {"prop": "info", "text": "-", "when": "not use_external and info"},
            {"label": "Options are disabled until the file is saved", "when": "not use_external and not is_saved"},
            {"prop": "use_disk_cache", "when": "not use_external", "enabled": "not is_baked and is_saved"},
            {"prop": "use_library_path", "text": "Use Library Path", "when": "not use_external", "enabled": "not is_baked and is_saved", "active": "use_disk_cache"},
            {"separator": true, "when": "not use_external and object.library and not use_disk_cache"},
            {"label": "Linked object baking requires Disk Cache to be enabled", "when": "not use_external and object.library and not use_disk_cache"},
            {"operator": "ptcache.bake", "text": "Bake (Disk Cache mandatory)", "icon": "STATUS_ERROR", "when": "not use_external and object.override_library and not use_disk_cache", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.free_bake", "text": "Delete Bake", "when": "not use_external and not (object.override_library and not use_disk_cache) and is_baked", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.bake", "text": "Bake", "props": {"bake": true}, "when": "not use_external and not (object.override_library and not use_disk_cache) and not is_baked", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.bake", "text": "Calculate to Frame", "props": {"bake": false}, "when": "not use_external", "enabled": "not is_baked", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.bake_from_cache", "text": "Current Cache to Bake", "when": "not use_external", "enabled": "not is_baked", "active": "not (object.library and not use_disk_cache)"},
            {"operator": "ptcache.bake_all", "text": "Bake All Physics", "props": {"bake": true}, "when": "not use_external"},
            {"operator": "ptcache.free_bake_all", "text": "Delete All Bakes", "when": "not use_external"},
            {"operator": "ptcache.bake_all", "text": "Update All to Frame", "props": {"bake": false}, "when": "not use_external"}
          ]
        },
        {
          "id": "PHYSICS_PT_softbody_goal", "title": "Goal", "closed": true, "header_prop": "use_goal", "header_active": "not soft_body_modifier.point_cache.is_baked",
          "rows": [
            {"prop": "vertex_group_goal", "text": "Vertex Group", "search": "object.vertex_groups", "active": "use_goal and not soft_body_modifier.point_cache.is_baked"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_softbody_goal_settings", "title": "Settings", "closed": true,
              "rows": [
                {"prop": "goal_spring", "text": "Stiffness", "active": "use_goal and not soft_body_modifier.point_cache.is_baked"},
                {"prop": "goal_friction", "text": "Damping", "active": "use_goal and not soft_body_modifier.point_cache.is_baked"}
              ]
            },
            {
              "id": "PHYSICS_PT_softbody_goal_strengths", "title": "Strengths", "closed": true,
              "rows": [
                {"prop": "goal_default", "text": "Default", "slider": true, "active": "use_goal and not soft_body_modifier.point_cache.is_baked"},
                {"separator": true},
                {"prop": "goal_min", "text": "Min", "slider": true, "active": "use_goal and not soft_body_modifier.point_cache.is_baked"},
                {"prop": "goal_max", "text": "Max", "slider": true, "active": "use_goal and not soft_body_modifier.point_cache.is_baked"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_softbody_edge", "title": "Edges", "closed": true, "header_prop": "use_edges", "header_active": "not soft_body_modifier.point_cache.is_baked",
          "rows": [
            {"prop": "vertex_group_spring", "text": "Springs", "search": "object.vertex_groups", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "pull", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
            {"prop": "push", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "damping", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
            {"prop": "plastic", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
            {"prop": "bend", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "spring_length", "text": "Length", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "use_edge_collision", "text": "Edge", "heading": "Collision", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
            {"prop": "use_face_collision", "text": "Face", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_softbody_edge_aerodynamics", "title": "Aerodynamics", "closed": true,
              "rows": [
                {"prop": "aerodynamics_type", "text": "Type", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"},
                {"prop": "aero", "text": "Factor", "active": "use_edges and not soft_body_modifier.point_cache.is_baked"}
              ]
            },
            {
              "id": "PHYSICS_PT_softbody_edge_stiffness", "title": "Stiffness", "closed": true, "header_prop": "use_stiff_quads", "header_active": "not soft_body_modifier.point_cache.is_baked",
              "rows": [
                {"prop": "shear", "slider": true, "active": "use_edges and use_stiff_quads and not soft_body_modifier.point_cache.is_baked"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_softbody_collision", "title": "Self Collision", "closed": true, "header_prop": "use_self_collision", "header_active": "not soft_body_modifier.point_cache.is_baked",
          "rows": [
            {"prop": "collision_type", "text": "Calculation Type", "active": "use_self_collision and not soft_body_modifier.point_cache.is_baked"},
            {"separator": true},
            {"prop": "ball_size", "text": "Ball Size", "active": "use_self_collision and not soft_body_modifier.point_cache.is_baked"},
            {"prop": "ball_stiff", "text": "Stiffness", "active": "use_self_collision and not soft_body_modifier.point_cache.is_baked"},
            {"prop": "ball_damp", "text": "Dampening", "active": "use_self_collision and not soft_body_modifier.point_cache.is_baked"}
          ]
        },
        {
          "id": "PHYSICS_PT_softbody_solver", "title": "Solver", "closed": true,
          "rows": [
            {"prop": "step_min", "text": "Step Size Min", "active": "not soft_body_modifier.point_cache.is_baked"},
            {"prop": "step_max", "text": "Max", "active": "not soft_body_modifier.point_cache.is_baked"},
            {"prop": "use_auto_step", "text": "Auto-Step", "active": "not soft_body_modifier.point_cache.is_baked"},
            {"prop": "error_threshold", "active": "not soft_body_modifier.point_cache.is_baked"}
          ],
          "children": [
            {
              "id": "PHYSICS_PT_softbody_solver_diagnostics", "title": "Diagnostics", "closed": true,
              "rows": [
                {"prop": "use_diagnose", "active": "not soft_body_modifier.point_cache.is_baked"},
                {"prop": "use_estimate_matrix", "active": "not soft_body_modifier.point_cache.is_baked"}
              ]
            },
            {
              "id": "PHYSICS_PT_softbody_solver_helpers", "title": "Helpers", "closed": true,
              "rows": [
                {"prop": "choke", "active": "not soft_body_modifier.point_cache.is_baked"},
                {"prop": "fuzzy", "active": "not soft_body_modifier.point_cache.is_baked"}
              ]
            }
          ]
        },
        {
          "id": "PHYSICS_PT_softbody_field_weights", "title": "Field Weights", "closed": true, "data": "soft_body_modifier.settings.effector_weights",
          "rows": [
            {"prop": "collection"},
            {"prop": "gravity", "slider": true},
            {"prop": "all", "slider": true},
            {"prop": "force", "slider": true},
            {"prop": "vortex", "slider": true},
            {"prop": "magnetic", "slider": true},
            {"prop": "harmonic", "slider": true},
            {"prop": "charge", "slider": true},
            {"prop": "lennardjones", "slider": true},
            {"prop": "wind", "slider": true},
            {"prop": "curve_guide", "slider": true},
            {"prop": "texture", "slider": true},
            {"prop": "smokeflow", "slider": true},
            {"prop": "turbulence", "slider": true},
            {"prop": "drag", "slider": true},
            {"prop": "boid", "slider": true}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** The Particles tab (`properties_particle.py`), native: the particle systems list, the active
 * system's settings picker, and every particle panel in Blender's order with its poll (Emission,
 * Hair Dynamics with the system's own cloth, Cache with the point-cache context, Velocity,
 * Rotation, Physics, Render, Viewport Display, Children, Field Weights, Force Field Settings,
 * Vertex Groups, Textures, Hair Shape, Custom Properties). */
static const char *const k_properties_particles = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "PARTICLE_PT_context_particles", "hide_header": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"list": "particle_systems", "text": "Particle Systems", "active": "particle_systems.active_index", "icon": "PARTICLE_DATA", "rows": 3, "add": "object.particle_system_add", "remove": "object.particle_system_remove", "menu": "PARTICLE_MT_context_menu"},
        {"id_picker": "particle_systems.active.settings", "text": "-", "new": "particle.new", "when": "particle_systems.active and not particle_systems.active.settings.is_fluid", "enabled": "not particle_systems.active.settings or (particle_systems.active.settings.type == 'EMITTER' and particle_systems.active.settings.physics_type in {'NO', 'KEYED'}) or (not particle_systems.active.point_cache.is_baked and not particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"value_label": "'{:d} fluid particles for this frame'.format(C.particle_system.settings.count)", "text": "", "from": "properties_particle.py:223", "when": "particle_systems.active.settings and particle_systems.active.settings.is_fluid"},
        {"prop": "particle_systems.active.settings.type", "text": "-", "expand": true, "when": "particle_systems.active.settings and not particle_systems.active.settings.is_fluid", "enabled": "(particle_systems.active.settings.type == 'EMITTER' and particle_systems.active.settings.physics_type in {'NO', 'KEYED'}) or (not particle_systems.active.point_cache.is_baked and not particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"operator": "particle.edited_clear", "text": "Delete Edit", "when": "particle_systems.active.settings.type == 'HAIR' and particle_systems.active.is_edited"},
        {"prop": "particle_systems.active.settings.use_regrow_hair", "when": "particle_systems.active.settings.type == 'HAIR' and not particle_systems.active.is_edited", "enabled": "(particle_systems.active.settings.type == 'EMITTER' and particle_systems.active.settings.physics_type in {'NO', 'KEYED'}) or (not particle_systems.active.point_cache.is_baked and not particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "particle_systems.active.settings.use_advanced_hair", "when": "particle_systems.active.settings.type == 'HAIR' and not particle_systems.active.is_edited", "enabled": "(particle_systems.active.settings.type == 'EMITTER' and particle_systems.active.settings.physics_type in {'NO', 'KEYED'}) or (not particle_systems.active.point_cache.is_baked and not particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"operator": "particle.connect_hair", "props": {"all": false}, "when": "particle_systems.active.settings.type == 'HAIR' and particle_systems.active.is_edited and particle_systems.active.is_global_hair"},
        {"operator": "particle.connect_hair", "text": "Connect All", "props": {"all": true}, "when": "particle_systems.active.settings.type == 'HAIR' and particle_systems.active.is_edited and particle_systems.active.is_global_hair"},
        {"operator": "particle.disconnect_hair", "props": {"all": false}, "when": "particle_systems.active.settings.type == 'HAIR' and particle_systems.active.is_edited and not particle_systems.active.is_global_hair"},
        {"operator": "particle.disconnect_hair", "text": "Disconnect All", "props": {"all": true}, "when": "particle_systems.active.settings.type == 'HAIR' and particle_systems.active.is_edited and not particle_systems.active.is_global_hair"}
      ]
    },
    {
      "id": "PARTICLE_PT_emission", "title": "Emission", "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and not object.particle_systems.active.point_cache.use_external",
      "rows": [
        {"prop": "count", "active": "emit_from == 'VERT' or distribution != 'GRID'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and not object.particle_systems.active.has_multiple_caches"},
        {"prop": "object.particle_systems.active.seed", "active": "emit_from == 'VERT' or distribution != 'GRID'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and not object.particle_systems.active.has_multiple_caches"},
        {"prop": "hair_length", "when": "type == 'HAIR'", "active": "emit_from == 'VERT' or distribution != 'GRID'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and not object.particle_systems.active.has_multiple_caches"},
        {"prop": "hair_step", "when": "type == 'HAIR'", "active": "emit_from == 'VERT' or distribution != 'GRID'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and not object.particle_systems.active.has_multiple_caches"},
        {"prop": "frame_start", "text": "Frame Start", "when": "type != 'HAIR'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and not object.particle_systems.active.has_multiple_caches"},
        {"prop": "frame_end", "text": "End", "when": "type != 'HAIR'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and not object.particle_systems.active.has_multiple_caches"},
        {"prop": "lifetime", "when": "type != 'HAIR'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and not object.particle_systems.active.has_multiple_caches"},
        {"prop": "lifetime_random", "text": "Lifetime Randomness", "slider": true, "when": "type != 'HAIR'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and not object.particle_systems.active.has_multiple_caches"}
      ],
      "children": [
        {
          "id": "PARTICLE_PT_emission_source", "title": "Source", "closed": true, "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "emit_from"},
            {"prop": "use_modifier_stack"},
            {"prop": "distribution", "when": "emit_from in {'FACE', 'VOLUME'}"},
            {"prop": "use_emit_random", "text": "Random Order", "when": "emit_from == 'VERT' or distribution != 'GRID'"},
            {"prop": "invert_grid", "when": "emit_from != 'VERT' and distribution == 'GRID'"},
            {"prop": "hexagonal_grid", "when": "emit_from != 'VERT' and distribution == 'GRID'"},
            {"prop": "use_even_distribution", "when": "emit_from != 'VERT' and distribution != 'GRID'"},
            {"prop": "userjit", "text": "Particles/Face", "when": "emit_from in {'FACE', 'VOLUME'} and distribution == 'JIT'"},
            {"prop": "jitter_factor", "text": "Jittering Amount", "slider": true, "when": "emit_from in {'FACE', 'VOLUME'} and distribution == 'JIT'"},
            {"prop": "grid_resolution", "when": "emit_from in {'FACE', 'VOLUME'} and distribution == 'GRID'"},
            {"prop": "grid_random", "text": "Random", "slider": true, "when": "emit_from in {'FACE', 'VOLUME'} and distribution == 'GRID'"}
          ]
        }
      ]
    },
    {
      "id": "PARTICLE_PT_hair_dynamics", "title": "Hair Dynamics", "closed": true, "data": "object.particle_systems.active", "when": "settings and settings.type == 'HAIR' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "use_hair_dynamics", "header_preset": {"subdir": "hair_dynamics", "menu": "PARTICLE_PT_hair_dynamics_presets", "add": "particle.hair_dynamics_preset_add", "when": "object.particle_systems.active.cloth", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
      "rows": [
        {"label": "Hair dynamics disabled", "when": "not cloth"},
        {"prop": "cloth.settings.quality", "text": "Quality Steps", "slider": true, "when": "cloth", "enabled": "use_hair_dynamics and not point_cache.is_baked"},
        {"separator": true, "when": "cloth"},
        {"prop": "cloth.settings.pin_stiffness", "text": "Pin Goal Strength", "when": "cloth", "enabled": "use_hair_dynamics and not point_cache.is_baked"},
        {"separator": true, "when": "cloth"},
        {"value_label": "(lambda r: (' ' if not r.status else 'Success' if r.status == {'SUCCESS'} else 'No Convergence' if r.status - {'SUCCESS'} == {'NO_CONVERGENCE'} else 'ERROR') if r else None)(D.cloth.solver_result)", "text": "", "from": "properties_particle.py:430", "when": "cloth", "enabled": "use_hair_dynamics and not point_cache.is_baked"},
        {"value_label": "(lambda r: '{:d} .. {:d} (avg. {:d})'.format(r.min_iterations, r.max_iterations, int(r.avg_iterations)) if r else None)(D.cloth.solver_result)", "text": "Iterations", "from": "properties_particle.py:431", "when": "cloth", "enabled": "use_hair_dynamics and not point_cache.is_baked"},
        {"value_label": "(lambda r: '{:.5f} .. {:.5f} (avg. {:.5f})'.format(r.min_error, r.max_error, r.avg_error) if r else None)(D.cloth.solver_result)", "text": "Error", "from": "properties_particle.py:437", "when": "cloth", "enabled": "use_hair_dynamics and not point_cache.is_baked"}
      ],
      "children": [
        {
          "id": "PARTICLE_PT_hair_dynamics_collision", "title": "Collisions", "closed": true, "data": "object.particle_systems.active.cloth.collision_settings", "when": "object.particle_systems.active.cloth",
          "rows": [
            {"prop": "collision_quality", "text": "Quality", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"separator": true},
            {"prop": "distance_min", "text": "Distance", "slider": true, "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"prop": "impulse_clamp", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"prop": "collection", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"}
          ]
        },
        {
          "id": "PARTICLE_PT_hair_dynamics_structure", "title": "Structure", "closed": true, "data": "object.particle_systems.active.cloth.settings", "when": "object.particle_systems.active.cloth",
          "rows": [
            {"prop": "mass", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"prop": "bending_stiffness", "text": "Stiffness", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"prop": "object.particle_systems.active.settings.bending_random", "text": "Random", "slider": true, "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"prop": "bending_damping", "text": "Damping", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"}
          ]
        },
        {
          "id": "PARTICLE_PT_hair_dynamics_volume", "title": "Volume", "closed": true, "data": "object.particle_systems.active.cloth.settings", "when": "object.particle_systems.active.cloth",
          "rows": [
            {"prop": "air_damping", "text": "Air Drag", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"prop": "internal_friction", "slider": true, "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"prop": "voxel_cell_size", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"separator": true},
            {"prop": "density_target", "text": "Density Target", "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"},
            {"prop": "density_strength", "text": "Density Strength", "slider": true, "enabled": "object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked"}
          ]
        }
      ]
    },
    {
      "id": "PARTICLE_PT_cache", "title": "Cache", "closed": true, "data": "object.particle_systems.active.point_cache", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and object.particle_systems.active.settings and not object.particle_systems.active.settings.is_fluid and object.particle_systems.active.settings.physics_type not in {'NO', 'KEYED'} and (object.particle_systems.active.settings.type == 'EMITTER' or (object.particle_systems.active.settings.type == 'HAIR' and (object.particle_systems.active.use_hair_dynamics or is_baked)))", "each_context": "point_cache",
      "rows": [
        {"list": "point_caches", "text": "Point Caches", "active": "point_caches.active_index", "rows": 1, "add": "ptcache.add", "remove": "ptcache.remove"},
        {"prop": "use_external"},
        {"prop": "index", "text": "Index", "when": "use_external"},
        {"prop": "filepath", "text": "Path", "when": "use_external"},
        {"prop": "info", "text": "-", "when": "use_external and info"},
        {"prop": "frame_start", "text": "Simulation Start", "when": "not use_external and object.particle_systems.active.settings.type == 'HAIR'", "enabled": "not is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
        {"prop": "frame_end", "when": "not use_external and object.particle_systems.active.settings.type == 'HAIR'", "enabled": "not is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
        {"prop": "frame_step", "when": "not use_external", "enabled": "not (object.particle_systems.active.settings.type == 'HAIR') or (not is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "info", "text": "-", "when": "not use_external and info"},
        {"label": "Options are disabled until the file is saved", "when": "not use_external and not is_saved"},
        {"prop": "use_disk_cache", "when": "not use_external", "enabled": "not is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT' and is_saved"},
        {"prop": "use_library_path", "text": "Use Library Path", "when": "not use_external", "active": "use_disk_cache", "enabled": "not is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT' and is_saved"},
        {"label": "Linked object baking requires Disk Cache to be enabled", "when": "not use_external and object.library and not use_disk_cache"},
        {"operator": "ptcache.bake", "text": "Bake (Disk Cache mandatory)", "icon": "STATUS_ERROR", "when": "not use_external and object.override_library and not use_disk_cache", "active": "not (object.library and not use_disk_cache)"},
        {"operator": "ptcache.free_bake", "text": "Delete Bake", "when": "not use_external and not (object.override_library and not use_disk_cache) and is_baked", "active": "not (object.library and not use_disk_cache)"},
        {"operator": "ptcache.bake", "text": "Bake", "props": {"bake": true}, "when": "not use_external and not (object.override_library and not use_disk_cache) and not is_baked", "active": "not (object.library and not use_disk_cache)"},
        {"operator": "ptcache.bake", "text": "Calculate to Frame", "props": {"bake": false}, "when": "not use_external", "active": "not (object.library and not use_disk_cache)", "enabled": "not is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
        {"operator": "ptcache.bake_from_cache", "text": "Current Cache to Bake", "when": "not use_external", "active": "not (object.library and not use_disk_cache)", "enabled": "not is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
        {"operator": "ptcache.bake_all", "text": "Bake All Physics", "props": {"bake": true}, "when": "not use_external"},
        {"operator": "ptcache.free_bake_all", "text": "Delete All Bakes", "when": "not use_external"},
        {"operator": "ptcache.bake_all", "text": "Update All to Frame", "props": {"bake": false}, "when": "not use_external"}
      ]
    },
    {
      "id": "PARTICLE_PT_velocity", "title": "Velocity", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and (type != 'HAIR' or use_advanced_hair) and physics_type != 'BOIDS' and not object.particle_systems.active.point_cache.use_external",
      "rows": [
        {"prop": "normal_factor", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "tangent_factor", "text": "Tangent", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "tangent_phase", "text": "Tangent Phase", "slider": true, "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"separator": true},
        {"prop": "object_align_factor", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"separator": true},
        {"prop": "object_factor", "slider": true, "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "factor_random", "text": "Randomize", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"}
      ]
    },
    {
      "id": "PARTICLE_PT_rotation", "title": "Rotation", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and (type != 'HAIR' or use_advanced_hair) and physics_type != 'BOIDS' and not object.particle_systems.active.point_cache.use_external", "header_prop": "use_rotations", "header_enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')",
      "rows": [
        {"prop": "rotation_mode", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and use_rotations"},
        {"prop": "rotation_factor_random", "text": "Randomize", "slider": true, "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and use_rotations"},
        {"separator": true},
        {"prop": "phase_factor", "slider": true, "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and use_rotations"},
        {"prop": "phase_factor_random", "text": "Randomize Phase", "slider": true, "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and use_rotations"},
        {"prop": "use_dynamic_rotation", "when": "type != 'HAIR'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and use_rotations"}
      ],
      "children": [
        {
          "id": "PARTICLE_PT_rotation_angular_velocity", "title": "Angular Velocity", "closed": true, "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "angular_velocity_mode", "text": "Axis", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and use_rotations"},
            {"prop": "angular_velocity_factor", "text": "Amount", "active": "angular_velocity_mode != 'NONE'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and use_rotations"}
          ]
        }
      ]
    },
    {
      "id": "PARTICLE_PT_physics", "title": "Physics", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and (type != 'HAIR' or use_advanced_hair) and not object.particle_systems.active.point_cache.use_external",
      "rows": [
        {"prop": "physics_type", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "mass", "when": "physics_type != 'NO'", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "use_multiply_size_mass", "text": "Multiply Mass with Size", "when": "physics_type != 'NO'", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"separator": true, "when": "physics_type == 'FLUID'"},
        {"prop": "fluid.solver", "when": "physics_type == 'FLUID'", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "fluid.stiffness", "text": "Stiffness", "when": "physics_type == 'FLUID'", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "fluid.linear_viscosity", "text": "Viscosity", "when": "physics_type == 'FLUID'", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "fluid.buoyancy", "text": "Buoyancy", "slider": true, "when": "physics_type == 'FLUID'", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "keyed_loops", "text": "Loops", "when": "physics_type == 'KEYED'", "active": "not object.particle_systems.active.use_keyed_timing", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
        {"prop": "object.particle_systems.active.use_keyed_timing", "text": "Use Timing", "when": "physics_type == 'KEYED'", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"}
      ],
      "children": [
        {
          "id": "PARTICLE_PT_physics_boids_movement", "title": "Movement", "closed": true, "data": "object.particle_systems.active.settings.boids", "when": "object.particle_systems.active.settings.physics_type == 'BOIDS'",
          "rows": [
            {"prop": "use_flight"},
            {"prop": "use_land"},
            {"prop": "use_climb"},
            {"prop": "air_speed_max", "active": "use_flight"},
            {"prop": "air_speed_min", "slider": true, "active": "use_flight"},
            {"prop": "air_acc_max", "slider": true, "active": "use_flight"},
            {"prop": "air_ave_max", "slider": true, "active": "use_flight"},
            {"prop": "air_personal_space", "active": "use_flight"},
            {"prop": "land_smooth", "active": "(use_flight) and (use_land or use_climb)"},
            {"separator": true},
            {"prop": "land_speed_max", "active": "use_land or use_climb"},
            {"prop": "land_jump_speed", "active": "use_land or use_climb"},
            {"prop": "land_acc_max", "slider": true, "active": "use_land or use_climb"},
            {"prop": "land_ave_max", "slider": true, "active": "use_land or use_climb"},
            {"prop": "land_personal_space", "active": "use_land or use_climb"},
            {"prop": "land_stick_force", "active": "use_land or use_climb"},
            {"separator": true},
            {"prop": "object.particle_systems.active.settings.collision_collection"}
          ]
        },
        {
          "id": "PARTICLE_PT_physics_boids_battle", "title": "Battle", "closed": true, "data": "object.particle_systems.active.settings.boids", "when": "object.particle_systems.active.settings.physics_type == 'BOIDS'",
          "rows": [
            {"prop": "health"},
            {"prop": "strength"},
            {"prop": "aggression"},
            {"prop": "accuracy"},
            {"prop": "range"}
          ]
        },
        {
          "id": "PARTICLE_PT_physics_boids_misc", "title": "Misc", "closed": true, "data": "object.particle_systems.active.settings.boids", "when": "object.particle_systems.active.settings.physics_type == 'BOIDS'",
          "rows": [
            {"prop": "bank", "slider": true},
            {"prop": "pitch", "slider": true},
            {"prop": "height", "slider": true}
          ]
        },
        {
          "id": "PARTICLE_PT_physics_forces", "title": "Forces", "when": "physics_type in {'NEWTON', 'FLUID'}",
          "rows": [
            {"prop": "brownian_factor", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
            {"prop": "drag_factor", "slider": true, "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
            {"prop": "damping", "slider": true, "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"}
          ]
        },
        {
          "id": "PARTICLE_PT_physics_deflection", "title": "Deflection", "closed": true, "when": "physics_type in {'NEWTON', 'FLUID'}",
          "rows": [
            {"prop": "use_size_deflect", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
            {"prop": "use_die_on_collision", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
            {"prop": "collision_collection", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"}
          ]
        },
        {
          "id": "PARTICLE_PT_physics_integration", "title": "Integration", "closed": true, "when": "physics_type in {'NEWTON', 'FLUID'}",
          "rows": [
            {"prop": "integrator", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
            {"prop": "timestep", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
            {"prop": "subframes", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
            {"prop": "use_adaptive_subframes", "text": "Adaptive", "when": "physics_type == 'FLUID'", "enabled": "(type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')"},
            {"prop": "courant_target", "text": "Threshold", "when": "physics_type == 'FLUID'", "enabled": "((type == 'EMITTER' and physics_type in {'NO', 'KEYED'}) or (not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT')) and (use_adaptive_subframes)"}
          ]
        },
        {
          "id": "PARTICLE_PT_physics_relations", "title": "Relations", "closed": true, "data": "object.particle_systems.active", "when": "settings.physics_type in {'KEYED', 'BOIDS'}",
          "rows": [
            {"list": "targets", "text": "Targets", "active": "active_particle_target_index", "rows": 4, "add": "particle.new_target", "remove": "particle.target_remove"},
            {"operator": "particle.target_move_up", "icon": "TRIA_UP"},
            {"operator": "particle.target_move_down", "icon": "TRIA_DOWN"},
            {"prop": "active_particle_target.object", "when": "active_particle_target"},
            {"prop": "active_particle_target.system", "text": "System", "when": "active_particle_target"},
            {"prop": "active_particle_target.time", "when": "active_particle_target and settings.physics_type == 'KEYED'", "active": "use_keyed_timing"},
            {"prop": "active_particle_target.duration", "when": "active_particle_target and settings.physics_type == 'KEYED'", "active": "use_keyed_timing"},
            {"prop": "active_particle_target.alliance", "when": "active_particle_target and settings.physics_type == 'BOIDS'"}
          ]
        },
        {
          "id": "PARTICLE_PT_physics_fluid_springs", "title": "Springs", "closed": true, "data": "object.particle_systems.active.settings.fluid", "when": "object.particle_systems.active.settings.physics_type == 'FLUID' and solver == 'DDR'",
          "rows": [
            {"prop": "spring_force", "text": "Force"}
          ],
          "children": [
            {
              "id": "PARTICLE_PT_physics_fluid_springs_viscoelastic", "title": "Viscoelastic Springs", "closed": true, "when": "object.particle_systems.active.settings.physics_type == 'FLUID' and solver == 'DDR'", "header_prop": "use_viscoelastic_springs",
              "rows": [
                {"prop": "yield_ratio", "slider": true, "active": "use_viscoelastic_springs"},
                {"prop": "plasticity", "slider": true, "active": "use_viscoelastic_springs"},
                {"separator": true},
                {"prop": "use_initial_rest_length", "active": "use_viscoelastic_springs"},
                {"prop": "spring_frames", "text": "Frames", "active": "use_viscoelastic_springs"}
              ]
            },
            {
              "id": "PARTICLE_PT_physics_fluid_springs_advanced", "title": "Advanced", "closed": true, "when": "object.particle_systems.active.settings.physics_type == 'FLUID' and solver == 'DDR'",
              "rows": [
                {"prop": "rest_length", "slider": true, "when": "use_factor_rest_length"},
                {"prop": "rest_length", "when": "not use_factor_rest_length"},
                {"prop": "use_factor_rest_length"}
              ]
            }
          ]
        },
        {
          "id": "PARTICLE_PT_physics_fluid_advanced", "title": "Advanced", "closed": true, "data": "object.particle_systems.active.settings.fluid", "when": "object.particle_systems.active.settings.physics_type == 'FLUID'",
          "rows": [
            {"prop": "repulsion", "slider": true, "when": "(solver == 'DDR') and (use_factor_repulsion)"},
            {"prop": "repulsion", "when": "(solver == 'DDR') and (not use_factor_repulsion)"},
            {"prop": "use_factor_repulsion", "when": "solver == 'DDR'"},
            {"prop": "stiff_viscosity", "slider": true, "when": "(solver == 'DDR') and (use_factor_stiff_viscosity)"},
            {"prop": "stiff_viscosity", "when": "(solver == 'DDR') and (not use_factor_stiff_viscosity)"},
            {"prop": "use_factor_stiff_viscosity", "when": "solver == 'DDR'"},
            {"prop": "fluid_radius", "slider": true, "when": "use_factor_radius"},
            {"prop": "fluid_radius", "when": "not use_factor_radius"},
            {"prop": "use_factor_radius"},
            {"prop": "rest_density", "slider": true, "when": "use_factor_density"},
            {"prop": "rest_density", "when": "not use_factor_density"},
            {"prop": "use_factor_density"},
            {"value_label": "'{:g}'.format(pow(D.id_data.mass / D.rest_density, 1.0 / 3.0))", "text": "Spacing", "from": "properties_particle.py:832", "when": "solver == 'CLASSICAL'"}
          ]
        },
        {
          "id": "PARTICLE_PT_physics_fluid_interaction", "title": "Fluid Interaction", "closed": true, "data": "object.particle_systems.active", "when": "settings.physics_type == 'FLUID'",
          "rows": [
            {"list": "targets", "text": "Targets", "active": "active_particle_target_index", "rows": 4, "add": "particle.new_target", "remove": "particle.target_remove"},
            {"operator": "particle.target_move_up", "icon": "TRIA_UP"},
            {"operator": "particle.target_move_down", "icon": "TRIA_DOWN"},
            {"prop": "active_particle_target.object", "when": "active_particle_target"},
            {"prop": "active_particle_target.system", "text": "System", "when": "active_particle_target"}
          ]
        },
        {
          "id": "PARTICLE_PT_boidbrain", "title": "Boid Brain", "closed": true, "data": "object.particle_systems.active.settings.boids.active_boid_state", "when": "object.particle_systems.active.settings.physics_type == 'BOIDS' and not object.particle_systems.active.point_cache.use_external and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"list": "rules", "text": "Boid Rules", "active": "active_boid_rule_index", "rows": 4, "remove": "boid.rule_del", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"operator": "boid.rule_add", "icon": "ADD", "enum_menu": "type", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"operator": "boid.rule_move_up", "icon": "TRIA_UP", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"operator": "boid.rule_move_down", "icon": "TRIA_DOWN", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "ruleset_type", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "rule_fuzzy", "slider": true, "when": "ruleset_type == 'FUZZY'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.use_in_air", "when": "active_boid_rule", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.use_on_land", "when": "active_boid_rule", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.object", "when": "active_boid_rule and active_boid_rule.type == 'GOAL'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.use_predict", "when": "active_boid_rule and active_boid_rule.type == 'GOAL'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.object", "when": "active_boid_rule and active_boid_rule.type == 'AVOID'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.use_predict", "when": "active_boid_rule and active_boid_rule.type == 'AVOID'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.fear_factor", "when": "active_boid_rule and active_boid_rule.type == 'AVOID'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.use_avoid", "when": "active_boid_rule and active_boid_rule.type == 'AVOID_COLLISION'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.use_avoid_collision", "when": "active_boid_rule and active_boid_rule.type == 'AVOID_COLLISION'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.look_ahead", "when": "active_boid_rule and active_boid_rule.type == 'AVOID_COLLISION'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.object", "when": "active_boid_rule and active_boid_rule.type == 'FOLLOW_LEADER'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.distance", "when": "active_boid_rule and active_boid_rule.type == 'FOLLOW_LEADER'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.use_line", "when": "active_boid_rule and active_boid_rule.type == 'FOLLOW_LEADER'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.queue_count", "active": "active_boid_rule.use_line", "when": "active_boid_rule and active_boid_rule.type == 'FOLLOW_LEADER'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.speed", "slider": true, "when": "active_boid_rule and active_boid_rule.type == 'AVERAGE_SPEED'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.wander", "slider": true, "when": "active_boid_rule and active_boid_rule.type == 'AVERAGE_SPEED'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.level", "slider": true, "when": "active_boid_rule and active_boid_rule.type == 'AVERAGE_SPEED'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.distance", "when": "active_boid_rule and active_boid_rule.type == 'FIGHT'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"},
            {"prop": "active_boid_rule.flee_distance", "when": "active_boid_rule and active_boid_rule.type == 'FIGHT'", "enabled": "not object.particle_systems.active.point_cache.is_baked and not object.particle_systems.active.is_edited and object.mode != 'PARTICLE_EDIT'"}
          ]
        }
      ]
    },
    {
      "id": "PARTICLE_PT_render", "title": "Render", "closed": true, "data": "object.particle_systems.active.settings", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "render_type", "text": "Render As"},
        {"prop": "particle_size", "text": "Scale", "when": "(type == 'EMITTER' or is_fluid or (render_type in {'OBJECT', 'COLLECTION'} and type == 'HAIR')) and render_type != 'NONE'"},
        {"prop": "size_random", "text": "Scale Randomness", "slider": true, "when": "(type == 'EMITTER' or is_fluid or (render_type in {'OBJECT', 'COLLECTION'} and type == 'HAIR')) and render_type != 'NONE'"},
        {"prop": "material_slot", "text": "Material", "when": "render_type not in {'OBJECT', 'COLLECTION', 'NONE'}"},
        {"prop": "object.particle_systems.active.parent", "text": "Coordinate System", "when": "render_type not in {'OBJECT', 'COLLECTION', 'NONE'}"},
        {"separator": true},
        {"prop": "object.show_instancer_for_render", "text": "Show Emitter"}
      ],
      "children": [
        {
          "id": "PARTICLE_PT_render_path", "title": "Path", "when": "render_type == 'PATH'",
          "rows": [
            {"prop": "use_hair_bspline"},
            {"prop": "render_step", "text": "Steps"}
          ]
        },
        {
          "id": "PARTICLE_PT_render_path_timing", "title": "Timing", "closed": true, "when": "render_type == 'PATH'",
          "rows": [
            {"prop": "use_absolute_path_time"},
            {"prop": "path_start", "text": "Start", "slider": true, "when": "(type == 'HAIR' or object.particle_systems.active.point_cache.is_baked) and not use_absolute_path_time"},
            {"prop": "path_start", "text": "Start", "when": "(type == 'HAIR' or object.particle_systems.active.point_cache.is_baked) and use_absolute_path_time"},
            {"prop": "path_end", "text": "End", "slider": true, "when": "not use_absolute_path_time"},
            {"prop": "path_end", "text": "End", "when": "use_absolute_path_time"},
            {"prop": "length_random", "text": "Random", "slider": true}
          ]
        },
        {
          "id": "PARTICLE_PT_render_object", "title": "Object", "when": "render_type == 'OBJECT'",
          "rows": [
            {"prop": "instance_object", "text": "Instance Object"},
            {"prop": "use_global_instance", "text": "Global Coordinates"},
            {"prop": "use_rotation_instance", "text": "Object Rotation"},
            {"prop": "use_scale_instance", "text": "Object Scale"}
          ]
        },
        {
          "id": "PARTICLE_PT_render_collection", "title": "Collection", "when": "render_type == 'COLLECTION'",
          "rows": [
            {"prop": "instance_collection", "text": "Instance Collection"},
            {"prop": "use_whole_collection"},
            {"prop": "use_collection_pick_random", "active": "not use_whole_collection"},
            {"prop": "use_global_instance", "text": "Global Coordinates", "active": "not use_whole_collection"},
            {"prop": "use_rotation_instance", "text": "Object Rotation", "active": "not use_whole_collection"},
            {"prop": "use_scale_instance", "text": "Object Scale", "active": "not use_whole_collection"}
          ],
          "children": [
            {
              "id": "PARTICLE_PT_render_collection_use_count", "title": "Use Count", "closed": true, "when": "render_type == 'COLLECTION'", "header_prop": "use_collection_count", "header_active": "not use_whole_collection",
              "rows": [
                {"list": "instance_weights", "text": "Instance Weights", "active": "active_instanceweight_index", "list_active": "use_collection_count and not use_whole_collection", "add": "particle.dupliob_copy", "remove": "particle.dupliob_remove"},
                {"operator": "particle.dupliob_move_up", "icon": "TRIA_UP", "active": "use_collection_count and not use_whole_collection"},
                {"operator": "particle.dupliob_move_down", "icon": "TRIA_DOWN", "active": "use_collection_count and not use_whole_collection"},
                {"operator": "particle.dupliob_refresh", "icon": "FILE_REFRESH", "active": "use_collection_count and not use_whole_collection"},
                {"prop": "active_instanceweight.count", "when": "active_instanceweight", "active": "use_collection_count and not use_whole_collection"}
              ]
            }
          ]
        },
        {
          "id": "PARTICLE_PT_render_extra", "title": "Extra", "closed": true, "when": "render_type != 'NONE'",
          "rows": [
            {"prop": "use_parent_particles", "text": "Parent Particles"},
            {"prop": "show_unborn", "text": "Unborn"},
            {"prop": "use_dead", "text": "Dead"}
          ]
        }
      ]
    },
    {
      "id": "PARTICLE_PT_draw", "title": "Viewport Display", "closed": true, "data": "object.particle_systems.active.settings", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "display_method", "text": "Display As"},
        {"separator": true, "when": "display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')"},
        {"prop": "display_color", "text": "Color", "when": "display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')"},
        {"prop": "color_maximum", "text": "Fade Distance", "when": "(display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')) and (display_color in {'VELOCITY', 'ACCELERATION'})"},
        {"prop": "display_step", "text": "Strand Steps", "when": "(display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')) and (render_type == 'PATH' and display_method == 'RENDER')"},
        {"prop": "display_percentage", "text": "Amount", "slider": true, "when": "display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')"},
        {"prop": "display_size", "text": "Size", "when": "(display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')) and (display_method != 'RENDER' or render_type == 'HALO')"},
        {"label": "Display percentage makes dynamics inaccurate without baking", "when": "(display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')) and (display_percentage != 100 and ((type == 'HAIR' and object.particle_systems.active.use_hair_dynamics and not object.particle_systems.active.point_cache.is_baked) or (type != 'HAIR' and physics_type not in {'NO', 'KEYED'} and not object.particle_systems.active.point_cache.is_baked)))"},
        {"separator": true, "when": "display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')"},
        {"prop": "object.show_instancer_for_viewport", "text": "Show Emitter", "when": "display_method != 'NONE' and (render_type != 'NONE' or display_method != 'RENDER')"}
      ]
    },
    {
      "id": "PARTICLE_PT_children", "title": "Children", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "child_type", "text": "-", "expand": true},
        {"prop": "child_percent", "text": "Display Amount", "when": "child_type != 'NONE'"},
        {"prop": "rendered_child_count", "text": "Render Amount", "when": "child_type != 'NONE'"},
        {"separator": true, "when": "child_type != 'NONE'"},
        {"prop": "child_length", "slider": true, "when": "child_type != 'NONE'"},
        {"prop": "child_length_threshold", "slider": true, "when": "child_type != 'NONE'"},
        {"prop": "object.particle_systems.active.child_seed", "text": "Seed", "when": "child_type != 'NONE'"},
        {"separator": true, "when": "child_type != 'NONE'"},
        {"prop": "virtual_parents", "slider": true, "when": "(child_type != 'NONE') and (child_type == 'INTERPOLATED')"},
        {"prop": "create_long_hair_children", "when": "(child_type != 'NONE') and (child_type == 'INTERPOLATED')"},
        {"separator": true, "when": "(child_type != 'NONE') and (child_type != 'INTERPOLATED')"},
        {"prop": "child_size", "text": "Size", "when": "(child_type != 'NONE') and (child_type != 'INTERPOLATED')"},
        {"prop": "child_size_random", "text": "Randomize Size", "slider": true, "when": "(child_type != 'NONE') and (child_type != 'INTERPOLATED')"},
        {"separator": true, "when": "(child_type != 'NONE') and (child_type == 'SIMPLE')"},
        {"prop": "child_radius", "text": "Radius", "when": "(child_type != 'NONE') and (child_type == 'SIMPLE')"},
        {"prop": "child_roundness", "text": "Roundness", "slider": true, "when": "(child_type != 'NONE') and (child_type == 'SIMPLE')"}
      ],
      "children": [
        {
          "id": "PARTICLE_PT_children_parting", "title": "Parting", "closed": true, "when": "child_type == 'INTERPOLATED'",
          "rows": [
            {"label": "Parting not available with virtual parents", "when": "virtual_parents > 0"},
            {"prop": "child_parting_factor", "text": "Parting", "slider": true, "active": "virtual_parents <= 0"},
            {"prop": "child_parting_min", "text": "Min", "active": "virtual_parents <= 0"},
            {"prop": "child_parting_max", "text": "Max", "active": "virtual_parents <= 0"}
          ]
        },
        {
          "id": "PARTICLE_PT_children_clumping", "title": "Clumping", "closed": true, "when": "child_type != 'NONE'",
          "rows": [
            {"prop": "use_clump_curve"},
            {"curve": "clump_curve", "when": "use_clump_curve"},
            {"prop": "clump_factor", "slider": true, "when": "not use_clump_curve"},
            {"prop": "clump_shape", "slider": true, "when": "not use_clump_curve"},
            {"prop": "twist", "when": "child_type == 'SIMPLE'"},
            {"prop": "use_twist_curve", "when": "child_type == 'SIMPLE'"},
            {"curve": "twist_curve", "when": "child_type == 'SIMPLE' and use_twist_curve"}
          ],
          "children": [
            {
              "id": "PARTICLE_PT_children_clumping_noise", "title": "Clump Noise", "closed": true, "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "use_clump_noise",
              "rows": [
                {"prop": "clump_noise_size", "enabled": "use_clump_noise"}
              ]
            }
          ]
        },
        {
          "id": "PARTICLE_PT_children_roughness", "title": "Roughness", "closed": true, "when": "child_type != 'NONE'",
          "rows": [
            {"prop": "use_roughness_curve"},
            {"curve": "roughness_curve", "when": "use_roughness_curve"},
            {"prop": "roughness_1", "text": "Roughness", "when": "use_roughness_curve"},
            {"prop": "roughness_1", "text": "Uniform", "when": "not use_roughness_curve"},
            {"prop": "roughness_1_size", "text": "Size"},
            {"prop": "roughness_endpoint", "text": "Endpoint", "when": "not use_roughness_curve"},
            {"prop": "roughness_end_shape", "when": "not use_roughness_curve"},
            {"prop": "roughness_2", "text": "Random", "when": "not use_roughness_curve"},
            {"prop": "roughness_2_size", "text": "Size", "when": "not use_roughness_curve"},
            {"prop": "roughness_2_threshold", "slider": true, "when": "not use_roughness_curve"}
          ]
        },
        {
          "id": "PARTICLE_PT_children_kink", "title": "Kink", "closed": true, "when": "child_type != 'NONE'",
          "rows": [
            {"prop": "kink", "text": "Kink Type"},
            {"prop": "kink_amplitude", "text": "Amplitude", "when": "kink == 'SPIRAL'"},
            {"prop": "kink_amplitude_random", "text": "Randomize Amplitude", "slider": true, "when": "kink == 'SPIRAL'"},
            {"separator": true, "when": "kink == 'SPIRAL'"},
            {"prop": "kink_axis", "when": "kink == 'SPIRAL'"},
            {"prop": "kink_axis_random", "text": "Randomize Axis", "slider": true, "when": "kink == 'SPIRAL'"},
            {"separator": true, "when": "kink == 'SPIRAL'"},
            {"prop": "kink_frequency", "text": "Frequency", "when": "kink == 'SPIRAL'"},
            {"prop": "kink_shape", "text": "Shape", "slider": true, "when": "kink == 'SPIRAL'"},
            {"prop": "kink_extra_steps", "text": "Steps", "when": "kink == 'SPIRAL'"},
            {"prop": "kink_amplitude", "when": "kink in {'CURL', 'RADIAL', 'WAVE', 'BRAID'}"},
            {"prop": "kink_amplitude_clump", "text": "Clump", "slider": true, "when": "kink in {'CURL', 'RADIAL', 'WAVE', 'BRAID'}"},
            {"prop": "kink_flat", "slider": true, "when": "kink in {'CURL', 'RADIAL', 'WAVE', 'BRAID'}"},
            {"prop": "kink_frequency", "when": "kink in {'CURL', 'RADIAL', 'WAVE', 'BRAID'}"},
            {"prop": "kink_shape", "slider": true, "when": "kink in {'CURL', 'RADIAL', 'WAVE', 'BRAID'}"}
          ]
        }
      ]
    },
    {
      "id": "PARTICLE_PT_hair_shape", "title": "Hair Shape", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and type == 'HAIR'",
      "rows": [
        {"prop": "shape", "text": "Strand Shape", "slider": true},
        {"prop": "root_radius", "text": "Diameter Root"},
        {"prop": "tip_radius", "text": "Tip"},
        {"prop": "radius_scale"},
        {"prop": "use_close_tip"}
      ]
    },
    {
      "id": "PARTICLE_PT_field_weights", "title": "Field Weights", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "effector_weights.collection"},
        {"prop": "effector_weights.gravity", "slider": true},
        {"prop": "effector_weights.all", "slider": true},
        {"prop": "effector_weights.force", "slider": true},
        {"prop": "effector_weights.vortex", "slider": true},
        {"prop": "effector_weights.magnetic", "slider": true},
        {"prop": "effector_weights.harmonic", "slider": true},
        {"prop": "effector_weights.charge", "slider": true},
        {"prop": "effector_weights.lennardjones", "slider": true},
        {"prop": "effector_weights.wind", "slider": true},
        {"prop": "effector_weights.curve_guide", "slider": true},
        {"prop": "effector_weights.texture", "slider": true},
        {"prop": "effector_weights.smokeflow", "slider": true},
        {"prop": "effector_weights.turbulence", "slider": true},
        {"prop": "effector_weights.drag", "slider": true},
        {"prop": "effector_weights.boid", "slider": true},
        {"prop": "effector_weights.apply_to_hair_growing", "when": "type == 'HAIR'"},
        {"prop": "apply_effector_to_children", "when": "type == 'HAIR'"},
        {"prop": "effect_hair", "slider": true, "when": "type == 'HAIR'"}
      ]
    },
    {
      "id": "PARTICLE_PT_force_fields", "title": "Force Field Settings", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "use_self_effect"},
        {"prop": "effector_amount", "text": "Effector Amount"}
      ],
      "children": [
        {
          "id": "PARTICLE_PT_force_fields_type1", "title": "Type 1", "data": "object.particle_systems.active.settings.force_field_1", "when": "not object.particle_systems.active.settings.is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "type", "text": "Type 1"},
            {"prop": "linear_drag", "text": "Linear", "when": "(type != 'NONE') and (type == 'DRAG')"},
            {"prop": "strength", "when": "(type != 'NONE') and (type != 'DRAG')"},
            {"prop": "size", "when": "(type != 'NONE') and (type == 'TURBULENCE')"},
            {"prop": "flow", "when": "(type != 'NONE') and (type not in {'HARMONIC', 'DRAG'} and not (type == 'VORTEX' and shape != 'POINT'))"},
            {"prop": "harmonic_damping", "text": "Damping", "when": "(type != 'NONE') and (type == 'HARMONIC')"},
            {"prop": "rest_length", "when": "(type != 'NONE') and (type == 'HARMONIC')"},
            {"prop": "inflow", "when": "(type != 'NONE') and (type == 'VORTEX' and shape != 'POINT')"},
            {"prop": "quadratic_drag", "text": "Quadratic", "when": "(type != 'NONE') and (type == 'DRAG')"},
            {"prop": "apply_to_location", "text": "Location", "heading": "Affect", "when": "type != 'NONE'"},
            {"prop": "apply_to_rotation", "text": "Rotation", "when": "type != 'NONE'"},
            {"prop": "noise", "text": "Noise Amount", "when": "type != 'NONE'"},
            {"prop": "seed", "text": "Seed", "when": "type != 'NONE'"},
            {"prop": "use_global_coords", "text": "Global", "when": "(type != 'NONE') and (type == 'TURBULENCE')"},
            {"prop": "use_multiple_springs", "when": "(type != 'NONE') and (type == 'HARMONIC')"},
            {"prop": "use_gravity_falloff", "text": "Gravitation", "when": "(type != 'NONE') and (type == 'FORCE')"},
            {"prop": "use_absorption", "when": "type != 'NONE'"},
            {"prop": "wind_factor", "slider": true, "when": "type != 'NONE'"}
          ],
          "children": [
            {
              "id": "PARTICLE_PT_force_fields_type1_falloff", "title": "Falloff", "closed": true, "when": "not object.particle_systems.active.settings.is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
              "rows": [
                {"prop": "z_direction", "when": "type != 'NONE'"},
                {"prop": "falloff_power", "text": "Power", "when": "type != 'NONE'"},
                {"prop": "distance_min", "text": "Min Distance", "leading": "use_min_distance", "when": "type != 'NONE'"},
                {"prop": "distance_max", "text": "Max Distance", "leading": "use_max_distance", "when": "type != 'NONE'"}
              ]
            }
          ]
        },
        {
          "id": "PARTICLE_PT_force_fields_type2", "title": "Type 2", "data": "object.particle_systems.active.settings.force_field_2", "when": "not object.particle_systems.active.settings.is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
          "rows": [
            {"prop": "type", "text": "Type 2"},
            {"prop": "linear_drag", "text": "Linear", "when": "(type != 'NONE') and (type == 'DRAG')"},
            {"prop": "strength", "when": "(type != 'NONE') and (type != 'DRAG')"},
            {"prop": "size", "when": "(type != 'NONE') and (type == 'TURBULENCE')"},
            {"prop": "flow", "when": "(type != 'NONE') and (type not in {'HARMONIC', 'DRAG'} and not (type == 'VORTEX' and shape != 'POINT'))"},
            {"prop": "harmonic_damping", "text": "Damping", "when": "(type != 'NONE') and (type == 'HARMONIC')"},
            {"prop": "rest_length", "when": "(type != 'NONE') and (type == 'HARMONIC')"},
            {"prop": "inflow", "when": "(type != 'NONE') and (type == 'VORTEX' and shape != 'POINT')"},
            {"prop": "quadratic_drag", "text": "Quadratic", "when": "(type != 'NONE') and (type == 'DRAG')"},
            {"prop": "apply_to_location", "text": "Location", "heading": "Affect", "when": "type != 'NONE'"},
            {"prop": "apply_to_rotation", "text": "Rotation", "when": "type != 'NONE'"},
            {"prop": "noise", "text": "Noise Amount", "when": "type != 'NONE'"},
            {"prop": "seed", "text": "Seed", "when": "type != 'NONE'"},
            {"prop": "use_global_coords", "text": "Global", "when": "(type != 'NONE') and (type == 'TURBULENCE')"},
            {"prop": "use_multiple_springs", "when": "(type != 'NONE') and (type == 'HARMONIC')"},
            {"prop": "use_gravity_falloff", "text": "Gravitation", "when": "(type != 'NONE') and (type == 'FORCE')"},
            {"prop": "use_absorption", "when": "type != 'NONE'"},
            {"prop": "wind_factor", "slider": true, "when": "type != 'NONE'"}
          ],
          "children": [
            {
              "id": "PARTICLE_PT_force_fields_type2_falloff", "title": "Falloff", "closed": true, "when": "not object.particle_systems.active.settings.is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
              "rows": [
                {"prop": "z_direction", "when": "type != 'NONE'"},
                {"prop": "falloff_power", "text": "Power", "when": "type != 'NONE'"},
                {"prop": "distance_min", "text": "Min Distance", "leading": "use_min_distance", "when": "type != 'NONE'"},
                {"prop": "distance_max", "text": "Max Distance", "leading": "use_max_distance", "when": "type != 'NONE'"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "PARTICLE_PT_vertexgroups", "title": "Vertex Groups", "closed": true, "data": "object.particle_systems.active", "when": "settings and not settings.is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "vertex_group_density", "text": "Density", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_density", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert"}]},
        {"prop": "vertex_group_length", "text": "Length", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_length", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert"}]},
        {"prop": "vertex_group_clump", "text": "Clump", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_clump", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert"}]},
        {"prop": "vertex_group_kink", "text": "Kink", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_kink", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert"}]},
        {"prop": "vertex_group_roughness_1", "text": "Roughness 1", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_roughness_1", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert"}]},
        {"prop": "vertex_group_roughness_2", "text": "Roughness 2", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_roughness_2", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert"}]},
        {"prop": "vertex_group_roughness_end", "text": "Roughness End", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_roughness_end", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert"}]},
        {"prop": "vertex_group_twist", "text": "Twist", "search": "object.vertex_groups", "trailing": [{"prop": "invert_vertex_group_twist", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert"}]}
      ]
    },
    {
      "id": "PARTICLE_PT_textures", "title": "Textures", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"list": "texture_slots", "text": "Texture Slots", "active": "active_texture_index", "rows": 2, "move": "texture.slot_move", "move_prop": "type", "menu": "TEXTURE_MT_context_menu"},
        {"id_picker": "active_texture", "text": "-", "new": "texture.new", "when": "not active_texture"}
      ],
      "children": [
        {
          "id": "PARTICLE_PT_textures_slot", "title": "", "hide_header": true,
          "data": "object.particle_systems.active.settings.texture_slots[active_texture_index]",
          "when": "texture",
          "rows": [
            {"id_picker": "texture", "text": "-", "new": "texture.new"}
          ]
        }
      ]
    },
    {
      "id": "PARTICLE_PT_animation", "title": "Animation", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "animation_data.action", "text": "Action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    },
    {
      "id": "PARTICLE_PT_custom_props", "title": "Custom Properties", "closed": true, "data": "object.particle_systems.active.settings", "when": "not is_fluid and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "particle_system.settings"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

/** The Output tab (`properties_output.py`), native: Format (with its presets), Frame Range, Time
 * Stretching, Stereoscopy, Output with the image format settings written out from
 * `uiTemplateImageSettings` (Views, Color Management, Encoding, Video, Audio), Metadata, Post
 * Processing. */
static const char *const k_properties_output = R"JSON(
{
  "root": "scene",
  "sections": [
    {
      "id": "RENDER_PT_format", "title": "Format", "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_preset": {"subdir": "render", "menu": "RENDER_PT_format_presets", "add": "render.preset_add"},
      "rows": [
        {"prop": "resolution_x", "text": "Resolution X"},
        {"prop": "resolution_y", "text": "Y"},
        {"prop": "resolution_percentage", "text": "%", "slider": true},
        {"prop": "pixel_aspect_x", "text": "Aspect X"},
        {"prop": "pixel_aspect_y", "text": "Y"},
        {"prop": "use_border"},
        {"prop": "use_crop_to_border", "active": "use_border"},
        {"auto": "framerate"},
        {"prop": "fps", "when": "framerate_custom"},
        {"prop": "fps_base", "text": "Base", "when": "framerate_custom"}
      ]
    },
    {
      "id": "RENDER_PT_frame_range", "title": "Frame Range", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "frame_start", "text": "Frame Start"},
        {"prop": "frame_end", "text": "End"},
        {"prop": "frame_step", "text": "Step"}
      ],
      "children": [
        {
          "id": "RENDER_PT_time_stretching", "title": "Time Stretching", "closed": true, "data": "scene.render",
          "rows": [
            {"prop": "frame_map_old", "text": "Old"},
            {"prop": "frame_map_new", "text": "New"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_stereoscopy", "title": "Stereoscopy", "closed": true, "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "use_multiview",
      "rows": [
        {"prop": "views_format", "text": "-", "expand": true, "active": "use_multiview"},
        {"list": "stereo_views", "active": "views.active_index", "list_active": "use_multiview", "rows": 2, "icon": "RESTRICT_RENDER_OFF", "toggles": [{"prop": "use", "icon_on": "CHECKBOX_HLT", "icon_off": "CHECKBOX_DEHLT", "name": "Enabled"}], "when": "views_format == 'STEREO_3D'"},
        {"prop": "views.active.file_suffix", "when": "views_format == 'STEREO_3D'", "active": "use_multiview"},
        {"list": "views", "active": "views.active_index", "list_active": "use_multiview", "rows": 2, "icon": "RESTRICT_RENDER_OFF", "toggles": [{"prop": "use", "icon_on": "CHECKBOX_HLT", "icon_off": "CHECKBOX_DEHLT", "name": "Enabled"}], "add": "scene.render_view_add", "remove": "scene.render_view_remove", "when": "views_format != 'STEREO_3D'"},
        {"prop": "views.active.camera_suffix", "when": "views_format != 'STEREO_3D'", "active": "use_multiview"}
      ]
    },
    {
      "id": "RENDER_PT_output", "title": "Output", "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}", "header_prop": "save_output",
      "rows": [
        {"prop": "filepath", "text": "-", "active": "save_output"},
        {"prop": "use_file_extension", "heading": "Saving", "active": "save_output"},
        {"prop": "use_render_cache", "active": "save_output"},
        {"prop": "image_settings.media_type", "active": "save_output"},
        {"prop": "image_settings.file_format", "when": "image_settings.media_type == 'IMAGE'", "active": "save_output"},
        {"prop": "image_settings.color_mode", "text": "Color", "expand": true, "when": "image_settings.file_format != 'OPEN_EXR_MULTILAYER'", "active": "save_output"},
        {"prop": "image_settings.color_depth", "expand": true, "when": "image_settings.file_format in {'PNG', 'TIFF', 'OPEN_EXR', 'OPEN_EXR_MULTILAYER', 'DPX', 'JPEG2000', 'AVIF'}", "active": "save_output"},
        {"prop": "image_settings.quality", "slider": true, "when": "image_settings.file_format in {'JPEG', 'JPEG2000', 'WEBP', 'AVIF'}", "active": "save_output"},
        {"prop": "image_settings.compression", "slider": true, "when": "image_settings.file_format == 'PNG'", "active": "save_output"},
        {"prop": "image_settings.exr_codec", "when": "image_settings.file_format in {'OPEN_EXR', 'OPEN_EXR_MULTILAYER'}", "active": "save_output"},
        {"prop": "image_settings.quality", "slider": true, "when": "image_settings.file_format in {'OPEN_EXR', 'OPEN_EXR_MULTILAYER'} and image_settings.exr_codec in {'DWAA', 'DWAB'}", "active": "save_output"},
        {"prop": "image_settings.use_exr_interleave", "when": "image_settings.file_format == 'OPEN_EXR_MULTILAYER'", "active": "save_output"},
        {"prop": "image_settings.use_preview", "when": "image_settings.file_format in {'OPEN_EXR', 'OPEN_EXR_MULTILAYER'}", "active": "save_output"},
        {"prop": "image_settings.jpeg2k_codec", "when": "image_settings.file_format == 'JPEG2000'", "active": "save_output"},
        {"prop": "image_settings.use_jpeg2k_cinema_preset", "when": "image_settings.file_format == 'JPEG2000'", "active": "save_output"},
        {"prop": "image_settings.use_jpeg2k_cinema_48", "when": "image_settings.file_format == 'JPEG2000'", "active": "save_output"},
        {"prop": "image_settings.use_jpeg2k_ycc", "when": "image_settings.file_format == 'JPEG2000'", "active": "save_output"},
        {"prop": "image_settings.use_cineon_log", "when": "image_settings.file_format == 'DPX'", "active": "save_output"},
        {"label": "Hard coded Non-Linear, Gamma:1.7", "when": "image_settings.file_format == 'CINEON'", "active": "save_output"},
        {"prop": "image_settings.tiff_codec", "when": "image_settings.file_format == 'TIFF'", "active": "save_output"},
        {"prop": "use_overwrite", "heading": "Image Sequence", "when": "not is_movie_format", "active": "save_output"},
        {"prop": "use_placeholder", "when": "not is_movie_format", "active": "save_output"}
      ],
      "children": [
        {
          "id": "RENDER_PT_output_views", "title": "Views", "when": "use_multiview",
          "rows": [
            {"prop": "image_settings.views_format", "expand": true},
            {"prop": "image_settings.stereo_3d_format.display_mode", "when": "image_settings.views_format == 'STEREO_3D' and image_settings.file_format != 'OPEN_EXR_MULTILAYER'"},
            {"prop": "image_settings.stereo_3d_format.anaglyph_type", "when": "image_settings.views_format == 'STEREO_3D' and image_settings.file_format != 'OPEN_EXR_MULTILAYER' and image_settings.stereo_3d_format.display_mode == 'ANAGLYPH'"},
            {"prop": "image_settings.stereo_3d_format.interlace_type", "when": "image_settings.views_format == 'STEREO_3D' and image_settings.file_format != 'OPEN_EXR_MULTILAYER' and image_settings.stereo_3d_format.display_mode == 'INTERLACE'"},
            {"prop": "image_settings.stereo_3d_format.use_interlace_swap", "when": "image_settings.views_format == 'STEREO_3D' and image_settings.file_format != 'OPEN_EXR_MULTILAYER' and image_settings.stereo_3d_format.display_mode == 'INTERLACE'"},
            {"prop": "image_settings.stereo_3d_format.use_sidebyside_crosseyed", "when": "image_settings.views_format == 'STEREO_3D' and image_settings.file_format != 'OPEN_EXR_MULTILAYER' and image_settings.stereo_3d_format.display_mode == 'SIDEBYSIDE'"},
            {"prop": "image_settings.stereo_3d_format.use_squeezed_frame", "when": "image_settings.views_format == 'STEREO_3D' and image_settings.file_format != 'OPEN_EXR_MULTILAYER' and image_settings.stereo_3d_format.display_mode in {'SIDEBYSIDE', 'TOPBOTTOM'}"}
          ]
        },
        {
          "id": "RENDER_PT_output_color_management", "title": "Color Management", "closed": true, "data": "scene.render.image_settings",
          "rows": [
            {"prop": "color_management", "text": " ", "expand": true, "active": "scene.render.save_output"},
            {"prop": "linear_colorspace_settings.name", "text": "Color Space", "when": "has_linear_colorspace and color_management == 'OVERRIDE'", "active": "scene.render.save_output"},
            {"prop": "display_settings.display_device", "when": "not has_linear_colorspace and color_management == 'OVERRIDE'", "active": "scene.render.save_output"},
            {"separator": true, "when": "not has_linear_colorspace and color_management == 'OVERRIDE'"},
            {"prop": "view_settings.view_transform", "text": "View", "when": "not has_linear_colorspace and color_management == 'OVERRIDE'", "active": "scene.render.save_output"},
            {"prop": "view_settings.look", "text": "Look", "when": "not has_linear_colorspace and color_management == 'OVERRIDE'", "active": "scene.render.save_output"},
            {"prop": "view_settings.exposure", "slider": true, "when": "not has_linear_colorspace and color_management == 'OVERRIDE'", "active": "scene.render.save_output"},
            {"prop": "view_settings.gamma", "slider": true, "when": "not has_linear_colorspace and color_management == 'OVERRIDE'", "active": "scene.render.save_output"},
            {"prop": "view_settings.use_curve_mapping", "when": "not has_linear_colorspace and color_management == 'OVERRIDE'", "active": "scene.render.save_output"},
            {"curve": "view_settings.curve_mapping", "when": "not has_linear_colorspace and color_management == 'OVERRIDE' and (view_settings.use_curve_mapping)", "active": "scene.render.save_output"},
            {"prop": "view_settings.use_white_balance", "when": "not has_linear_colorspace and color_management == 'OVERRIDE'", "active": "scene.render.save_output"},
            {"prop": "view_settings.white_balance_temperature", "when": "not has_linear_colorspace and color_management == 'OVERRIDE' and (view_settings.use_white_balance)", "active": "scene.render.save_output"},
            {"prop": "view_settings.white_balance_tint", "slider": true, "when": "not has_linear_colorspace and color_management == 'OVERRIDE' and (view_settings.use_white_balance)", "active": "scene.render.save_output"},
            {"prop": "scene.display_settings.display_device", "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE'", "enabled": "False", "active": "scene.render.save_output"},
            {"separator": true, "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE'"},
            {"prop": "scene.view_settings.view_transform", "text": "View", "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE'", "enabled": "False", "active": "scene.render.save_output"},
            {"prop": "scene.view_settings.look", "text": "Look", "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE'", "enabled": "False", "active": "scene.render.save_output"},
            {"prop": "scene.view_settings.exposure", "slider": true, "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE'", "enabled": "False", "active": "scene.render.save_output"},
            {"prop": "scene.view_settings.gamma", "slider": true, "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE'", "enabled": "False", "active": "scene.render.save_output"},
            {"prop": "scene.view_settings.use_curve_mapping", "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE'", "enabled": "False", "active": "scene.render.save_output"},
            {"curve": "scene.view_settings.curve_mapping", "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE' and (scene.view_settings.use_curve_mapping)", "enabled": "False", "active": "scene.render.save_output"},
            {"prop": "scene.view_settings.use_white_balance", "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE'", "enabled": "False", "active": "scene.render.save_output"},
            {"prop": "scene.view_settings.white_balance_temperature", "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE' and (scene.view_settings.use_white_balance)", "enabled": "False", "active": "scene.render.save_output"},
            {"prop": "scene.view_settings.white_balance_tint", "slider": true, "when": "not has_linear_colorspace and color_management == 'FOLLOW_SCENE' and (scene.view_settings.use_white_balance)", "enabled": "False", "active": "scene.render.save_output"}
          ]
        },
        {
          "id": "RENDER_PT_output_pixel_density", "title": "Pixel Density", "closed": true,
          "rows": [
            {"prop": "ppm_factor", "text": "Pixels", "active": "save_output"},
            {"operator": "wm.call_menu", "props": {"name": "RENDER_MT_pixeldensity_presets"}, "text": "Unit", "active": "save_output"},
            {"prop": "ppm_base", "text": "Base", "active": "save_output"}
          ]
        },
        {
          "id": "RENDER_PT_encoding", "title": "Encoding", "closed": true, "when": "image_settings.file_format == 'FFMPEG'", "header_preset": {"subdir": "ffmpeg", "menu": "RENDER_PT_ffmpeg_presets", "operator": "script.python_file_run"},
          "rows": [
            {"prop": "ffmpeg.format"},
            {"prop": "ffmpeg.use_autosplit"}
          ],
          "children": [
            {
              "id": "RENDER_PT_encoding_video", "title": "Video", "when": "image_settings.file_format == 'FFMPEG'",
              "rows": [
                {"prop": "ffmpeg.codec", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'}"},
                {"label": "HDR needs H.265 or AV1", "icon": "STATUS_ERROR", "when": "not (ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec == 'NONE') and ((image_settings.color_management == 'OVERRIDE' and image_settings.view_settings.is_hdr) or (image_settings.color_management != 'OVERRIDE' and scene.view_settings.is_hdr)) and (not (ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'}) or ffmpeg.codec not in {'H265', 'AV1'})"},
                {"prop": "image_settings.color_depth", "expand": true, "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec in {'H264', 'H265', 'AV1', 'PRORES', 'FFV1'}"},
                {"label": "HDR needs 10 or 12 bits", "icon": "STATUS_ERROR", "when": "not (ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec == 'NONE') and ((image_settings.color_management == 'OVERRIDE' and image_settings.view_settings.is_hdr) or (image_settings.color_management != 'OVERRIDE' and scene.view_settings.is_hdr)) and image_settings.color_depth not in {'10', '12'}"},
                {"prop": "image_settings.display_settings.display_device", "text": "Color Space", "enabled": "False", "when": "not (ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec == 'NONE') and image_settings.color_management == 'OVERRIDE'"},
                {"prop": "scene.display_settings.display_device", "text": "Color Space", "enabled": "False", "when": "not (ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec == 'NONE') and image_settings.color_management != 'OVERRIDE'"},
                {"prop": "ffmpeg.use_lossless_output", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec == 'DNXHD'"},
                {"prop": "ffmpeg.ffmpeg_prores_profile", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec == 'PRORES'"},
                {"prop": "ffmpeg.constant_rate_factor", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'}"},
                {"prop": "ffmpeg.custom_constant_rate_factor", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'} and ffmpeg.constant_rate_factor == 'CUSTOM'"},
                {"prop": "ffmpeg.ffmpeg_preset", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'DNXHD', 'FFV1', 'HUFFYUV', 'PNG', 'PRORES', 'QTRLE'}"},
                {"prop": "ffmpeg.gopsize", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'DNXHD', 'HUFFYUV', 'PNG', 'PRORES'}"},
                {"prop": "ffmpeg.max_b_frames", "text": "Max B-frames", "leading": "ffmpeg.use_max_b_frames", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'DNXHD', 'HUFFYUV', 'PNG', 'PRORES', 'FFV1', 'QTRLE'}"},
                {"prop": "ffmpeg.video_bitrate", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'FFV1', 'HUFFYUV', 'PNG', 'PRORES', 'QTRLE'} and (ffmpeg.codec not in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'} or ffmpeg.constant_rate_factor == 'NONE')"},
                {"prop": "ffmpeg.minrate", "text": "Minimum", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'FFV1', 'HUFFYUV', 'PNG', 'PRORES', 'QTRLE'} and (ffmpeg.codec not in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'} or ffmpeg.constant_rate_factor == 'NONE') and ffmpeg.codec != 'DNXHD'"},
                {"prop": "ffmpeg.maxrate", "text": "Maximum", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'FFV1', 'HUFFYUV', 'PNG', 'PRORES', 'QTRLE'} and (ffmpeg.codec not in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'} or ffmpeg.constant_rate_factor == 'NONE') and ffmpeg.codec != 'DNXHD'"},
                {"prop": "ffmpeg.buffersize", "text": "Buffer", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'FFV1', 'HUFFYUV', 'PNG', 'PRORES', 'QTRLE'} and (ffmpeg.codec not in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'} or ffmpeg.constant_rate_factor == 'NONE') and ffmpeg.codec != 'DNXHD'"},
                {"separator": true, "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'FFV1', 'HUFFYUV', 'PNG', 'PRORES', 'QTRLE'} and (ffmpeg.codec not in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'} or ffmpeg.constant_rate_factor == 'NONE') and ffmpeg.codec != 'DNXHD'"},
                {"prop": "ffmpeg.muxrate", "text": "Mux Rate", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'FFV1', 'HUFFYUV', 'PNG', 'PRORES', 'QTRLE'} and (ffmpeg.codec not in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'} or ffmpeg.constant_rate_factor == 'NONE') and ffmpeg.codec != 'DNXHD'"},
                {"prop": "ffmpeg.packetsize", "text": "Mux Packet Size", "when": "ffmpeg.format in {'AVI', 'QUICKTIME', 'MKV', 'OGG', 'MPEG4', 'WEBM'} and ffmpeg.codec not in {'NONE', 'FFV1', 'HUFFYUV', 'PNG', 'PRORES', 'QTRLE'} and (ffmpeg.codec not in {'H264', 'H265', 'MPEG4', 'WEBM', 'AV1'} or ffmpeg.constant_rate_factor == 'NONE') and ffmpeg.codec != 'DNXHD'"}
              ]
            },
            {
              "id": "RENDER_PT_encoding_audio", "title": "Audio", "when": "image_settings.file_format == 'FFMPEG'",
              "rows": [
                {"prop": "ffmpeg.audio_codec", "text": "Audio Codec"},
                {"prop": "ffmpeg.audio_channels", "when": "ffmpeg.audio_codec != 'NONE'"},
                {"prop": "ffmpeg.audio_mixrate", "text": "Sample Rate", "when": "ffmpeg.audio_codec != 'NONE'"},
                {"prop": "ffmpeg.audio_bitrate", "when": "ffmpeg.audio_codec not in {'NONE', 'FLAC', 'PCM'}"},
                {"prop": "ffmpeg.audio_volume", "slider": true, "when": "ffmpeg.audio_codec != 'NONE'"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_stamp", "title": "Metadata", "closed": true, "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "metadata_input", "when": "use_sequencer"},
        {"prop": "use_stamp_date", "text": "Date", "heading": "Include"},
        {"prop": "use_stamp_time", "text": "Time"},
        {"prop": "use_stamp_render_time", "text": "Render Time"},
        {"prop": "use_stamp_frame", "text": "Frame"},
        {"prop": "use_stamp_frame_range", "text": "Frame Range"},
        {"prop": "use_stamp_memory", "text": "Memory"},
        {"prop": "use_stamp_hostname", "text": "Hostname"},
        {"prop": "use_stamp_camera", "text": "Camera"},
        {"prop": "use_stamp_lens", "text": "Lens"},
        {"prop": "use_stamp_scene", "text": "Scene"},
        {"prop": "use_stamp_marker", "text": "Marker"},
        {"prop": "use_stamp_filename", "text": "Filename"},
        {"prop": "use_stamp_sequencer_strip", "text": "Strip Name", "when": "use_sequencer"}
      ],
      "children": [
        {
          "id": "RENDER_PT_stamp_note", "title": "Note", "closed": true, "header_prop": "use_stamp_note",
          "rows": [
            {"prop": "stamp_note_text", "text": "-", "active": "use_stamp_note"}
          ]
        },
        {
          "id": "RENDER_PT_stamp_burn", "title": "Burn Into Image", "closed": true, "header_prop": "use_stamp",
          "rows": [
            {"prop": "stamp_font_size", "text": "Font Size", "active": "use_stamp"},
            {"prop": "stamp_foreground", "slider": true, "active": "use_stamp"},
            {"prop": "stamp_background", "slider": true, "active": "use_stamp"},
            {"prop": "use_stamp_labels", "text": "Include Labels", "active": "use_stamp"}
          ]
        }
      ]
    },
    {
      "id": "RENDER_PT_post_processing", "title": "Post Processing", "closed": true, "data": "scene.render", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH'}",
      "rows": [
        {"prop": "use_compositing", "heading": "Pipeline"},
        {"prop": "use_sequencer"},
        {"prop": "dither_intensity", "text": "Dither", "slider": true}
      ]
    },
    {
      "id": "CYCLES_PT_post_processing", "title": "Post Processing", "closed": true, "data": "scene.render", "when": "engine == 'CYCLES'",
      "rows": [
        {"prop": "use_compositing", "heading": "Pipeline"},
        {"prop": "use_sequencer"},
        {"prop": "dither_intensity", "text": "Dither", "slider": true}
      ]
    }
  ]
}
)JSON";

/** The View Layer tab (`properties_view_layer.py`, Cycles' and EEVEE's passes), native: View
 * Layer, Passes (Data, Light, Cryptomatte, Shader AOV and Light Groups lists), Filter, Override,
 * by engine. Blender's own tab while Freestyle is on. */
static const char *const k_properties_view_layer = R"JSON(
{
  "root": "view_layer",
  "sections": [
    {
      "id": "VIEWLAYER_PT_context_layer", "hide_header": true, "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "window.view_layer", "text": "-", "search": "scene.view_layers"},
        {"prop": "name", "text": "Name", "icon": "RENDER_RESULT"},
        {"operator": "scene.view_layer_add", "enum_menu": "type", "icon": "DUPLICATE"},
        {"operator": "scene.view_layer_remove", "icon": "X"}
      ]
    },
    {
      "id": "VIEWLAYER_PT_layer", "title": "View Layer", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "use", "text": "Use for Rendering"},
        {"prop": "scene.render.use_single_layer", "text": "Render Single Layer"}
      ]
    },
    {
      "id": "VIEWLAYER_PT_layer_passes", "title": "Passes", "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH'}",
      "rows": [
      ],
      "children": [
        {
          "id": "VIEWLAYER_PT_workbench_layer_passes_data", "title": "Data", "when": "engine == 'BLENDER_WORKBENCH'",
          "rows": [
            {"prop": "use_pass_combined"},
            {"prop": "use_pass_z"},
            {"prop": "use_pass_grease_pencil", "text": "Grease Pencil"}
          ]
        },
        {
          "id": "VIEWLAYER_PT_eevee_layer_passes_data", "title": "Data", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "use_pass_combined"},
            {"prop": "use_pass_z"},
            {"prop": "use_pass_mist"},
            {"prop": "use_pass_normal"},
            {"prop": "use_pass_position"},
            {"prop": "use_pass_vector", "active": "not scene.render.use_motion_blur"},
            {"prop": "use_pass_grease_pencil", "text": "Grease Pencil"},
            {"prop": "eevee.denoising_store_passes", "text": "Denoising Data", "heading": "Denoising", "when": "preferences.view.show_developer_ui"},
            {"prop": "eevee.denoising_pass_use_albedo_roughness_weighting", "text": "Albedo Roughness Weighting", "active": "eevee.denoising_store_passes", "when": "preferences.view.show_developer_ui"},
            {"prop": "eevee.denoising_store_passes", "text": "Denoising Data", "when": "not preferences.view.show_developer_ui"}
          ]
        },
        {
          "id": "VIEWLAYER_PT_eevee_layer_passes_light", "title": "Light", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "use_pass_diffuse_direct", "text": "Light", "heading": "Diffuse"},
            {"prop": "use_pass_diffuse_color", "text": "Color"},
            {"prop": "use_pass_glossy_direct", "text": "Light", "heading": "Specular"},
            {"prop": "use_pass_glossy_color", "text": "Color"},
            {"prop": "eevee.use_pass_volume_direct", "text": "Light", "heading": "Volume"},
            {"prop": "use_pass_emit", "text": "Emission", "heading": "Other"},
            {"prop": "use_pass_environment"},
            {"prop": "use_pass_shadow"},
            {"prop": "use_pass_ambient_occlusion", "text": "Ambient Occlusion"},
            {"prop": "eevee.use_pass_transparent", "text": "Transparent"},
            {"prop": "eevee.ambient_occlusion_distance", "text": "Occlusion Distance", "active": "use_pass_ambient_occlusion"}
          ]
        },
        {
          "id": "VIEWLAYER_PT_layer_passes_cryptomatte", "title": "Cryptomatte", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"prop": "use_pass_cryptomatte_object", "text": "Object"},
            {"prop": "use_pass_cryptomatte_material", "text": "Material"},
            {"prop": "use_pass_cryptomatte_asset", "text": "Asset"},
            {"prop": "pass_cryptomatte_depth", "text": "Levels", "active": "use_pass_cryptomatte_object or use_pass_cryptomatte_material or use_pass_cryptomatte_asset"}
          ]
        },
        {
          "id": "VIEWLAYER_PT_layer_passes_aov", "title": "Shader AOV", "when": "engine == 'BLENDER_EEVEE'",
          "rows": [
            {"list": "aovs", "text": "Shader AOV", "active": "active_aov_index", "rows": 3, "detail": ["type"], "add": "scene.view_layer_add_aov", "remove": "scene.view_layer_remove_aov"},
            {"label": "Conflicts with another render pass with the same name", "icon": "STATUS_ERROR", "when": "active_aov and not active_aov.is_valid"}
          ]
        },
        {
          "id": "VIEWLAYER_PT_layer_passes_lightgroups", "title": "Light Groups", "when": "engine == 'CYCLES'",
          "rows": [
            {"list": "lightgroups", "text": "Light Groups", "active": "active_lightgroup_index", "rows": 3, "add": "scene.view_layer_add_lightgroup", "remove": "scene.view_layer_remove_lightgroup", "menu": "VIEWLAYER_MT_lightgroup_sync"}
          ]
        }
      ]
    },
    {
      "id": "VIEWLAYER_PT_filter", "title": "Filter", "closed": true, "when": "engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "use_sky", "text": "Environment", "heading": "Include"},
        {"prop": "use_solid", "text": "Surfaces"},
        {"prop": "use_strand", "text": "Curves"},
        {"prop": "use_volumes", "text": "Volumes"},
        {"prop": "use_grease_pencil", "text": "Grease Pencil"},
        {"prop": "use_motion_blur", "text": "Motion Blur", "heading": "Use", "active": "scene.render.use_motion_blur"}
      ]
    },
    {
      "id": "VIEWLAYER_PT_override", "title": "Override", "closed": true, "when": "engine in {'BLENDER_EEVEE', 'CYCLES'}",
      "rows": [
        {"prop": "material_override"},
        {"prop": "world_override"},
        {"prop": "samples"}
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_passes", "title": "Passes", "when": "engine == 'CYCLES'",
      "rows": [
      ],
      "children": [
        {
          "id": "CYCLES_RENDER_PT_passes_data", "title": "Data",
          "rows": [
            {"prop": "use_pass_combined", "heading": "Include"},
            {"prop": "use_pass_z"},
            {"prop": "use_pass_mist"},
            {"prop": "use_pass_position"},
            {"prop": "use_pass_normal"},
            {"prop": "use_pass_vector", "active": "not scene.render.use_motion_blur"},
            {"prop": "use_pass_uv"},
            {"prop": "use_pass_grease_pencil", "text": "Grease Pencil"},
            {"prop": "cycles.denoising_store_passes", "text": "Data Passes", "heading": "Denoising", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "cycles.denoising_store_motion_passes", "text": "Motion", "active": "cycles.denoising_store_passes", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "cycles.denoising_pass_follow_reflections", "text": "Follow Reflections", "active": "cycles.denoising_store_passes", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "cycles.denoising_pass_use_albedo_roughness_weighting", "text": "Albedo Roughness Weighting", "active": "cycles.denoising_store_passes", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "cycles.denoising_store_passes", "text": "Denoising Data", "when": "not (preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui)"},
            {"prop": "use_pass_object_index", "heading": "Indexes"},
            {"prop": "use_pass_material_index"},
            {"prop": "cycles.pass_debug_sample_count", "text": "Sample Count", "heading": "Debug"},
            {"prop": "cycles.pass_render_time", "text": "Render Time", "enabled": "scene.cycles.device == 'CPU'"},
            {"prop": "pass_alpha_threshold", "slider": true}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_passes_light", "title": "Light",
          "rows": [
            {"prop": "use_pass_diffuse_direct", "text": "Direct", "heading": "Diffuse"},
            {"prop": "use_pass_diffuse_indirect", "text": "Indirect"},
            {"prop": "use_pass_diffuse_color", "text": "Color"},
            {"prop": "use_pass_glossy_direct", "text": "Direct", "heading": "Glossy"},
            {"prop": "use_pass_glossy_indirect", "text": "Indirect"},
            {"prop": "use_pass_glossy_color", "text": "Color"},
            {"prop": "use_pass_transmission_direct", "text": "Direct", "heading": "Transmission"},
            {"prop": "use_pass_transmission_indirect", "text": "Indirect"},
            {"prop": "use_pass_transmission_color", "text": "Color"},
            {"prop": "cycles.use_pass_volume_direct", "text": "Direct", "heading": "Volume"},
            {"prop": "cycles.use_pass_volume_indirect", "text": "Indirect"},
            {"prop": "cycles.use_pass_volume_scatter", "text": "Scatter", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "cycles.use_pass_volume_transmit", "text": "Transmit", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "cycles.use_pass_volume_majorant", "text": "Majorant", "when": "preferences.experimental.use_cycles_debug and preferences.view.show_developer_ui"},
            {"prop": "use_pass_emit", "text": "Emission", "heading": "Other"},
            {"prop": "use_pass_environment"},
            {"prop": "use_pass_ambient_occlusion", "text": "Ambient Occlusion"},
            {"prop": "cycles.use_pass_shadow_catcher"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_passes_crypto", "title": "Cryptomatte",
          "rows": [
            {"prop": "use_pass_cryptomatte_object", "text": "Object"},
            {"prop": "use_pass_cryptomatte_material", "text": "Material"},
            {"prop": "use_pass_cryptomatte_asset", "text": "Asset"},
            {"prop": "pass_cryptomatte_depth", "text": "Levels", "active": "use_pass_cryptomatte_object or use_pass_cryptomatte_material or use_pass_cryptomatte_asset"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_passes_aov", "title": "Shader AOV",
          "rows": [
            {"list": "aovs", "text": "Shader AOV", "active": "active_aov_index", "rows": 3, "detail": ["type"], "add": "scene.view_layer_add_aov", "remove": "scene.view_layer_remove_aov"},
            {"label": "Conflicts with another render pass with the same name", "icon": "STATUS_ERROR", "when": "active_aov and not active_aov.is_valid"}
          ]
        },
        {
          "id": "CYCLES_RENDER_PT_passes_lightgroups", "title": "Light Groups",
          "rows": [
            {"list": "lightgroups", "text": "Light Groups", "active": "active_lightgroup_index", "rows": 3, "add": "scene.view_layer_add_lightgroup", "remove": "scene.view_layer_remove_lightgroup", "menu": "VIEWLAYER_MT_lightgroup_sync"}
          ]
        }
      ]
    },
    {
      "id": "CYCLES_RENDER_PT_filter", "title": "Filter", "closed": true, "when": "engine == 'CYCLES'",
      "rows": [
        {"prop": "use_sky", "text": "Environment", "heading": "Include"},
        {"prop": "use_solid", "text": "Surfaces"},
        {"prop": "use_strand", "text": "Curves"},
        {"prop": "use_volumes", "text": "Volumes"},
        {"prop": "use_grease_pencil", "text": "Grease Pencil"},
        {"prop": "use_motion_blur", "text": "Motion Blur", "heading": "Use", "active": "scene.render.use_motion_blur"},
        {"prop": "cycles.use_denoising", "text": "Denoising", "active": "scene.cycles.use_denoising"}
      ]
    },
    {
      "id": "VIEWLAYER_PT_layer_custom_props", "title": "Custom Properties", "closed": true,
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "view_layer"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

/** The Scene tab (`properties_scene.py`), native: Scene (camera, background scene, active clip),
 * Units, Keying Sets (the sets and their paths), Audio, Gravity, Simulation, Rigid Body World
 * (Settings, Cache with the point-cache context, Field Weights), Light Probes, Animation, Custom
 * Properties. */
static const char *const k_properties_scene = R"JSON(
{
  "root": "scene",
  "sections": [
    {
      "id": "SCENE_PT_context_scene", "hide_header": true,
      "rows": [
        {"id_picker": "window.scene", "text": "-"},
        {"prop": "name", "text": "Name", "icon": "SCENE_DATA"},
        {"operator": "scene.new", "enum_menu": "type", "icon": "DUPLICATE"},
        {"operator": "scene.delete", "icon": "X"}
      ]
    },
    {
      "id": "SCENE_PT_scene", "title": "Scene",
      "rows": [
        {"prop": "camera"},
        {"prop": "background_set"},
        {"prop": "active_clip", "text": "Active Clip"}
      ]
    },
    {
      "id": "SCENE_PT_unit", "title": "Units", "closed": true, "data": "scene.unit_settings",
      "rows": [
        {"prop": "system"},
        {"prop": "scale_length", "enabled": "system != 'NONE'"},
        {"prop": "use_separate", "enabled": "system != 'NONE'"},
        {"prop": "system_rotation", "text": "Rotation"},
        {"prop": "length_unit", "text": "Length", "enabled": "system != 'NONE'"},
        {"prop": "mass_unit", "text": "Mass", "enabled": "system != 'NONE'"},
        {"prop": "time_unit", "text": "Time", "enabled": "system != 'NONE'"},
        {"prop": "temperature_unit", "text": "Temperature", "enabled": "system != 'NONE'"}
      ]
    },
    {
      "id": "SCENE_PT_physics", "title": "Gravity", "closed": true, "header_prop": "use_gravity",
      "rows": [
        {"prop": "gravity", "active": "use_gravity"}
      ]
    },
    {
      "id": "SCENE_PT_simulation", "title": "Simulation", "closed": true,
      "rows": [
        {"prop": "use_custom_simulation_range", "text": "Simulation Range"},
        {"prop": "simulation_frame_start", "text": "Start", "active": "use_custom_simulation_range"},
        {"prop": "simulation_frame_end", "text": "End", "active": "use_custom_simulation_range"}
      ]
    },
    {
      "id": "SCENE_PT_keying_sets", "title": "Keying Sets", "closed": true,
      "rows": [
        {"list": "keying_sets", "text": "Keying Sets", "active": "keying_sets.active_index", "rows": 1, "add": "anim.keying_set_add", "remove": "anim.keying_set_remove"},
        {"prop": "keying_sets.active.bl_description", "when": "keying_sets.active and keying_sets.active.is_path_absolute"},
        {"operator": "anim.keying_set_export", "text": "Export to File", "props": {"filepath": "keyingset.py"}, "when": "keying_sets.active and keying_sets.active.is_path_absolute"}
      ],
      "children": [
        {
          "id": "SCENE_PT_keying_set_paths", "title": "Active Keying Set", "data": "scene.keying_sets.active", "when": "is_path_absolute",
          "rows": [
            {"label": "Paths:"},
            {"list": "paths", "text": "Paths", "active": "paths.active_index", "rows": 1, "add": "anim.keying_set_path_add", "remove": "anim.keying_set_path_remove"},
            {"prop": "paths.active.id_type", "text": "Target ID-Block", "when": "paths.active"},
            {"prop": "paths.active.id", "text": " ", "when": "paths.active"},
            {"separator": true, "when": "paths.active"},
            {"prop": "paths.active.data_path", "text": "Data Path", "icon": "RNA", "when": "paths.active"},
            {"prop": "paths.active.use_entire_array", "text": "Array All Items", "when": "paths.active"},
            {"prop": "paths.active.array_index", "text": "Index", "when": "paths.active and not paths.active.use_entire_array"},
            {"separator": true, "when": "paths.active"},
            {"prop": "paths.active.group_method", "text": "F-Curve Grouping", "when": "paths.active"},
            {"prop": "paths.active.group", "when": "paths.active and paths.active.group_method == 'NAMED'"}
          ]
        },
        {
          "id": "SCENE_PT_keyframing_settings", "title": "Keyframing Settings", "data": "scene.keying_sets.active", "when": "is_path_absolute",
          "rows": [
            {"label": "General Override"},
            {"prop": "use_insertkey_needed", "text": "Needed", "when": "use_insertkey_override_needed", "active": "use_insertkey_override_needed", "trailing": [{"prop": "use_insertkey_override_needed", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"prop": "preferences.edit.use_auto_keyframe_insert_needed", "text": "Needed", "when": "not use_insertkey_override_needed", "active": "use_insertkey_override_needed", "trailing": [{"prop": "use_insertkey_override_needed", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"prop": "use_insertkey_visual", "text": "Visual", "when": "use_insertkey_override_visual", "active": "use_insertkey_override_visual", "trailing": [{"prop": "use_insertkey_override_visual", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"prop": "preferences.edit.use_visual_keying", "text": "Visual", "when": "not use_insertkey_override_visual", "active": "use_insertkey_override_visual", "trailing": [{"prop": "use_insertkey_override_visual", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"separator": true, "when": "paths.active"},
            {"label": "Active Set Override", "when": "paths.active"},
            {"prop": "paths.active.use_insertkey_needed", "text": "Needed", "when": "paths.active and paths.active.use_insertkey_override_needed", "active": "paths.active.use_insertkey_override_needed", "trailing": [{"prop": "paths.active.use_insertkey_override_needed", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"prop": "use_insertkey_needed", "text": "Needed", "when": "paths.active and not paths.active.use_insertkey_override_needed and use_insertkey_override_needed", "active": "paths.active.use_insertkey_override_needed", "trailing": [{"prop": "paths.active.use_insertkey_override_needed", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"prop": "preferences.edit.use_auto_keyframe_insert_needed", "text": "Needed", "when": "paths.active and not paths.active.use_insertkey_override_needed and not use_insertkey_override_needed", "active": "paths.active.use_insertkey_override_needed", "trailing": [{"prop": "paths.active.use_insertkey_override_needed", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"prop": "paths.active.use_insertkey_visual", "text": "Visual", "when": "paths.active and paths.active.use_insertkey_override_visual", "active": "paths.active.use_insertkey_override_visual", "trailing": [{"prop": "paths.active.use_insertkey_override_visual", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"prop": "use_insertkey_visual", "text": "Visual", "when": "paths.active and not paths.active.use_insertkey_override_visual and use_insertkey_override_visual", "active": "paths.active.use_insertkey_override_visual", "trailing": [{"prop": "paths.active.use_insertkey_override_visual", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
            {"prop": "preferences.edit.use_visual_keying", "text": "Visual", "when": "paths.active and not paths.active.use_insertkey_override_visual and not use_insertkey_override_visual", "active": "paths.active.use_insertkey_override_visual", "trailing": [{"prop": "paths.active.use_insertkey_override_visual", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]}
          ]
        }
      ]
    },
    {
      "id": "SCENE_PT_audio", "title": "Audio", "closed": true,
      "rows": [
        {"prop": "audio_volume"},
        {"separator": true},
        {"prop": "audio_distance_model"},
        {"prop": "audio_doppler_speed", "text": "Doppler Speed"},
        {"prop": "audio_doppler_factor", "text": "Doppler Factor"},
        {"separator": true},
        {"operator": "sound.bake_animation"}
      ]
    },
    {
      "id": "SCENE_PT_rigid_body_world", "title": "Rigid Body World", "closed": true, "header_prop": "rigidbody_world.enabled",
      "rows": [
        {"operator": "rigidbody.world_add", "when": "not rigidbody_world"},
        {"operator": "rigidbody.world_remove", "when": "rigidbody_world"}
      ],
      "children": [
        {
          "id": "SCENE_PT_rigid_body_world_settings", "title": "Settings", "data": "scene.rigidbody_world", "when": "scene.rigidbody_world",
          "rows": [
            {"prop": "collection", "active": "enabled"},
            {"prop": "constraints", "active": "enabled"},
            {"prop": "time_scale", "text": "Speed", "active": "enabled"},
            {"prop": "use_split_impulse", "active": "enabled"},
            {"prop": "substeps_per_frame", "active": "enabled"},
            {"prop": "solver_iterations", "active": "enabled"}
          ]
        },
        {
          "id": "SCENE_PT_rigid_body_cache", "title": "Cache", "closed": true, "data": "scene.rigidbody_world.point_cache", "each_context": "point_cache", "when": "scene.rigidbody_world",
          "rows": [
            {"prop": "index", "text": "Index", "when": "use_external"},
            {"prop": "filepath", "text": "Path", "when": "use_external"},
            {"value_label": "D.info or None", "text": "", "from": "properties_physics_common.py:147", "when": "use_external"},
            {"prop": "frame_start", "text": "Simulation Start", "when": "not use_external", "enabled": "not is_baked and scene.rigidbody_world.enabled"},
            {"prop": "frame_end", "when": "not use_external", "enabled": "not is_baked and scene.rigidbody_world.enabled"},
            {"value_label": "D.info or None", "text": "", "from": "properties_physics_common.py:171", "when": "not use_external"},
            {"separator": true, "when": "not use_external"},
            {"operator": "ptcache.bake", "text": "Bake (Disk Cache mandatory)", "icon": "STATUS_ERROR", "when": "not use_external and scene.override_library and not use_disk_cache"},
            {"operator": "ptcache.free_bake", "text": "Delete Bake", "when": "not use_external and not (scene.override_library and not use_disk_cache) and is_baked"},
            {"operator": "ptcache.bake", "text": "Bake", "props": {"bake": true}, "when": "not use_external and not (scene.override_library and not use_disk_cache) and not is_baked"},
            {"operator": "ptcache.bake", "text": "Calculate to Frame", "props": {"bake": false}, "when": "not use_external", "enabled": "not is_baked and scene.rigidbody_world.enabled"},
            {"operator": "ptcache.bake_from_cache", "text": "Current Cache to Bake", "when": "not use_external", "enabled": "not is_baked and scene.rigidbody_world.enabled"},
            {"operator": "ptcache.bake_all", "text": "Bake All Physics", "props": {"bake": true}, "when": "not use_external"},
            {"operator": "ptcache.free_bake_all", "text": "Delete All Bakes", "when": "not use_external"},
            {"operator": "ptcache.bake_all", "text": "Update All to Frame", "props": {"bake": false}, "when": "not use_external"}
          ]
        },
        {
          "id": "SCENE_PT_rigid_body_field_weights", "title": "Field Weights", "closed": true, "data": "scene.rigidbody_world.effector_weights", "when": "scene.rigidbody_world",
          "rows": [
            {"prop": "collection"},
            {"prop": "gravity", "slider": true},
            {"prop": "all", "slider": true},
            {"prop": "force", "slider": true},
            {"prop": "vortex", "slider": true},
            {"prop": "magnetic", "slider": true},
            {"prop": "harmonic", "slider": true},
            {"prop": "charge", "slider": true},
            {"prop": "lennardjones", "slider": true},
            {"prop": "wind", "slider": true},
            {"prop": "curve_guide", "slider": true},
            {"prop": "texture", "slider": true},
            {"prop": "smokeflow", "slider": true},
            {"prop": "turbulence", "slider": true},
            {"prop": "drag", "slider": true},
            {"prop": "boid", "slider": true}
          ]
        }
      ]
    },
    {
      "id": "SCENE_PT_eevee_light_probes", "title": "Light Probes", "closed": true, "data": "scene.eevee", "when": "engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "gi_cubemap_resolution", "text": "Spheres Resolution"},
        {"buttons": [{"operator": "object.lightprobe_cache_bake", "text": "Bake All Light Probe Volumes", "props": {"subset": "ALL"}}, {"operator": "object.lightprobe_cache_free", "text": "-", "icon": "TRASH", "props": {"subset": "ALL"}}]}
      ]
    },
    {
      "id": "SCENE_PT_animation", "title": "Animation", "closed": true,
      "rows": [
        {"label": "Scene"},
        {"prop": "animation_data.action", "text": "Action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "search": "animation_data.action_suitable_slots", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    },
    {
      "id": "SCENE_PT_custom_props", "title": "Custom Properties", "closed": true,
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "scene"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

/** Adjust Last Operation (Blender's redo panel): the last operator's settings, laid out
 * automatically; changing one repeats the operator, as Blender's panel does. */
static const char *const k_sharit_last_operator = R"JSON(
{
  "root": "scene",
  "sections": [
    {
      "id": "SHARIT_PT_last_operator", "title": "Adjust Last Operation",
      "rows": [ { "auto": "last_operator" } ]
    }
  ]
}
)JSON";

/** A tab's set with Freestyle's panels after its own (`freestyle_sections`): the sections
 * spliced in before the set's closing bracket. */
static std::string with_freestyle(const char *base, const char *tab)
{
  std::string s = base;
  const StringRef extra = freestyle_sections(tab);
  const size_t end = s.rfind(']');
  if (extra.is_empty() || end == std::string::npos) {
    return s;
  }
  s.insert(end, ",\n" + std::string(extra) + "\n");
  return s;
}

StringRef panel_set_builtin(StringRef name)
{
  if (name == "properties_object") {
    return k_properties_object;
  }
  if (name == "properties_modifiers") {
    return k_properties_modifiers;
  }
  if (name == "properties_constraints") {
    return k_properties_constraints;
  }
  if (name == "properties_data_mesh") {
    return k_properties_data_mesh;
  }
  if (name == "properties_material") {
    static const std::string set = with_freestyle(k_properties_material, "material");
    return set;
  }
  if (name == "properties_render") {
    static const std::string set = with_freestyle(k_properties_render, "render");
    return set;
  }
  if (name == "properties_compositor") {
    return k_properties_compositor;
  }
  if (name == "properties_world") {
    return k_properties_world;
  }
  if (name == "properties_data_camera") {
    return k_properties_data_camera;
  }
  if (name == "properties_data_light") {
    return k_properties_data_light;
  }
  if (name == "properties_data_curve") {
    return k_properties_data_curve;
  }
  if (name == "properties_data_armature") {
    return k_properties_data_armature;
  }
  if (name == "properties_physics") {
    return k_properties_physics;
  }
  if (name == "properties_particles") {
    return k_properties_particles;
  }
  if (name == "properties_output") {
    return k_properties_output;
  }
  if (name == "properties_view_layer") {
    static const std::string set = with_freestyle(k_properties_view_layer, "view_layer");
    return set;
  }
  if (name == "properties_scene") {
    return k_properties_scene;
  }
  if (name == "properties_tool_sculpt") {
    return k_properties_tool_sculpt;
  }
  if (name == "properties_tool_vertex_paint") {
    return k_properties_tool_vertex_paint;
  }
  if (name == "properties_tool_weight_paint") {
    return k_properties_tool_weight_paint;
  }
  if (name == "properties_tool_texture_paint") {
    return k_properties_tool_texture_paint;
  }
  if (name == "popover_texture_slots") {
    return k_popover_texture_slots;
  }
  if (name == "popover_texture_masking") {
    return k_popover_texture_masking;
  }
  if (name == "popover_overlays") {
    return k_popover_overlays;
  }
  if (name == "popover_shading") {
    return k_popover_shading;
  }
  if (name == "popover_gizmos") {
    return k_popover_gizmos;
  }
  if (name == "popover_mesh_options") {
    return k_popover_mesh_options;
  }
  if (name == "popover_snapping") {
    return k_popover_snapping;
  }
  if (name == "popover_proportional") {
    return k_popover_proportional;
  }
  if (name == "popover_automasking") {
    return k_popover_automasking;
  }
  if (name == "popover_sculpt_snapping") {
    return k_popover_sculpt_snapping;
  }
  if (name == "popover_sculpt_symmetry") {
    return k_popover_sculpt_symmetry;
  }
  if (name == "popover_sculpt_dyntopo") {
    return k_popover_sculpt_dyntopo;
  }
  if (name == "popover_sculpt_remesh") {
    return k_popover_sculpt_remesh;
  }
  if (name == "popover_sculpt_options") {
    return k_popover_sculpt_options;
  }
  if (name == "popover_vertex_symmetry") {
    return k_popover_vertex_symmetry;
  }
  if (name == "popover_weight_symmetry") {
    return k_popover_weight_symmetry;
  }
  if (name == "popover_texture_symmetry") {
    return k_popover_texture_symmetry;
  }
  if (name == "popover_weight_options") {
    return k_popover_weight_options;
  }
  if (name == "popover_texture_options") {
    return k_popover_texture_options;
  }
  if (name == "popover_overlay_edit_mesh") {
    return k_popover_overlay_edit_mesh;
  }
  if (name == "popover_overlay_sculpt") {
    return k_popover_overlay_sculpt;
  }
  if (name == "popover_overlay_weight_paint") {
    return k_popover_overlay_weight_paint;
  }
  if (name == "popover_overlay_texture_paint") {
    return k_popover_overlay_texture_paint;
  }
  if (name == "popover_overlay_vertex_paint") {
    return k_popover_overlay_vertex_paint;
  }
  if (name == "popover_overlay_bones") {
    return k_popover_overlay_bones;
  }
  if (name == "popover_overlay_edit_curve") {
    return k_popover_overlay_edit_curve;
  }
  if (name == "popover_overlay_edit_curves") {
    return k_popover_overlay_edit_curves;
  }
  if (name == "popover_overlay_sculpt_curves") {
    return k_popover_overlay_sculpt_curves;
  }
  if (name == "popover_overlay_grease_pencil") {
    return k_popover_overlay_grease_pencil;
  }
  if (name == "properties_bone_constraints") {
    /* The Bone Constraints tab: the same cards for the active pose bone's constraints, added
     * with Blender's Add Bone Constraint (`pose.constraint_add`). */
    static const std::string bone = [] {
      std::string s = k_properties_constraints;
      auto replace = [&](const std::string &from, const std::string &to) {
        const size_t at = s.find(from);
        BLI_assert(at != std::string::npos);
        s.replace(at, from.size(), to);
      };
      replace("\"root\": \"object\"", "\"root\": \"pose_bone\"");
      replace("SHARIT_PT_constraint_add", "SHARIT_PT_bone_constraint_add");
      replace("\"object.constraint_add\", \"text\": \"Add Object Constraint\"",
              "\"pose.constraint_add\", \"text\": \"Add Bone Constraint\"");
      replace("\"SHARIT_PT_constraint\"", "\"SHARIT_PT_bone_constraint\"");
      return s;
    }();
    return bone;
  }
  if (name == "sharit_last_operator") {
    return k_sharit_last_operator;
  }
  if (name == "prefs_interface") {
    return k_prefs_interface;
  }
  if (name == "prefs_viewport") {
    return k_prefs_viewport;
  }
  if (name == "prefs_editing") {
    return k_prefs_editing;
  }
  if (name == "prefs_animation") {
    return k_prefs_animation;
  }
  if (name == "prefs_input") {
    return k_prefs_input;
  }
  if (name == "prefs_system") {
    return k_prefs_system;
  }
  if (name == "prefs_save_load") {
    return k_prefs_save_load;
  }
  if (name == "prefs_file_paths") {
    return k_prefs_file_paths;
  }
  if (name == "prefs_navigation") {
    return k_prefs_navigation;
  }
  if (name == "prefs_assets") {
    return k_prefs_assets;
  }
  if (name == "prefs_addons") {
    return k_prefs_addons;
  }
  if (name == "prefs_extensions") {
    return k_prefs_extensions;
  }
  if (name == "prefs_donate") {
    return k_prefs_donate;
  }
  if (name == "prefs_lights") {
    return k_prefs_lights;
  }
  if (name == "prefs_themes") {
    /* Made from Blender's theme structs (`sharit_preferences.mm`), as its panels are made. */
    return prefs_themes_json();
  }
  return header_set_builtin(name);
}

}  // namespace blender::ed::sharit
