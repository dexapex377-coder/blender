/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * More Properties tabs native: the Bone tab first. Each a panel set as the
 * other tabs' (`sharit_panel_builtin.cc`).
 */

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

/** The Bone tab (`properties_data_bone.py`): the bone's name; Transform (the pose bone's in Pose
 * Mode, with its locks and the rotation mode's conversion menu; the edit bone's head, tail, roll,
 * length and lock in Edit Mode); Bendy Bones (the bone's own settings, the pose bone's curve,
 * roll, scale and ease in Pose Mode, the edit bone's in Edit Mode); Relations with Bone
 * Collections; Viewport Display with Custom Shape; Inverse Kinematics; Deform. Paths are rooted
 * (`bone`, `edit_bone`, `pose_bone`, `armature`: Blender's Properties context), as Edit Mode has
 * no Bone and no pose bone. */
static const char *const k_properties_bone = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "BONE_PT_context_bone", "hide_header": true,
      "rows": [
        {"prop": "bone.name", "text": "-", "icon": "BONE_DATA", "when": "bone"},
        {"prop": "edit_bone.name", "text": "-", "icon": "BONE_DATA", "when": "not bone and edit_bone"}
      ]
    },
    {
      "id": "BONE_PT_transform", "title": "Transform",
      "when": "edit_bone or (object and object.mode == 'POSE' and bone)",
      "rows": [
        {"prop": "pose_bone.location", "when": "bone and pose_bone", "active": "not (bone.parent and bone.use_connect)", "trailing": [{"prop": "pose_bone.lock_location"}]},
        {"prop": "pose_bone.rotation_quaternion", "text": "Rotation", "when": "bone and pose_bone and pose_bone.rotation_mode == 'QUATERNION'", "trailing": [{"prop": "pose_bone.lock_rotation_w"}, {"prop": "pose_bone.lock_rotation"}]},
        {"prop": "pose_bone.rotation_axis_angle", "text": "Rotation", "when": "bone and pose_bone and pose_bone.rotation_mode == 'AXIS_ANGLE'", "trailing": [{"prop": "pose_bone.lock_rotation_w"}, {"prop": "pose_bone.lock_rotation"}]},
        {"prop": "pose_bone.rotation_euler", "text": "Rotation", "when": "bone and pose_bone and pose_bone.rotation_mode not in {'QUATERNION', 'AXIS_ANGLE'}", "trailing": [{"prop": "pose_bone.lock_rotation"}]},
        {"prop": "pose_bone.rotation_mode", "text": "Mode", "when": "bone and pose_bone"},
        {"operator": "wm.call_menu", "text": "Convert Rotation Mode", "icon": "DOWNARROW_HLT", "props": {"name": "ANIM_MT_rotation_mode_convert"}, "when": "bone and pose_bone"},
        {"prop": "pose_bone.scale", "when": "bone and pose_bone", "trailing": [{"prop": "pose_bone.lock_scale"}]},
        {"prop": "edit_bone.head", "when": "not (bone and pose_bone) and edit_bone"},
        {"prop": "edit_bone.tail", "when": "not (bone and pose_bone) and edit_bone"},
        {"prop": "edit_bone.roll", "when": "not (bone and pose_bone) and edit_bone"},
        {"prop": "edit_bone.length", "when": "not (bone and pose_bone) and edit_bone"},
        {"prop": "edit_bone.lock", "when": "not (bone and pose_bone) and edit_bone"}
      ]
    },
    {
      "id": "BONE_PT_curved", "title": "Bendy Bones", "closed": true, "when": "bone or edit_bone",
      "rows": [
        {"prop": "bone.bbone_segments", "text": "Segments", "when": "bone"},
        {"prop": "bone.bbone_x", "text": "Display Size X", "when": "bone"},
        {"prop": "bone.bbone_z", "text": "Z", "when": "bone"},
        {"prop": "bone.bbone_mapping_mode", "text": "Vertex Mapping", "when": "bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_curveinx", "text": "Curve In X", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_curveinz", "text": "Z", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_curveoutx", "text": "Curve Out X", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_curveoutz", "text": "Z", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_rollin", "text": "Roll In", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_rollout", "text": "Out", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "bone.use_endroll_as_inroll", "when": "bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_scalein", "text": "Scale In", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_scaleout", "text": "Scale Out", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_easein", "text": "Ease In", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "pose_bone.bbone_easeout", "text": "Out", "when": "bone and pose_bone", "active": "bone.bbone_segments > 1"},
        {"prop": "bone.use_scale_easing", "when": "bone", "active": "bone.bbone_segments > 1"},
        {"prop": "bone.bbone_handle_type_start", "text": "Start Handle", "when": "bone", "active": "bone.bbone_segments > 1"},
        {"prop": "bone.bbone_custom_handle_start", "text": "Custom", "search": "armature.bones", "when": "bone", "active": "bone.bbone_segments > 1 and bone.bbone_handle_type_start != 'AUTO'"},
        {"prop": "bone.bbone_handle_use_scale_start", "text": "Scale", "toggle": true, "when": "bone", "active": "bone.bbone_segments > 1"},
        {"prop": "bone.bbone_handle_use_ease_start", "text": "Ease", "toggle": true, "when": "bone", "active": "bone.bbone_segments > 1"},
        {"prop": "bone.bbone_handle_type_end", "text": "End Handle", "when": "bone", "active": "bone.bbone_segments > 1"},
        {"prop": "bone.bbone_custom_handle_end", "text": "Custom", "search": "armature.bones", "when": "bone", "active": "bone.bbone_segments > 1 and bone.bbone_handle_type_end != 'AUTO'"},
        {"prop": "bone.bbone_handle_use_scale_end", "text": "Scale", "toggle": true, "when": "bone", "active": "bone.bbone_segments > 1"},
        {"prop": "bone.bbone_handle_use_ease_end", "text": "Ease", "toggle": true, "when": "bone", "active": "bone.bbone_segments > 1"},

        {"prop": "edit_bone.bbone_segments", "text": "Segments", "when": "not bone and edit_bone"},
        {"prop": "edit_bone.bbone_x", "text": "Display Size X", "when": "not bone and edit_bone"},
        {"prop": "edit_bone.bbone_z", "text": "Z", "when": "not bone and edit_bone"},
        {"prop": "edit_bone.bbone_mapping_mode", "text": "Vertex Mapping", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_curveinx", "text": "Curve In X", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_curveinz", "text": "Z", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_curveoutx", "text": "Curve Out X", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_curveoutz", "text": "Z", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_rollin", "text": "Roll In", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_rollout", "text": "Out", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.use_endroll_as_inroll", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_scalein", "text": "Scale In", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_scaleout", "text": "Scale Out", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_easein", "text": "Ease In", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_easeout", "text": "Out", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.use_scale_easing", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_handle_type_start", "text": "Start Handle", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_custom_handle_start", "text": "Custom", "search": "armature.edit_bones", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1 and edit_bone.bbone_handle_type_start != 'AUTO'"},
        {"prop": "edit_bone.bbone_handle_use_scale_start", "text": "Scale", "toggle": true, "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_handle_use_ease_start", "text": "Ease", "toggle": true, "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_handle_type_end", "text": "End Handle", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_custom_handle_end", "text": "Custom", "search": "armature.edit_bones", "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1 and edit_bone.bbone_handle_type_end != 'AUTO'"},
        {"prop": "edit_bone.bbone_handle_use_scale_end", "text": "Scale", "toggle": true, "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"},
        {"prop": "edit_bone.bbone_handle_use_ease_end", "text": "Ease", "toggle": true, "when": "not bone and edit_bone", "active": "edit_bone.bbone_segments > 1"}
      ]
    },
    {
      "id": "BONE_PT_relations", "title": "Relations", "closed": true, "when": "bone or edit_bone",
      "rows": [
        {"prop": "bone.parent", "when": "bone"},
        {"prop": "edit_bone.parent", "search": "armature.edit_bones", "when": "not bone and edit_bone"},
        {"prop": "bone.use_relative_parent", "when": "bone and pose_bone"},
        {"prop": "bone.use_connect", "when": "bone", "active": "bone.parent"},
        {"prop": "bone.use_local_location", "when": "bone", "active": "not bone.parent or not bone.use_connect"},
        {"prop": "bone.use_inherit_rotation", "when": "bone", "active": "bone.parent"},
        {"prop": "bone.inherit_scale", "when": "bone", "active": "bone.parent"},
        {"prop": "edit_bone.use_connect", "when": "not bone and edit_bone", "active": "edit_bone.parent"},
        {"prop": "edit_bone.use_local_location", "when": "not bone and edit_bone", "active": "not edit_bone.parent or not edit_bone.use_connect"},
        {"prop": "edit_bone.use_inherit_rotation", "when": "not bone and edit_bone", "active": "edit_bone.parent"},
        {"prop": "edit_bone.inherit_scale", "when": "not bone and edit_bone", "active": "edit_bone.parent"}
      ],
      "children": [
        {
          "id": "BONE_PT_collections", "title": "Bone Collections",
          "rows": [
            {"label": "Not assigned to any bone collection.", "when": "bone and not bone.collections"},
            {"label": "Not assigned to any bone collection.", "when": "not bone and edit_bone and not edit_bone.collections"},
            {"list": "bone.collections", "text": "-", "when": "bone and bone.collections",
             "toggles": [{"prop": "is_visible", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON", "name": "Visible"},
                         {"prop": "is_solo", "icon_on": "SOLO_ON", "icon_off": "SOLO_OFF", "name": "Solo"},
                         {"operator": "armature.collection_unassign_named", "icon_off": "X", "name": "Unassign", "props": {"name": "@item", "bone_name": "@owner"}}]},
            {"list": "edit_bone.collections", "text": "-", "when": "not bone and edit_bone and edit_bone.collections",
             "toggles": [{"prop": "is_visible", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON", "name": "Visible"},
                         {"prop": "is_solo", "icon_on": "SOLO_ON", "icon_off": "SOLO_OFF", "name": "Solo"},
                         {"operator": "armature.collection_unassign_named", "icon_off": "X", "name": "Unassign", "props": {"name": "@item", "bone_name": "@owner"}}]}
          ]
        }
      ]
    },
    {
      "id": "BONE_PT_inverse_kinematics", "title": "Inverse Kinematics", "closed": true,
      "when": "object and object.mode == 'POSE' and bone and pose_bone",
      "rows": [
        {"prop": "pose_bone.ik_stretch", "slider": true, "active": "pose_bone.is_in_ik_chain or object.pose.use_auto_ik"},
        {"separator": true},
        {"prop": "pose_bone.lock_ik_x", "text": "Lock IK X"},
        {"prop": "pose_bone.lock_ik_y", "text": "Y"},
        {"prop": "pose_bone.lock_ik_z", "text": "Z"},
        {"prop": "pose_bone.ik_stiffness_x", "text": "Stiffness X", "slider": true, "active": "not pose_bone.lock_ik_x and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.ik_stiffness_y", "text": "Y", "slider": true, "active": "not pose_bone.lock_ik_y and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.ik_stiffness_z", "text": "Z", "slider": true, "active": "not pose_bone.lock_ik_z and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.use_ik_limit_x", "text": "Limit X", "active": "not pose_bone.lock_ik_x and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.ik_min_x", "text": "Min", "active": "not pose_bone.lock_ik_x and pose_bone.use_ik_limit_x and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.ik_max_x", "text": "Max", "active": "not pose_bone.lock_ik_x and pose_bone.use_ik_limit_x and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"separator": true},
        {"prop": "pose_bone.use_ik_limit_y", "text": "Limit Y", "active": "not pose_bone.lock_ik_y and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.ik_min_y", "text": "Min", "active": "not pose_bone.lock_ik_y and pose_bone.use_ik_limit_y and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.ik_max_y", "text": "Max", "active": "not pose_bone.lock_ik_y and pose_bone.use_ik_limit_y and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"separator": true},
        {"prop": "pose_bone.use_ik_limit_z", "text": "Limit Z", "active": "not pose_bone.lock_ik_z and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.ik_min_z", "text": "Min", "active": "not pose_bone.lock_ik_z and pose_bone.use_ik_limit_z and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"prop": "pose_bone.ik_max_z", "text": "Max", "active": "not pose_bone.lock_ik_z and pose_bone.use_ik_limit_z and (pose_bone.is_in_ik_chain or object.pose.use_auto_ik)"},
        {"separator": true, "when": "object.pose.ik_solver == 'ITASC'"},
        {"prop": "pose_bone.use_ik_rotation_control", "text": "Control Rotation", "when": "object.pose.ik_solver == 'ITASC'", "active": "pose_bone.is_in_ik_chain or object.pose.use_auto_ik"},
        {"prop": "pose_bone.ik_rotation_weight", "text": "IK Rotation Weight", "slider": true, "when": "object.pose.ik_solver == 'ITASC'", "active": "pose_bone.is_in_ik_chain or object.pose.use_auto_ik"}
      ]
    },
    {
      "id": "BONE_PT_deform", "title": "Deform", "closed": true, "when": "bone", "header_prop": "bone.use_deform",
      "rows": [
        {"prop": "bone.envelope_distance", "text": "Envelope Distance", "active": "bone.use_deform"},
        {"prop": "bone.envelope_weight", "text": "Envelope Weight", "active": "bone.use_deform"},
        {"prop": "bone.use_envelope_multiply", "text": "Envelope Multiply", "active": "bone.use_deform"},
        {"separator": true},
        {"prop": "bone.head_radius", "text": "Radius Head", "active": "bone.use_deform"},
        {"prop": "bone.tail_radius", "text": "Tail", "active": "bone.use_deform"}
      ]
    },
    {
      "id": "BONE_PT_deform", "title": "Deform", "closed": true, "when": "not bone and edit_bone", "header_prop": "edit_bone.use_deform",
      "rows": [
        {"prop": "edit_bone.envelope_distance", "text": "Envelope Distance", "active": "edit_bone.use_deform"},
        {"prop": "edit_bone.envelope_weight", "text": "Envelope Weight", "active": "edit_bone.use_deform"},
        {"prop": "edit_bone.use_envelope_multiply", "text": "Envelope Multiply", "active": "edit_bone.use_deform"},
        {"separator": true},
        {"prop": "edit_bone.head_radius", "text": "Radius Head", "active": "edit_bone.use_deform"},
        {"prop": "edit_bone.tail_radius", "text": "Tail", "active": "edit_bone.use_deform"}
      ]
    },
    {
      "id": "BONE_PT_display", "title": "Viewport Display", "closed": true, "when": "bone or edit_bone",
      "rows": [
        {"prop": "pose_bone.hide", "text": "Hide", "when": "bone and pose_bone"},
        {"prop": "bone.hide_select", "invert": true, "when": "bone", "active": "not (pose_bone and pose_bone.hide)"},
        {"prop": "bone.display_type", "text": "Display As", "when": "bone"},
        {"prop": "bone.color.palette", "text": "Bone Color", "when": "bone and pose_bone"},
        {"operator": "armature.copy_bone_color_to_selected", "text": "Copy Bone Color to Selected", "icon": "UV_SYNC_SELECT", "props": {"bone_type": "EDIT"}, "when": "bone and pose_bone"},
        {"prop": "bone.color.custom.normal", "text": "Custom Colors", "when": "bone and pose_bone and bone.color.is_custom"},
        {"prop": "bone.color.custom.select", "text": "Select", "when": "bone and pose_bone and bone.color.is_custom"},
        {"prop": "bone.color.custom.active", "text": "Active", "when": "bone and pose_bone and bone.color.is_custom"},
        {"prop": "pose_bone.color.palette", "text": "Pose Bone Color", "when": "bone and pose_bone"},
        {"operator": "armature.copy_bone_color_to_selected", "text": "Copy Pose Bone Color to Selected", "icon": "UV_SYNC_SELECT", "props": {"bone_type": "POSE"}, "when": "bone and pose_bone"},
        {"prop": "pose_bone.color.custom.normal", "text": "Custom Colors", "when": "bone and pose_bone and pose_bone.color.is_custom"},
        {"prop": "pose_bone.color.custom.select", "text": "Select", "when": "bone and pose_bone and pose_bone.color.is_custom"},
        {"prop": "pose_bone.color.custom.active", "text": "Active", "when": "bone and pose_bone and pose_bone.color.is_custom"},
        {"prop": "edit_bone.hide", "text": "Hide", "when": "not bone and edit_bone"},
        {"prop": "edit_bone.hide_select", "invert": true, "when": "not bone and edit_bone", "active": "not edit_bone.hide"},
        {"prop": "edit_bone.display_type", "text": "Display As", "when": "not bone and edit_bone"},
        {"prop": "edit_bone.color.palette", "text": "Bone Color", "when": "not bone and edit_bone"},
        {"prop": "edit_bone.color.custom.normal", "text": "Custom Colors", "when": "not bone and edit_bone and edit_bone.color.is_custom"},
        {"prop": "edit_bone.color.custom.select", "text": "Select", "when": "not bone and edit_bone and edit_bone.color.is_custom"},
        {"prop": "edit_bone.color.custom.active", "text": "Active", "when": "not bone and edit_bone and edit_bone.color.is_custom"}
      ],
      "children": [
        {
          "id": "BONE_PT_display_custom_shape", "title": "Custom Shape", "when": "bone and pose_bone",
          "rows": [
            {"prop": "pose_bone.custom_shape"},
            {"prop": "pose_bone.custom_shape_translation", "text": "Translation", "active": "pose_bone.custom_shape"},
            {"prop": "pose_bone.custom_shape_rotation_euler", "text": "Rotation", "active": "pose_bone.custom_shape"},
            {"prop": "pose_bone.custom_shape_scale_xyz", "text": "Scale", "active": "pose_bone.custom_shape"},
            {"prop": "pose_bone.custom_shape_transform", "text": "Override Transform", "search": "object.pose.bones", "active": "pose_bone.custom_shape"},
            {"prop": "pose_bone.use_transform_at_custom_shape", "active": "pose_bone.custom_shape and pose_bone.custom_shape_transform"},
            {"prop": "pose_bone.use_transform_around_custom_shape", "active": "pose_bone.custom_shape and pose_bone.custom_shape_transform and pose_bone.use_transform_at_custom_shape"},
            {"prop": "pose_bone.use_custom_shape_bone_size", "active": "pose_bone.custom_shape"},
            {"separator": true},
            {"prop": "bone.show_wire", "text": "Wireframe", "active": "pose_bone.custom_shape"},
            {"prop": "pose_bone.custom_shape_wire_width", "active": "pose_bone.custom_shape"}
          ]
        }
      ]
    }
  ]
}
)JSON";

/** The Collection tab (`properties_collection.py`): Visibility with the View Layer's flags,
 * Instancing (with its offset menu), Line Art, Custom Properties. The importer and exporter lists
 * (`template_collection_importer` / `_exporters`) are Blender's own still (a gap). */
static const char *const k_properties_collection = R"JSON(
{
  "root": "collection",
  "sections": [
    {
      "id": "COLLECTION_PT_collection_flags", "title": "Visibility", "data": "collection", "when": "collection and not collection_is_scene",
      "rows": [
        {"prop": "hide_select", "text": "Selectable", "invert": true},
        {"prop": "hide_render", "text": "Renders", "heading": "Show In", "invert": true}
      ],
      "children": [
        {
          "id": "COLLECTION_PT_viewlayer_flags", "title": "View Layer", "data": "view_layer.active_layer_collection",
          "rows": [
            {"prop": "exclude", "text": "Include", "invert": true},
            {"prop": "holdout"},
            {"prop": "indirect_only"}
          ]
        }
      ]
    },
    {
      "id": "COLLECTION_PT_instancing", "title": "Instancing", "data": "collection", "when": "collection and not collection_is_scene",
      "rows": [
        {"prop": "instance_offset"},
        {"operator": "wm.call_menu", "text": "Instance Offset", "icon": "DOWNARROW_HLT", "props": {"name": "COLLECTION_MT_context_menu_instance_offset"}}
      ]
    },
    {
      "id": "COLLECTION_PT_lineart_collection", "title": "Line Art", "data": "collection", "when": "collection and not collection_is_scene",
      "rows": [
        {"prop": "lineart_usage"},
        {"prop": "lineart_use_intersection_mask", "text": "Collection Mask"},
        {"prop": "lineart_intersection_mask", "text": "Masks", "toggle": true, "active": "lineart_use_intersection_mask"},
        {"prop": "lineart_intersection_priority", "text": "Intersection Priority", "leading": "use_lineart_intersection_priority"}
      ]
    },
    {
      "id": "COLLECTION_PT_collection_custom_props", "title": "Custom Properties", "closed": true, "data": "collection", "when": "collection and not collection_is_scene",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "collection"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

/** The Grease Pencil Data tab (`properties_data_grease_pencil.py`): the data-block; Layers as
 * Blender's tree of layers and groups (`root_nodes`, a group's `children`; a tap makes a layer or
 * a group the active one), the add / group / remove / extras / move buttons, the active layer's
 * blend, opacity and lights, its Masks (list), Transform, Adjustments, Relations and Display; a
 * group's Display; Onion Skinning with Custom Colors and Display; Settings; Attributes; Custom
 * Properties. */
static const char *const k_properties_data_grease_pencil = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "DATA_PT_context_grease_pencil", "hide_header": true, "when": "object and object.type == 'GREASEPENCIL'",
      "rows": [
        {"id_picker": "object.data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_grease_pencil_layers", "title": "Layers", "data": "object.data", "when": "object and object.type == 'GREASEPENCIL'",
      "rows": [
        {"list": "root_nodes", "text": "Layers", "children": "children", "expanded": "is_expanded",
         "active_ptr": ["layers.active", "layer_groups.active"], "icon": "OUTLINER_DATA_GP_LAYER", "icon_group": "FILE_FOLDER", "rows": 6,
         "toggles": [{"prop": "hide", "icon_on": "HIDE_ON", "icon_off": "HIDE_OFF", "name": "Hide"},
                     {"prop": "lock", "icon_on": "LOCKED", "icon_off": "UNLOCKED", "name": "Lock"}],
         "add": "grease_pencil.layer_add", "remove": "grease_pencil.layer_remove",
         "menu": "GREASE_PENCIL_MT_grease_pencil_add_layer_extra", "move": "grease_pencil.layer_move", "move_prop": "direction"},
        {"operator": "grease_pencil.layer_group_add", "text": "Add Group", "icon": "NEWFOLDER"},
        {"operator": "grease_pencil.layer_group_remove", "text": "Remove Group", "icon": "REMOVE", "props": {"keep_children": true}, "when": "layer_groups.active"},
        {"prop": "layers.active.blend_mode", "text": "Blend Mode", "when": "layers.active"},
        {"prop": "layers.active.opacity", "text": "Opacity", "slider": true, "when": "layers.active"},
        {"prop": "layers.active.use_lights", "text": "Lights", "when": "layers.active"}
      ],
      "children": [
        {
          "id": "DATA_PT_grease_pencil_layer_masks", "title": "Masks", "closed": true, "data": "object.data.layers.active", "header_prop": "use_masks",
          "rows": [
            {"list": "mask_layers", "text": "Masks", "active": "mask_layers.active_mask_index", "rows": 4, "enabled": "use_masks",
             "toggles": [{"prop": "invert", "icon_on": "SELECT_INTERSECT", "icon_off": "SELECT_DIFFERENCE", "name": "Invert"},
                         {"prop": "hide", "icon_on": "HIDE_ON", "icon_off": "HIDE_OFF", "name": "Hide"}],
             "remove": "grease_pencil.layer_mask_remove", "menu": "GREASE_PENCIL_MT_layer_mask_add",
             "move": "grease_pencil.layer_mask_reorder", "move_prop": "direction"}
          ]
        },
        {
          "id": "DATA_PT_grease_pencil_layer_transform", "title": "Transform", "closed": true, "data": "object.data.layers.active",
          "rows": [
            {"prop": "translation", "active": "not lock"},
            {"prop": "rotation", "active": "not lock"},
            {"prop": "scale", "active": "not lock"}
          ]
        },
        {
          "id": "DATA_PT_grease_pencil_layer_adjustments", "title": "Adjustments", "closed": true, "data": "object.data.layers.active",
          "rows": [
            {"prop": "tint_color", "active": "not lock"},
            {"prop": "tint_factor", "text": "Factor", "slider": true, "active": "not lock"},
            {"prop": "radius_offset", "text": "Stroke Thickness", "active": "not lock"}
          ]
        },
        {
          "id": "DATA_PT_grease_pencil_layer_relations", "title": "Relations", "closed": true, "data": "object.data.layers.active",
          "rows": [
            {"prop": "parent", "text": "Parent", "active": "not lock"},
            {"prop": "parent_bone", "text": "Bone", "search": "parent.data.bones", "when": "parent and parent.type == 'ARMATURE'", "active": "not lock"},
            {"separator": true},
            {"prop": "pass_index", "active": "not lock"},
            {"prop": "viewlayer_render", "text": "View Layer", "search": "scene.view_layers", "active": "not lock"},
            {"prop": "use_viewlayer_masks", "active": "not lock", "enabled": "viewlayer_render"}
          ]
        },
        {
          "id": "DATA_PT_grease_pencil_layer_display", "title": "Display", "closed": true, "data": "object.data.layers.active",
          "rows": [
            {"prop": "channel_color", "text": "Channel Color"}
          ]
        },
        {
          "id": "DATA_PT_grease_pencil_layer_group_display", "title": "Display", "closed": true, "data": "object.data.layer_groups.active",
          "rows": [
            {"prop": "channel_color", "text": "Channel Color"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_grease_pencil_onion_skinning", "title": "Onion Skinning", "data": "object.data", "when": "object and object.type == 'GREASEPENCIL'",
      "rows": [
        {"prop": "onion_mode"},
        {"prop": "onion_factor", "text": "Opacity", "slider": true},
        {"prop": "onion_keyframe_type"},
        {"prop": "ghost_before_range", "text": "Frames Before", "when": "onion_mode == 'ABSOLUTE'"},
        {"prop": "ghost_after_range", "text": "Frames After", "when": "onion_mode == 'ABSOLUTE'"},
        {"prop": "ghost_before_range", "text": "Keyframes Before", "when": "onion_mode == 'RELATIVE'"},
        {"prop": "ghost_after_range", "text": "Keyframes After", "when": "onion_mode == 'RELATIVE'"}
      ],
      "children": [
        {
          "id": "DATA_PT_grease_pencil_onion_skinning_custom_colors", "title": "Custom Colors", "closed": true, "header_prop": "use_ghost_custom_colors",
          "rows": [
            {"prop": "before_color", "text": "Before", "enabled": "users <= 1 and use_ghost_custom_colors"},
            {"prop": "after_color", "text": "After", "enabled": "users <= 1 and use_ghost_custom_colors"}
          ]
        },
        {
          "id": "DATA_PT_grease_pencil_onion_skinning_display", "title": "Display", "closed": true,
          "rows": [
            {"prop": "use_onion_fade", "text": "Fade", "enabled": "users <= 1"},
            {"prop": "use_onion_loop", "text": "Show Start Frame", "enabled": "users <= 1", "active": "onion_mode in {'RELATIVE', 'SELECTED'}"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_grease_pencil_settings", "title": "Settings", "closed": true, "data": "object.data", "when": "object and object.type == 'GREASEPENCIL'",
      "rows": [
        {"prop": "stroke_depth_order", "text": "Stroke Depth Order"}
      ]
    },
    {
      "id": "DATA_PT_grease_pencil_attributes", "title": "Attributes", "closed": true, "data": "object.data", "when": "object and object.type == 'GREASEPENCIL'",
      "rows": [
        {"list": "attributes", "text": "Attributes", "active": "attributes.active_index", "rows": 3,
         "detail": ["domain", "data_type"], "item_when": "not is_internal",
         "add": "geometry.attribute_add", "remove": "geometry.attribute_remove"}
      ]
    },
    {
      "id": "DATA_PT_grease_pencil_custom_props", "title": "Custom Properties", "closed": true, "data": "object.data", "when": "object and object.type == 'GREASEPENCIL'",
      "rows": [
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

/** The Effects tab of a Grease Pencil object (`properties_data_shaderfx.py`, the effects' panels
 * from `shader_fx/intern`): Add Effect (its types), then one card per effect, named after it,
 * with its viewport and render switches, its own settings (the automatic layout: what every
 * effect has is left out) and Duplicate / Delete as its header's menu has them. */
static const char *const k_properties_shaderfx = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "DATA_PT_shader_fx", "hide_header": true,
      "rows": [
        {"operator": "object.shaderfx_add", "enum_menu": "type", "text": "Add Effect", "icon": "ADD"}
      ]
    },
    {
      "id": "SHARIT_PT_shader_fx", "title": "Effect", "each": "shader_effects", "each_context": "shader_fx",
      "rows": [
        {"prop": "show_viewport", "text": "Show in Viewport"},
        {"prop": "show_render", "text": "Show in Render"},
        {"auto": ""},
        {"operator": "object.shaderfx_copy", "text": "Duplicate", "icon": "DUPLICATE"},
        {"operator": "object.shaderfx_remove", "text": "Delete", "icon": "X"}
      ]
    }
  ]
}
)JSON";

/** The Material tab of a Grease Pencil object (`properties_material_gpencil.py`, the slots from
 * `GreasePencilMaterialsPanel`): the slots with each material's onion skin, hide and lock, the
 * isolate buttons, the material picker; Surface with Stroke (and Randomize) and Fill, each locked
 * with the material; Settings; Custom Properties. Gaps: the material presets and the Preview. */
static const char *const k_properties_material_gpencil = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "MATERIAL_PT_gpencil_slots", "hide_header": true, "when": "object",
      "rows": [
        {"list": "material_slots", "text": "Material Slots", "active": "active_material_index", "icon": "MATERIAL", "rows": 7,
         "toggles": [{"prop": "material.grease_pencil.ghost", "icon_on": "ONIONSKIN_OFF", "icon_off": "ONIONSKIN_ON", "name": "Hide in Onion Skinning"},
                     {"prop": "material.grease_pencil.hide", "icon_on": "HIDE_ON", "icon_off": "HIDE_OFF", "name": "Hide"},
                     {"prop": "material.grease_pencil.lock", "icon_on": "LOCKED", "icon_off": "UNLOCKED", "name": "Lock"}],
         "add": "object.material_slot_add", "remove": "object.material_slot_remove",
         "menu": "GREASE_PENCIL_MT_material_context_menu", "move": "object.material_slot_move", "move_prop": "direction"},
        {"operator": "grease_pencil.material_isolate", "text": "Isolate Visibility", "icon": "RESTRICT_VIEW_ON", "props": {"affect_visibility": true}},
        {"operator": "grease_pencil.material_isolate", "text": "Isolate Lock", "icon": "LOCKED", "props": {"affect_visibility": false}},
        {"id_picker": "active_material", "text": "-", "new": "material.new"}
      ]
    },
    {
      "id": "MATERIAL_PT_gpencil_surface", "title": "Surface", "data": "object.active_material.grease_pencil", "when": "object.active_material and object.active_material.grease_pencil",
      "rows": [],
      "children": [
        {
          "id": "MATERIAL_PT_gpencil_strokecolor", "title": "Stroke",
          "rows": [
            {"prop": "mode", "enabled": "not lock"},
            {"prop": "stroke_style", "text": "Style", "enabled": "not lock"},
            {"prop": "placement_mode", "when": "mode in {'DOTS', 'BOX'}", "enabled": "not lock"},
            {"prop": "placement_count", "when": "mode in {'DOTS', 'BOX'} and placement_mode == 'COUNT'", "enabled": "not lock"},
            {"prop": "placement_density", "when": "mode in {'DOTS', 'BOX'} and placement_mode == 'DENSITY'", "enabled": "not lock"},
            {"prop": "placement_radius_spacing", "when": "mode in {'DOTS', 'BOX'} and placement_mode == 'RADIUS'", "enabled": "not lock"},
            {"prop": "color", "text": "Base Color", "enabled": "not lock"},
            {"prop": "use_stroke_holdout", "enabled": "not lock"},
            {"id_picker": "stroke_image", "text": "-", "when": "stroke_style == 'TEXTURE'", "enabled": "not lock"},
            {"operator": "image.open", "text": "Open Image", "icon": "FILE_FOLDER", "when": "stroke_style == 'TEXTURE'", "enabled": "not lock"},
            {"prop": "mix_stroke_factor", "text": "Blend", "slider": true, "when": "stroke_style == 'TEXTURE'", "enabled": "not lock"},
            {"prop": "pixel_size", "text": "UV Factor", "when": "stroke_style == 'TEXTURE' and mode == 'LINE'", "enabled": "not lock"},
            {"prop": "alignment_mode", "when": "mode in {'DOTS', 'BOX'}", "enabled": "not lock"},
            {"prop": "alignment_rotation", "when": "mode in {'DOTS', 'BOX'}", "enabled": "not lock"},
            {"prop": "use_overlap_strokes", "when": "mode == 'LINE'", "enabled": "not lock"}
          ],
          "children": [
            {
              "id": "MATERIAL_PT_gpencil_random", "title": "Randomize", "closed": true, "header_prop": "use_randomization", "when": "mode in {'DOTS', 'BOX'}",
              "rows": [
                {"prop": "random_size_factor", "slider": true, "enabled": "not lock and use_randomization"},
                {"prop": "random_strength_factor", "slider": true, "enabled": "not lock and use_randomization"},
                {"prop": "random_rotation_factor", "slider": true, "enabled": "not lock and use_randomization"},
                {"prop": "random_hue_factor", "slider": true, "enabled": "not lock and use_randomization"},
                {"prop": "random_saturation_factor", "slider": true, "enabled": "not lock and use_randomization"},
                {"prop": "random_value_factor", "slider": true, "enabled": "not lock and use_randomization"},
                {"prop": "random_noise_scale", "slider": true, "enabled": "not lock and use_randomization"}
              ]
            }
          ]
        },
        {
          "id": "MATERIAL_PT_gpencil_fillcolor", "title": "Fill",
          "rows": [
            {"prop": "fill_style", "text": "Style", "enabled": "not lock"},
            {"prop": "fill_color", "text": "Base Color", "when": "fill_style == 'SOLID'", "enabled": "not lock"},
            {"prop": "use_fill_holdout", "when": "fill_style == 'SOLID'", "enabled": "not lock"},
            {"prop": "gradient_type", "when": "fill_style == 'GRADIENT'", "enabled": "not lock"},
            {"ramp": "gradient", "when": "fill_style == 'GRADIENT'", "enabled": "not lock"},
            {"prop": "use_fill_holdout", "when": "fill_style == 'GRADIENT'", "enabled": "not lock"},
            {"prop": "texture_offset", "text": "Location", "when": "fill_style == 'GRADIENT'", "enabled": "not lock"},
            {"prop": "texture_angle", "text": "Rotation", "when": "fill_style == 'GRADIENT'", "enabled": "not lock and gradient_type == 'LINEAR'"},
            {"prop": "texture_scale", "text": "Scale", "when": "fill_style == 'GRADIENT'", "enabled": "not lock"},
            {"prop": "fill_color", "text": "Base Color", "when": "fill_style == 'TEXTURE'", "enabled": "not lock"},
            {"prop": "use_fill_holdout", "when": "fill_style == 'TEXTURE'", "enabled": "not lock"},
            {"id_picker": "fill_image", "text": "-", "when": "fill_style == 'TEXTURE'", "enabled": "not lock"},
            {"operator": "image.open", "text": "Open Image", "icon": "FILE_FOLDER", "when": "fill_style == 'TEXTURE'", "enabled": "not lock"},
            {"prop": "mix_factor", "text": "Blend", "slider": true, "when": "fill_style == 'TEXTURE'", "enabled": "not lock"},
            {"prop": "texture_offset", "text": "Location", "when": "fill_style == 'TEXTURE'", "enabled": "not lock"},
            {"prop": "texture_angle", "text": "Rotation", "when": "fill_style == 'TEXTURE'", "enabled": "not lock"},
            {"prop": "texture_scale", "text": "Scale", "when": "fill_style == 'TEXTURE'", "enabled": "not lock"},
            {"prop": "texture_clamp", "text": "Clip Image", "when": "fill_style == 'TEXTURE'", "enabled": "not lock"}
          ]
        }
      ]
    },
    {
      "id": "MATERIAL_PT_gpencil_settings", "title": "Settings", "closed": true, "data": "object.active_material.grease_pencil", "when": "object.active_material and object.active_material.grease_pencil",
      "rows": [
        {"prop": "pass_index"}
      ]
    },
    {
      "id": "MATERIAL_PT_gpencil_custom_props", "title": "Custom Properties", "closed": true, "data": "object.active_material", "when": "object.active_material and object.active_material.grease_pencil",
      "rows": [
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

StringRef props_more_set_builtin(StringRef name)
{
  if (name == "properties_material_gpencil") {
    return k_properties_material_gpencil;
  }
  if (name == "properties_shaderfx") {
    return k_properties_shaderfx;
  }
  if (name == "properties_data_grease_pencil") {
    return k_properties_data_grease_pencil;
  }
  if (name == "properties_collection") {
    return k_properties_collection;
  }
  if (name == "properties_bone") {
    return k_properties_bone;
  }
  return "";
}

}  // namespace blender::ed::sharit
