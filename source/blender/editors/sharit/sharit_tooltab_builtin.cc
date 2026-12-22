/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The Tool tab in the modes without one of their own so far (Object, Edit, Pose, Curves,
 * Grease Pencil): Blender's 3D View sidebar panels of category "Tool" for the mode, the
 * active tool's settings by `tool` (its stored operator and gizmo properties through the
 * `tool_op:` / `tool_gizmo:` roots). Generated from `tools/sharit/tool_drafts` by
 * `tools/sharit/gen_tooltab_builtin.py`; edit the drafts, not this file.
 */

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

static const char *const k_properties_tool_edit_armature = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true},
        {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.use_depth", "when": "tool == 'builtin.cursor'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.orientation", "when": "tool == 'builtin.cursor'"},
        {"label": "Gizmos:", "when": "tool == 'builtin.transform'"},
        {"prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action", "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"},
        {"prop": "scene.transform_orientation_slots[1].type", "when": "tool in {'builtin.move', 'builtin.transform'}"},
        {"prop": "scene.transform_orientation_slots[2].type", "when": "tool in {'builtin.rotate', 'builtin.shear'}"},
        {"prop": "scene.transform_orientation_slots[3].type", "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"},
            {"prop": "tool_gizmo:VIEW3D_GGT_xform_extrude.axis_type", "expand": true, "when": "tool == 'builtin.extrude'"},
            {"prop": "workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"separator": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_armatureedit_options", "title": "Options", "closed": false, "data": "object.data",
      "rows": [
        {"prop": "use_mirror_x"}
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

static const char *const k_properties_tool_edit_curves = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true},
        {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.use_depth", "when": "tool == 'builtin.cursor'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.orientation", "when": "tool == 'builtin.cursor'"},
        {"label": "Gizmos:", "when": "tool == 'builtin.transform'"},
        {"prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action", "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"},
        {"prop": "scene.transform_orientation_slots[1].type", "when": "tool in {'builtin.move', 'builtin.transform'}"},
        {"prop": "scene.transform_orientation_slots[2].type", "when": "tool == 'builtin.rotate'"},
        {"prop": "scene.transform_orientation_slots[3].type", "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"},
            {"prop": "curve_paint_settings.curve_type", "when": "tool == 'builtin.draw'"},
            {"separator": true, "when": "tool == 'builtin.draw'"},
            {"prop": "curve_paint_settings.fit_method", "when": "tool == 'builtin.draw' and curve_paint_settings.curve_type == 'BEZIER'"},
            {"prop": "curve_paint_settings.error_threshold", "when": "tool == 'builtin.draw' and curve_paint_settings.curve_type == 'BEZIER'"},
            {"prop": "curve_paint_settings.corner_angle", "text": "Detect Corners", "leading": "curve_paint_settings.use_corners_detect", "when": "tool == 'builtin.draw' and curve_paint_settings.curve_type == 'BEZIER'"},
            {"separator": true, "when": "tool == 'builtin.draw' and curve_paint_settings.curve_type == 'BEZIER'"},
            {"prop": "curve_paint_settings.radius_taper_start", "text": "Taper Start", "slider": true, "when": "tool == 'builtin.draw'"},
            {"prop": "curve_paint_settings.radius_taper_end", "text": "End", "slider": true, "when": "tool == 'builtin.draw'"},
            {"prop": "curve_paint_settings.radius_min", "text": "Radius Min", "when": "tool == 'builtin.draw'"},
            {"prop": "curve_paint_settings.radius_max", "text": "Max", "when": "tool == 'builtin.draw'"},
            {"prop": "curve_paint_settings.use_pressure_radius", "when": "tool == 'builtin.draw'"},
            {"separator": true, "when": "tool == 'builtin.draw'"},
            {"prop": "curve_paint_settings.depth_mode", "expand": true, "when": "tool == 'builtin.draw'"},
            {"prop": "curve_paint_settings.use_project_only_selected", "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE'"},
            {"prop": "curve_paint_settings.surface_offset", "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE'"},
            {"prop": "curve_paint_settings.use_offset_absolute", "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE'"},
            {"prop": "curve_paint_settings.use_stroke_endpoints", "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE'"},
            {"prop": "curve_paint_settings.surface_plane", "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE' and curve_paint_settings.use_stroke_endpoints"},
            {"prop": "tool_op:CURVES_OT_draw.is_curve_2d", "text": "Curve 2D", "when": "tool == 'builtin.draw'"},
            {"prop": "tool_op:CURVES_OT_draw.bezier_as_nurbs", "text": "As NURBS", "when": "tool == 'builtin.draw'"},
            {"prop": "tool_op:CURVES_OT_pen.size", "when": "tool == 'builtin.pen'"},
            {"prop": "workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"separator": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"}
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

static const char *const k_properties_tool_edit_grease_pencil = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true,
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true},
        {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
        {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.use_depth", "when": "tool == 'builtin.cursor'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.orientation", "when": "tool == 'builtin.cursor'"},
        {"prop": "scene.transform_orientation_slots[1].type", "when": "tool == 'builtin.move'"},
        {"prop": "scene.transform_orientation_slots[2].type", "when": "tool == 'builtin.rotate'"},
        {"prop": "scene.transform_orientation_slots[3].type", "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"},
        {"label": "Gizmos:", "when": "tool == 'builtin.transform'"},
        {"prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action", "when": "tool == 'builtin.transform' and scene.tool_settings.workspace_tool_type != 'FALLBACK'"},
        {"prop": "scene.transform_orientation_slots[1].type", "when": "tool == 'builtin.transform'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_pen.size", "when": "tool == 'builtin.pen'"},
        {"separator": true, "when": "tool == 'builtin.pen'"},
        {"prop": "scene.tool_settings.gpencil_stroke_placement_view3d", "text": "-", "when": "tool == 'builtin.pen'"},
        {"prop": "scene.tool_settings.gpencil_sculpt.lock_axis", "text": "-", "when": "tool == 'builtin.pen'", "active": "scene.tool_settings.gpencil_stroke_placement_view3d != 'SURFACE'"},
        {"prop": "scene.transform_orientation_slots[2].type", "when": "tool == 'builtin.shear'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.layers", "when": "tool == 'builtin.interpolate'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.exclude_breakdowns", "when": "tool == 'builtin.interpolate'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.flip", "when": "tool == 'builtin.interpolate'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.smooth_factor", "when": "tool == 'builtin.interpolate'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.smooth_steps", "when": "tool == 'builtin.interpolate'"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "scene.tool_settings.annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "scene.tool_settings.use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "scene.tool_settings.use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"},
            {"prop": "scene.tool_settings.workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"separator": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_lasso', 'builtin.select_circle'}"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"}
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

static const char *const k_properties_tool_edit_mesh = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true},
        {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.use_depth", "when": "tool == 'builtin.cursor'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.orientation", "when": "tool == 'builtin.cursor'"},
        {"label": "Gizmos:", "when": "tool == 'builtin.transform'"},
        {"prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action", "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"},
        {"prop": "scene.transform_orientation_slots[1].type", "when": "tool in {'builtin.move', 'builtin.transform'}"},
        {"prop": "scene.transform_orientation_slots[2].type", "when": "tool in {'builtin.rotate', 'builtin.shear'}"},
        {"prop": "scene.transform_orientation_slots[3].type", "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"},
            {"prop": "plane_depth", "text": "Depth", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "plane_orientation", "text": "Orientation", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "snap_elements_tool", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "plane_axis", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "plane_axis_auto", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"label": "Base", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:VIEW3D_OT_interactive_add.plane_origin_base", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:VIEW3D_OT_interactive_add.plane_aspect_base", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"label": "Height", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:VIEW3D_OT_interactive_add.plane_origin_depth", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:VIEW3D_OT_interactive_add.plane_aspect_depth", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:MESH_OT_primitive_cone_add.vertices", "when": "tool == 'builtin.primitive_cone_add'"},
            {"prop": "tool_op:MESH_OT_primitive_cone_add.end_fill_type", "when": "tool == 'builtin.primitive_cone_add'"},
            {"prop": "tool_op:MESH_OT_primitive_cylinder_add.vertices", "when": "tool == 'builtin.primitive_cylinder_add'"},
            {"prop": "tool_op:MESH_OT_primitive_cylinder_add.end_fill_type", "when": "tool == 'builtin.primitive_cylinder_add'"},
            {"prop": "tool_op:MESH_OT_primitive_uv_sphere_add.segments", "when": "tool == 'builtin.primitive_uv_sphere_add'"},
            {"prop": "tool_op:MESH_OT_primitive_uv_sphere_add.ring_count", "when": "tool == 'builtin.primitive_uv_sphere_add'"},
            {"prop": "tool_op:MESH_OT_primitive_quad_sphere_add.segments", "when": "tool == 'builtin.primitive_quad_sphere_add'"},
            {"prop": "tool_op:MESH_OT_primitive_quad_sphere_add.method", "when": "tool == 'builtin.primitive_quad_sphere_add'"},
            {"prop": "tool_op:MESH_OT_primitive_ico_sphere_add.subdivisions", "when": "tool == 'builtin.primitive_ico_sphere_add'"},
            {"prop": "tool_gizmo:VIEW3D_GGT_xform_extrude.axis_type", "expand": true, "when": "tool == 'builtin.extrude_region'"},
            {"prop": "tool_op:MESH_OT_extrude_region_shrink_fatten.TRANSFORM_OT_shrink_fatten.use_even_offset", "when": "tool == 'builtin.extrude_along_normals'"},
            {"prop": "tool_op:MESH_OT_dupli_extrude_cursor.rotate_source", "when": "tool == 'builtin.extrude_to_cursor'"},
            {"prop": "tool_op:MESH_OT_inset.use_outset", "when": "tool == 'builtin.inset_faces'"},
            {"prop": "tool_op:MESH_OT_inset.use_individual", "when": "tool == 'builtin.inset_faces'"},
            {"prop": "tool_op:MESH_OT_inset.use_even_offset", "when": "tool == 'builtin.inset_faces'"},
            {"prop": "tool_op:MESH_OT_inset.use_relative_offset", "when": "tool == 'builtin.inset_faces'"},
            {"prop": "tool_op:MESH_OT_bevel.affect", "expand": true, "when": "tool == 'builtin.bevel'"},
            {"separator": true, "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.offset_type", "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.segments", "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.profile", "text": "Shape", "slider": true, "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.material", "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.harden_normals", "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.clamp_overlap", "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.loop_slide", "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.mark_seam", "text": "Seam", "heading": "Mark", "when": "tool == 'builtin.bevel'", "active": "tool_op:MESH_OT_bevel.affect == 'EDGES'"},
            {"prop": "tool_op:MESH_OT_bevel.mark_sharp", "text": "Sharp", "when": "tool == 'builtin.bevel'", "active": "tool_op:MESH_OT_bevel.affect == 'EDGES'"},
            {"prop": "tool_op:MESH_OT_bevel.miter_outer", "text": "Miter Outer", "when": "tool == 'builtin.bevel'", "active": "tool_op:MESH_OT_bevel.affect == 'EDGES'"},
            {"prop": "tool_op:MESH_OT_bevel.miter_inner", "text": "Inner", "when": "tool == 'builtin.bevel'", "active": "tool_op:MESH_OT_bevel.affect == 'EDGES'"},
            {"prop": "tool_op:MESH_OT_bevel.spread", "when": "tool == 'builtin.bevel' and tool_op:MESH_OT_bevel.miter_inner == 'ARC'", "active": "tool_op:MESH_OT_bevel.affect == 'EDGES'"},
            {"separator": true, "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.vmesh_method", "text": "Intersections", "when": "tool == 'builtin.bevel'", "active": "tool_op:MESH_OT_bevel.affect == 'EDGES'"},
            {"prop": "tool_op:MESH_OT_bevel.face_strength_mode", "text": "Face Strength", "when": "tool == 'builtin.bevel'"},
            {"prop": "tool_op:MESH_OT_bevel.profile_type", "when": "tool == 'builtin.bevel'"},
            {"curve": "custom_bevel_profile_preset", "when": "tool == 'builtin.bevel' and tool_op:MESH_OT_bevel.profile_type == 'CUSTOM'"},
            {"prop": "custom_bevel_profile_preset.use_sample_straight_edges", "text": "Sample Straight Edges", "when": "tool == 'builtin.bevel' and tool_op:MESH_OT_bevel.profile_type == 'CUSTOM'"},
            {"prop": "custom_bevel_profile_preset.use_sample_even_lengths", "text": "Sample Even Lengths", "when": "tool == 'builtin.bevel' and tool_op:MESH_OT_bevel.profile_type == 'CUSTOM'"},
            {"prop": "tool_op:MESH_OT_loopcut_slide.MESH_OT_loopcut.number_cuts", "when": "tool == 'builtin.loop_cut'"},
            {"prop": "tool_op:MESH_OT_loopcut_slide.TRANSFORM_OT_edge_slide.correct_uv", "when": "tool == 'builtin.loop_cut'"},
            {"prop": "tool_op:MESH_OT_knife_tool.use_occlude_geometry", "when": "tool == 'builtin.knife'"},
            {"prop": "tool_op:MESH_OT_knife_tool.only_selected", "when": "tool == 'builtin.knife'"},
            {"prop": "tool_op:MESH_OT_knife_tool.xray", "when": "tool == 'builtin.knife'"},
            {"prop": "tool_op:MESH_OT_knife_tool.visible_measurements", "when": "tool == 'builtin.knife'"},
            {"prop": "tool_op:MESH_OT_knife_tool.angle_snapping", "when": "tool == 'builtin.knife'"},
            {"prop": "tool_op:MESH_OT_knife_tool.angle_snapping_increment", "text": "Snap Increment", "when": "tool == 'builtin.knife'"},
            {"prop": "tool_op:MESH_OT_bisect.use_fill", "when": "tool == 'builtin.bisect'"},
            {"prop": "tool_op:MESH_OT_bisect.clear_inner", "when": "tool == 'builtin.bisect'"},
            {"prop": "tool_op:MESH_OT_bisect.clear_outer", "when": "tool == 'builtin.bisect'"},
            {"prop": "tool_op:MESH_OT_bisect.threshold", "when": "tool == 'builtin.bisect'"},
            {"prop": "tool_op:MESH_OT_polybuild_face_at_cursor_move.MESH_OT_polybuild_face_at_cursor.create_quads", "when": "tool == 'builtin.poly_build'"},
            {"prop": "tool_op:MESH_OT_spin.steps", "when": "tool == 'builtin.spin'"},
            {"prop": "tool_op:MESH_OT_spin.dupli", "when": "tool == 'builtin.spin'"},
            {"prop": "tool_gizmo:MESH_GGT_spin.axis", "expand": true, "when": "tool == 'builtin.spin'"},
            {"prop": "tool_op:MESH_OT_vertices_smooth.repeat", "when": "tool == 'builtin.smooth'"},
            {"prop": "tool_op:TRANSFORM_OT_vertex_random.uniform", "when": "tool == 'builtin.randomize'"},
            {"prop": "tool_op:TRANSFORM_OT_vertex_random.normal", "when": "tool == 'builtin.randomize'"},
            {"prop": "tool_op:TRANSFORM_OT_vertex_random.seed", "when": "tool == 'builtin.randomize'"},
            {"prop": "tool_op:TRANSFORM_OT_edge_slide.correct_uv", "when": "tool == 'builtin.edge_slide'"},
            {"prop": "tool_op:TRANSFORM_OT_vert_slide.correct_uv", "when": "tool == 'builtin.vertex_slide'"},
            {"prop": "tool_op:TRANSFORM_OT_shrink_fatten.use_even_offset", "when": "tool == 'builtin.shrink_fatten'"},
            {"prop": "tool_op:MESH_OT_rip_move.MESH_OT_rip.use_fill", "when": "tool == 'builtin.rip_region'"},
            {"prop": "workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"separator": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_meshedit_options", "title": "Options", "closed": true, "data": "scene.tool_settings",
      "rows": [
      ],
      "children": [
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

static const char *const k_properties_tool_object = R"JSON(
{
  "root": "object",
  "needs": "",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true},
        {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.use_depth", "when": "tool == 'builtin.cursor'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.orientation", "when": "tool == 'builtin.cursor'"},
        {"label": "Gizmos:", "when": "tool == 'builtin.transform'"},
        {"prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action", "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"},
        {"prop": "scene.transform_orientation_slots[1].type", "when": "tool in {'builtin.move', 'builtin.transform'}"},
        {"prop": "scene.transform_orientation_slots[2].type", "when": "tool == 'builtin.rotate'"},
        {"prop": "scene.transform_orientation_slots[3].type", "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"},
            {"prop": "plane_depth", "text": "Depth", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "plane_orientation", "text": "Orientation", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "snap_elements_tool", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "plane_axis", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "plane_axis_auto", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"label": "Base", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:VIEW3D_OT_interactive_add.plane_origin_base", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:VIEW3D_OT_interactive_add.plane_aspect_base", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"label": "Height", "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:VIEW3D_OT_interactive_add.plane_origin_depth", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:VIEW3D_OT_interactive_add.plane_aspect_depth", "expand": true, "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"},
            {"prop": "tool_op:MESH_OT_primitive_cone_add.vertices", "when": "tool == 'builtin.primitive_cone_add'"},
            {"prop": "tool_op:MESH_OT_primitive_cone_add.end_fill_type", "when": "tool == 'builtin.primitive_cone_add'"},
            {"prop": "tool_op:MESH_OT_primitive_cylinder_add.vertices", "when": "tool == 'builtin.primitive_cylinder_add'"},
            {"prop": "tool_op:MESH_OT_primitive_cylinder_add.end_fill_type", "when": "tool == 'builtin.primitive_cylinder_add'"},
            {"prop": "tool_op:MESH_OT_primitive_uv_sphere_add.segments", "when": "tool == 'builtin.primitive_uv_sphere_add'"},
            {"prop": "tool_op:MESH_OT_primitive_uv_sphere_add.ring_count", "when": "tool == 'builtin.primitive_uv_sphere_add'"},
            {"prop": "tool_op:MESH_OT_primitive_quad_sphere_add.segments", "when": "tool == 'builtin.primitive_quad_sphere_add'"},
            {"prop": "tool_op:MESH_OT_primitive_quad_sphere_add.method", "when": "tool == 'builtin.primitive_quad_sphere_add'"},
            {"prop": "tool_op:MESH_OT_primitive_ico_sphere_add.subdivisions", "when": "tool == 'builtin.primitive_ico_sphere_add'"},
            {"prop": "workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"separator": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_object_options", "title": "Options", "closed": false, "data": "scene.tool_settings",
      "rows": [
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_object_options_transform", "title": "Transform", "closed": false, "hide_header": true, "data": "scene.tool_settings",
          "rows": [
            {"prop": "use_transform_data_origin", "text": "Origins", "heading": "Affect Only"},
            {"prop": "use_transform_pivot_point_align", "text": "Locations"},
            {"prop": "use_transform_skip_children", "text": "Parents"}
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

static const char *const k_properties_tool_paint_grease_pencil = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.gpencil_paint",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true},
        {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
        {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.use_depth", "when": "tool == 'builtin.cursor'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.orientation", "when": "tool == 'builtin.cursor'"},
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_gpencil_paint"}, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush"},
        {"id_picker": "brush.gpencil_settings.material", "text": "-", "enabled": "False", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.gpencil_settings.use_material_pin"},
        {"id_picker": "object.active_material", "text": "-", "enabled": "False", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and not brush.gpencil_settings.use_material_pin"},
        {"prop": "brush.gpencil_settings.use_material_pin", "text": "-", "icon": "UNPINNED", "toggle": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush"},
        {"prop": "color_mode", "text": "-", "expand": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.gpencil_brush_type in {'DRAW', 'FILL'} and not brush.gpencil_settings.pin_draw_mode"},
        {"prop": "brush.gpencil_settings.brush_draw_mode", "text": "-", "expand": true, "enabled": "not brush.gpencil_settings.pin_draw_mode", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.gpencil_brush_type in {'DRAW', 'FILL'} and brush.gpencil_settings.pin_draw_mode"},
        {"prop": "brush.color", "text": "-", "wheel": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.gpencil_brush_type in {'DRAW', 'FILL'} and ((not brush.gpencil_settings.pin_draw_mode and color_mode == 'VERTEXCOLOR') or (brush.gpencil_settings.pin_draw_mode and brush.gpencil_settings.brush_draw_mode == 'VERTEXCOLOR')) and not brush.use_unified_color"},
        {"prop": "unified_paint_settings.color", "text": "-", "wheel": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.gpencil_brush_type in {'DRAW', 'FILL'} and ((not brush.gpencil_settings.pin_draw_mode and color_mode == 'VERTEXCOLOR') or (brush.gpencil_settings.pin_draw_mode and brush.gpencil_settings.brush_draw_mode == 'VERTEXCOLOR')) and brush.use_unified_color"},
        {"prop": "brush.gpencil_settings.pin_draw_mode", "text": "-", "icon": "UNPINNED", "toggle": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.gpencil_brush_type in {'DRAW', 'FILL'}"},
        {"prop": "brush.size", "text": "Size", "slider": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.use_locked_size != 'SCENE' and not brush.use_unified_size", "trailing": [{"prop": "brush.use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "unified_paint_settings.size", "text": "Size", "slider": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.use_locked_size != 'SCENE' and brush.use_unified_size", "trailing": [{"prop": "brush.use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "brush.unprojected_size", "text": "Size", "slider": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.use_locked_size == 'SCENE' and not brush.use_unified_size", "trailing": [{"prop": "brush.use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "unified_paint_settings.unprojected_size", "text": "Size", "slider": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.use_locked_size == 'SCENE' and brush.use_unified_size", "trailing": [{"prop": "brush.use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "brush.strength", "text": "Strength", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and not brush.use_unified_strength", "trailing": [{"prop": "brush.use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "unified_paint_settings.strength", "text": "Strength", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush and brush.use_unified_strength", "trailing": [{"prop": "brush.use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
        {"prop": "tool_op:GREASE_PENCIL_OT_primitive_box.subdivision", "when": "tool == 'builtin.box' and brush"},
        {"prop": "tool_op:GREASE_PENCIL_OT_primitive_circle.subdivision", "when": "tool == 'builtin.circle' and brush"},
        {"prop": "tool_op:GREASE_PENCIL_OT_primitive_line.subdivision", "when": "tool == 'builtin.line' and brush"},
        {"prop": "tool_op:GREASE_PENCIL_OT_primitive_polyline.subdivision", "when": "tool == 'builtin.polyline' and brush"},
        {"prop": "tool_op:GREASE_PENCIL_OT_primitive_arc.subdivision", "when": "tool == 'builtin.arc' and brush"},
        {"prop": "tool_op:GREASE_PENCIL_OT_primitive_curve.subdivision", "when": "tool == 'builtin.curve' and brush"},
        {"prop": "brush.gpencil_settings.stroke_type", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush"},
        {"prop": "brush.gpencil_settings.caps_type", "text": "Caps Type", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush"},
        {"prop": "scene.tool_settings.gpencil_sculpt.use_thickness_curve", "text": "Thickness Profile", "icon": "SPHERECURVE", "toggle": true, "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and brush"},
        {"prop": "brush.gpencil_settings.use_active_layer_only", "when": "tool in {'builtin.trim', 'builtin.carver'} and brush"},
        {"prop": "brush.gpencil_settings.use_keep_caps_eraser", "when": "tool in {'builtin.trim', 'builtin.carver'} and brush"},
        {"prop": "tool_op:UI_OT_eyedropper_grease_pencil_color.mode", "text": "-", "expand": true, "when": "tool == 'builtin.eyedropper'"},
        {"prop": "tool_op:UI_OT_eyedropper_grease_pencil_color.material_mode", "when": "tool == 'builtin.eyedropper' and tool_op:UI_OT_eyedropper_grease_pencil_color.mode == 'MATERIAL'"},
        {"id_picker": "palette", "text": "-", "new": "palette.new", "when": "tool == 'builtin.eyedropper' and tool_op:UI_OT_eyedropper_grease_pencil_color.mode == 'PALETTE'"},
        {"palette": "palette", "when": "tool == 'builtin.eyedropper' and tool_op:UI_OT_eyedropper_grease_pencil_color.mode == 'PALETTE' and palette"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.layers", "when": "tool == 'builtin.interpolate'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.flip", "when": "tool == 'builtin.interpolate'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.smooth_factor", "when": "tool == 'builtin.interpolate'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.smooth_steps", "when": "tool == 'builtin.interpolate'"},
        {"prop": "tool_op:GREASE_PENCIL_OT_interpolate.exclude_breakdowns", "when": "tool == 'builtin.interpolate'"},
        {"prop": "scene.tool_settings.workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
        {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
        {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
        {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
        {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
        {"separator": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_lasso', 'builtin.select_circle'}"},
        {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
        {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.gpencil_paint", "when": "tool in {'builtin.brush', 'builtin_brush.Erase', 'builtin_brush.Fill', 'builtin.box', 'builtin.circle', 'builtin.line', 'builtin.polyline', 'builtin.arc', 'builtin.curve'}",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_gpencil_paint"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_settings", "title": "Brush Settings", "closed": true, "data": "scene.tool_settings.gpencil_paint.brush", "when": "tool in {'builtin.brush', 'builtin_brush.Erase', 'builtin_brush.Fill', 'builtin.box', 'builtin.circle', 'builtin.line', 'builtin.polyline', 'builtin.arc', 'builtin.curve'} and scene.tool_settings.gpencil_paint.brush", "header_preset": {"subdir": "gpencil_brush", "menu": "VIEW3D_PT_gpencil_brush_presets", "add": "scene.gpencil_brush_preset_add"},
      "rows": [
        {"id_picker": "gpencil_settings.material", "text": "-", "when": "gpencil_brush_type in {'DRAW', 'FILL'} and gpencil_settings.use_material_pin"},
        {"id_picker": "object.active_material", "text": "-", "enabled": "False", "when": "gpencil_brush_type in {'DRAW', 'FILL'} and not gpencil_settings.use_material_pin"},
        {"prop": "gpencil_settings.use_material_pin", "text": "-", "icon": "UNPINNED", "toggle": true, "when": "gpencil_brush_type in {'DRAW', 'FILL'}"},
        {"prop": "size", "text": "Size", "slider": true, "when": "(gpencil_brush_type in {'DRAW', 'ERASE', 'TINT'} or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and (use_locked_size != 'SCENE' or not (gpencil_brush_type == 'DRAW' or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'})) and not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_paint.unified_paint_settings.size", "text": "Size", "slider": true, "when": "(gpencil_brush_type in {'DRAW', 'ERASE', 'TINT'} or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and (use_locked_size != 'SCENE' or not (gpencil_brush_type == 'DRAW' or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'})) and use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "unprojected_size", "text": "Size", "slider": true, "when": "(gpencil_brush_type in {'DRAW', 'ERASE', 'TINT'} or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and use_locked_size == 'SCENE' and (gpencil_brush_type == 'DRAW' or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_paint.unified_paint_settings.unprojected_size", "text": "Size", "slider": true, "when": "(gpencil_brush_type in {'DRAW', 'ERASE', 'TINT'} or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and use_locked_size == 'SCENE' and (gpencil_brush_type == 'DRAW' or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "gpencil_settings.curve_sensitivity", "when": "(gpencil_brush_type in {'DRAW', 'ERASE', 'TINT'} or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and scene.tool_settings.gpencil_paint.show_size_curve", "active": "use_pressure_size"},
        {"prop": "strength", "text": "Strength", "when": "(gpencil_brush_type in {'DRAW', 'ERASE', 'TINT'} or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_paint.unified_paint_settings.strength", "text": "Strength", "when": "(gpencil_brush_type in {'DRAW', 'ERASE', 'TINT'} or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "gpencil_settings.curve_strength", "when": "(gpencil_brush_type in {'DRAW', 'ERASE', 'TINT'} or tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}) and scene.tool_settings.gpencil_paint.show_strength_curve", "active": "use_pressure_strength"},
        {"prop": "gpencil_settings.stroke_type", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}"},
        {"prop": "gpencil_settings.caps_type", "text": "Caps Type", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}"},
        {"prop": "scene.tool_settings.gpencil_sculpt.use_thickness_curve", "text": "Use Thickness Profile", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'}"},
        {"curve": "scene.tool_settings.gpencil_sculpt.thickness_primitive_curve", "when": "tool in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and scene.tool_settings.gpencil_sculpt.use_thickness_curve"},
        {"prop": "gpencil_settings.stroke_type", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'DRAW'"},
        {"prop": "gpencil_settings.use_cyclic_stroke", "text": "Cyclic", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'DRAW'"},
        {"prop": "gpencil_settings.caps_type", "text": "Caps Type", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'DRAW'"},
        {"prop": "gpencil_settings.fill_direction", "text": "-", "expand": true, "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'FILL'"},
        {"prop": "gpencil_settings.fill_factor", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'FILL' and gpencil_settings.fill_solver == 'PIXEL'"},
        {"prop": "gpencil_settings.dilate", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'FILL' and gpencil_settings.fill_solver == 'PIXEL'"},
        {"prop": "size", "text": "Thickness", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'FILL' and gpencil_settings.fill_solver == 'PIXEL'"},
        {"prop": "size", "text": "Size", "slider": true, "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'FILL' and gpencil_settings.fill_solver != 'PIXEL' and use_locked_size != 'SCENE'"},
        {"prop": "unprojected_size", "text": "Size", "slider": true, "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'FILL' and gpencil_settings.fill_solver != 'PIXEL' and use_locked_size == 'SCENE'"},
        {"prop": "gpencil_settings.eraser_mode", "expand": true, "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'ERASE'"},
        {"prop": "gpencil_settings.use_active_layer_only", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'ERASE'"},
        {"prop": "gpencil_settings.use_keep_caps_eraser", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'ERASE' and gpencil_settings.eraser_mode in {'HARD', 'SOFT'}"},
        {"prop": "gpencil_settings.vertex_mode", "text": "Stroke Mode", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'TINT'"},
        {"prop": "curve_distance_falloff_preset", "text": "Falloff", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'TINT'"},
        {"curve": "curve_distance_falloff", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'TINT' and curve_distance_falloff_preset == 'CUSTOM'"},
        {"prop": "gpencil_settings.use_active_layer_only", "when": "tool not in {'builtin.arc', 'builtin.curve', 'builtin.line', 'builtin.box', 'builtin.circle', 'builtin.polyline'} and gpencil_brush_type == 'TINT'"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_advanced", "title": "Advanced", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_paint.brush and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type not in {'ERASE', 'TINT', 'FILL'}",
          "rows": [
            {"prop": "use_locked_size", "expand": true},
            {"separator": true},
            {"prop": "spacing", "slider": true},
            {"separator": true},
            {"prop": "gpencil_settings.active_smooth_factor"},
            {"separator": true},
            {"prop": "gpencil_settings.angle", "slider": true},
            {"prop": "gpencil_settings.angle_factor", "text": "Factor", "slider": true},
            {"separator": true},
            {"prop": "gpencil_settings.hardness", "slider": true},
            {"prop": "gpencil_settings.aspect", "enabled": "not (scene.tool_settings.gpencil_paint.brush.gpencil_settings.use_material_pin and scene.tool_settings.gpencil_paint.brush.gpencil_settings.material.grease_pencil.mode == 'LINE') and not (not scene.tool_settings.gpencil_paint.brush.gpencil_settings.use_material_pin and object.active_material.grease_pencil.mode == 'LINE')"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_fill_advanced", "title": "Advanced", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_paint.brush and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type == 'FILL'",
          "rows": [
            {"prop": "gpencil_settings.fill_solver"},
            {"separator": true},
            {"prop": "use_locked_size", "expand": true, "when": "gpencil_settings.fill_solver == 'DELAUNAY'"},
            {"separator": true, "when": "gpencil_settings.fill_solver == 'DELAUNAY'"},
            {"prop": "gpencil_settings.fill_draw_mode", "text": "Boundary", "trailing": [{"prop": "gpencil_settings.show_fill_boundary", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]},
            {"separator": true},
            {"prop": "gpencil_settings.fill_layer_mode", "text": "Layers"},
            {"separator": true, "when": "gpencil_settings.fill_solver == 'PIXEL'"},
            {"prop": "gpencil_settings.fill_simplify_level", "text": "Simplify", "when": "gpencil_settings.fill_solver == 'PIXEL'"},
            {"prop": "gpencil_settings.fill_threshold", "text": "Ignore Transparent", "leading": "gpencil_settings.show_fill", "when": "gpencil_settings.fill_draw_mode != 'STROKE'"},
            {"separator": true},
            {"prop": "gpencil_settings.use_fill_limit", "when": "gpencil_settings.fill_solver == 'PIXEL'"},
            {"prop": "gpencil_settings.use_auto_remove_fill_guides"}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_gap_closure", "title": "Gap Closure", "closed": false, "when": "scene.tool_settings.gpencil_paint.brush and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type == 'FILL'",
              "rows": [
                {"prop": "gpencil_settings.extend_stroke_factor", "text": "Size", "when": "gpencil_settings.fill_solver == 'PIXEL'"},
                {"prop": "gpencil_settings.fill_extend_mode", "text": "Mode", "when": "gpencil_settings.fill_solver == 'PIXEL'"},
                {"prop": "gpencil_settings.show_fill_extend", "text": "Visual Aids", "when": "gpencil_settings.fill_solver == 'PIXEL'"},
                {"prop": "gpencil_settings.use_collide_strokes", "when": "gpencil_settings.fill_solver == 'PIXEL' and gpencil_settings.fill_extend_mode == 'EXTEND'"},
                {"prop": "gpencil_settings.fill_internal_gaps", "when": "gpencil_settings.fill_solver != 'PIXEL'"},
                {"prop": "gpencil_settings.fill_gap_factor", "text": "Detection Factor", "when": "gpencil_settings.fill_solver != 'PIXEL' and gpencil_settings.fill_internal_gaps"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_stroke", "title": "Stroke", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_paint.brush and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type == 'DRAW'",
          "rows": [
          ],
          "children": [
            {
              "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_post_processing", "title": "Post-Processing", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_paint.brush and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type not in {'ERASE', 'FILL', 'TINT'}", "header_prop": "gpencil_settings.use_settings_postprocess",
              "rows": [
                {"prop": "gpencil_settings.pen_smooth_factor", "active": "gpencil_settings.use_settings_postprocess"},
                {"prop": "gpencil_settings.pen_smooth_steps", "active": "gpencil_settings.use_settings_postprocess"},
                {"prop": "gpencil_settings.pen_subdivision_steps", "text": "Subdivisions", "active": "gpencil_settings.use_settings_postprocess and gpencil_settings.simplify_pixel_threshold == 0"},
                {"prop": "gpencil_settings.simplify_pixel_threshold", "slider": true, "active": "gpencil_settings.use_settings_postprocess"},
                {"prop": "gpencil_settings.use_trim", "active": "gpencil_settings.use_settings_postprocess"},
                {"separator": true},
                {"prop": "gpencil_settings.material_alt", "text": "Outline", "leading": "gpencil_settings.use_settings_outline", "active": "gpencil_settings.use_settings_postprocess"},
                {"prop": "gpencil_settings.outline_thickness_factor", "active": "gpencil_settings.use_settings_postprocess", "enabled": "gpencil_settings.use_settings_outline"},
                {"separator": true},
                {"prop": "gpencil_settings.curve_type", "active": "gpencil_settings.use_settings_postprocess"},
                {"prop": "gpencil_settings.conversion_threshold", "active": "gpencil_settings.use_settings_postprocess", "enabled": "gpencil_settings.curve_type != 'POLY'"}
              ]
            },
            {
              "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_random", "title": "Randomize", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_paint.brush and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type not in {'ERASE', 'FILL', 'TINT'}", "header_prop": "gpencil_settings.use_settings_random",
              "rows": [
                {"prop": "gpencil_settings.random_pressure", "text": "Radius", "slider": true, "enabled": "gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure", "trailing": [{"prop": "gpencil_settings.use_stroke_random_radius", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "gpencil_settings.use_random_press_radius", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"curve": "gpencil_settings.curve_random_pressure", "when": "gpencil_settings.use_random_press_radius", "enabled": "gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure"},
                {"prop": "gpencil_settings.random_strength", "text": "Strength", "slider": true, "enabled": "gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure", "trailing": [{"prop": "gpencil_settings.use_stroke_random_strength", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "gpencil_settings.use_random_press_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"curve": "gpencil_settings.curve_random_strength", "when": "gpencil_settings.use_random_press_strength", "enabled": "gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure"},
                {"prop": "gpencil_settings.uv_random", "text": "Rotation", "slider": true, "enabled": "gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure", "trailing": [{"prop": "gpencil_settings.use_stroke_random_uv", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "gpencil_settings.use_random_press_uv", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"curve": "gpencil_settings.curve_random_uv", "when": "gpencil_settings.use_random_press_uv", "enabled": "gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure"},
                {"separator": true},
                {"prop": "hue_jitter", "slider": true, "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR' and gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure", "trailing": [{"prop": "use_stroke_random_hue", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_hue", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"curve": "curve_random_hue", "when": "use_random_press_hue", "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR' and gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure"},
                {"prop": "saturation_jitter", "slider": true, "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR' and gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure", "trailing": [{"prop": "use_stroke_random_sat", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_sat", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"curve": "curve_random_saturation", "when": "use_random_press_sat", "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR' and gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure"},
                {"prop": "value_jitter", "slider": true, "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR' and gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure", "trailing": [{"prop": "use_stroke_random_val", "icon_on": "GP_SELECT_STROKES", "icon_off": "GP_SELECT_STROKES"}, {"prop": "use_random_press_val", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}]},
                {"curve": "curve_random_value", "when": "use_random_press_val", "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR' and gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure"},
                {"separator": true},
                {"prop": "gpencil_settings.pen_jitter", "slider": true, "enabled": "gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure", "trailing": [{"prop": "gpencil_settings.use_jitter_pressure", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_paint.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
                {"curve": "gpencil_settings.curve_jitter", "when": "scene.tool_settings.gpencil_paint.show_jitter_curve", "enabled": "gpencil_settings.use_settings_random", "active": "not scene.tool_settings.gpencil_paint.show_jitter_curve or gpencil_settings.use_jitter_pressure"}
              ]
            },
            {
              "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_stabilizer", "title": "Stabilize Stroke", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_paint.brush and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type == 'DRAW'", "header_prop": "use_smooth_stroke",
              "rows": [
                {"prop": "smooth_stroke_radius", "text": "Radius", "slider": true, "active": "use_smooth_stroke"},
                {"prop": "smooth_stroke_factor", "text": "Factor", "slider": true, "active": "use_smooth_stroke"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_grease_pencil_paint_appearance", "title": "Cursor", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_paint.brush", "header_prop": "scene.tool_settings.gpencil_paint.show_brush",
          "rows": [
            {"prop": "gpencil_settings.show_lasso", "text": "Show Fill Color While Drawing", "when": "gpencil_brush_type == 'DRAW'", "active": "scene.tool_settings.gpencil_paint.show_brush"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_mixcolor", "title": "Color", "closed": false, "data": "scene.tool_settings.gpencil_paint.brush", "when": "object and scene.tool_settings.gpencil_paint.brush and tool not in {'builtin.trim', 'builtin.carver', 'builtin.eyedropper', 'builtin.interpolate'} and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type in {'DRAW', 'FILL', 'TINT'}",
      "rows": [
        {"prop": "scene.tool_settings.gpencil_paint.color_mode", "text": "-", "expand": true},
        {"prop": "color", "text": "-", "wheel": true, "when": "not use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}], "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR'"},
        {"prop": "scene.tool_settings.gpencil_paint.unified_paint_settings.color", "text": "-", "wheel": true, "when": "use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}], "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR'"},
        {"prop": "secondary_color", "text": "-", "when": "not use_unified_color", "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR'"},
        {"prop": "scene.tool_settings.gpencil_paint.unified_paint_settings.secondary_color", "text": "-", "when": "use_unified_color", "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR'"},
        {"operator": "paint.brush_colors_flip", "text": "-", "icon": "FILE_REFRESH", "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR'"},
        {"prop": "gpencil_settings.vertex_color_factor", "text": "Mix Factor", "slider": true, "when": "gpencil_brush_type in {'DRAW', 'FILL'}", "enabled": "scene.tool_settings.gpencil_paint.color_mode == 'VERTEXCOLOR'"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_grease_pencil_v3_brush_mix_palette", "title": "Palette", "closed": false, "data": "scene.tool_settings.gpencil_paint", "when": "object and scene.tool_settings.gpencil_paint.brush and tool not in {'builtin.trim', 'builtin.carver', 'builtin.eyedropper', 'builtin.interpolate'} and scene.tool_settings.gpencil_paint.brush.gpencil_brush_type in {'DRAW', 'FILL', 'TINT'}",
          "rows": [
            {"id_picker": "palette", "text": "-", "new": "palette.new", "enabled": "color_mode == 'VERTEXCOLOR'"},
            {"palette": "palette", "when": "palette", "enabled": "color_mode == 'VERTEXCOLOR'"}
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

static const char *const k_properties_tool_pose = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true},
        {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
        {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.use_depth", "when": "tool == 'builtin.cursor'"},
        {"prop": "tool_op:VIEW3D_OT_cursor3d.orientation", "when": "tool == 'builtin.cursor'"},
        {"label": "Gizmos:", "when": "tool == 'builtin.transform'"},
        {"prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action", "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"},
        {"prop": "scene.transform_orientation_slots[1].type", "when": "tool in {'builtin.move', 'builtin.transform'}"},
        {"prop": "scene.transform_orientation_slots[2].type", "when": "tool == 'builtin.rotate'"},
        {"prop": "scene.transform_orientation_slots[3].type", "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"},
            {"prop": "workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"separator": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_posemode_options", "title": "Pose Options", "closed": false, "data": "object.pose",
      "rows": [
        {"prop": "use_auto_ik"},
        {"prop": "use_mirror_x"},
        {"prop": "use_mirror_relative", "active": "use_mirror_x and not use_auto_ik"},
        {"label": "Affect Only"},
        {"prop": "scene.tool_settings.use_transform_pivot_point_align", "text": "Locations"}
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

static const char *const k_properties_tool_sculpt_curves = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.curves_sculpt",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "scene.tool_settings.annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "scene.tool_settings.use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "scene.tool_settings.use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.curves_sculpt", "when": "tool in {'builtin.brush', 'builtin_brush.selection_paint', 'builtin_brush.density', 'builtin_brush.add', 'builtin_brush.delete'}",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_sculpt_curves"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_brush_settings", "title": "Brush Settings", "closed": false, "data": "scene.tool_settings.curves_sculpt.brush", "when": "tool in {'builtin.brush', 'builtin_brush.selection_paint', 'builtin_brush.density', 'builtin_brush.add', 'builtin_brush.delete'} and scene.tool_settings.curves_sculpt.brush",
      "rows": [
        {"prop": "size", "text": "Size", "slider": true, "when": "not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.curves_sculpt.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.curves_sculpt.unified_paint_settings.size", "text": "Size", "slider": true, "when": "use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.curves_sculpt.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_size", "when": "scene.tool_settings.curves_sculpt.show_size_curve", "active": "use_pressure_size"},
        {"prop": "strength", "slider": true, "when": "curves_sculpt_brush_type not in {'SLIDE', 'ADD', 'DELETE'} and not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.curves_sculpt.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.curves_sculpt.unified_paint_settings.strength", "slider": true, "when": "curves_sculpt_brush_type not in {'SLIDE', 'ADD', 'DELETE'} and use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.curves_sculpt.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "strength", "slider": true, "when": "curves_sculpt_brush_type == 'SLIDE' and not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "scene.tool_settings.curves_sculpt.unified_paint_settings.strength", "slider": true, "when": "curves_sculpt_brush_type == 'SLIDE' and use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"curve": "curve_strength", "when": "curves_sculpt_brush_type not in {'SLIDE', 'ADD', 'DELETE'} and scene.tool_settings.curves_sculpt.show_strength_curve", "active": "use_pressure_strength"},
        {"separator": true, "when": "curves_sculpt_brush_type not in {'ADD', 'DELETE'}"},
        {"prop": "direction", "expand": true, "when": "curves_sculpt_brush_type in {'GROW_SHRINK', 'SELECTION_PAINT'}"},
        {"prop": "curves_sculpt_settings.add_amount", "when": "curves_sculpt_brush_type == 'ADD'"},
        {"prop": "curves_sculpt_settings.density_add_attempts", "text": "Count Max", "when": "curves_sculpt_brush_type == 'DENSITY'"},
        {"prop": "curves_sculpt_settings.use_length_interpolate", "text": "Length", "heading": "Interpolate", "when": "curves_sculpt_brush_type in {'ADD', 'DENSITY'}"},
        {"prop": "curves_sculpt_settings.use_radius_interpolate", "text": "Radius", "when": "curves_sculpt_brush_type in {'ADD', 'DENSITY'}"},
        {"prop": "curves_sculpt_settings.use_shape_interpolate", "text": "Shape", "when": "curves_sculpt_brush_type in {'ADD', 'DENSITY'}"},
        {"prop": "curves_sculpt_settings.use_point_count_interpolate", "text": "Point Count", "when": "curves_sculpt_brush_type in {'ADD', 'DENSITY'}"},
        {"prop": "curves_sculpt_settings.curve_length", "text": "Length", "when": "curves_sculpt_brush_type in {'ADD', 'DENSITY'}", "active": "not curves_sculpt_settings.use_length_interpolate"},
        {"prop": "curves_sculpt_settings.curve_radius", "text": "Radius", "when": "curves_sculpt_brush_type in {'ADD', 'DENSITY'}", "active": "not curves_sculpt_settings.use_radius_interpolate"},
        {"prop": "curves_sculpt_settings.points_per_curve", "text": "Points", "when": "curves_sculpt_brush_type in {'ADD', 'DENSITY'}", "active": "not curves_sculpt_settings.use_point_count_interpolate"},
        {"prop": "curves_sculpt_settings.use_uniform_scale", "when": "curves_sculpt_brush_type == 'GROW_SHRINK'"},
        {"prop": "curves_sculpt_settings.minimum_length", "when": "curves_sculpt_brush_type == 'GROW_SHRINK'"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_brush_stroke", "title": "Stroke", "closed": true, "when": "tool in {'builtin.brush', 'builtin_brush.selection_paint', 'builtin_brush.density', 'builtin_brush.add', 'builtin_brush.delete'}",
          "rows": [
            {"prop": "stroke_method"},
            {"separator": true},
            {"prop": "use_edge_to_edge", "text": "Edge to Edge", "when": "stroke_method == 'ANCHORED'"},
            {"prop": "rate", "text": "Rate", "slider": true, "when": "stroke_method == 'AIRBRUSH'"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method == 'SPACE'", "trailing": [{"prop": "use_pressure_spacing", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.curves_sculpt.show_spacing_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_spacing", "when": "stroke_method == 'SPACE' and scene.tool_settings.curves_sculpt.show_spacing_curve", "active": "use_pressure_spacing"},
            {"prop": "spacing", "text": "Spacing", "when": "stroke_method in {'LINE', 'CURVE'}"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"id_picker": "paint_curve", "text": "-", "new": "paintcurve.new", "when": "stroke_method == 'CURVE'"},
            {"operator": "paintcurve.draw", "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method == 'CURVE'"},
            {"separator": true, "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_ratio", "text": "Dash Ratio", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"prop": "dash_samples", "text": "Dash Length", "when": "stroke_method in {'SPACE', 'LINE', 'CURVE'}"},
            {"separator": true},
            {"prop": "jitter", "slider": true, "when": "jitter_unit == 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.curves_sculpt.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"prop": "jitter_absolute", "when": "jitter_unit != 'BRUSH'", "trailing": [{"prop": "use_pressure_jitter", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.curves_sculpt.show_jitter_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
            {"curve": "curve_jitter", "when": "scene.tool_settings.curves_sculpt.show_jitter_curve", "active": "use_pressure_jitter"},
            {"prop": "jitter_unit", "expand": true},
            {"separator": true},
            {"prop": "input_samples", "slider": true, "when": "not use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
            {"prop": "scene.tool_settings.curves_sculpt.unified_paint_settings.input_samples", "slider": true, "when": "use_unified_input_samples", "trailing": [{"prop": "use_unified_input_samples", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]}
          ],
          "children": [
            {
              "id": "VIEW3D_PT_tools_brush_stroke_smooth_stroke", "title": "Stabilize Stroke", "closed": true, "when": "tool in {'builtin.brush', 'builtin_brush.selection_paint', 'builtin_brush.density', 'builtin_brush.add', 'builtin_brush.delete'} and scene.tool_settings.curves_sculpt.brush.brush_capabilities.has_smooth_stroke", "header_prop": "use_smooth_stroke",
              "rows": [
                {"prop": "smooth_stroke_radius", "text": "Radius", "slider": true, "active": "use_smooth_stroke"},
                {"prop": "smooth_stroke_factor", "text": "Factor", "slider": true, "active": "use_smooth_stroke"}
              ]
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_falloff", "title": "Falloff", "closed": true, "when": "tool in {'builtin.brush', 'builtin_brush.selection_paint', 'builtin_brush.density', 'builtin_brush.add', 'builtin_brush.delete'} and scene.tool_settings.curves_sculpt.brush.curve_distance_falloff and scene.tool_settings.curves_sculpt.brush.curves_sculpt_brush_type not in {'ADD', 'DELETE', 'CUT'}",
          "rows": [
            {"prop": "curve_distance_falloff_preset", "text": "-"},
            {"curve": "curve_distance_falloff", "when": "curve_distance_falloff_preset == 'CUSTOM'"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_brush_display", "title": "Cursor", "closed": true, "header_prop": "scene.tool_settings.curves_sculpt.show_brush",
          "rows": [
            {"prop": "cursor_color_add", "text": "Cursor Color", "active": "scene.tool_settings.curves_sculpt.show_brush"},
            {"separator": true},
            {"prop": "cursor_overlay_alpha", "text": "Falloff Opacity", "active": "scene.tool_settings.curves_sculpt.show_brush", "trailing": [{"prop": "use_cursor_overlay_override", "icon_on": "BRUSH_DATA", "icon_off": "BRUSH_DATA"}, {"prop": "use_cursor_overlay", "icon_on": "HIDE_OFF", "icon_off": "HIDE_ON"}]}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_curves_sculpt_symmetry", "title": "Symmetry", "closed": true, "when": "object.type == 'CURVES'",
      "rows": [
        {"prop": "object.data.use_mirror_x", "with": ["object.data.use_mirror_y", "object.data.use_mirror_z"], "labels": ["X", "Y", "Z"], "toggle": true, "text": "Mirror"}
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

static const char *const k_properties_tool_sculpt_grease_pencil = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.gpencil_sculpt_paint",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "scene.tool_settings.annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "scene.tool_settings.use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "scene.tool_settings.use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
            {"prop": "scene.tool_settings.workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"separator": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_lasso', 'builtin.select_circle'}"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_sculpt_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.gpencil_sculpt_paint", "when": "tool in {'builtin.brush', 'builtin_brush.clone'}",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_gpencil_sculpt"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_sculpt_settings", "title": "Brush Settings", "closed": false, "data": "scene.tool_settings.gpencil_sculpt_paint.brush", "when": "scene.tool_settings.gpencil_sculpt_paint.brush",
      "rows": [
        {"prop": "size", "text": "Size", "slider": true, "when": "not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_sculpt_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_sculpt_paint.unified_paint_settings.size", "text": "Size", "slider": true, "when": "use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_sculpt_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "gpencil_settings.curve_sensitivity", "when": "scene.tool_settings.gpencil_sculpt_paint.show_size_curve", "active": "use_pressure_size"},
        {"prop": "strength", "text": "Strength", "when": "not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_sculpt_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_sculpt_paint.unified_paint_settings.strength", "text": "Strength", "when": "use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_sculpt_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "gpencil_settings.curve_strength", "when": "scene.tool_settings.gpencil_sculpt_paint.show_strength_curve", "active": "use_pressure_strength"},
        {"prop": "gpencil_settings.use_edit_position", "text": "Position", "heading": "Affect", "when": "gpencil_sculpt_brush_type in {'SMOOTH', 'RANDOMIZE'}"},
        {"prop": "gpencil_settings.use_edit_strength", "text": "Strength", "when": "gpencil_sculpt_brush_type in {'SMOOTH', 'RANDOMIZE'}"},
        {"prop": "gpencil_settings.use_edit_thickness", "text": "Thickness", "when": "gpencil_sculpt_brush_type in {'SMOOTH', 'RANDOMIZE'}"},
        {"prop": "gpencil_settings.use_edit_uv", "text": "UV", "when": "gpencil_sculpt_brush_type in {'SMOOTH', 'RANDOMIZE'}"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_grease_pencil_brush_sculpt_falloff", "title": "Falloff", "closed": true, "when": "scene.tool_settings.gpencil_sculpt_paint.brush and scene.tool_settings.gpencil_sculpt_paint.brush.curve_distance_falloff",
          "rows": [
            {"prop": "curve_distance_falloff_preset", "text": "-"},
            {"curve": "curve_distance_falloff", "when": "curve_distance_falloff_preset == 'CUSTOM'"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_grease_pencil_sculpt_appearance", "title": "Cursor", "closed": true, "when": "object.mode == 'SCULPT_GREASE_PENCIL'", "header_prop": "scene.tool_settings.gpencil_sculpt_paint.show_brush",
          "rows": [
            {"prop": "cursor_color_add", "text": "Cursor Color", "active": "scene.tool_settings.gpencil_sculpt_paint.show_brush"},
            {"prop": "cursor_color_subtract", "text": "Inverse Color", "when": "gpencil_sculpt_brush_type in {'THICKNESS', 'STRENGTH', 'PINCH', 'TWIST'}", "active": "scene.tool_settings.gpencil_sculpt_paint.show_brush"}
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

static const char *const k_properties_tool_vertex_grease_pencil = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.gpencil_vertex_paint",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "scene.tool_settings.annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "scene.tool_settings.use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "scene.tool_settings.use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_lasso'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool == 'builtin.select_circle'"},
            {"prop": "scene.tool_settings.workspace_tool_type", "text": "-", "expand": true, "heading": "Drag", "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Tweak", "props": {"name": "builtin.select", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Box", "props": {"name": "builtin.select_box", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Circle", "props": {"name": "builtin.select_circle", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"operator": "wm.tool_set_by_id", "text": "Select Lasso", "props": {"name": "builtin.select_lasso", "as_fallback": true, "space_type": "VIEW_3D"}, "when": "tool_fallback and tool != tool_fallback"},
            {"separator": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_lasso', 'builtin.select_circle'}"},
            {"prop": "tool_op:VIEW3D_OT_select_box.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"},
            {"prop": "tool_op:VIEW3D_OT_select_lasso.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.mode", "text": "-", "expand": true, "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"},
            {"prop": "tool_op:VIEW3D_OT_select_circle.radius", "when": "tool_fallback and tool != tool_fallback and scene.tool_settings.workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_vertex_paint_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.gpencil_vertex_paint", "when": "tool in {'builtin.brush', 'builtin_brush.blur', 'builtin_brush.average', 'builtin_brush.smear', 'builtin_brush.replace'}",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_gpencil_vertex"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_vertex_paint_settings", "title": "Brush Settings", "closed": false, "data": "scene.tool_settings.gpencil_vertex_paint.brush", "when": "scene.tool_settings.gpencil_vertex_paint.brush",
      "rows": [
        {"prop": "blend", "text": "Blend", "when": "gpencil_vertex_brush_type == 'DRAW'"},
        {"separator": true, "when": "gpencil_vertex_brush_type == 'DRAW'"},
        {"prop": "size", "text": "Size", "slider": true, "when": "not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_vertex_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_vertex_paint.unified_paint_settings.size", "text": "Size", "slider": true, "when": "use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_vertex_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "gpencil_settings.curve_sensitivity", "when": "scene.tool_settings.gpencil_vertex_paint.show_size_curve", "active": "use_pressure_size"},
        {"prop": "strength", "text": "Strength", "when": "gpencil_vertex_brush_type in {'DRAW', 'BLUR', 'SMEAR'} and not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_vertex_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_vertex_paint.unified_paint_settings.strength", "text": "Strength", "when": "gpencil_vertex_brush_type in {'DRAW', 'BLUR', 'SMEAR'} and use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_vertex_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "gpencil_settings.curve_strength", "when": "gpencil_vertex_brush_type in {'DRAW', 'BLUR', 'SMEAR'} and scene.tool_settings.gpencil_vertex_paint.show_strength_curve", "active": "use_pressure_strength"},
        {"prop": "gpencil_settings.vertex_mode", "text": "Stroke Mode", "when": "gpencil_vertex_brush_type in {'DRAW', 'REPLACE'}"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_grease_pencil_vertex_appearance", "title": "Cursor", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_paint.brush and scene.tool_settings.gpencil_vertex_paint.brush", "header_prop": "scene.tool_settings.gpencil_vertex_paint.show_brush",
          "rows": [
            {"prop": "scene.tool_settings.gpencil_vertex_paint.show_brush", "text": "Display Cursor"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_brush_vertex_color", "title": "Color", "closed": false, "data": "scene.tool_settings.gpencil_vertex_paint.brush", "when": "object and scene.tool_settings.gpencil_vertex_paint.brush and scene.tool_settings.gpencil_vertex_paint.brush.gpencil_vertex_brush_type not in {'BLUR', 'AVERAGE', 'SMEAR'}",
      "rows": [
        {"prop": "color", "text": "-", "wheel": true, "when": "not use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "scene.tool_settings.gpencil_vertex_paint.unified_paint_settings.color", "text": "-", "wheel": true, "when": "use_unified_color", "trailing": [{"prop": "use_unified_color", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "secondary_color", "text": "-", "when": "not use_unified_color"},
        {"prop": "scene.tool_settings.gpencil_vertex_paint.unified_paint_settings.secondary_color", "text": "-", "when": "use_unified_color"},
        {"operator": "paint.brush_colors_flip", "text": "-", "icon": "FILE_REFRESH"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_grease_pencil_brush_vertex_palette", "title": "Palette", "closed": false, "data": "scene.tool_settings.gpencil_vertex_paint", "when": "object and scene.tool_settings.gpencil_vertex_paint.brush and scene.tool_settings.gpencil_vertex_paint.brush.gpencil_vertex_brush_type not in {'BLUR', 'AVERAGE', 'SMEAR'}",
          "rows": [
            {"id_picker": "palette", "text": "-", "new": "palette.new"},
            {"palette": "palette", "when": "palette"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_brush_vertex_falloff", "title": "Falloff", "closed": true, "data": "scene.tool_settings.gpencil_vertex_paint.brush", "when": "scene.tool_settings.gpencil_vertex_paint.brush and scene.tool_settings.gpencil_vertex_paint.brush.curve_distance_falloff",
      "rows": [
        {"prop": "curve_distance_falloff_preset", "text": "-"},
        {"curve": "curve_distance_falloff", "when": "curve_distance_falloff_preset == 'CUSTOM'"}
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

static const char *const k_properties_tool_weight_grease_pencil = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate", "title": "Active Tool", "closed": false, "hide_header": true, "data": "scene.tool_settings.gpencil_weight_paint",
      "rows": [
        {"label": "@tool", "tool_icon": true},
        {"separator": true}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation", "title": "", "hide_header": true, "data": "py:C.active_annotation_layer", "data_type": "AnnotationLayer", "from": "space_toolsystem_toolbar.py:188", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {"prop": "color", "text": "Annotation"},
            {"prop": "scene.annotation.layers.active_note", "text": "-"}
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest", "title": "", "hide_header": true,
          "rows": [
            {"prop": "scene.tool_settings.annotation_stroke_placement_view3d", "text": "Placement", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"},
            {"prop": "scene.tool_settings.use_annotation_stroke_endpoints", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "scene.tool_settings.use_annotation_project_only_selected", "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and scene.tool_settings.annotation_stroke_placement_view3d == 'SURFACE'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start", "text": "Style Start", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end", "text": "End", "when": "tool == 'builtin.annotate_line'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer", "text": "Stabilize Stroke", "when": "tool == 'builtin.annotate'"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius", "text": "Radius", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor", "text": "Factor", "slider": true, "when": "tool == 'builtin.annotate'", "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"},
            {"prop": "preferences.edit.grease_pencil_eraser_radius", "text": "Radius", "when": "tool == 'builtin.annotate_eraser'"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_weight_paint_select", "title": "Brush Asset", "closed": false, "data": "scene.tool_settings.gpencil_weight_paint", "when": "tool in {'builtin.brush', 'builtin_brush.blur', 'builtin_brush.average', 'builtin_brush.smear'}",
      "rows": [
        {"operator": "wm.call_asset_shelf_popover", "text": "Brush", "icon": "BRUSH_DATA", "props": {"name": "VIEW3D_AST_brush_gpencil_weight"}},
        {"prop": "brush.name", "text": "-", "when": "brush"},
        {"operator": "wm.call_menu", "text": "Brush Specials", "icon": "DOWNARROW_HLT", "props": {"name": "VIEW3D_MT_brush_context_menu"}, "when": "brush"}
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_weight_paint_settings", "title": "Brush Settings", "closed": false, "data": "scene.tool_settings.gpencil_weight_paint.brush", "when": "scene.tool_settings.gpencil_weight_paint.brush",
      "rows": [
        {"prop": "size", "text": "Size", "slider": true, "when": "not use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_weight_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_weight_paint.unified_paint_settings.size", "text": "Size", "slider": true, "when": "use_unified_size", "trailing": [{"prop": "use_unified_size", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_size", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_weight_paint.show_size_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_size", "when": "scene.tool_settings.gpencil_weight_paint.show_size_curve", "active": "use_pressure_size"},
        {"prop": "strength", "text": "Strength", "when": "not use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_weight_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"prop": "scene.tool_settings.gpencil_weight_paint.unified_paint_settings.strength", "text": "Strength", "when": "use_unified_strength", "trailing": [{"prop": "use_unified_strength", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}, {"prop": "use_pressure_strength", "icon_on": "STYLUS_PRESSURE", "icon_off": "STYLUS_PRESSURE"}, {"prop": "scene.tool_settings.gpencil_weight_paint.show_strength_curve", "icon_on": "DOWNARROW_HLT", "icon_off": "RIGHTARROW"}]},
        {"curve": "curve_strength", "when": "scene.tool_settings.gpencil_weight_paint.show_strength_curve", "active": "use_pressure_strength"},
        {"prop": "weight", "text": "Weight", "slider": true, "when": "gpencil_weight_brush_type == 'WEIGHT' and not use_unified_weight", "trailing": [{"prop": "use_unified_weight", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "scene.tool_settings.gpencil_weight_paint.unified_paint_settings.weight", "text": "Weight", "slider": true, "when": "gpencil_weight_brush_type == 'WEIGHT' and use_unified_weight", "trailing": [{"prop": "use_unified_weight", "icon_on": "BRUSHES_ALL", "icon_off": "BRUSHES_ALL"}]},
        {"prop": "direction", "text": "Direction", "expand": true, "when": "gpencil_weight_brush_type == 'WEIGHT'"}
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_grease_pencil_brush_weight_falloff", "title": "Falloff", "closed": true, "when": "scene.tool_settings.gpencil_weight_paint.brush and scene.tool_settings.gpencil_weight_paint.brush.curve_distance_falloff",
          "rows": [
            {"prop": "curve_distance_falloff_preset", "text": "-"},
            {"curve": "curve_distance_falloff", "when": "curve_distance_falloff_preset == 'CUSTOM'"}
          ]
        },
        {
          "id": "VIEW3D_PT_tools_grease_pencil_weight_appearance", "title": "Cursor", "closed": true, "when": "object.type == 'GREASEPENCIL' and scene.tool_settings.gpencil_weight_paint.brush", "header_prop": "scene.tool_settings.gpencil_weight_paint.show_brush",
          "rows": [
            {"prop": "cursor_color_add", "text": "Cursor Color", "active": "scene.tool_settings.gpencil_weight_paint.show_brush"}
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_grease_pencil_weight_options", "title": "Options", "closed": true,
      "rows": [
        {"prop": "scene.tool_settings.use_auto_normalize", "text": "Auto Normalize"}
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

StringRef tooltab_set_builtin(StringRef name)
{
  if (name == "properties_tool_edit_armature") {
    return k_properties_tool_edit_armature;
  }
  if (name == "properties_tool_edit_curves") {
    return k_properties_tool_edit_curves;
  }
  if (name == "properties_tool_edit_grease_pencil") {
    return k_properties_tool_edit_grease_pencil;
  }
  if (name == "properties_tool_edit_mesh") {
    return k_properties_tool_edit_mesh;
  }
  if (name == "properties_tool_object") {
    return k_properties_tool_object;
  }
  if (name == "properties_tool_paint_grease_pencil") {
    return k_properties_tool_paint_grease_pencil;
  }
  if (name == "properties_tool_pose") {
    return k_properties_tool_pose;
  }
  if (name == "properties_tool_sculpt_curves") {
    return k_properties_tool_sculpt_curves;
  }
  if (name == "properties_tool_sculpt_grease_pencil") {
    return k_properties_tool_sculpt_grease_pencil;
  }
  if (name == "properties_tool_vertex_grease_pencil") {
    return k_properties_tool_vertex_grease_pencil;
  }
  if (name == "properties_tool_weight_grease_pencil") {
    return k_properties_tool_weight_grease_pencil;
  }
  return "";
}

}  // namespace blender::ed::sharit
