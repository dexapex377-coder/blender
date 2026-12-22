/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The Data tab of empties, lattices, speakers, light probes, hair curves, point clouds, volumes
 * and metaballs (`properties_data_*.py`, Blender 5.3), generated from `tools/sharit/data_drafts`
 * by `tools/sharit/gen_data_builtin.py`: edit the drafts, not this file.
 */

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

static const char *const k_properties_data_empty = R"JSON(
{
  "root": "object",
  "needs": "object",
  "sections": [
    {
      "id": "DATA_PT_empty",
      "title": "Empty",
      "when": "object.type == 'EMPTY'",
      "rows": [
        {"prop": "empty_display_type", "text": "Display As"},
        {"prop": "empty_display_size", "text": "Size"},
        {"prop": "empty_image_offset", "index": 0, "text": "Offset X", "when": "empty_display_type == 'IMAGE'"},
        {"prop": "empty_image_offset", "index": 1, "text": "Y", "when": "empty_display_type == 'IMAGE'"},
        {"prop": "empty_image_depth", "text": "Depth", "expand": true, "when": "empty_display_type == 'IMAGE'", "enabled": "not show_in_front"},
        {"prop": "empty_image_side", "text": "Side", "expand": true, "when": "empty_display_type == 'IMAGE'"},
        {"prop": "show_empty_image_orthographic", "text": "Orthographic", "heading": "Show In", "when": "empty_display_type == 'IMAGE'"},
        {"prop": "show_empty_image_perspective", "text": "Perspective", "when": "empty_display_type == 'IMAGE'"},
        {"prop": "show_empty_image_only_axis_aligned", "text": "Only Axis Aligned", "when": "empty_display_type == 'IMAGE'"},
        {"prop": "color", "index": 3, "text": "Opacity", "leading": "use_empty_image_alpha", "slider": true, "when": "empty_display_type == 'IMAGE'"}
      ]
    },
    {
      "id": "DATA_PT_empty_image",
      "title": "Image",
      "when": "object.type == 'EMPTY' and empty_display_type == 'IMAGE'",
      "rows": [
        {"id_picker": "data", "open": "image.open", "unlink": "object.unlink_data"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_lattice = R"JSON(
{
  "root": "object",
  "needs": "object.data",
  "sections": [
    {
      "id": "DATA_PT_context_lattice",
      "hide_header": true,
      "when": "object.type == 'LATTICE'",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_lattice",
      "title": "Lattice",
      "data": "object.data",
      "when": "object.type == 'LATTICE'",
      "rows": [
        {"prop": "points_u", "text": "Resolution U"},
        {"prop": "points_v"},
        {"prop": "points_w"},
        {"separator": true},
        {"prop": "interpolation_type_u", "text": "Interpolation U"},
        {"prop": "interpolation_type_v", "text": "V"},
        {"prop": "interpolation_type_w", "text": "W"},
        {"separator": true},
        {"prop": "use_outside"},
        {"separator": true},
        {"prop": "vertex_group", "search": "object.vertex_groups"}
      ]
    },
    {
      "id": "DATA_PT_lattice_animation",
      "title": "Animation",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'LATTICE'",
      "rows": [
        {"label": "Lattice"},
        {"prop": "animation_data.action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"},
        {"label": "Shape Keys", "when": "shape_keys"},
        {"prop": "shape_keys.animation_data.action", "when": "shape_keys and shape_keys.animation_data"},
        {"prop": "shape_keys.animation_data.action_slot", "text": "Slot", "when": "shape_keys and shape_keys.animation_data and shape_keys.animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "shape_keys and not shape_keys.animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_lattice",
      "title": "Custom Properties",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'LATTICE'",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_speaker = R"JSON(
{
  "root": "object",
  "needs": "object.data",
  "sections": [
    {
      "id": "DATA_PT_context_speaker",
      "hide_header": true,
      "when": "object.type == 'SPEAKER' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_speaker",
      "title": "Sound",
      "data": "object.data",
      "when": "object.type == 'SPEAKER' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"id_picker": "sound", "open": "sound.open_mono"},
        {"prop": "muted"},
        {"prop": "volume", "slider": true, "active": "not muted"},
        {"prop": "pitch", "active": "not muted"}
      ]
    },
    {
      "id": "DATA_PT_distance",
      "title": "Distance",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'SPEAKER' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "volume_min", "slider": true, "text": "Volume Min", "active": "not muted"},
        {"prop": "volume_max", "slider": true, "text": "Max", "active": "not muted"},
        {"prop": "attenuation", "active": "not muted"},
        {"separator": true},
        {"prop": "distance_max", "text": "Max Distance", "active": "not muted"},
        {"prop": "distance_reference", "text": "Distance Reference", "active": "not muted"}
      ]
    },
    {
      "id": "DATA_PT_cone",
      "title": "Cone",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'SPEAKER' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "cone_angle_outer", "text": "Angle Outer", "active": "not muted"},
        {"prop": "cone_angle_inner", "text": "Inner", "active": "not muted"},
        {"separator": true},
        {"prop": "cone_volume_outer", "slider": true, "active": "not muted"}
      ]
    },
    {
      "id": "DATA_PT_speaker_animation",
      "title": "Animation",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'SPEAKER' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "animation_data.action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_speaker",
      "title": "Custom Properties",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'SPEAKER' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_lightprobe = R"JSON(
{
  "root": "object",
  "needs": "object.data",
  "sections": [
    {
      "id": "DATA_PT_context_lightprobe",
      "hide_header": true,
      "when": "object.type == 'LIGHT_PROBE' and engine in {'BLENDER_EEVEE', 'CYCLES'}",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_lightprobe",
      "title": "Probe",
      "data": "object.data",
      "when": "object.type == 'LIGHT_PROBE' and engine == 'CYCLES'",
      "rows": [
        {"prop": "influence_distance", "text": "Distance", "when": "type == 'VOLUME'"},
        {"prop": "falloff", "when": "type == 'VOLUME'"},
        {"prop": "intensity", "when": "type == 'VOLUME'"},
        {"prop": "resolution_x", "when": "type == 'VOLUME'"},
        {"prop": "resolution_y", "text": "Y", "when": "type == 'VOLUME'"},
        {"prop": "resolution_z", "text": "Z", "when": "type == 'VOLUME'"},
        {"prop": "influence_distance", "text": "Distance", "when": "type == 'PLANE'"},
        {"prop": "falloff", "when": "type == 'PLANE'"},
        {"prop": "influence_type", "when": "type == 'SPHERE'"},
        {"prop": "influence_distance", "text": "Radius", "when": "type == 'SPHERE' and influence_type == 'ELIPSOID'"},
        {"prop": "influence_distance", "text": "Size", "when": "type == 'SPHERE' and influence_type != 'ELIPSOID'"},
        {"prop": "falloff", "when": "type == 'SPHERE'"},
        {"prop": "intensity", "when": "type == 'SPHERE'"},
        {"prop": "clip_start", "text": "Clipping Offset", "when": "type == 'PLANE'"},
        {"prop": "clip_start", "text": "Clipping Start", "when": "type != 'PLANE'"},
        {"prop": "clip_end", "text": "End", "when": "type != 'PLANE'"}
      ],
      "children": [
        {
          "id": "DATA_PT_lightprobe_visibility",
          "title": "Visibility",
          "rows": [
            {"prop": "visibility_buffer_bias", "text": "Bias", "when": "type == 'VOLUME'"},
            {"prop": "visibility_bleed_bias", "text": "Bleed Bias", "when": "type == 'VOLUME'"},
            {"prop": "visibility_blur", "text": "Blur", "when": "type == 'VOLUME'"},
            {"prop": "visibility_collection", "trailing": [{"prop": "invert_visibility_collection", "icon_on": "ARROW_LEFTRIGHT", "icon_off": "ARROW_LEFTRIGHT", "name": "Invert Collection"}]}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_lightprobe_eevee",
      "title": "Probe",
      "data": "object.data",
      "when": "object.type == 'LIGHT_PROBE' and engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "intensity", "when": "type == 'VOLUME'"},
        {"separator": true, "when": "type == 'VOLUME'"},
        {"prop": "normal_bias", "when": "type == 'VOLUME'"},
        {"prop": "view_bias", "when": "type == 'VOLUME'"},
        {"prop": "facing_bias", "when": "type == 'VOLUME'"},
        {"separator": true, "when": "type == 'VOLUME'"},
        {"prop": "validity_threshold", "when": "type == 'VOLUME'"},
        {"prop": "dilation_threshold", "when": "type == 'VOLUME'"},
        {"prop": "dilation_radius", "text": "Radius", "when": "type == 'VOLUME'"},
        {"separator": true, "when": "type == 'VOLUME'"},
        {"prop": "influence_type", "when": "type == 'SPHERE'"},
        {"prop": "influence_distance", "text": "Radius", "when": "type == 'SPHERE' and influence_type == 'ELIPSOID'"},
        {"prop": "influence_distance", "text": "Size", "when": "type == 'SPHERE' and influence_type != 'ELIPSOID'"},
        {"prop": "falloff", "when": "type == 'SPHERE'"},
        {"prop": "influence_distance", "text": "Distance", "when": "type == 'PLANE'"},
        {"prop": "parallax_distance", "text": "Parallax", "when": "type == 'PLANE'"}
      ]
    },
    {
      "id": "DATA_PT_lightprobe_capture",
      "title": "Capture",
      "data": "object.data",
      "when": "object.type == 'LIGHT_PROBE' and engine == 'BLENDER_EEVEE' and object.data.type in {'SPHERE', 'PLANE'}",
      "rows": [
        {"prop": "clip_start", "text": "Clipping Start", "when": "type == 'SPHERE'"},
        {"prop": "clip_end", "text": "End", "when": "type == 'SPHERE'"},
        {"prop": "clip_start", "text": "Clipping Offset", "when": "type == 'PLANE'"}
      ]
    },
    {
      "id": "DATA_PT_lightprobe_bake",
      "title": "Bake",
      "data": "object.data",
      "when": "object.type == 'LIGHT_PROBE' and engine == 'BLENDER_EEVEE' and object.data.type == 'VOLUME'",
      "rows": [
        {"buttons": [{"operator": "object.lightprobe_cache_bake", "props": {"subset": "ACTIVE"}}, {"operator": "object.lightprobe_cache_free", "text": "-", "icon": "TRASH", "props": {"subset": "ACTIVE"}}]}
      ],
      "children": [
        {
          "id": "DATA_PT_lightprobe_bake_resolution",
          "title": "Resolution",
          "rows": [
            {"prop": "resolution_x"},
            {"prop": "resolution_y", "text": "Y"},
            {"prop": "resolution_z", "text": "Z"},
            {"prop": "bake_samples"},
            {"prop": "surfel_density"}
          ]
        },
        {
          "id": "DATA_PT_lightprobe_bake_capture",
          "title": "Capture",
          "rows": [
            {"prop": "capture_distance", "text": "Distance"},
            {"prop": "capture_world", "text": "World", "heading": "Contributions"},
            {"prop": "capture_indirect", "text": "Indirect Light"},
            {"prop": "capture_emission", "text": "Emission"}
          ],
          "children": [
            {
              "id": "DATA_PT_lightprobe_bake_clamping",
              "title": "Clamping",
              "closed": true,
              "rows": [
                {"prop": "clamp_direct", "text": "Direct Light"},
                {"prop": "clamp_indirect", "text": "Indirect Light"}
              ]
            },
            {
              "id": "DATA_PT_lightprobe_bake_offset",
              "title": "Offset",
              "closed": true,
              "rows": [
                {"prop": "surface_bias"},
                {"prop": "escape_bias"}
              ]
            }
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_lightprobe_parallax",
      "title": "Custom Parallax",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'LIGHT_PROBE' and engine in {'BLENDER_EEVEE', 'CYCLES'} and object.data.type == 'SPHERE'",
      "header_prop": "use_custom_parallax",
      "rows": [
        {"prop": "parallax_type", "active": "use_custom_parallax"},
        {"prop": "parallax_distance", "text": "Radius", "when": "parallax_type == 'ELIPSOID'", "active": "use_custom_parallax"},
        {"prop": "parallax_distance", "text": "Size", "when": "parallax_type != 'ELIPSOID'", "active": "use_custom_parallax"}
      ]
    },
    {
      "id": "DATA_PT_lightprobe_display",
      "title": "Viewport Display",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'LIGHT_PROBE' and engine == 'CYCLES'",
      "rows": [
        {"prop": "object.empty_display_size", "text": "Arrow Size", "when": "type == 'PLANE'"},
        {"prop": "show_influence", "when": "type == 'PLANE'"},
        {"prop": "show_influence", "when": "type in {'VOLUME', 'SPHERE'}"},
        {"prop": "show_clip", "when": "type in {'VOLUME', 'SPHERE'}"},
        {"prop": "show_parallax", "when": "type == 'SPHERE'", "active": "use_custom_parallax"}
      ]
    },
    {
      "id": "DATA_PT_lightprobe_display_eevee",
      "title": "Viewport Display",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'LIGHT_PROBE' and engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "data_display_size", "text": "Size", "heading": "Data", "leading": "use_data_display", "slider": true, "when": "type in {'VOLUME', 'SPHERE'}"},
        {"prop": "show_clip", "when": "type in {'VOLUME', 'SPHERE'}"},
        {"prop": "show_influence", "when": "type in {'VOLUME', 'SPHERE'}"},
        {"prop": "show_parallax", "when": "type == 'SPHERE'", "active": "use_custom_parallax"},
        {"prop": "object.empty_display_size", "text": "Arrow Size", "when": "type == 'PLANE'"},
        {"prop": "use_data_display", "text": "Capture", "when": "type == 'PLANE'"},
        {"prop": "show_influence", "when": "type == 'PLANE'"}
      ]
    },
    {
      "id": "DATA_PT_lightprobe_animation",
      "title": "Animation",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'LIGHT_PROBE' and engine == 'BLENDER_EEVEE'",
      "rows": [
        {"prop": "animation_data.action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_curves = R"JSON(
{
  "root": "object",
  "needs": "object.data",
  "sections": [
    {
      "id": "DATA_PT_context_curves",
      "hide_header": true,
      "when": "object.type == 'CURVES' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_CURVES_attributes",
      "title": "Attributes",
      "data": "object.data",
      "when": "object.type == 'CURVES' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"list": "attributes", "text": "Attributes", "active": "attributes.active_index", "rows": 3, "detail": ["domain", "data_type"], "item_when": "not is_internal", "add": "geometry.attribute_add", "remove": "geometry.attribute_remove", "menu": "CURVES_MT_attribute_context_menu"}
      ]
    },
    {
      "id": "DATA_PT_curves_surface",
      "title": "Surface",
      "data": "object.data",
      "when": "object.type == 'CURVES' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "surface"},
        {"prop": "surface_uv_map", "text": "UV Map", "icon": "GROUP_UVS", "search": "surface.data.uv_layers", "when": "surface"},
        {"prop": "surface_uv_map", "text": "UV Map", "when": "not surface", "active": "surface"}
      ]
    },
    {
      "id": "DATA_PT_curves_animation",
      "title": "Animation",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'CURVES' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "animation_data.action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_curves",
      "title": "Custom Properties",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'CURVES' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_pointcloud = R"JSON(
{
  "root": "object",
  "needs": "object.data",
  "sections": [
    {
      "id": "DATA_PT_context_pointcloud",
      "hide_header": true,
      "when": "object.type == 'POINTCLOUD' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_pointcloud_type",
      "title": "Type",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'POINTCLOUD' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "type"}
      ]
    },
    {
      "id": "DATA_PT_pointcloud_attributes",
      "title": "Attributes",
      "data": "object.data",
      "when": "object.type == 'POINTCLOUD' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"list": "attributes", "text": "Attributes", "active": "attributes.active_index", "rows": 3, "detail": ["data_type"], "item_when": "not is_internal", "add": "geometry.attribute_add", "remove": "geometry.attribute_remove", "menu": "POINTCLOUD_MT_attribute_context_menu"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_pointcloud",
      "title": "Custom Properties",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'POINTCLOUD' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_volume = R"JSON(
{
  "root": "object",
  "needs": "object.data",
  "sections": [
    {
      "id": "DATA_PT_context_volume",
      "hide_header": true,
      "when": "object.type == 'VOLUME' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_volume_grids",
      "title": "Grids",
      "data": "object.data",
      "when": "object.type == 'VOLUME' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"list": "grids", "active": "grids.active_index", "rows": 3, "detail": ["data_type"]}
      ]
    },
    {
      "id": "DATA_PT_volume_file",
      "title": "OpenVDB File",
      "data": "object.data",
      "when": "object.type == 'VOLUME' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "filepath", "text": "-"},
        {"prop": "is_sequence", "when": "filepath"},
        {"prop": "frame_duration", "when": "filepath and is_sequence"},
        {"prop": "frame_start", "text": "Start", "when": "filepath and is_sequence"},
        {"prop": "frame_offset", "when": "filepath and is_sequence"},
        {"prop": "sequence_mode", "text": "Mode", "when": "filepath and is_sequence"}
      ]
    },
    {
      "id": "DATA_PT_volume_viewport_display",
      "title": "Viewport Display",
      "data": "object.data",
      "when": "object.type == 'VOLUME' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "display.wireframe_type"},
        {"prop": "display.wireframe_detail", "text": "Detail", "active": "display.wireframe_type in {'BOXES', 'POINTS'}"},
        {"prop": "display.density"},
        {"prop": "display.interpolation_method"}
      ],
      "children": [
        {
          "id": "DATA_PT_volume_viewport_display_slicing",
          "title": "Slice",
          "header_prop": "display.use_slice",
          "rows": [
            {"prop": "display.slice_axis", "active": "display.use_slice"},
            {"prop": "display.slice_depth", "active": "display.use_slice"}
          ]
        }
      ]
    },
    {
      "id": "DATA_PT_volume_render",
      "title": "Render",
      "data": "object.data",
      "when": "object.type == 'VOLUME' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "render.space"},
        {"prop": "render.step_size", "when": "engine == 'CYCLES'"},
        {"prop": "render.clipping", "when": "engine == 'CYCLES'"},
        {"prop": "render.precision", "when": "engine == 'CYCLES'"},
        {"prop": "velocity_grid", "when": "engine == 'CYCLES'"},
        {"prop": "velocity_unit", "when": "engine == 'CYCLES'"},
        {"prop": "velocity_scale", "when": "engine == 'CYCLES'"}
      ]
    },
    {
      "id": "DATA_PT_volume_animation",
      "title": "Animation",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'VOLUME' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"prop": "animation_data.action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_volume",
      "title": "Custom Properties",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'VOLUME' and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_data_metaball = R"JSON(
{
  "root": "object",
  "needs": "object.data",
  "sections": [
    {
      "id": "DATA_PT_context_metaball",
      "hide_header": true,
      "when": "object.type == 'META'",
      "rows": [
        {"id_picker": "data", "text": "-"}
      ]
    },
    {
      "id": "DATA_PT_metaball",
      "title": "Metaball",
      "data": "object.data",
      "when": "object.type == 'META'",
      "rows": [
        {"prop": "resolution", "text": "Resolution Viewport"},
        {"prop": "render_resolution", "text": "Render"},
        {"separator": true},
        {"prop": "threshold", "text": "Influence Threshold"},
        {"separator": true},
        {"prop": "update_method", "text": "Update on Edit"}
      ]
    },
    {
      "id": "DATA_PT_mball_texture_space",
      "title": "Texture Space",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'META'",
      "rows": [
        {"prop": "use_auto_texspace"},
        {"prop": "texspace_location"},
        {"prop": "texspace_size"}
      ]
    },
    {
      "id": "DATA_PT_metaball_element",
      "title": "Active Element",
      "data": "object.data.elements.active",
      "when": "object.type == 'META'",
      "rows": [
        {"prop": "type"},
        {"separator": true},
        {"prop": "stiffness"},
        {"prop": "radius"},
        {"prop": "use_negative"},
        {"prop": "hide"},
        {"prop": "size_x", "when": "type in {'CUBE', 'ELLIPSOID', 'CAPSULE', 'PLANE'}"},
        {"prop": "size_y", "text": "Y", "when": "type in {'CUBE', 'ELLIPSOID', 'PLANE'}"},
        {"prop": "size_z", "text": "Z", "when": "type in {'CUBE', 'ELLIPSOID'}"}
      ]
    },
    {
      "id": "DATA_PT_metaball_animation",
      "title": "Animation",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'META'",
      "rows": [
        {"prop": "animation_data.action", "when": "animation_data"},
        {"prop": "animation_data.action_slot", "text": "Slot", "when": "animation_data and animation_data.action"},
        {"label": "No animation yet: insert a keyframe to make an Action.", "when": "not animation_data"}
      ]
    },
    {
      "id": "DATA_PT_custom_props_metaball",
      "title": "Custom Properties",
      "closed": true,
      "data": "object.data",
      "when": "object.type == 'META'",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "object.data"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

StringRef data_set_builtin(StringRef name)
{
  if (name == "properties_data_empty") {
    return k_properties_data_empty;
  }
  if (name == "properties_data_lattice") {
    return k_properties_data_lattice;
  }
  if (name == "properties_data_speaker") {
    return k_properties_data_speaker;
  }
  if (name == "properties_data_lightprobe") {
    return k_properties_data_lightprobe;
  }
  if (name == "properties_data_curves") {
    return k_properties_data_curves;
  }
  if (name == "properties_data_pointcloud") {
    return k_properties_data_pointcloud;
  }
  if (name == "properties_data_volume") {
    return k_properties_data_volume;
  }
  if (name == "properties_data_metaball") {
    return k_properties_data_metaball;
  }
  return "";
}

}  // namespace blender::ed::sharit
