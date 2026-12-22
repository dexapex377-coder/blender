/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The Tool tab of the edit modes of legacy curves, surfaces, text, metaballs, lattices and point
 * clouds, Particle Edit, and Sculpt and the mesh paint modes with a tool that uses no brushes
 * (Blender 5.3), generated from `tools/sharit/tool_drafts2` by `tools/sharit/gen_tooltab2_builtin.py`:
 * edit the drafts' generator, not this file.
 */

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

static const char *const k_properties_tool_edit_curve = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.use_depth",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.orientation",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "label": "Gizmos:",
          "when": "tool == 'builtin.transform'"
        },
        {
          "prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action",
          "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"
        },
        {
          "prop": "scene.transform_orientation_slots[1].type",
          "when": "tool in {'builtin.move', 'builtin.transform'}"
        },
        {
          "prop": "scene.transform_orientation_slots[2].type",
          "when": "tool in {'builtin.rotate', 'builtin.shear'}"
        },
        {
          "prop": "scene.transform_orientation_slots[3].type",
          "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"
        },
        {
          "prop": "curve_paint_settings.curve_type",
          "when": "tool == 'builtin.draw'"
        },
        {
          "separator": true,
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "curve_paint_settings.fit_method",
          "when": "tool == 'builtin.draw' and curve_paint_settings.curve_type == 'BEZIER'"
        },
        {
          "prop": "curve_paint_settings.error_threshold",
          "when": "tool == 'builtin.draw' and curve_paint_settings.curve_type == 'BEZIER'"
        },
        {
          "prop": "curve_paint_settings.corner_angle",
          "text": "Detect Corners",
          "leading": "curve_paint_settings.use_corners_detect",
          "when": "tool == 'builtin.draw' and curve_paint_settings.curve_type == 'BEZIER'"
        },
        {
          "separator": true,
          "when": "tool == 'builtin.draw' and curve_paint_settings.curve_type == 'BEZIER'"
        },
        {
          "prop": "curve_paint_settings.radius_taper_start",
          "text": "Taper Start",
          "slider": true,
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "curve_paint_settings.radius_taper_end",
          "text": "End",
          "slider": true,
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "curve_paint_settings.radius_min",
          "text": "Radius Min",
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "curve_paint_settings.radius_max",
          "text": "Max",
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "curve_paint_settings.use_pressure_radius",
          "when": "tool == 'builtin.draw'"
        },
        {
          "separator": true,
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "curve_paint_settings.depth_mode",
          "expand": true,
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "curve_paint_settings.use_project_only_selected",
          "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE'"
        },
        {
          "prop": "curve_paint_settings.surface_offset",
          "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE'"
        },
        {
          "prop": "curve_paint_settings.use_offset_absolute",
          "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE'"
        },
        {
          "prop": "curve_paint_settings.use_stroke_endpoints",
          "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE'"
        },
        {
          "prop": "curve_paint_settings.surface_plane",
          "when": "tool == 'builtin.draw' and curve_paint_settings.depth_mode == 'SURFACE' and curve_paint_settings.use_stroke_endpoints"
        },
        {
          "prop": "tool_op:CURVES_OT_draw.is_curve_2d",
          "text": "Curve 2D",
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "tool_op:CURVES_OT_draw.bezier_as_nurbs",
          "text": "As NURBS",
          "when": "tool == 'builtin.draw'"
        },
        {
          "prop": "tool_op:CURVE_OT_pen.close_spline",
          "when": "tool == 'builtin.pen'"
        },
        {
          "prop": "tool_op:CURVE_OT_pen.extrude_handle",
          "when": "tool == 'builtin.pen'"
        },
        {
          "prop": "tool_gizmo:VIEW3D_GGT_xform_extrude.axis_type",
          "expand": true,
          "when": "tool == 'builtin.extrude'"
        },
        {
          "prop": "tool_op:TRANSFORM_OT_vertex_random.uniform",
          "when": "tool == 'builtin.randomize'"
        },
        {
          "prop": "tool_op:TRANSFORM_OT_vertex_random.normal",
          "when": "tool == 'builtin.randomize'"
        },
        {
          "prop": "tool_op:TRANSFORM_OT_vertex_random.seed",
          "when": "tool == 'builtin.randomize'"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            },
            {
              "prop": "workspace_tool_type",
              "text": "-",
              "expand": true,
              "heading": "Drag",
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Tweak",
              "props": {
                "name": "builtin.select",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Box",
              "props": {
                "name": "builtin.select_box",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Circle",
              "props": {
                "name": "builtin.select_circle",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Lasso",
              "props": {
                "name": "builtin.select_lasso",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "separator": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_box.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.radius",
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_edit_lattice = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.use_depth",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.orientation",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "label": "Gizmos:",
          "when": "tool == 'builtin.transform'"
        },
        {
          "prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action",
          "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"
        },
        {
          "prop": "scene.transform_orientation_slots[1].type",
          "when": "tool in {'builtin.move', 'builtin.transform'}"
        },
        {
          "prop": "scene.transform_orientation_slots[2].type",
          "when": "tool in {'builtin.rotate', 'builtin.shear'}"
        },
        {
          "prop": "scene.transform_orientation_slots[3].type",
          "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            },
            {
              "prop": "workspace_tool_type",
              "text": "-",
              "expand": true,
              "heading": "Drag",
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Tweak",
              "props": {
                "name": "builtin.select",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Box",
              "props": {
                "name": "builtin.select_box",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Circle",
              "props": {
                "name": "builtin.select_circle",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Lasso",
              "props": {
                "name": "builtin.select_lasso",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "separator": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_box.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.radius",
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_edit_metaball = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.use_depth",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.orientation",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "label": "Gizmos:",
          "when": "tool == 'builtin.transform'"
        },
        {
          "prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action",
          "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"
        },
        {
          "prop": "scene.transform_orientation_slots[1].type",
          "when": "tool in {'builtin.move', 'builtin.transform'}"
        },
        {
          "prop": "scene.transform_orientation_slots[2].type",
          "when": "tool in {'builtin.rotate', 'builtin.shear'}"
        },
        {
          "prop": "scene.transform_orientation_slots[3].type",
          "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            },
            {
              "prop": "workspace_tool_type",
              "text": "-",
              "expand": true,
              "heading": "Drag",
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Tweak",
              "props": {
                "name": "builtin.select",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Box",
              "props": {
                "name": "builtin.select_box",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Circle",
              "props": {
                "name": "builtin.select_circle",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Lasso",
              "props": {
                "name": "builtin.select_lasso",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "separator": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_box.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.radius",
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_edit_pointcloud = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.use_depth",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.orientation",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "label": "Gizmos:",
          "when": "tool == 'builtin.transform'"
        },
        {
          "prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action",
          "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"
        },
        {
          "prop": "scene.transform_orientation_slots[1].type",
          "when": "tool in {'builtin.move', 'builtin.transform'}"
        },
        {
          "prop": "scene.transform_orientation_slots[2].type",
          "when": "tool == 'builtin.rotate'"
        },
        {
          "prop": "scene.transform_orientation_slots[3].type",
          "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            },
            {
              "prop": "workspace_tool_type",
              "text": "-",
              "expand": true,
              "heading": "Drag",
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Tweak",
              "props": {
                "name": "builtin.select",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Box",
              "props": {
                "name": "builtin.select_box",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Circle",
              "props": {
                "name": "builtin.select_circle",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Lasso",
              "props": {
                "name": "builtin.select_lasso",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "separator": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_box.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.radius",
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_edit_surface = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.use_depth",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.orientation",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "label": "Gizmos:",
          "when": "tool == 'builtin.transform'"
        },
        {
          "prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action",
          "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"
        },
        {
          "prop": "scene.transform_orientation_slots[1].type",
          "when": "tool in {'builtin.move', 'builtin.transform'}"
        },
        {
          "prop": "scene.transform_orientation_slots[2].type",
          "when": "tool in {'builtin.rotate', 'builtin.shear'}"
        },
        {
          "prop": "scene.transform_orientation_slots[3].type",
          "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            },
            {
              "prop": "workspace_tool_type",
              "text": "-",
              "expand": true,
              "heading": "Drag",
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Tweak",
              "props": {
                "name": "builtin.select",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Box",
              "props": {
                "name": "builtin.select_box",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Circle",
              "props": {
                "name": "builtin.select_circle",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Lasso",
              "props": {
                "name": "builtin.select_lasso",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "separator": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_box.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.radius",
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_edit_text = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.use_depth",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.orientation",
          "when": "tool == 'builtin.cursor'"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_particle = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.use_depth",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.orientation",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "workspace_tool_type",
          "text": "-",
          "expand": true,
          "heading": "Drag",
          "when": "tool_fallback and tool != tool_fallback"
        },
        {
          "operator": "wm.tool_set_by_id",
          "text": "Tweak",
          "props": {
            "name": "builtin.select",
            "as_fallback": true,
            "space_type": "VIEW_3D"
          },
          "when": "tool_fallback and tool != tool_fallback"
        },
        {
          "operator": "wm.tool_set_by_id",
          "text": "Select Box",
          "props": {
            "name": "builtin.select_box",
            "as_fallback": true,
            "space_type": "VIEW_3D"
          },
          "when": "tool_fallback and tool != tool_fallback"
        },
        {
          "operator": "wm.tool_set_by_id",
          "text": "Select Circle",
          "props": {
            "name": "builtin.select_circle",
            "as_fallback": true,
            "space_type": "VIEW_3D"
          },
          "when": "tool_fallback and tool != tool_fallback"
        },
        {
          "operator": "wm.tool_set_by_id",
          "text": "Select Lasso",
          "props": {
            "name": "builtin.select_lasso",
            "as_fallback": true,
            "space_type": "VIEW_3D"
          },
          "when": "tool_fallback and tool != tool_fallback"
        },
        {
          "separator": true,
          "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_particlemode",
      "title": "Particle Tool",
      "closed": false,
      "data": "scene.tool_settings.particle_edit",
      "when": "scene.tool_settings.particle_edit.brush and object",
      "rows": [
        {
          "prop": "brush.size",
          "slider": true,
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'}"
        },
        {
          "prop": "brush.count",
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool == 'ADD'"
        },
        {
          "prop": "use_default_interpolate",
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool == 'ADD'"
        },
        {
          "prop": "brush.steps",
          "slider": true,
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool == 'ADD'"
        },
        {
          "prop": "default_key_count",
          "slider": true,
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool == 'ADD'"
        },
        {
          "prop": "brush.strength",
          "slider": true,
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool != 'ADD'"
        },
        {
          "prop": "brush.length_mode",
          "expand": true,
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool == 'LENGTH'"
        },
        {
          "prop": "brush.puff_mode",
          "expand": true,
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool == 'PUFF'"
        },
        {
          "prop": "brush.use_puff_volume",
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool == 'PUFF'"
        },
        {
          "prop": "emitter_distance",
          "text": "Deflect Emitter",
          "leading": "use_emitter_deflect",
          "when": "tool in {'builtin_brush.Comb', 'builtin_brush.Smooth', 'builtin_brush.Add', 'builtin_brush.Length', 'builtin_brush.Puff', 'builtin_brush.Cut', 'builtin_brush.Weight'} and scene.tool_settings.particle_edit.tool == 'COMB'"
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_particlemode_options",
      "title": "Options",
      "closed": true,
      "data": "scene.tool_settings.particle_edit",
      "rows": [
        {
          "prop": "type",
          "text": "Editing Type"
        },
        {
          "list": "object.particle_systems",
          "text": "-",
          "active": "object.particle_systems.active_index",
          "rows": 2,
          "when": "type == 'PARTICLES' and object.particle_systems[1]"
        },
        {
          "list": "object.particle_systems.active.point_cache.point_caches",
          "text": "-",
          "active": "object.particle_systems.active.point_cache.point_caches.active_index",
          "rows": 2,
          "when": "type == 'PARTICLES' and object.particle_systems and object.particle_systems.active.point_cache.point_caches[1]"
        },
        {
          "label": "Point cache must be baked",
          "when": "not is_editable"
        },
        {
          "label": "in memory to enable editing!",
          "when": "not is_editable"
        },
        {
          "prop": "use_auto_velocity",
          "text": "Auto-Velocity",
          "when": "not is_hair",
          "active": "is_editable"
        },
        {
          "separator": true,
          "when": "not is_hair"
        },
        {
          "prop": "object.data.use_mirror_x",
          "heading": "Mirror",
          "active": "is_editable"
        },
        {
          "prop": "object.data.use_mirror_topology",
          "when": "scene.tool_settings.particle_edit.tool == 'ADD'",
          "active": "is_editable"
        },
        {
          "separator": true
        },
        {
          "prop": "use_preserve_length",
          "text": "Strand Lengths",
          "heading": "Preserve",
          "active": "is_editable"
        },
        {
          "prop": "use_preserve_root",
          "text": "Root Positions",
          "active": "is_editable"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_particlemode_options_shapecut",
          "title": "Cut Particles to Shape",
          "closed": true,
          "rows": [
            {
              "prop": "shape_object"
            },
            {
              "operator": "particle.shape_cut",
              "text": "Cut"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_tools_particlemode_options_display",
          "title": "Viewport Display",
          "closed": false,
          "rows": [
            {
              "prop": "display_step",
              "text": "Path Steps",
              "active": "is_editable"
            },
            {
              "prop": "show_particles",
              "text": "Children",
              "when": "is_hair",
              "active": "is_editable"
            },
            {
              "prop": "show_particles",
              "text": "Particles",
              "when": "not is_hair and type == 'PARTICLES'",
              "active": "is_editable"
            },
            {
              "prop": "fade_frames",
              "text": "Fade Time",
              "slider": true,
              "leading": "use_fade_time",
              "when": "not is_hair"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_sculpt_tools = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:PAINT_OT_mask_box_gesture.use_front_faces_only",
          "when": "tool == 'builtin.box_mask'"
        },
        {
          "prop": "tool_op:PAINT_OT_mask_lasso_gesture.use_front_faces_only",
          "when": "tool == 'builtin.lasso_mask'"
        },
        {
          "prop": "tool_op:PAINT_OT_mask_lasso_gesture.use_smooth_stroke",
          "when": "tool == 'builtin.lasso_mask'"
        },
        {
          "prop": "tool_op:PAINT_OT_mask_lasso_gesture.smooth_stroke_radius",
          "text": "Radius",
          "slider": true,
          "when": "tool == 'builtin.lasso_mask'",
          "active": "tool_op:PAINT_OT_mask_lasso_gesture.use_smooth_stroke"
        },
        {
          "prop": "tool_op:PAINT_OT_mask_lasso_gesture.smooth_stroke_factor",
          "text": "Factor",
          "slider": true,
          "when": "tool == 'builtin.lasso_mask'",
          "active": "tool_op:PAINT_OT_mask_lasso_gesture.use_smooth_stroke"
        },
        {
          "prop": "tool_op:PAINT_OT_mask_line_gesture.use_front_faces_only",
          "when": "tool == 'builtin.line_mask'"
        },
        {
          "prop": "tool_op:PAINT_OT_mask_line_gesture.use_limit_to_segment",
          "when": "tool == 'builtin.line_mask'"
        },
        {
          "prop": "tool_op:PAINT_OT_mask_polyline_gesture.use_front_faces_only",
          "when": "tool == 'builtin.polyline_mask'"
        },
        {
          "prop": "tool_op:PAINT_OT_hide_show.area",
          "when": "tool == 'builtin.box_hide'"
        },
        {
          "prop": "tool_op:PAINT_OT_hide_show_lasso_gesture.area",
          "when": "tool == 'builtin.lasso_hide'"
        },
        {
          "prop": "tool_op:PAINT_OT_hide_show_lasso_gesture.use_smooth_stroke",
          "when": "tool == 'builtin.lasso_hide'"
        },
        {
          "prop": "tool_op:PAINT_OT_hide_show_lasso_gesture.smooth_stroke_radius",
          "text": "Radius",
          "slider": true,
          "when": "tool == 'builtin.lasso_hide'",
          "active": "tool_op:PAINT_OT_hide_show_lasso_gesture.use_smooth_stroke"
        },
        {
          "prop": "tool_op:PAINT_OT_hide_show_lasso_gesture.smooth_stroke_factor",
          "text": "Factor",
          "slider": true,
          "when": "tool == 'builtin.lasso_hide'",
          "active": "tool_op:PAINT_OT_hide_show_lasso_gesture.use_smooth_stroke"
        },
        {
          "prop": "tool_op:PAINT_OT_hide_show_line_gesture.use_limit_to_segment",
          "when": "tool == 'builtin.line_hide'"
        },
        {
          "prop": "tool_op:PAINT_OT_hide_show_polyline_gesture.area",
          "when": "tool == 'builtin.polyline_hide'"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_box_gesture.use_front_faces_only",
          "when": "tool == 'builtin.box_face_set'"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_lasso_gesture.use_front_faces_only",
          "when": "tool == 'builtin.lasso_face_set'"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_lasso_gesture.use_smooth_stroke",
          "when": "tool == 'builtin.lasso_face_set'"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_lasso_gesture.smooth_stroke_radius",
          "text": "Radius",
          "slider": true,
          "when": "tool == 'builtin.lasso_face_set'",
          "active": "tool_op:SCULPT_OT_face_set_lasso_gesture.use_smooth_stroke"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_lasso_gesture.smooth_stroke_factor",
          "text": "Factor",
          "slider": true,
          "when": "tool == 'builtin.lasso_face_set'",
          "active": "tool_op:SCULPT_OT_face_set_lasso_gesture.use_smooth_stroke"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_line_gesture.use_front_faces_only",
          "when": "tool == 'builtin.line_face_set'"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_line_gesture.use_limit_to_segment",
          "when": "tool == 'builtin.line_face_set'"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_polyline_gesture.use_front_faces_only",
          "when": "tool == 'builtin.polyline_face_set'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_box_gesture.trim_solver",
          "when": "tool == 'builtin.box_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_box_gesture.trim_mode",
          "when": "tool == 'builtin.box_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_box_gesture.trim_orientation",
          "when": "tool == 'builtin.box_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_box_gesture.trim_extrude_mode",
          "when": "tool == 'builtin.box_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_box_gesture.use_cursor_depth",
          "when": "tool == 'builtin.box_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_lasso_gesture.trim_solver",
          "when": "tool == 'builtin.lasso_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_lasso_gesture.trim_mode",
          "when": "tool == 'builtin.lasso_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_lasso_gesture.trim_orientation",
          "when": "tool == 'builtin.lasso_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_lasso_gesture.trim_extrude_mode",
          "when": "tool == 'builtin.lasso_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_lasso_gesture.use_cursor_depth",
          "when": "tool == 'builtin.lasso_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_lasso_gesture.use_smooth_stroke",
          "when": "tool == 'builtin.lasso_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_lasso_gesture.smooth_stroke_radius",
          "text": "Radius",
          "slider": true,
          "when": "tool == 'builtin.lasso_trim'",
          "active": "tool_op:SCULPT_OT_trim_lasso_gesture.use_smooth_stroke"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_lasso_gesture.smooth_stroke_factor",
          "text": "Factor",
          "slider": true,
          "when": "tool == 'builtin.lasso_trim'",
          "active": "tool_op:SCULPT_OT_trim_lasso_gesture.use_smooth_stroke"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_line_gesture.trim_solver",
          "when": "tool == 'builtin.line_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_line_gesture.trim_orientation",
          "when": "tool == 'builtin.line_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_line_gesture.trim_extrude_mode",
          "when": "tool == 'builtin.line_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_line_gesture.use_cursor_depth",
          "when": "tool == 'builtin.line_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_line_gesture.use_limit_to_segment",
          "when": "tool == 'builtin.line_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_polyline_gesture.trim_solver",
          "when": "tool == 'builtin.polyline_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_polyline_gesture.trim_mode",
          "when": "tool == 'builtin.polyline_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_polyline_gesture.trim_orientation",
          "when": "tool == 'builtin.polyline_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_polyline_gesture.trim_extrude_mode",
          "when": "tool == 'builtin.polyline_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_trim_polyline_gesture.use_cursor_depth",
          "when": "tool == 'builtin.polyline_trim'"
        },
        {
          "prop": "tool_op:SCULPT_OT_project_line_gesture.use_limit_to_segment",
          "when": "tool == 'builtin.line_project'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.type",
          "when": "tool == 'builtin.mesh_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.strength",
          "when": "tool == 'builtin.mesh_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.deform_axis",
          "expand": true,
          "when": "tool == 'builtin.mesh_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.orientation",
          "when": "tool == 'builtin.mesh_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.surface_smooth_shape_preservation",
          "when": "tool == 'builtin.mesh_filter' and tool_op:SCULPT_OT_mesh_filter.type == 'SURFACE_SMOOTH'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.surface_smooth_current_vertex",
          "when": "tool == 'builtin.mesh_filter' and tool_op:SCULPT_OT_mesh_filter.type == 'SURFACE_SMOOTH'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.sharpen_smooth_ratio",
          "when": "tool == 'builtin.mesh_filter' and tool_op:SCULPT_OT_mesh_filter.type == 'SHARPEN'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.sharpen_intensify_detail_strength",
          "when": "tool == 'builtin.mesh_filter' and tool_op:SCULPT_OT_mesh_filter.type == 'SHARPEN'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mesh_filter.sharpen_curvature_smooth_iterations",
          "when": "tool == 'builtin.mesh_filter' and tool_op:SCULPT_OT_mesh_filter.type == 'SHARPEN'"
        },
        {
          "prop": "tool_op:SCULPT_OT_cloth_filter.type",
          "when": "tool == 'builtin.cloth_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_cloth_filter.strength",
          "when": "tool == 'builtin.cloth_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_cloth_filter.force_axis",
          "expand": true,
          "when": "tool == 'builtin.cloth_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_cloth_filter.orientation",
          "when": "tool == 'builtin.cloth_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_cloth_filter.cloth_mass",
          "when": "tool == 'builtin.cloth_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_cloth_filter.cloth_damping",
          "when": "tool == 'builtin.cloth_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_cloth_filter.use_face_sets",
          "when": "tool == 'builtin.cloth_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_cloth_filter.use_collisions",
          "when": "tool == 'builtin.cloth_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_color_filter.type",
          "when": "tool == 'builtin.color_filter'"
        },
        {
          "prop": "sculpt.unified_paint_settings.color",
          "text": "-",
          "when": "tool == 'builtin.color_filter' and tool_op:SCULPT_OT_color_filter.type == 'FILL' and sculpt"
        },
        {
          "prop": "sculpt.unified_paint_settings.secondary_color",
          "text": "-",
          "when": "tool == 'builtin.color_filter' and tool_op:SCULPT_OT_color_filter.type == 'FILL' and sculpt"
        },
        {
          "operator": "paint.brush_colors_flip",
          "icon": "FILE_REFRESH",
          "when": "tool == 'builtin.color_filter' and tool_op:SCULPT_OT_color_filter.type == 'FILL' and sculpt"
        },
        {
          "prop": "tool_op:SCULPT_OT_color_filter.strength",
          "when": "tool == 'builtin.color_filter'"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_edit.mode",
          "when": "tool == 'builtin.face_set_edit'"
        },
        {
          "prop": "tool_op:SCULPT_OT_face_set_edit.modify_hidden",
          "when": "tool == 'builtin.face_set_edit'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mask_by_color.threshold",
          "when": "tool == 'builtin.mask_by_color'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mask_by_color.contiguous",
          "when": "tool == 'builtin.mask_by_color'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mask_by_color.invert",
          "when": "tool == 'builtin.mask_by_color'"
        },
        {
          "prop": "tool_op:SCULPT_OT_mask_by_color.preserve_previous_mask",
          "when": "tool == 'builtin.mask_by_color'"
        },
        {
          "label": "Gizmos:",
          "when": "tool == 'builtin.transform'"
        },
        {
          "prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action",
          "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"
        },
        {
          "prop": "sculpt.transform_mode",
          "when": "tool in {'builtin.move', 'builtin.rotate', 'builtin.scale', 'builtin.transform'}"
        },
        {
          "prop": "scene.transform_orientation_slots[1].type",
          "when": "tool in {'builtin.move', 'builtin.transform'}"
        },
        {
          "prop": "scene.transform_orientation_slots[2].type",
          "when": "tool == 'builtin.rotate'"
        },
        {
          "prop": "scene.transform_orientation_slots[3].type",
          "when": "tool == 'builtin.scale'"
        },
        {
          "prop": "plane_depth",
          "text": "Depth",
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "plane_orientation",
          "text": "Orientation",
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "snap_elements_tool",
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "plane_axis",
          "expand": true,
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "plane_axis_auto",
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "label": "Base",
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "tool_op:VIEW3D_OT_interactive_add.plane_origin_base",
          "expand": true,
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "tool_op:VIEW3D_OT_interactive_add.plane_aspect_base",
          "expand": true,
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "label": "Height",
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "tool_op:VIEW3D_OT_interactive_add.plane_origin_depth",
          "expand": true,
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "tool_op:VIEW3D_OT_interactive_add.plane_aspect_depth",
          "expand": true,
          "when": "tool in {'builtin.primitive_cube_add', 'builtin.primitive_cone_add', 'builtin.primitive_cylinder_add', 'builtin.primitive_uv_sphere_add', 'builtin.primitive_quad_sphere_add', 'builtin.primitive_ico_sphere_add'}"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_cone_add.vertices",
          "when": "tool == 'builtin.primitive_cone_add'"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_cone_add.end_fill_type",
          "when": "tool == 'builtin.primitive_cone_add'"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_cylinder_add.vertices",
          "when": "tool == 'builtin.primitive_cylinder_add'"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_cylinder_add.end_fill_type",
          "when": "tool == 'builtin.primitive_cylinder_add'"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_uv_sphere_add.segments",
          "when": "tool == 'builtin.primitive_uv_sphere_add'"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_uv_sphere_add.ring_count",
          "when": "tool == 'builtin.primitive_uv_sphere_add'"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_quad_sphere_add.segments",
          "when": "tool == 'builtin.primitive_quad_sphere_add'"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_quad_sphere_add.method",
          "when": "tool == 'builtin.primitive_quad_sphere_add'"
        },
        {
          "prop": "tool_op:MESH_OT_primitive_ico_sphere_add.subdivisions",
          "when": "tool == 'builtin.primitive_ico_sphere_add'"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            }
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_sculpt_dyntopo",
      "title": "Dyntopo",
      "closed": true,
      "data": "scene.tool_settings.sculpt",
      "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
      "header_prop": "object.use_dynamic_topology_sculpting",
      "header_operator": "sculpt.dynamic_topology_toggle",
      "rows": [
        {
          "prop": "constant_detail_resolution",
          "when": "detail_type_method in {'CONSTANT', 'MANUAL'}",
          "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"
        },
        {
          "operator": "sculpt.sample_detail_size",
          "icon": "EYEDROPPER",
          "props": {
            "mode": "DYNTOPO"
          },
          "when": "detail_type_method in {'CONSTANT', 'MANUAL'}",
          "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"
        },
        {
          "prop": "detail_percent",
          "when": "detail_type_method == 'BRUSH'",
          "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"
        },
        {
          "prop": "detail_size",
          "when": "detail_type_method not in {'CONSTANT', 'MANUAL', 'BRUSH'}",
          "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"
        },
        {
          "prop": "detail_refine_method",
          "text": "Refine Method",
          "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"
        },
        {
          "prop": "detail_type_method",
          "text": "Detailing",
          "active": "object.use_dynamic_topology_sculpting and ((brush and brush.sculpt_capabilities.has_dyntopo) or detail_type_method == 'MANUAL')"
        },
        {
          "operator": "sculpt.detail_flood_fill",
          "when": "detail_type_method in {'CONSTANT', 'MANUAL'}",
          "active": "object.use_dynamic_topology_sculpting"
        }
      ]
    },
    {
      "id": "VIEW3D_PT_sculpt_voxel_remesh",
      "title": "Remesh",
      "closed": true,
      "data": "object.data",
      "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
      "rows": [
        {
          "prop": "remesh_voxel_size"
        },
        {
          "operator": "sculpt.sample_detail_size",
          "icon": "EYEDROPPER",
          "props": {
            "mode": "VOXEL"
          }
        },
        {
          "prop": "remesh_voxel_adaptivity"
        },
        {
          "prop": "use_remesh_fix_poles"
        },
        {
          "prop": "use_remesh_preserve_volume",
          "text": "Volume",
          "heading": "Preserve"
        },
        {
          "prop": "use_remesh_preserve_attributes",
          "text": "Attributes"
        },
        {
          "operator": "object.voxel_remesh",
          "text": "Remesh"
        }
      ]
    },
    {
      "id": "VIEW3D_PT_sculpt_symmetry",
      "title": "Symmetry",
      "closed": true,
      "data": "scene.tool_settings.sculpt",
      "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
      "rows": [
        {
          "prop": "object.data.use_mirror_x",
          "with": [
            "object.data.use_mirror_y",
            "object.data.use_mirror_z"
          ],
          "labels": [
            "X",
            "Y",
            "Z"
          ],
          "text": "Mirror"
        },
        {
          "prop": "lock_x",
          "with": [
            "lock_y",
            "lock_z"
          ],
          "labels": [
            "X",
            "Y",
            "Z"
          ],
          "text": "Lock"
        },
        {
          "prop": "tile_x",
          "with": [
            "tile_y",
            "tile_z"
          ],
          "labels": [
            "X",
            "Y",
            "Z"
          ],
          "text": "Tiling"
        },
        {
          "prop": "use_symmetry_feather",
          "text": "Feather"
        },
        {
          "prop": "object.data.radial_symmetry",
          "text": "Radial"
        },
        {
          "prop": "tile_offset",
          "text": "Tile Offset"
        },
        {
          "separator": true
        },
        {
          "label": "Symmetrize"
        },
        {
          "prop": "symmetrize_direction"
        },
        {
          "operator": "sculpt.symmetrize"
        }
      ]
    },
    {
      "id": "VIEW3D_PT_sculpt_options",
      "title": "Options",
      "closed": true,
      "data": "scene.tool_settings.sculpt",
      "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt",
      "rows": [
        {
          "prop": "scene.tool_settings.use_transform_data_pivot",
          "text": "Pivot",
          "heading": "Transform Only"
        },
        {
          "separator": true
        },
        {
          "prop": "show_low_resolution",
          "heading": "Display"
        },
        {
          "prop": "use_sculpt_delay_updates"
        },
        {
          "prop": "use_deform_only"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_sculpt_options_gravity",
          "title": "Gravity",
          "closed": false,
          "when": "object.mode == 'SCULPT' and scene.tool_settings.sculpt and scene.tool_settings.sculpt.brush",
          "rows": [
            {
              "prop": "gravity",
              "text": "Factor",
              "slider": true,
              "active": "brush.sculpt_capabilities.has_gravity"
            },
            {
              "prop": "gravity_object",
              "active": "brush.sculpt_capabilities.has_gravity"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_texture_paint_tools = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            },
            {
              "prop": "workspace_tool_type",
              "text": "-",
              "expand": true,
              "heading": "Drag",
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Tweak",
              "props": {
                "name": "builtin.select",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Box",
              "props": {
                "name": "builtin.select_box",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Circle",
              "props": {
                "name": "builtin.select_circle",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Lasso",
              "props": {
                "name": "builtin.select_lasso",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "separator": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_box.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.radius",
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
            }
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_imagepaint_symmetry",
      "title": "Symmetry",
      "closed": true,
      "rows": [
        {
          "prop": "data.use_mirror_x",
          "with": [
            "data.use_mirror_y",
            "data.use_mirror_z"
          ],
          "labels": [
            "X",
            "Y",
            "Z"
          ],
          "text": "Mirror"
        },
        {
          "prop": "scene.tool_settings.image_paint.tile_x",
          "with": [
            "scene.tool_settings.image_paint.tile_y",
            "scene.tool_settings.image_paint.tile_z"
          ],
          "labels": [
            "X",
            "Y",
            "Z"
          ],
          "text": "Tiling",
          "when": "preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'}"
        },
        {
          "prop": "scene.tool_settings.image_paint.use_symmetry_feather",
          "text": "Feather",
          "when": "preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'}"
        },
        {
          "prop": "data.radial_symmetry",
          "text": "Radial",
          "when": "preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'}"
        },
        {
          "prop": "scene.tool_settings.image_paint.tile_offset",
          "text": "Tile Offset",
          "when": "preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'}"
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_imagepaint_options",
      "title": "Options",
      "closed": true,
      "data": "scene.tool_settings.image_paint",
      "when": "scene.tool_settings.image_paint.brush",
      "rows": [
        {
          "prop": "dither",
          "slider": true,
          "when": "preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'}",
          "active": "False"
        },
        {
          "prop": "seam_bleed",
          "when": "not (preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'})"
        },
        {
          "prop": "dither",
          "slider": true,
          "when": "not (preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'})"
        },
        {
          "prop": "use_occlude",
          "when": "not (preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'})"
        },
        {
          "prop": "use_backface_culling",
          "text": "Backface Culling",
          "when": "not (preferences.experimental.use_3d_texture_paint and scene.tool_settings.image_paint.brush and scene.tool_settings.image_paint.brush.image_brush_type in {'DRAW', 'MASK'})"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_tools_imagepaint_options_external",
          "title": "External",
          "closed": true,
          "rows": [
            {
              "prop": "screen_grab_size",
              "text": "Image Size"
            },
            {
              "separator": true
            },
            {
              "operator": "image.project_edit",
              "text": "Quick Edit..."
            },
            {
              "operator": "image.project_apply",
              "text": "Apply"
            },
            {
              "operator": "paint.project_image",
              "text": "Apply Camera Image"
            }
          ]
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_vertex_paint_tools = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            },
            {
              "prop": "workspace_tool_type",
              "text": "-",
              "expand": true,
              "heading": "Drag",
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Tweak",
              "props": {
                "name": "builtin.select",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Box",
              "props": {
                "name": "builtin.select_box",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Circle",
              "props": {
                "name": "builtin.select_circle",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Lasso",
              "props": {
                "name": "builtin.select_lasso",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "separator": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_box.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.radius",
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
            }
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_vertexpaint_symmetry",
      "title": "Symmetry",
      "closed": true,
      "rows": [
        {
          "prop": "use_mesh_mirror_x",
          "with": [
            "use_mesh_mirror_y",
            "use_mesh_mirror_z"
          ],
          "labels": [
            "X",
            "Y",
            "Z"
          ],
          "text": "Mirror"
        },
        {
          "prop": "data.radial_symmetry",
          "text": "Radial"
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_tool_weight_paint_tools = R"JSON(
{
  "root": "object",
  "sections": [
    {
      "id": "VIEW3D_PT_active_tool_duplicate",
      "title": "Active Tool",
      "closed": false,
      "hide_header": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "label": "@tool",
          "tool_icon": true
        },
        {
          "separator": true
        },
        {
          "prop": "weight_paint.brush.weight",
          "slider": true,
          "when": "tool == 'builtin.gradient' and weight_paint.brush and not weight_paint.brush.use_unified_weight"
        },
        {
          "prop": "weight_paint.unified_paint_settings.weight",
          "slider": true,
          "when": "tool == 'builtin.gradient' and weight_paint.brush and weight_paint.brush.use_unified_weight"
        },
        {
          "prop": "weight_paint.brush.strength",
          "when": "tool == 'builtin.gradient' and weight_paint.brush and not weight_paint.brush.use_unified_strength"
        },
        {
          "prop": "weight_paint.unified_paint_settings.strength",
          "when": "tool == 'builtin.gradient' and weight_paint.brush and weight_paint.brush.use_unified_strength"
        },
        {
          "prop": "tool_op:PAINT_OT_weight_gradient.type",
          "expand": true,
          "when": "tool == 'builtin.gradient'"
        },
        {
          "prop": "weight_paint.brush.curve_distance_falloff_preset",
          "text": "Falloff",
          "expand": true,
          "when": "tool == 'builtin.gradient' and weight_paint.brush"
        },
        {
          "curve": "weight_paint.brush.curve_distance_falloff",
          "when": "tool == 'builtin.gradient' and weight_paint.brush and weight_paint.brush.curve_distance_falloff_preset == 'CUSTOM'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.use_depth",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_cursor3d.orientation",
          "when": "tool == 'builtin.cursor'"
        },
        {
          "label": "Gizmos:",
          "when": "tool == 'builtin.transform'"
        },
        {
          "prop": "tool_gizmo:VIEW3D_GGT_xform_gizmo.drag_action",
          "when": "tool == 'builtin.transform' and workspace_tool_type != 'FALLBACK'"
        },
        {
          "prop": "scene.transform_orientation_slots[1].type",
          "when": "tool in {'builtin.move', 'builtin.transform'}"
        },
        {
          "prop": "scene.transform_orientation_slots[2].type",
          "when": "tool == 'builtin.rotate'"
        },
        {
          "prop": "scene.transform_orientation_slots[3].type",
          "when": "tool in {'builtin.scale', 'builtin.scale_cage'}"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_box.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_box'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_circle.radius",
          "when": "tool == 'builtin.select_circle'"
        },
        {
          "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
          "text": "-",
          "expand": true,
          "when": "tool == 'builtin.select_lasso'"
        }
      ],
      "children": [
        {
          "id": "VIEW3D_PT_active_tool_duplicate_annotation",
          "title": "",
          "hide_header": true,
          "data": "py:C.active_annotation_layer",
          "data_type": "AnnotationLayer",
          "from": "space_toolsystem_toolbar.py:188",
          "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}",
          "rows": [
            {
              "prop": "color",
              "text": "Annotation"
            },
            {
              "prop": "scene.annotation.layers.active_note",
              "text": "-"
            }
          ]
        },
        {
          "id": "VIEW3D_PT_active_tool_duplicate_rest",
          "title": "",
          "hide_header": true,
          "rows": [
            {
              "prop": "annotation_stroke_placement_view3d",
              "text": "Placement",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'}"
            },
            {
              "prop": "use_annotation_stroke_endpoints",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "use_annotation_project_only_selected",
              "when": "tool in {'builtin.annotate', 'builtin.annotate_line', 'builtin.annotate_polygon'} and annotation_stroke_placement_view3d == 'SURFACE'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_start",
              "text": "Style Start",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.arrowstyle_end",
              "text": "End",
              "when": "tool == 'builtin.annotate_line'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.use_stabilizer",
              "text": "Stabilize Stroke",
              "when": "tool == 'builtin.annotate'"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_radius",
              "text": "Radius",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "tool_op:GPENCIL_OT_annotate.stabilizer_factor",
              "text": "Factor",
              "slider": true,
              "when": "tool == 'builtin.annotate'",
              "active": "tool_op:GPENCIL_OT_annotate.use_stabilizer"
            },
            {
              "prop": "preferences.edit.grease_pencil_eraser_radius",
              "text": "Radius",
              "when": "tool == 'builtin.annotate_eraser'"
            },
            {
              "prop": "workspace_tool_type",
              "text": "-",
              "expand": true,
              "heading": "Drag",
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Tweak",
              "props": {
                "name": "builtin.select",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Box",
              "props": {
                "name": "builtin.select_box",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Circle",
              "props": {
                "name": "builtin.select_circle",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "operator": "wm.tool_set_by_id",
              "text": "Select Lasso",
              "props": {
                "name": "builtin.select_lasso",
                "as_fallback": true,
                "space_type": "VIEW_3D"
              },
              "when": "tool_fallback and tool != tool_fallback"
            },
            {
              "separator": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback in {'builtin.select_box', 'builtin.select_circle', 'builtin.select_lasso'}"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_box.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_box'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_circle.radius",
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_circle'"
            },
            {
              "prop": "tool_op:VIEW3D_OT_select_lasso.mode",
              "text": "-",
              "expand": true,
              "when": "tool_fallback and tool != tool_fallback and workspace_tool_type == 'FALLBACK' and tool_fallback == 'builtin.select_lasso'"
            }
          ]
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_weightpaint_symmetry",
      "title": "Symmetry",
      "closed": true,
      "rows": [
        {
          "prop": "data.use_mirror_vertex_groups"
        },
        {
          "prop": "use_mesh_mirror_x",
          "with": [
            "use_mesh_mirror_y",
            "use_mesh_mirror_z"
          ],
          "labels": [
            "X",
            "Y",
            "Z"
          ],
          "text": "Mirror"
        },
        {
          "prop": "data.radial_symmetry",
          "text": "Radial",
          "active": "not data.use_mirror_vertex_groups"
        },
        {
          "prop": "data.use_mirror_topology",
          "active": "data.use_mirror_vertex_groups"
        }
      ]
    },
    {
      "id": "VIEW3D_PT_tools_weightpaint_options",
      "title": "Options",
      "closed": true,
      "data": "scene.tool_settings",
      "rows": [
        {
          "prop": "use_auto_normalize",
          "text": "Auto Normalize"
        },
        {
          "prop": "use_lock_relative",
          "text": "Lock-Relative"
        },
        {
          "prop": "use_multipaint",
          "text": "Multi-Paint"
        },
        {
          "prop": "weight_paint.use_group_restrict"
        }
      ]
    },
    {
      "id": "WORKSPACE_PT_main",
      "title": "Workspace",
      "closed": true,
      "data": "workspace",
      "rows": [
        {
          "prop": "use_pin_scene"
        },
        {
          "prop": "object_mode",
          "text": "Mode"
        },
        {
          "prop": "sequencer_scene"
        },
        {
          "prop": "use_scene_time_sync"
        }
      ],
      "children": [
        {
          "id": "WORKSPACE_PT_addons",
          "title": "Filter Add-ons",
          "closed": false,
          "header_prop": "use_filter_by_owner",
          "rows": []
        },
        {
          "id": "WORKSPACE_PT_custom_props",
          "title": "Custom Properties",
          "closed": true,
          "when": "workspace",
          "rows": [
            {
              "operator": "wm.properties_add",
              "text": "New",
              "icon": "ADD",
              "props": {
                "data_path": "workspace"
              }
            },
            {
              "auto": "custom"
            }
          ]
        }
      ]
    }
  ]
}
)JSON";

StringRef tooltab2_set_builtin(StringRef name)
{
  if (name == "properties_tool_edit_curve") {
    return k_properties_tool_edit_curve;
  }
  if (name == "properties_tool_edit_lattice") {
    return k_properties_tool_edit_lattice;
  }
  if (name == "properties_tool_edit_metaball") {
    return k_properties_tool_edit_metaball;
  }
  if (name == "properties_tool_edit_pointcloud") {
    return k_properties_tool_edit_pointcloud;
  }
  if (name == "properties_tool_edit_surface") {
    return k_properties_tool_edit_surface;
  }
  if (name == "properties_tool_edit_text") {
    return k_properties_tool_edit_text;
  }
  if (name == "properties_tool_particle") {
    return k_properties_tool_particle;
  }
  if (name == "properties_tool_sculpt_tools") {
    return k_properties_tool_sculpt_tools;
  }
  if (name == "properties_tool_texture_paint_tools") {
    return k_properties_tool_texture_paint_tools;
  }
  if (name == "properties_tool_vertex_paint_tools") {
    return k_properties_tool_vertex_paint_tools;
  }
  if (name == "properties_tool_weight_paint_tools") {
    return k_properties_tool_weight_paint_tools;
  }
  return "";
}

}  // namespace blender::ed::sharit
