/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The Texture tab and the Freestyle panels (Render, View Layer and Material tabs), generated
 * from `tools/sharit/props_drafts` by `tools/sharit/gen_props_drafts_builtin.py`: edit the
 * drafts' generators, not this file.
 */

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

static const char *const k_properties_texture = R"JSON(
{
 "root": "scene",
 "sections": [
  {
   "id": "TEXTURE_PT_context",
   "hide_header": true,
   "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "auto": "texture_user",
     "when": "not (space.use_pin_id and space.pin_id.id_type == 'TEXTURE')"
    },
    {
     "id_picker": "space.pin_id",
     "text": "-",
     "when": "space.use_pin_id and space.pin_id.id_type == 'TEXTURE'"
    },
    {
     "id_picker": "texture_user.texture",
     "text": "-",
     "new": "texture.new",
     "when": "not (space.use_pin_id and space.pin_id.id_type == 'TEXTURE') and texture_user and texture_user.type not in {'VERTEX_WEIGHT_EDIT', 'VERTEX_WEIGHT_MIX', 'VERTEX_WEIGHT_PROXIMITY'} and not texture_user.flow_type and not texture_user.node"
    },
    {
     "id_picker": "texture_user.mask_texture",
     "text": "-",
     "new": "texture.new",
     "when": "not (space.use_pin_id and space.pin_id.id_type == 'TEXTURE') and texture_user.type in {'VERTEX_WEIGHT_EDIT', 'VERTEX_WEIGHT_MIX', 'VERTEX_WEIGHT_PROXIMITY'}"
    },
    {
     "id_picker": "texture_user.noise_texture",
     "text": "-",
     "new": "texture.new",
     "when": "not (space.use_pin_id and space.pin_id.id_type == 'TEXTURE') and texture_user.flow_type"
    },
    {
     "id_picker": "texture_user.default_value",
     "text": "-",
     "new": "texture.new",
     "when": "not (space.use_pin_id and space.pin_id.id_type == 'TEXTURE') and texture_user.node"
    },
    {
     "prop": "texture.type",
     "text": "Type",
     "when": "texture and (texture_user or (space.use_pin_id and space.pin_id.id_type == 'TEXTURE'))"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_preview",
   "title": "Preview",
   "data": "texture",
   "when": "texture_user.map_mode and (type != 'NONE' or use_nodes) and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "use_preview_alpha"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_clouds",
   "title": "Clouds",
   "data": "texture",
   "when": "type == 'CLOUDS' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "noise_basis",
     "text": "Noise Basis"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_type",
     "text": "Type"
    },
    {
     "separator": true
    },
    {
     "prop": "cloud_type"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_scale",
     "text": "Size"
    },
    {
     "prop": "noise_depth",
     "text": "Depth"
    },
    {
     "prop": "nabla",
     "text": "Nabla"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_wood",
   "title": "Wood",
   "data": "texture",
   "when": "type == 'WOOD' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "noise_basis",
     "text": "Noise Basis"
    },
    {
     "separator": true
    },
    {
     "prop": "wood_type"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_basis_2",
     "text": "Second Basis"
    },
    {
     "prop": "noise_type",
     "text": "Type",
     "active": "wood_type in {'RINGNOISE', 'BANDNOISE'}"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_scale",
     "text": "Size",
     "active": "wood_type in {'RINGNOISE', 'BANDNOISE'}"
    },
    {
     "prop": "turbulence",
     "active": "wood_type in {'RINGNOISE', 'BANDNOISE'}"
    },
    {
     "prop": "nabla",
     "active": "wood_type in {'RINGNOISE', 'BANDNOISE'}"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_marble",
   "title": "Marble",
   "data": "texture",
   "when": "type == 'MARBLE' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "noise_basis",
     "text": "Noise Basis"
    },
    {
     "separator": true
    },
    {
     "prop": "marble_type"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_basis_2",
     "text": "Second Basis"
    },
    {
     "prop": "noise_type",
     "text": "Type"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_scale",
     "text": "Size"
    },
    {
     "prop": "noise_depth",
     "text": "Depth"
    },
    {
     "prop": "turbulence"
    },
    {
     "prop": "nabla"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_magic",
   "title": "Magic",
   "data": "texture",
   "when": "type == 'MAGIC' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "noise_depth",
     "text": "Depth"
    },
    {
     "prop": "turbulence"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_blend",
   "title": "Blend",
   "data": "texture",
   "when": "type == 'BLEND' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "progression"
    },
    {
     "separator": true
    },
    {
     "prop": "use_flip_axis",
     "text": "Orientation",
     "active": "progression in {'LINEAR', 'QUADRATIC', 'EASING', 'RADIAL'}"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_stucci",
   "title": "Stucci",
   "data": "texture",
   "when": "type == 'STUCCI' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "noise_basis",
     "text": "Noise Basis"
    },
    {
     "separator": true
    },
    {
     "prop": "stucci_type"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_type",
     "text": "Type"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_scale",
     "text": "Size"
    },
    {
     "prop": "turbulence"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_image",
   "title": "Image",
   "data": "texture",
   "when": "type == 'IMAGE' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [],
   "children": [
    {
     "id": "TEXTURE_PT_image_settings",
     "title": "Settings",
     "rows": [
      {
       "id_picker": "image",
       "text": "-",
       "new": "image.new",
       "open": "image.open"
      },
      {
       "operator": "image.save",
       "text": "Save",
       "op_context": "edit_image=image",
       "when": "image and image.is_dirty"
      },
      {
       "operator": "image.reload",
       "text": "Discard",
       "op_context": "edit_image=image",
       "when": "image and image.is_dirty"
      },
      {
       "prop": "image.source",
       "when": "image",
       "enabled": "not image.is_dirty"
      },
      {
       "operator": "image.unpack",
       "text": "Unpack",
       "icon": "PACKAGE",
       "op_context": "edit_image=image",
       "when": "image and not image.source == 'GENERATED' and not (image.packed_file and not image.filepath) and image.packed_file",
       "enabled": "not image.is_dirty"
      },
      {
       "operator": "image.pack",
       "text": "Pack",
       "icon": "UGLYPACKAGE",
       "op_context": "edit_image=image",
       "when": "image and not image.source == 'GENERATED' and not (image.packed_file and not image.filepath) and not image.packed_file",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.filepath",
       "text": "-",
       "when": "image and not image.source == 'GENERATED' and not (image.packed_file and not image.filepath)",
       "enabled": "not image.is_dirty and not image.packed_file"
      },
      {
       "operator": "image.reload",
       "text": "Reload",
       "icon": "FILE_REFRESH",
       "op_context": "edit_image=image",
       "when": "image and not image.source == 'GENERATED' and not (image.packed_file and not image.filepath)",
       "enabled": "not image.is_dirty and not image.packed_file"
      },
      {
       "prop": "image.generated_width",
       "text": "X",
       "when": "image and image.source == 'GENERATED'",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.generated_height",
       "text": "Y",
       "when": "image and image.source == 'GENERATED'",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.use_generated_float",
       "when": "image and image.source == 'GENERATED'",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.generated_type",
       "text": "Type",
       "expand": true,
       "when": "image and image.source == 'GENERATED'",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.generated_color",
       "when": "image and image.source == 'GENERATED' and image.generated_type == 'BLANK'",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image_user.frame_duration",
       "text": "Frames",
       "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image_user.frame_start",
       "text": "Start",
       "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image_user.frame_offset",
       "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image_user.use_cyclic",
       "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image_user.use_auto_refresh",
       "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.use_deinterlace",
       "text": "Deinterlace",
       "when": "image and image.source == 'MOVIE'",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.colorspace_settings.name",
       "text": "Color Space",
       "when": "image",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.alpha_mode",
       "text": "Alpha",
       "when": "image and not image.source == 'GENERATED'",
       "enabled": "not image.is_dirty",
       "active": "not image.colorspace_settings.is_data"
      },
      {
       "prop": "image.use_half_precision",
       "when": "image and not image.source == 'GENERATED' and image.is_float",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.use_view_as_render",
       "when": "image",
       "enabled": "not image.is_dirty"
      },
      {
       "prop": "image.seam_margin",
       "when": "image",
       "enabled": "not image.is_dirty"
      }
     ]
    },
    {
     "id": "TEXTURE_PT_image_alpha",
     "title": "Alpha",
     "closed": true,
     "header_prop": "use_alpha",
     "rows": [
      {
       "prop": "use_calculate_alpha",
       "text": "Calculate",
       "active": "image and image.alpha_mode != 'NONE'"
      },
      {
       "prop": "invert_alpha",
       "text": "Invert",
       "active": "image and image.alpha_mode != 'NONE'"
      }
     ]
    },
    {
     "id": "TEXTURE_PT_image_mapping",
     "title": "Mapping",
     "closed": true,
     "rows": [
      {
       "prop": "use_flip_axis",
       "text": "Flip Axes"
      },
      {
       "separator": true
      },
      {
       "prop": "extension"
      },
      {
       "prop": "repeat_x",
       "text": "Repeat X",
       "when": "extension == 'REPEAT'"
      },
      {
       "prop": "repeat_y",
       "text": "Y",
       "when": "extension == 'REPEAT'"
      },
      {
       "prop": "use_mirror_x",
       "text": "X",
       "heading": "Mirror",
       "when": "extension == 'REPEAT'",
       "active": "repeat_x > 1"
      },
      {
       "prop": "use_mirror_y",
       "text": "Y",
       "when": "extension == 'REPEAT'",
       "active": "repeat_y > 1"
      },
      {
       "separator": true,
       "when": "extension == 'CHECKER'"
      },
      {
       "prop": "checker_distance",
       "text": "Distance",
       "when": "extension == 'CHECKER'"
      },
      {
       "prop": "use_checker_even",
       "text": "Even",
       "heading": "Tiles",
       "when": "extension == 'CHECKER'"
      },
      {
       "prop": "use_checker_odd",
       "text": "Odd",
       "when": "extension == 'CHECKER'"
      }
     ],
     "children": [
      {
       "id": "TEXTURE_PT_image_mapping_crop",
       "title": "Crop",
       "closed": true,
       "rows": [
        {
         "prop": "crop_min_x",
         "text": "Minimum X"
        },
        {
         "prop": "crop_min_y",
         "text": "Y"
        },
        {
         "prop": "crop_max_x",
         "text": "Maximum X"
        },
        {
         "prop": "crop_max_y",
         "text": "Y"
        }
       ]
      }
     ]
    },
    {
     "id": "TEXTURE_PT_image_sampling",
     "title": "Sampling",
     "closed": true,
     "rows": [
      {
       "prop": "use_interpolation"
      },
      {
       "prop": "filter_size",
       "text": "Size"
      }
     ]
    }
   ]
  },
  {
   "id": "TEXTURE_PT_musgrave",
   "title": "Musgrave",
   "data": "texture",
   "when": "type == 'MUSGRAVE' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "noise_basis",
     "text": "Noise Basis"
    },
    {
     "separator": true
    },
    {
     "prop": "musgrave_type"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_scale",
     "text": "Size"
    },
    {
     "prop": "nabla"
    },
    {
     "separator": true
    },
    {
     "prop": "dimension_max",
     "text": "Dimension"
    },
    {
     "prop": "lacunarity"
    },
    {
     "prop": "octaves"
    },
    {
     "separator": true
    },
    {
     "prop": "offset",
     "when": "musgrave_type in {'HETERO_TERRAIN', 'RIDGED_MULTIFRACTAL', 'HYBRID_MULTIFRACTAL'}"
    },
    {
     "prop": "noise_intensity",
     "text": "Intensity"
    },
    {
     "prop": "gain",
     "when": "musgrave_type in {'RIDGED_MULTIFRACTAL', 'HYBRID_MULTIFRACTAL'}"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_voronoi",
   "title": "Voronoi",
   "data": "texture",
   "when": "type == 'VORONOI' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "distance_metric"
    },
    {
     "prop": "minkovsky_exponent",
     "text": "Exponent",
     "active": "distance_metric == 'MINKOVSKY'"
    },
    {
     "separator": true
    },
    {
     "prop": "color_mode"
    },
    {
     "prop": "noise_intensity",
     "text": "Intensity"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_scale",
     "text": "Size"
    },
    {
     "prop": "nabla"
    }
   ],
   "children": [
    {
     "id": "TEXTURE_PT_voronoi_feature_weights",
     "title": "Feature Weights",
     "rows": [
      {
       "prop": "weight_1",
       "text": "First",
       "slider": true
      },
      {
       "prop": "weight_2",
       "text": "Second",
       "slider": true
      },
      {
       "prop": "weight_3",
       "text": "Third",
       "slider": true
      },
      {
       "prop": "weight_4",
       "text": "Fourth",
       "slider": true
      }
     ]
    }
   ]
  },
  {
   "id": "TEXTURE_PT_distortednoise",
   "title": "Distorted Noise",
   "data": "texture",
   "when": "type == 'DISTORTED_NOISE' and not use_nodes and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "noise_basis",
     "text": "Noise Basis"
    },
    {
     "separator": true
    },
    {
     "prop": "noise_distortion",
     "text": "Distortion"
    },
    {
     "separator": true
    },
    {
     "prop": "distortion",
     "text": "Amount"
    },
    {
     "prop": "noise_scale",
     "text": "Size"
    },
    {
     "prop": "nabla"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_influence",
   "title": "Influence",
   "data": "texture_slot",
   "closed": true,
   "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "time_factor",
     "text": "General Time",
     "slider": true,
     "leading": "use_map_time"
    },
    {
     "prop": "life_factor",
     "text": "Lifetime",
     "slider": true,
     "leading": "use_map_life"
    },
    {
     "prop": "density_factor",
     "text": "Density",
     "slider": true,
     "leading": "use_map_density"
    },
    {
     "prop": "size_factor",
     "text": "Size",
     "slider": true,
     "leading": "use_map_size"
    },
    {
     "separator": true
    },
    {
     "prop": "velocity_factor",
     "text": "Physics Velocity",
     "slider": true,
     "leading": "use_map_velocity"
    },
    {
     "prop": "damp_factor",
     "text": "Damp",
     "slider": true,
     "leading": "use_map_damp"
    },
    {
     "prop": "gravity_factor",
     "text": "Gravity",
     "slider": true,
     "leading": "use_map_gravity"
    },
    {
     "prop": "field_factor",
     "text": "Force Fields",
     "slider": true,
     "leading": "use_map_field"
    },
    {
     "separator": true
    },
    {
     "prop": "length_factor",
     "text": "Hair Length",
     "slider": true,
     "leading": "use_map_length"
    },
    {
     "prop": "clump_factor",
     "text": "Clump",
     "slider": true,
     "leading": "use_map_clump"
    },
    {
     "prop": "twist_factor",
     "text": "Twist",
     "slider": true,
     "leading": "use_map_twist"
    },
    {
     "prop": "kink_amp_factor",
     "text": "Kink Amplitude",
     "slider": true,
     "leading": "use_map_kink_amp"
    },
    {
     "prop": "kink_freq_factor",
     "text": "Kink Frequency",
     "slider": true,
     "leading": "use_map_kink_freq"
    },
    {
     "prop": "rough_factor",
     "text": "Rough",
     "slider": true,
     "leading": "use_map_rough"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_mapping",
   "title": "Mapping",
   "data": "texture_slot",
   "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "texture_coords",
     "text": "Coordinates"
    },
    {
     "prop": "uv_layer",
     "text": "Map",
     "search": "object.data.uv_layers",
     "when": "texture_coords == 'UV' and object.type == 'MESH'"
    },
    {
     "prop": "uv_layer",
     "text": "Map",
     "when": "texture_coords == 'UV' and object.type != 'MESH'"
    },
    {
     "prop": "object",
     "text": "Object",
     "when": "texture_coords == 'OBJECT'"
    },
    {
     "separator": true
    },
    {
     "prop": "offset"
    },
    {
     "prop": "scale"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_colors",
   "title": "Colors",
   "data": "texture",
   "closed": true,
   "when": "(type != 'NONE' or use_nodes) and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "prop": "use_clamp",
     "text": "Clamp"
    },
    {
     "prop": "factor_red",
     "text": "Multiply R"
    },
    {
     "prop": "factor_green",
     "text": "G"
    },
    {
     "prop": "factor_blue",
     "text": "B"
    },
    {
     "separator": true
    },
    {
     "prop": "intensity"
    },
    {
     "prop": "contrast"
    },
    {
     "prop": "saturation"
    }
   ],
   "children": [
    {
     "id": "TEXTURE_PT_colors_ramp",
     "title": "Color Ramp",
     "closed": true,
     "header_prop": "use_color_ramp",
     "rows": [
      {
       "ramp": "color_ramp",
       "when": "use_color_ramp"
      },
      {
       "label": "Enable the Color Ramp first",
       "when": "not use_color_ramp"
      }
     ]
    }
   ]
  },
  {
   "id": "TEXTURE_PT_animation",
   "title": "Animation",
   "data": "texture_user",
   "closed": true,
   "when": "texture.name",
   "rows": [
    {
     "label": "Object",
     "when": "id_data.id_type == 'OBJECT'"
    },
    {
     "label": "Particle Settings",
     "when": "id_data.id_type == 'PARTICLE'"
    },
    {
     "label": "Freestyle Line Style",
     "when": "id_data.id_type == 'LINESTYLE'"
    },
    {
     "label": "Geometry Node Tree",
     "when": "id_data.id_type == 'NODETREE'"
    },
    {
     "prop": "id_data.animation_data.action",
     "text": "Action",
     "when": "id_data.id_type in {'OBJECT', 'PARTICLE', 'LINESTYLE', 'NODETREE'} and id_data.animation_data"
    },
    {
     "prop": "id_data.animation_data.action_slot",
     "text": "Slot",
     "when": "id_data.id_type in {'OBJECT', 'PARTICLE', 'LINESTYLE', 'NODETREE'} and id_data.animation_data and id_data.animation_data.action"
    },
    {
     "label": "No animation yet: insert a keyframe to make an Action.",
     "when": "id_data.id_type in {'OBJECT', 'PARTICLE', 'LINESTYLE', 'NODETREE'} and not id_data.animation_data"
    },
    {
     "label": "Texture"
    },
    {
     "prop": "texture.animation_data.action",
     "text": "Action",
     "when": "texture.animation_data"
    },
    {
     "prop": "texture.animation_data.action_slot",
     "text": "Slot",
     "when": "texture.animation_data and texture.animation_data.action"
    },
    {
     "label": "No animation yet: insert a keyframe to make an Action.",
     "when": "not texture.animation_data"
    },
    {
     "label": "Shader Node Tree",
     "when": "texture.node_tree"
    },
    {
     "prop": "texture.node_tree.animation_data.action",
     "text": "Action",
     "when": "texture.node_tree and texture.node_tree.animation_data"
    },
    {
     "prop": "texture.node_tree.animation_data.action_slot",
     "text": "Slot",
     "when": "texture.node_tree and texture.node_tree.animation_data and texture.node_tree.animation_data.action"
    },
    {
     "label": "No animation yet: insert a keyframe to make an Action.",
     "when": "texture.node_tree and not texture.node_tree.animation_data"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_animation",
   "title": "Animation",
   "data": "texture",
   "closed": true,
   "when": "not texture_user",
   "rows": [
    {
     "label": "Texture"
    },
    {
     "prop": "animation_data.action",
     "text": "Action",
     "when": "animation_data"
    },
    {
     "prop": "animation_data.action_slot",
     "text": "Slot",
     "when": "animation_data and animation_data.action"
    },
    {
     "label": "No animation yet: insert a keyframe to make an Action.",
     "when": "not animation_data"
    },
    {
     "label": "Shader Node Tree",
     "when": "node_tree"
    },
    {
     "prop": "node_tree.animation_data.action",
     "text": "Action",
     "when": "node_tree and node_tree.animation_data"
    },
    {
     "prop": "node_tree.animation_data.action_slot",
     "text": "Slot",
     "when": "node_tree and node_tree.animation_data and node_tree.animation_data.action"
    },
    {
     "label": "No animation yet: insert a keyframe to make an Action.",
     "when": "node_tree and not node_tree.animation_data"
    }
   ]
  },
  {
   "id": "TEXTURE_PT_custom_props",
   "title": "Custom Properties",
   "data": "texture",
   "closed": true,
   "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
   "rows": [
    {
     "operator": "wm.properties_add",
     "text": "New",
     "icon": "ADD",
     "props": {
      "data_path": "texture"
     }
    },
    {
     "auto": "custom"
    }
   ]
  }
 ]
}
)JSON";

static const char *const k_freestyle_render = R"JSON(
{
 "id": "RENDER_PT_freestyle",
 "title": "Freestyle",
 "data": "scene.render",
 "closed": true,
 "header_prop": "use_freestyle",
 "when": "engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
 "rows": [
  {
   "prop": "line_thickness_mode",
   "text": "Line Thickness Mode",
   "expand": true,
   "active": "use_freestyle"
  },
  {
   "prop": "line_thickness",
   "when": "line_thickness_mode == 'ABSOLUTE'",
   "active": "use_freestyle"
  }
 ]
}
)JSON";

static const char *const k_freestyle_view_layer = R"JSON(
{
 "id": "VIEWLAYER_PT_freestyle",
 "title": "Freestyle",
 "data": "view_layer.freestyle_settings",
 "header_prop": "view_layer.use_freestyle",
 "header_active": "scene.render.use_freestyle",
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
 "rows": [
  {
   "prop": "mode",
   "text": "Control Mode",
   "active": "view_layer.use_freestyle"
  },
  {
   "prop": "use_view_map_cache",
   "text": "View Map Cache",
   "active": "view_layer.use_freestyle"
  },
  {
   "prop": "as_render_pass",
   "text": "As Render Pass",
   "active": "view_layer.use_freestyle"
  }
 ],
 "children": [
  {
   "id": "VIEWLAYER_PT_freestyle_edge_detection",
   "title": "Edge Detection",
   "rows": [
    {
     "prop": "crease_angle",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use_culling",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use_smoothness",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use_material_boundaries",
     "when": "mode == 'SCRIPT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use_ridges_and_valleys",
     "when": "mode == 'SCRIPT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use_suggestive_contours",
     "when": "mode == 'SCRIPT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "sphere_radius",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "kr_derivative_epsilon",
     "active": "view_layer.use_freestyle"
    }
   ]
  },
  {
   "id": "VIEWLAYER_PT_freestyle_style_modules",
   "title": "Style Modules",
   "when": "mode == 'SCRIPT'",
   "rows": [
    {
     "operator": "scene.freestyle_module_add",
     "text": "Add",
     "active": "view_layer.use_freestyle"
    }
   ],
   "children": [
    {
     "id": "SHARIT_PT_freestyle_module",
     "title": "Style Module",
     "each": "modules",
     "each_context": "freestyle_module",
     "rows": [
      {
       "prop": "use",
       "text": "-",
       "active": "view_layer.use_freestyle"
      },
      {
       "prop": "script",
       "text": "-",
       "active": "view_layer.use_freestyle"
      },
      {
       "operator": "scene.freestyle_module_open",
       "icon": "FILEBROWSER",
       "active": "view_layer.use_freestyle"
      },
      {
       "operator": "scene.freestyle_module_remove",
       "icon": "X",
       "active": "view_layer.use_freestyle"
      },
      {
       "operator": "scene.freestyle_module_move",
       "icon": "TRIA_UP",
       "props": {
        "direction": "UP"
       },
       "active": "view_layer.use_freestyle"
      },
      {
       "operator": "scene.freestyle_module_move",
       "icon": "TRIA_DOWN",
       "props": {
        "direction": "DOWN"
       },
       "active": "view_layer.use_freestyle"
      }
     ]
    }
   ]
  }
 ]
},
{
 "id": "VIEWLAYER_PT_freestyle_lineset",
 "title": "Freestyle Line Set",
 "data": "view_layer.freestyle_settings",
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and view_layer.use_freestyle and view_layer.freestyle_settings.mode == 'EDITOR'",
 "rows": [
  {
   "list": "linesets",
   "text": "Line Sets",
   "active": "linesets.active_index",
   "toggles": [
    {
     "prop": "show_render",
     "icon_on": "RESTRICT_RENDER_OFF",
     "icon_off": "RESTRICT_RENDER_ON",
     "name": "Render"
    }
   ],
   "add": "scene.freestyle_lineset_add",
   "remove": "scene.freestyle_lineset_remove",
   "menu": "RENDER_MT_lineset_context_menu",
   "move": "scene.freestyle_lineset_move",
   "move_prop": "direction"
  },
  {
   "id_picker": "linesets.active.linestyle",
   "text": "-",
   "new": "scene.freestyle_linestyle_new",
   "when": "linesets.active"
  },
  {
   "prop": "linesets.active.select_by_image_border",
   "text": "Image Border",
   "heading": "Select by",
   "when": "linesets.active"
  }
 ],
 "children": [
  {
   "id": "VIEWLAYER_PT_freestyle_lineset_visibilty",
   "title": "Visibility",
   "data": "view_layer.freestyle_settings.linesets.active",
   "header_prop": "select_by_visibility",
   "when": "linestyle",
   "rows": [
    {
     "prop": "visibility",
     "text": "Type",
     "active": "select_by_visibility"
    },
    {
     "prop": "qi_start",
     "when": "visibility == 'RANGE'",
     "active": "select_by_visibility"
    },
    {
     "prop": "qi_end",
     "when": "visibility == 'RANGE'",
     "active": "select_by_visibility"
    }
   ]
  },
  {
   "id": "VIEWLAYER_PT_freestyle_lineset_edgetype",
   "title": "Edge Type",
   "data": "view_layer.freestyle_settings.linesets.active",
   "header_prop": "select_by_edge_types",
   "when": "linestyle",
   "rows": [
    {
     "prop": "edge_type_negation",
     "text": "Negation",
     "expand": true,
     "active": "select_by_edge_types"
    },
    {
     "prop": "edge_type_combination",
     "text": "Combination",
     "expand": true,
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_silhouette",
     "heading": "Type",
     "trailing": [
      {
       "prop": "exclude_silhouette",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_crease",
     "trailing": [
      {
       "prop": "exclude_crease",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_border",
     "trailing": [
      {
       "prop": "exclude_border",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_edge_mark",
     "trailing": [
      {
       "prop": "exclude_edge_mark",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_contour",
     "trailing": [
      {
       "prop": "exclude_contour",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_external_contour",
     "trailing": [
      {
       "prop": "exclude_external_contour",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_material_boundary",
     "trailing": [
      {
       "prop": "exclude_material_boundary",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_suggestive_contour",
     "trailing": [
      {
       "prop": "exclude_suggestive_contour",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    },
    {
     "prop": "select_ridge_valley",
     "trailing": [
      {
       "prop": "exclude_ridge_valley",
       "icon_on": "X",
       "icon_off": "X",
       "name": "Exclude"
      }
     ],
     "active": "select_by_edge_types"
    }
   ]
  },
  {
   "id": "VIEWLAYER_PT_freestyle_lineset_facemarks",
   "title": "Face Marks",
   "data": "view_layer.freestyle_settings.linesets.active",
   "closed": true,
   "header_prop": "select_by_face_marks",
   "when": "linestyle",
   "rows": [
    {
     "prop": "face_mark_negation",
     "text": "Negation",
     "expand": true,
     "active": "select_by_face_marks"
    },
    {
     "prop": "face_mark_condition",
     "text": "Condition",
     "expand": true,
     "active": "select_by_face_marks"
    }
   ]
  },
  {
   "id": "VIEWLAYER_PT_freestyle_lineset_collection",
   "title": "Collection",
   "data": "view_layer.freestyle_settings.linesets.active",
   "closed": true,
   "header_prop": "select_by_collection",
   "when": "linestyle",
   "rows": [
    {
     "prop": "collection",
     "text": "Line Set Collection",
     "active": "select_by_collection"
    },
    {
     "prop": "collection_negation",
     "text": "Negation",
     "expand": true,
     "active": "select_by_collection"
    }
   ]
  }
 ]
},
{
 "id": "VIEWLAYER_PT_freestyle_linestyle_strokes",
 "title": "Freestyle Strokes",
 "data": "view_layer.freestyle_settings.linesets.active.linestyle",
 "closed": true,
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and view_layer.use_freestyle and view_layer.freestyle_settings.mode == 'EDITOR'",
 "rows": [
  {
   "label": "{view_layer.freestyle_settings.linesets.active.name} \u203a {name}",
   "icon": "LINE_DATA"
  },
  {
   "prop": "caps",
   "active": "view_layer.use_freestyle"
  }
 ],
 "children": [
  {
   "id": "VIEWLAYER_PT_freestyle_linestyle_strokes_chaining",
   "title": "Chaining",
   "header_prop": "use_chaining",
   "rows": [
    {
     "prop": "chaining",
     "text": "Method",
     "expand": true,
     "active": "use_chaining"
    },
    {
     "prop": "rounds",
     "when": "chaining == 'SKETCHY'",
     "active": "use_chaining"
    },
    {
     "prop": "use_same_object",
     "active": "use_chaining"
    }
   ]
  },
  {
   "id": "VIEWLAYER_PT_freestyle_linestyle_strokes_splitting",
   "title": "Splitting",
   "closed": true,
   "rows": [
    {
     "prop": "angle_min",
     "text": "Min 2D Angle",
     "leading": "use_angle_min"
    },
    {
     "prop": "angle_max",
     "text": "Max 2D Angle",
     "leading": "use_angle_max"
    },
    {
     "prop": "split_length",
     "text": "2D Length",
     "leading": "use_split_length"
    },
    {
     "prop": "material_boundary"
    }
   ],
   "children": [
    {
     "id": "VIEWLAYER_PT_freestyle_linestyle_strokes_splitting_pattern",
     "title": "Split Pattern",
     "closed": true,
     "header_prop": "use_split_pattern",
     "rows": [
      {
       "prop": "split_dash1",
       "text": "Dash 1",
       "active": "use_split_pattern"
      },
      {
       "prop": "split_dash2",
       "text": "2",
       "active": "use_split_pattern"
      },
      {
       "prop": "split_dash3",
       "text": "3",
       "active": "use_split_pattern"
      },
      {
       "prop": "split_gap1",
       "text": "Gap 1",
       "active": "use_split_pattern"
      },
      {
       "prop": "split_gap2",
       "text": "2",
       "active": "use_split_pattern"
      },
      {
       "prop": "split_gap3",
       "text": "3",
       "active": "use_split_pattern"
      }
     ]
    }
   ]
  },
  {
   "id": "VIEWLAYER_PT_freestyle_linestyle_strokes_sorting",
   "title": "Sorting",
   "closed": true,
   "header_prop": "use_sorting",
   "rows": [
    {
     "prop": "sort_key",
     "active": "use_sorting"
    },
    {
     "prop": "integration_type",
     "active": "use_sorting and sort_key in {'DISTANCE_FROM_CAMERA', 'PROJECTED_X', 'PROJECTED_Y'}"
    },
    {
     "prop": "sort_order",
     "text": "Sort Order",
     "expand": true,
     "active": "use_sorting"
    }
   ]
  },
  {
   "id": "VIEWLAYER_PT_freestyle_linestyle_strokes_selection",
   "title": "Selection",
   "closed": true,
   "rows": [
    {
     "prop": "length_min",
     "text": "Min 2D Length",
     "leading": "use_length_min"
    },
    {
     "prop": "length_max",
     "text": "Max 2D Length",
     "leading": "use_length_max"
    },
    {
     "prop": "chain_count",
     "text": "Chain Count",
     "leading": "use_chain_count"
    }
   ]
  },
  {
   "id": "VIEWLAYER_PT_freestyle_linestyle_strokes_dashedline",
   "title": "Dashed Line",
   "closed": true,
   "header_prop": "use_dashed_line",
   "rows": [
    {
     "prop": "dash1",
     "text": "Dash 1",
     "active": "use_dashed_line"
    },
    {
     "prop": "dash2",
     "text": "2",
     "active": "use_dashed_line"
    },
    {
     "prop": "dash3",
     "text": "3",
     "active": "use_dashed_line"
    },
    {
     "prop": "gap1",
     "text": "Gap 1",
     "active": "use_dashed_line"
    },
    {
     "prop": "gap2",
     "text": "2",
     "active": "use_dashed_line"
    },
    {
     "prop": "gap3",
     "text": "3",
     "active": "use_dashed_line"
    }
   ]
  }
 ]
},
{
 "id": "VIEWLAYER_PT_freestyle_linestyle_color",
 "title": "Freestyle Color",
 "data": "view_layer.freestyle_settings.linesets.active.linestyle",
 "closed": true,
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and view_layer.use_freestyle and view_layer.freestyle_settings.mode == 'EDITOR'",
 "rows": [
  {
   "label": "{view_layer.freestyle_settings.linesets.active.name} \u203a {name}",
   "icon": "LINE_DATA"
  },
  {
   "prop": "color",
   "text": "Base Color",
   "active": "view_layer.use_freestyle"
  },
  {
   "operator": "scene.freestyle_color_modifier_add",
   "enum_menu": "type",
   "text": "Add Modifier",
   "active": "view_layer.use_freestyle"
  }
 ],
 "children": [
  {
   "id": "SHARIT_PT_freestyle_color_modifier",
   "title": "Color Modifier",
   "each": "color_modifiers",
   "each_context": "modifier",
   "rows": [
    {
     "prop": "name",
     "text": "-",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use",
     "icon": "RESTRICT_RENDER_OFF",
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_copy",
     "icon": "DUPLICATE",
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_move",
     "icon": "TRIA_UP",
     "props": {
      "direction": "UP"
     },
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_move",
     "icon": "TRIA_DOWN",
     "props": {
      "direction": "DOWN"
     },
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_remove",
     "icon": "X",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "blend",
     "text": "Blend Mode",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "influence",
     "slider": true,
     "active": "view_layer.use_freestyle"
    },
    {
     "ramp": "color_ramp",
     "when": "type == 'ALONG_STROKE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "target",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "ramp": "color_ramp",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_min",
     "text": "Range Min",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_max",
     "text": "Max",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "ramp": "color_ramp",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_min",
     "text": "Range Min",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_max",
     "text": "Max",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "material_attribute",
     "text": "Material Attribute",
     "when": "type == 'MATERIAL'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use_ramp",
     "when": "type == 'MATERIAL'",
     "active": "view_layer.use_freestyle and material_attribute in {'LINE', 'DIFF', 'SPEC'}"
    },
    {
     "ramp": "color_ramp",
     "when": "type == 'MATERIAL' and (not (material_attribute in {'LINE', 'DIFF', 'SPEC'}) or use_ramp)",
     "active": "view_layer.use_freestyle"
    },
    {
     "ramp": "color_ramp",
     "when": "type == 'TANGENT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "amplitude",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "period",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "seed",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "ramp": "color_ramp",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle_min",
     "text": "Angle Min",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle_max",
     "text": "Max",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "ramp": "color_ramp",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "curvature_min",
     "text": "Curvature Min",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "curvature_max",
     "text": "Max",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "ramp": "color_ramp",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "label": "Enable Face Smoothness to use this modifier",
     "icon": "STATUS_ERROR",
     "when": "type == 'CURVATURE_3D' and not view_layer.freestyle_settings.use_smoothness"
    }
   ]
  }
 ]
},
{
 "id": "VIEWLAYER_PT_freestyle_linestyle_alpha",
 "title": "Freestyle Alpha",
 "data": "view_layer.freestyle_settings.linesets.active.linestyle",
 "closed": true,
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and view_layer.use_freestyle and view_layer.freestyle_settings.mode == 'EDITOR'",
 "rows": [
  {
   "label": "{view_layer.freestyle_settings.linesets.active.name} \u203a {name}",
   "icon": "LINE_DATA"
  },
  {
   "prop": "alpha",
   "text": "Base Transparency",
   "slider": true,
   "active": "view_layer.use_freestyle"
  },
  {
   "operator": "scene.freestyle_alpha_modifier_add",
   "enum_menu": "type",
   "text": "Add Modifier",
   "active": "view_layer.use_freestyle"
  }
 ],
 "children": [
  {
   "id": "SHARIT_PT_freestyle_alpha_modifier",
   "title": "Alpha Modifier",
   "each": "alpha_modifiers",
   "each_context": "modifier",
   "rows": [
    {
     "prop": "name",
     "text": "-",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use",
     "icon": "RESTRICT_RENDER_OFF",
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_copy",
     "icon": "DUPLICATE",
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_move",
     "icon": "TRIA_UP",
     "props": {
      "direction": "UP"
     },
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_move",
     "icon": "TRIA_DOWN",
     "props": {
      "direction": "DOWN"
     },
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_remove",
     "icon": "X",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "blend",
     "text": "Blend Mode",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "influence",
     "slider": true,
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'ALONG_STROKE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'ALONG_STROKE' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'ALONG_STROKE' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "target",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'DISTANCE_FROM_OBJECT' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_min",
     "text": "Range Min",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_max",
     "text": "Max",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'DISTANCE_FROM_OBJECT' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'DISTANCE_FROM_CAMERA' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_min",
     "text": "Range Min",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_max",
     "text": "Max",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'DISTANCE_FROM_CAMERA' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "material_attribute",
     "text": "Material Attribute",
     "when": "type == 'MATERIAL'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'MATERIAL'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'MATERIAL' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'MATERIAL' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'TANGENT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'TANGENT' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'TANGENT' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "amplitude",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "period",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "seed",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'NOISE' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'NOISE' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle_min",
     "text": "Angle Min",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle_max",
     "text": "Max",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'CREASE_ANGLE' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'CREASE_ANGLE' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'CURVATURE_3D' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'CURVATURE_3D' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "curvature_min",
     "text": "Curvature Min",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "curvature_max",
     "text": "Max",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "label": "Enable Face Smoothness to use this modifier",
     "icon": "STATUS_ERROR",
     "when": "type == 'CURVATURE_3D' and not view_layer.freestyle_settings.use_smoothness"
    }
   ]
  }
 ]
},
{
 "id": "VIEWLAYER_PT_freestyle_linestyle_thickness",
 "title": "Freestyle Thickness",
 "data": "view_layer.freestyle_settings.linesets.active.linestyle",
 "closed": true,
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and view_layer.use_freestyle and view_layer.freestyle_settings.mode == 'EDITOR'",
 "rows": [
  {
   "label": "{view_layer.freestyle_settings.linesets.active.name} \u203a {name}",
   "icon": "LINE_DATA"
  },
  {
   "prop": "thickness",
   "text": "Base Thickness",
   "active": "view_layer.use_freestyle"
  },
  {
   "prop": "thickness_position",
   "active": "view_layer.use_freestyle and chaining == 'PLAIN' and use_same_object"
  },
  {
   "prop": "thickness_ratio",
   "slider": true,
   "when": "thickness_position == 'RELATIVE'",
   "active": "view_layer.use_freestyle and chaining == 'PLAIN' and use_same_object"
  },
  {
   "operator": "scene.freestyle_thickness_modifier_add",
   "enum_menu": "type",
   "text": "Add Modifier",
   "active": "view_layer.use_freestyle"
  }
 ],
 "children": [
  {
   "id": "SHARIT_PT_freestyle_thickness_modifier",
   "title": "Thickness Modifier",
   "each": "thickness_modifiers",
   "each_context": "modifier",
   "rows": [
    {
     "prop": "name",
     "text": "-",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use",
     "icon": "RESTRICT_RENDER_OFF",
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_copy",
     "icon": "DUPLICATE",
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_move",
     "icon": "TRIA_UP",
     "props": {
      "direction": "UP"
     },
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_move",
     "icon": "TRIA_DOWN",
     "props": {
      "direction": "DOWN"
     },
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_remove",
     "icon": "X",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "blend",
     "text": "Blend Mode",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "influence",
     "slider": true,
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'ALONG_STROKE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'ALONG_STROKE' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "value_min",
     "text": "Value Min",
     "when": "type == 'ALONG_STROKE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "value_max",
     "text": "Max",
     "when": "type == 'ALONG_STROKE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'ALONG_STROKE' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "target",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'DISTANCE_FROM_OBJECT' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_min",
     "text": "Range Min",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_max",
     "text": "Max",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "value_min",
     "text": "Value Min",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "value_max",
     "text": "Max",
     "when": "type == 'DISTANCE_FROM_OBJECT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'DISTANCE_FROM_OBJECT' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'DISTANCE_FROM_CAMERA' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_min",
     "text": "Range Min",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "range_max",
     "text": "Max",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "value_min",
     "text": "Value Min",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "value_max",
     "text": "Max",
     "when": "type == 'DISTANCE_FROM_CAMERA'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'DISTANCE_FROM_CAMERA' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "material_attribute",
     "text": "Material Attribute",
     "when": "type == 'MATERIAL'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'MATERIAL'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'MATERIAL' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "value_min",
     "text": "Value Min",
     "when": "type == 'MATERIAL'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "value_max",
     "text": "Max",
     "when": "type == 'MATERIAL'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'MATERIAL' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "orientation",
     "when": "type == 'CALLIGRAPHY'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "thickness_min",
     "text": "Thickness Min",
     "when": "type == 'CALLIGRAPHY'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "thickness_max",
     "text": "Max",
     "when": "type == 'CALLIGRAPHY'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "thickness_min",
     "text": "Thickness Min",
     "when": "type == 'TANGENT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "thickness_max",
     "text": "Max",
     "when": "type == 'TANGENT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'TANGENT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'TANGENT' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'TANGENT' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "amplitude",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "period",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "seed",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use_asymmetric",
     "when": "type == 'NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "thickness_min",
     "text": "Thickness Min",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "thickness_max",
     "text": "Max",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle_min",
     "text": "Angle Min",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle_max",
     "text": "Max",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'CREASE_ANGLE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'CREASE_ANGLE' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'CREASE_ANGLE' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "thickness_min",
     "text": "Thickness Min",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "thickness_max",
     "text": "Max",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "curvature_min",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "curvature_max",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "mapping",
     "text": "Mapping",
     "when": "type == 'CURVATURE_3D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "invert",
     "when": "type == 'CURVATURE_3D' and mapping == 'LINEAR'",
     "active": "view_layer.use_freestyle"
    },
    {
     "curve": "curve",
     "when": "type == 'CURVATURE_3D' and mapping == 'CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "label": "Enable Face Smoothness to use this modifier",
     "icon": "STATUS_ERROR",
     "when": "type == 'CURVATURE_3D' and not view_layer.freestyle_settings.use_smoothness"
    }
   ]
  }
 ]
},
{
 "id": "VIEWLAYER_PT_freestyle_linestyle_geometry",
 "title": "Freestyle Geometry",
 "data": "view_layer.freestyle_settings.linesets.active.linestyle",
 "closed": true,
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and view_layer.use_freestyle and view_layer.freestyle_settings.mode == 'EDITOR'",
 "rows": [
  {
   "label": "{view_layer.freestyle_settings.linesets.active.name} \u203a {name}",
   "icon": "LINE_DATA"
  },
  {
   "operator": "scene.freestyle_geometry_modifier_add",
   "enum_menu": "type",
   "text": "Add Modifier",
   "active": "view_layer.use_freestyle"
  }
 ],
 "children": [
  {
   "id": "SHARIT_PT_freestyle_geometry_modifier",
   "title": "Geometry Modifier",
   "each": "geometry_modifiers",
   "each_context": "modifier",
   "rows": [
    {
     "prop": "name",
     "text": "-",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use",
     "icon": "RESTRICT_RENDER_OFF",
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_copy",
     "icon": "DUPLICATE",
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_move",
     "icon": "TRIA_UP",
     "props": {
      "direction": "UP"
     },
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_move",
     "icon": "TRIA_DOWN",
     "props": {
      "direction": "DOWN"
     },
     "active": "view_layer.use_freestyle"
    },
    {
     "operator": "scene.freestyle_modifier_remove",
     "icon": "X",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "sampling",
     "when": "type == 'SAMPLING'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "error",
     "when": "type == 'BEZIER_CURVE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "wavelength",
     "when": "type == 'SINUS_DISPLACEMENT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "amplitude",
     "when": "type == 'SINUS_DISPLACEMENT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "phase",
     "when": "type == 'SINUS_DISPLACEMENT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "amplitude",
     "when": "type == 'SPATIAL_NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "scale",
     "when": "type == 'SPATIAL_NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "octaves",
     "when": "type == 'SPATIAL_NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "smooth",
     "when": "type == 'SPATIAL_NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "use_pure_random",
     "when": "type == 'SPATIAL_NOISE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "frequency",
     "when": "type == 'PERLIN_NOISE_1D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "amplitude",
     "when": "type == 'PERLIN_NOISE_1D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "seed",
     "when": "type == 'PERLIN_NOISE_1D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "octaves",
     "when": "type == 'PERLIN_NOISE_1D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle",
     "when": "type == 'PERLIN_NOISE_1D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "frequency",
     "when": "type == 'PERLIN_NOISE_2D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "amplitude",
     "when": "type == 'PERLIN_NOISE_2D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "seed",
     "when": "type == 'PERLIN_NOISE_2D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "octaves",
     "when": "type == 'PERLIN_NOISE_2D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle",
     "when": "type == 'PERLIN_NOISE_2D'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "backbone_length",
     "when": "type == 'BACKBONE_STRETCHER'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "tip_length",
     "when": "type == 'TIP_REMOVER'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "error",
     "when": "type == 'POLYGONIZATION'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "offset",
     "when": "type == 'GUIDING_LINES'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "shape",
     "expand": true,
     "when": "type == 'BLUEPRINT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "rounds",
     "when": "type == 'BLUEPRINT'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "random_radius",
     "text": "Random Radius",
     "when": "type == 'BLUEPRINT' and shape in {'CIRCLES', 'ELLIPSES'}",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "random_center",
     "text": "Center",
     "when": "type == 'BLUEPRINT' and shape in {'CIRCLES', 'ELLIPSES'}",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "backbone_length",
     "text": "Backbone Length",
     "when": "type == 'BLUEPRINT' and shape == 'SQUARES'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "random_backbone",
     "text": "Randomness",
     "when": "type == 'BLUEPRINT' and shape == 'SQUARES'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "start",
     "when": "type == '2D_OFFSET'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "end",
     "when": "type == '2D_OFFSET'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "x",
     "when": "type == '2D_OFFSET'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "y",
     "when": "type == '2D_OFFSET'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "pivot",
     "when": "type == '2D_TRANSFORM'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "pivot_u",
     "slider": true,
     "when": "type == '2D_TRANSFORM' and pivot == 'PARAM'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "pivot_x",
     "text": "Pivot X",
     "when": "type == '2D_TRANSFORM' and pivot == 'ABSOLUTE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "pivot_y",
     "text": "Y",
     "when": "type == '2D_TRANSFORM' and pivot == 'ABSOLUTE'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "scale_x",
     "text": "Scale X",
     "when": "type == '2D_TRANSFORM'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "scale_y",
     "text": "Y",
     "when": "type == '2D_TRANSFORM'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "angle",
     "when": "type == '2D_TRANSFORM'",
     "active": "view_layer.use_freestyle"
    },
    {
     "prop": "tolerance",
     "when": "type == 'SIMPLIFICATION'",
     "active": "view_layer.use_freestyle"
    }
   ]
  }
 ]
},
{
 "id": "VIEWLAYER_PT_freestyle_linestyle_texture",
 "title": "Freestyle Texture",
 "data": "view_layer.freestyle_settings.linesets.active.linestyle",
 "closed": true,
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'} and view_layer.use_freestyle and view_layer.freestyle_settings.mode == 'EDITOR'",
 "rows": [
  {
   "label": "{view_layer.freestyle_settings.linesets.active.name} \u203a {name}",
   "icon": "LINE_DATA"
  },
  {
   "prop": "use_nodes",
   "active": "view_layer.use_freestyle"
  },
  {
   "prop": "texture_spacing",
   "text": "Spacing Along Stroke",
   "slider": true,
   "active": "view_layer.use_freestyle"
  },
  {
   "id_picker": "active_texture",
   "text": "-",
   "new": "texture.new",
   "active": "view_layer.use_freestyle"
  }
 ]
},
{
 "id": "VIEWLAYER_PT_freestyle_animation",
 "title": "Freestyle Animation",
 "data": "view_layer",
 "closed": true,
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
 "rows": [
  {
   "prop": "freestyle_settings.linesets.active.linestyle.animation_data.action",
   "text": "Action",
   "when": "freestyle_settings.linesets.active.linestyle.animation_data"
  },
  {
   "prop": "freestyle_settings.linesets.active.linestyle.animation_data.action_slot",
   "text": "Slot",
   "when": "freestyle_settings.linesets.active.linestyle.animation_data and freestyle_settings.linesets.active.linestyle.animation_data.action"
  },
  {
   "label": "No animation yet: insert a keyframe to make an Action.",
   "when": "freestyle_settings.linesets.active.linestyle and not freestyle_settings.linesets.active.linestyle.animation_data"
  },
  {
   "label": "No animatable data-block, please report as bug",
   "icon": "STATUS_ERROR",
   "when": "not freestyle_settings.linesets.active.linestyle"
  }
 ]
}
)JSON";

static const char *const k_freestyle_material = R"JSON(
{
 "id": "MATERIAL_PT_freestyle_line",
 "title": "Freestyle Line",
 "data": "object.active_material",
 "closed": true,
 "when": "scene.render.use_freestyle and engine in {'BLENDER_EEVEE', 'BLENDER_WORKBENCH', 'CYCLES'}",
 "rows": [
  {
   "prop": "line_color"
  },
  {
   "prop": "line_priority",
   "text": "Priority"
  }
 ]
}
)JSON";

/** The Image Editor's sidebar (Image, View and Mask tabs) for the dock's Tool tab while an
 * Image Editor is the main editor: from `tools/sharit/image_drafts`. */
static const char *const k_tooltab_image_editor = R"JSON(
{
 "root": "main_space",
 "context": "main_editor",
 "sections": [
  {
   "id": "IMAGE_PT_mask",
   "title": "Mask Settings",
   "closed": true,
   "data": "main_space.mask",
   "when": "main_space.mask and main_space.mode == 'MASK'",
   "rows": [
    {
     "prop": "frame_start"
    },
    {
     "prop": "frame_end"
    }
   ]
  },
  {
   "id": "IMAGE_PT_mask_layers",
   "title": "Mask Layers",
   "data": "main_space.mask",
   "when": "main_space.mask and main_space.mode == 'MASK'",
   "rows": [
    {
     "list": "layers",
     "text": "Mask Layers",
     "active": "active_layer_index",
     "rows": 4,
     "add": "mask.layer_new",
     "remove": "mask.layer_remove",
     "move": "mask.layer_move",
     "toggles": [
      {
       "prop": "hide",
       "icon_on": "HIDE_ON",
       "icon_off": "HIDE_OFF",
       "name": "Hide"
      },
      {
       "prop": "hide_select",
       "icon_on": "RESTRICT_SELECT_ON",
       "icon_off": "RESTRICT_SELECT_OFF",
       "name": "Restrict Select"
      },
      {
       "prop": "hide_render",
       "icon_on": "RESTRICT_RENDER_ON",
       "icon_off": "RESTRICT_RENDER_OFF",
       "name": "Restrict Render"
      }
     ]
    },
    {
     "prop": "layers.active.alpha",
     "when": "layers.active",
     "trailing": [
      {
       "prop": "layers.active.invert",
       "icon_on": "IMAGE_ALPHA",
       "icon_off": "IMAGE_ALPHA",
       "name": "Invert"
      }
     ]
    },
    {
     "prop": "layers.active.blend",
     "when": "layers.active"
    },
    {
     "prop": "layers.active.falloff",
     "when": "layers.active"
    },
    {
     "prop": "layers.active.fill_solver",
     "when": "layers.active"
    },
    {
     "prop": "layers.active.use_fill_overlap",
     "text": "Overlap",
     "when": "layers.active",
     "active": "layers.active.fill_solver == 'SWEEP_LINE'"
    },
    {
     "prop": "layers.active.use_fill_holes",
     "text": "Holes",
     "when": "layers.active"
    }
   ]
  },
  {
   "id": "IMAGE_PT_active_mask_spline",
   "title": "Active Spline",
   "data": "main_space.mask.layers.active.splines.active",
   "when": "main_space.mask and main_space.mode == 'MASK' and main_space.mask.layers.active and main_space.mask.layers.active.splines.active",
   "rows": [
    {
     "prop": "offset_mode"
    },
    {
     "prop": "weight_interpolation",
     "text": "Interpolation"
    },
    {
     "prop": "use_cyclic"
    },
    {
     "prop": "use_fill"
    },
    {
     "prop": "use_self_intersection_check"
    }
   ]
  },
  {
   "id": "IMAGE_PT_active_mask_point",
   "title": "Active Point",
   "data": "main_space.mask.layers.active.splines.active_point",
   "when": "main_space.mask and main_space.mode == 'MASK' and main_space.mask.layers.active and main_space.mask.layers.active.splines.active_point",
   "rows": [
    {
     "label": "Parent:"
    },
    {
     "id_picker": "parent.id",
     "text": "-"
    },
    {
     "prop": "parent.type",
     "expand": true,
     "when": "parent.id_type == 'MOVIECLIP' and parent.id"
    },
    {
     "prop": "parent.parent",
     "text": "Object",
     "icon": "OBJECT_DATA",
     "search": "parent.id.tracking.objects",
     "when": "parent.id_type == 'MOVIECLIP' and parent.id"
    },
    {
     "prop": "parent.sub_parent",
     "text": "Track",
     "icon": "ANIM_DATA",
     "search": "parent.id.tracking.tracks",
     "when": "parent.id_type == 'MOVIECLIP' and parent.id and parent.type == 'POINT_TRACK'"
    },
    {
     "prop": "parent.sub_parent",
     "text": "Track",
     "icon": "ANIM_DATA",
     "search": "parent.id.tracking.plane_tracks",
     "when": "parent.id_type == 'MOVIECLIP' and parent.id and parent.type != 'POINT_TRACK'"
    }
   ]
  },
  {
   "id": "IMAGE_PT_image_properties",
   "title": "Image",
   "data": "main_space",
   "when": "image",
   "rows": [
    {
     "id_picker": "image",
     "text": "-",
     "new": "image.new"
    },
    {
     "operator": "image.save",
     "text": "Save",
     "op_context": "edit_image=image",
     "when": "image and image.is_dirty"
    },
    {
     "operator": "image.reload",
     "text": "Discard",
     "op_context": "edit_image=image",
     "when": "image and image.is_dirty"
    },
    {
     "prop": "image.source",
     "when": "image",
     "enabled": "not image.is_dirty"
    },
    {
     "operator": "image.unpack",
     "text": "Unpack",
     "icon": "PACKAGE",
     "op_context": "edit_image=image",
     "when": "image and not image.source == 'GENERATED' and not (image.packed_file and not image.filepath) and image.packed_file",
     "enabled": "not image.is_dirty"
    },
    {
     "operator": "image.pack",
     "text": "Pack",
     "icon": "UGLYPACKAGE",
     "op_context": "edit_image=image",
     "when": "image and not image.source == 'GENERATED' and not (image.packed_file and not image.filepath) and not image.packed_file",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.filepath",
     "text": "-",
     "when": "image and not image.source == 'GENERATED' and not (image.packed_file and not image.filepath)",
     "enabled": "not image.is_dirty and not image.packed_file"
    },
    {
     "operator": "image.reload",
     "text": "Reload",
     "icon": "FILE_REFRESH",
     "op_context": "edit_image=image",
     "when": "image and not image.source == 'GENERATED' and not (image.packed_file and not image.filepath)",
     "enabled": "not image.is_dirty and not image.packed_file"
    },
    {
     "prop": "image.generated_width",
     "text": "X",
     "when": "image and image.source == 'GENERATED'",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.generated_height",
     "text": "Y",
     "when": "image and image.source == 'GENERATED'",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.use_generated_float",
     "when": "image and image.source == 'GENERATED'",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.generated_type",
     "text": "Type",
     "expand": true,
     "when": "image and image.source == 'GENERATED'",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.generated_color",
     "when": "image and image.source == 'GENERATED' and image.generated_type == 'BLANK'",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image_user.frame_duration",
     "text": "Frames",
     "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image_user.frame_start",
     "text": "Start",
     "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image_user.frame_offset",
     "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image_user.use_cyclic",
     "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image_user.use_auto_refresh",
     "when": "image and image.source in {'MOVIE', 'SEQUENCE'}",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.use_deinterlace",
     "text": "Deinterlace",
     "when": "image and image.source == 'MOVIE'",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.colorspace_settings.name",
     "text": "Color Space",
     "when": "image",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.alpha_mode",
     "text": "Alpha",
     "when": "image and not image.source == 'GENERATED'",
     "enabled": "not image.is_dirty",
     "active": "not image.colorspace_settings.is_data"
    },
    {
     "prop": "image.use_half_precision",
     "when": "image and not image.source == 'GENERATED' and image.is_float",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.use_view_as_render",
     "when": "image",
     "enabled": "not image.is_dirty"
    },
    {
     "prop": "image.seam_margin",
     "when": "image",
     "enabled": "not image.is_dirty"
    }
   ]
  },
  {
   "id": "IMAGE_PT_render_slots",
   "title": "Render Slots",
   "data": "main_space.image",
   "when": "main_space.image and main_space.show_render",
   "rows": [
    {
     "list": "render_slots",
     "text": "Render Slots",
     "active": "render_slots.active_index",
     "rows": 3,
     "add": "image.add_render_slot",
     "remove": "image.remove_render_slot"
    },
    {
     "operator": "image.clear_render_slot",
     "text": "Clear Render Slot",
     "icon": "X"
    }
   ]
  },
  {
   "id": "IMAGE_PT_udim_tiles",
   "title": "UDIM Tiles",
   "data": "main_space.image",
   "when": "main_space.image and main_space.image.source == 'TILED'",
   "rows": [
    {
     "list": "tiles",
     "text": "UDIM Tiles",
     "active": "tiles.active_index",
     "rows": 4,
     "add": "image.tile_add",
     "remove": "image.tile_remove"
    },
    {
     "operator": "image.tile_fill",
     "when": "tiles.active"
    }
   ]
  },
  {
   "id": "IMAGE_PT_view_display",
   "title": "Display",
   "data": "main_space",
   "when": "image or show_uvedit",
   "rows": [
    {
     "prop": "image.display_aspect",
     "text": "Aspect Ratio",
     "when": "image"
    },
    {
     "prop": "show_repeat",
     "text": "Repeat Image",
     "when": "image",
     "active": "image.source != 'TILED'"
    },
    {
     "prop": "uv_editor.show_pixel_coords",
     "text": "Pixel Coordinates",
     "when": "show_uvedit"
    }
   ]
  },
  {
   "id": "IMAGE_PT_uv_cursor",
   "title": "2D Cursor",
   "data": "main_space",
   "when": "show_uvedit or show_maskedit",
   "rows": [
    {
     "prop": "cursor_location",
     "text": "Location"
    }
   ]
  }
 ]
}
)JSON";

/** The Movie Clip editor's tool and sidebar panels (Track, Solve, Stabilization, Footage, View;
 * Mask) for the dock's Tool tab while a Movie Clip editor is the main editor: from
 * `tools/sharit/clip_drafts`. */
static const char *const k_tooltab_clip_editor = R"JSON(
{
 "root": "main_space",
 "context": "main_editor",
 "sections": [
  {
   "id": "SHARIT_PT_clip_categories_tracking",
   "title": "",
   "hide_header": true,
   "data": "main_space",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING'",
   "rows": [
    {
     "categories": "clip_tracking",
     "segments": [
      {
       "category": "TRACK",
       "text": "Track"
      },
      {
       "category": "SOLVE",
       "text": "Solve"
      },
      {
       "category": "STABILIZATION",
       "text": "Stabilization"
      },
      {
       "category": "FOOTAGE",
       "text": "Footage"
      },
      {
       "category": "VIEW",
       "text": "View"
      }
     ]
    }
   ]
  },
  {
   "id": "SHARIT_PT_clip_categories_mask",
   "title": "",
   "hide_header": true,
   "data": "main_space",
   "when": "main_space.mode == 'MASK'",
   "rows": [
    {
     "categories": "clip_mask",
     "segments": [
      {
       "category": "MASK",
       "text": "Mask"
      },
      {
       "category": "FOOTAGE",
       "text": "Footage"
      },
      {
       "category": "VIEW",
       "text": "View"
      }
     ]
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_clip",
   "title": "Clip",
   "data": "main_space",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "rows": [
    {
     "operator": "clip.set_scene_frames"
    },
    {
     "operator": "clip.prefetch",
     "text": "Prefetch"
    },
    {
     "operator": "clip.reload",
     "text": "Reload"
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_marker",
   "title": "Marker",
   "data": "main_space",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "rows": [
    {
     "operator": "clip.add_marker_at_click",
     "text": "Add"
    },
    {
     "operator": "clip.delete_track",
     "text": "Delete"
    },
    {
     "operator": "clip.detect_features"
    }
   ]
  },
  {
   "id": "CLIP_PT_tracking_settings",
   "title": "Tracking Settings",
   "data": "main_space.clip.tracking.settings",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "header_preset": {
    "subdir": "tracking_settings",
    "menu": "CLIP_PT_tracking_settings_presets",
    "add": "clip.tracking_settings_preset_add"
   },
   "rows": [
    {
     "prop": "default_pattern_size"
    },
    {
     "prop": "default_search_size"
    },
    {
     "separator": true
    },
    {
     "prop": "default_motion_model"
    },
    {
     "prop": "default_pattern_match",
     "text": "Match"
    },
    {
     "prop": "use_default_brute"
    },
    {
     "prop": "use_default_normalization"
    },
    {
     "prop": "use_default_red_channel",
     "with": [
      "use_default_green_channel",
      "use_default_blue_channel"
     ],
     "labels": [
      "R",
      "G",
      "B"
     ],
     "text": "-"
    },
    {
     "separator": true
    },
    {
     "operator": "clip.track_settings_as_default",
     "text": "Copy from Active Track"
    }
   ],
   "children": [
    {
     "id": "CLIP_PT_tracking_settings_extras",
     "title": "Tracking Settings Extra",
     "closed": true,
     "data": "main_space.clip.tracking.settings",
     "rows": [
      {
       "prop": "default_weight",
       "slider": true
      },
      {
       "prop": "default_correlation_min"
      },
      {
       "prop": "default_margin"
      },
      {
       "prop": "use_default_mask"
      }
     ]
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_tracking",
   "title": "Track",
   "closed": true,
   "data": "main_space",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "rows": [
    {
     "label": "Track:"
    },
    {
     "operator": "clip.track_markers",
     "text": "Backwards One Frame",
     "icon": "TRACKING_BACKWARDS_SINGLE",
     "props": {
      "backwards": true,
      "sequence": false
     }
    },
    {
     "operator": "clip.track_markers",
     "text": "Backwards",
     "icon": "TRACKING_BACKWARDS",
     "props": {
      "backwards": true,
      "sequence": true
     }
    },
    {
     "operator": "clip.track_markers",
     "text": "Forwards",
     "icon": "TRACKING_FORWARDS",
     "props": {
      "backwards": false,
      "sequence": true
     }
    },
    {
     "operator": "clip.track_markers",
     "text": "Forwards One Frame",
     "icon": "TRACKING_FORWARDS_SINGLE",
     "props": {
      "backwards": false,
      "sequence": false
     }
    },
    {
     "label": "Clear:"
    },
    {
     "operator": "clip.clear_track_path",
     "text": "Before",
     "icon": "TRACKING_CLEAR_BACKWARDS",
     "props": {
      "action": "UPTO"
     }
    },
    {
     "operator": "clip.clear_track_path",
     "text": "After",
     "icon": "TRACKING_CLEAR_FORWARDS",
     "props": {
      "action": "REMAINED"
     }
    },
    {
     "label": "Refine:"
    },
    {
     "operator": "clip.refine_markers",
     "text": "Backwards",
     "icon": "TRACKING_REFINE_BACKWARDS",
     "props": {
      "backwards": true
     }
    },
    {
     "operator": "clip.refine_markers",
     "text": "Forwards",
     "icon": "TRACKING_REFINE_FORWARDS",
     "props": {
      "backwards": false
     }
    },
    {
     "label": "Merge:"
    },
    {
     "operator": "clip.join_tracks",
     "text": "Join Tracks"
    },
    {
     "operator": "clip.average_tracks",
     "text": "Average Tracks"
    }
   ]
  },
  {
   "id": "CLIP_PT_track",
   "title": "Active Track",
   "data": "main_space.clip.tracking",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "rows": [
    {
     "label": "No active track",
     "when": "not tracks.active",
     "active": "False"
    },
    {
     "prop": "tracks.active.name",
     "text": "Name",
     "when": "tracks.active",
     "trailing": [
      {
       "prop": "tracks.active.lock",
       "icon_on": "LOCKED",
       "icon_off": "UNLOCKED",
       "name": "Lock"
      }
     ]
    },
    {
     "prop": "tracks.active.use_red_channel",
     "with": [
      "tracks.active.use_green_channel",
      "tracks.active.use_blue_channel"
     ],
     "labels": [
      "R",
      "G",
      "B"
     ],
     "text": "-",
     "when": "tracks.active"
    },
    {
     "prop": "tracks.active.use_grayscale_preview",
     "text": "B/W",
     "when": "tracks.active"
    },
    {
     "prop": "tracks.active.use_alpha_preview",
     "when": "tracks.active"
    },
    {
     "prop": "tracks.active.weight",
     "slider": true,
     "when": "tracks.active"
    },
    {
     "prop": "tracks.active.weight_stab",
     "slider": true,
     "when": "tracks.active"
    },
    {
     "label": "Average Error: {tracks.active.average_error:.2f} px",
     "when": "tracks.active and tracks.active.has_bundle"
    },
    {
     "prop": "tracks.active.use_custom_color",
     "when": "tracks.active"
    },
    {
     "operator": "clip.track_copy_color",
     "icon": "COPY_ID"
    },
    {
     "prop": "tracks.active.color",
     "text": "-",
     "when": "tracks.active and tracks.active.use_custom_color"
    }
   ]
  },
  {
   "id": "CLIP_PT_objects",
   "title": "Objects",
   "closed": true,
   "data": "main_space.clip.tracking",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "rows": [
    {
     "list": "objects",
     "text": "Objects",
     "active": "active_object_index",
     "rows": 2,
     "add": "clip.tracking_object_new",
     "remove": "clip.tracking_object_remove"
    }
   ]
  },
  {
   "id": "CLIP_PT_plane_track",
   "title": "Plane Track",
   "closed": true,
   "data": "main_space.clip.tracking",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "rows": [
    {
     "label": "No active plane track",
     "when": "not plane_tracks.active",
     "active": "False"
    },
    {
     "prop": "plane_tracks.active.name",
     "when": "plane_tracks.active"
    },
    {
     "prop": "plane_tracks.active.use_auto_keying",
     "when": "plane_tracks.active"
    },
    {
     "id_picker": "plane_tracks.active.image",
     "new": "image.new",
     "text": "Image",
     "when": "plane_tracks.active"
    },
    {
     "menu": "CLIP_MT_plane_track_image_context_menu",
     "text": "Image Specials",
     "when": "plane_tracks.active"
    },
    {
     "prop": "plane_tracks.active.image_opacity",
     "slider": true,
     "text": "Opacity",
     "when": "plane_tracks.active",
     "active": "plane_tracks.active.image"
    }
   ]
  },
  {
   "id": "CLIP_PT_track_settings",
   "title": "Active Track Settings",
   "closed": true,
   "data": "main_space.clip.tracking",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "rows": [
    {
     "label": "No active track",
     "when": "not tracks.active",
     "active": "False"
    },
    {
     "prop": "tracks.active.motion_model",
     "when": "tracks.active"
    },
    {
     "prop": "tracks.active.pattern_match",
     "text": "Match",
     "when": "tracks.active"
    },
    {
     "prop": "tracks.active.use_brute",
     "when": "tracks.active"
    },
    {
     "prop": "tracks.active.use_normalization",
     "when": "tracks.active"
    }
   ],
   "children": [
    {
     "id": "CLIP_PT_track_settings_extras",
     "title": "Tracking Settings Extras",
     "closed": true,
     "data": "main_space.clip.tracking",
     "when": "tracks.active",
     "rows": [
      {
       "prop": "tracks.active.correlation_min"
      },
      {
       "prop": "tracks.active.margin"
      },
      {
       "prop": "tracks.active.use_mask"
      },
      {
       "prop": "tracks.active.frames_limit"
      },
      {
       "prop": "settings.speed"
      }
     ]
    }
   ]
  },
  {
   "id": "CLIP_PT_tracking_camera",
   "title": "Camera",
   "closed": true,
   "data": "main_space.clip.tracking.camera",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking in {'', 'TRACK'}",
   "header_preset": {
    "subdir": "tracking_camera",
    "menu": "CLIP_PT_camera_presets",
    "add": "clip.camera_preset_add"
   },
   "rows": [
    {
     "prop": "sensor_width",
     "text": "Sensor Width"
    },
    {
     "prop": "pixel_aspect",
     "text": "Pixel Aspect"
    }
   ],
   "children": [
    {
     "id": "CLIP_PT_tracking_lens",
     "title": "Lens",
     "closed": true,
     "data": "main_space.clip.tracking.camera",
     "rows": [
      {
       "prop": "focal_length",
       "when": "units == 'MILLIMETERS'"
      },
      {
       "prop": "focal_length_pixels",
       "when": "units != 'MILLIMETERS'"
      },
      {
       "prop": "units",
       "text": "Units"
      },
      {
       "prop": "principal_point",
       "text": "Optical Center"
      },
      {
       "prop": "distortion_model",
       "text": "Lens Distortion"
      },
      {
       "prop": "k1",
       "when": "distortion_model == 'POLYNOMIAL'"
      },
      {
       "prop": "k2",
       "when": "distortion_model == 'POLYNOMIAL'"
      },
      {
       "prop": "k3",
       "when": "distortion_model == 'POLYNOMIAL'"
      },
      {
       "prop": "division_k1",
       "when": "distortion_model == 'DIVISION'"
      },
      {
       "prop": "division_k2",
       "when": "distortion_model == 'DIVISION'"
      },
      {
       "prop": "nuke_k1",
       "when": "distortion_model == 'NUKE'"
      },
      {
       "prop": "nuke_k2",
       "when": "distortion_model == 'NUKE'"
      },
      {
       "prop": "nuke_p1",
       "when": "distortion_model == 'NUKE'"
      },
      {
       "prop": "nuke_p2",
       "when": "distortion_model == 'NUKE'"
      },
      {
       "prop": "brown_k1",
       "when": "distortion_model == 'BROWN'"
      },
      {
       "prop": "brown_k2",
       "when": "distortion_model == 'BROWN'"
      },
      {
       "prop": "brown_k3",
       "when": "distortion_model == 'BROWN'"
      },
      {
       "prop": "brown_k4",
       "when": "distortion_model == 'BROWN'"
      },
      {
       "prop": "brown_p1",
       "when": "distortion_model == 'BROWN'"
      },
      {
       "prop": "brown_p2",
       "when": "distortion_model == 'BROWN'"
      }
     ]
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_plane_tracking",
   "title": "Plane Track",
   "closed": true,
   "data": "main_space",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking == 'SOLVE'",
   "rows": [
    {
     "operator": "clip.create_plane_track"
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_solve",
   "title": "Solve",
   "data": "main_space.clip.tracking",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking == 'SOLVE'",
   "rows": [
    {
     "prop": "settings.use_tripod_solver",
     "text": "Tripod"
    },
    {
     "prop": "settings.use_keyframe_selection",
     "text": "Keyframe",
     "active": "not settings.use_tripod_solver"
    },
    {
     "prop": "objects.active.keyframe_a",
     "active": "not settings.use_tripod_solver and not settings.use_keyframe_selection"
    },
    {
     "prop": "objects.active.keyframe_b",
     "active": "not settings.use_tripod_solver and not settings.use_keyframe_selection"
    },
    {
     "prop": "settings.refine_intrinsics_focal_length",
     "text": "Focal Length",
     "heading": "Refine",
     "active": "objects.active.is_camera"
    },
    {
     "prop": "settings.refine_intrinsics_principal_point",
     "text": "Optical Center",
     "heading": "Refine",
     "active": "objects.active.is_camera"
    },
    {
     "prop": "settings.refine_intrinsics_radial_distortion",
     "text": "Radial Distortion",
     "heading": "Refine",
     "active": "objects.active.is_camera"
    },
    {
     "prop": "settings.refine_intrinsics_tangential_distortion",
     "text": "Tangential Distortion",
     "heading": "Refine",
     "active": "objects.active.is_camera and camera.distortion_model in {'BROWN', 'NUKE'}"
    },
    {
     "operator": "clip.solve_camera",
     "text": "Solve Camera Motion",
     "when": "objects.active.is_camera"
    },
    {
     "operator": "clip.solve_camera",
     "text": "Solve Object Motion",
     "when": "not objects.active.is_camera"
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_cleanup",
   "title": "Clean Up",
   "closed": true,
   "data": "main_space.clip.tracking.settings",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking == 'SOLVE'",
   "rows": [
    {
     "prop": "clean_frames",
     "text": "Frames"
    },
    {
     "prop": "clean_error",
     "text": "Error"
    },
    {
     "prop": "clean_action",
     "text": "Type"
    },
    {
     "separator": true
    },
    {
     "operator": "clip.clean_tracks"
    },
    {
     "operator": "clip.filter_tracks"
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_geometry",
   "title": "Geometry",
   "closed": true,
   "data": "main_space",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking == 'SOLVE'",
   "rows": [
    {
     "operator": "clip.bundles_to_mesh"
    },
    {
     "operator": "clip.track_to_empty"
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_orientation",
   "title": "Orientation",
   "data": "main_space.clip.tracking.settings",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking == 'SOLVE'",
   "rows": [
    {
     "operator": "clip.set_plane",
     "text": "Floor",
     "props": {
      "plane": "FLOOR"
     }
    },
    {
     "operator": "clip.set_plane",
     "text": "Wall",
     "props": {
      "plane": "WALL"
     }
    },
    {
     "operator": "clip.set_origin"
    },
    {
     "operator": "clip.set_axis",
     "text": "Set X Axis",
     "props": {
      "axis": "X"
     }
    },
    {
     "operator": "clip.set_axis",
     "text": "Set Y Axis",
     "props": {
      "axis": "Y"
     }
    },
    {
     "separator": true
    },
    {
     "operator": "clip.set_scale"
    },
    {
     "operator": "clip.apply_solution_scale",
     "text": "Apply Scale"
    },
    {
     "prop": "distance"
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_object",
   "title": "Object",
   "data": "main_space.clip.tracking",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking == 'SOLVE' and not main_space.clip.tracking.objects.active.is_camera",
   "rows": [
    {
     "prop": "objects.active.scale"
    },
    {
     "separator": true
    },
    {
     "operator": "clip.set_solution_scale",
     "text": "Set Scale"
    },
    {
     "prop": "settings.object_distance"
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_scenesetup",
   "title": "Scene Setup",
   "data": "main_space",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking == 'SOLVE'",
   "rows": [
    {
     "operator": "clip.set_viewport_background"
    },
    {
     "operator": "clip.setup_tracking_scene"
    }
   ]
  },
  {
   "id": "CLIP_PT_stabilization",
   "title": "2D Stabilization",
   "data": "main_space.clip.tracking.stabilization",
   "when": "main_space.clip and main_space.view == 'CLIP' and main_space.mode == 'TRACKING' and category.clip_tracking == 'STABILIZATION'",
   "header_prop": "use_2d_stabilization",
   "rows": [
    {
     "prop": "anchor_frame",
     "active": "use_2d_stabilization"
    },
    {
     "prop": "use_stabilize_rotation",
     "text": "Rotation",
     "active": "use_2d_stabilization"
    },
    {
     "prop": "use_stabilize_scale",
     "text": "Scale",
     "active": "use_2d_stabilization and use_stabilize_rotation"
    },
    {
     "label": "Tracks for Location"
    },
    {
     "list": "tracks",
     "text": "Tracks for Location",
     "active": "active_track_index",
     "rows": 2,
     "add": "clip.stabilize_2d_add",
     "remove": "clip.stabilize_2d_remove",
     "menu": "CLIP_MT_stabilize_2d_context_menu",
     "list_active": "use_2d_stabilization"
    },
    {
     "label": "Tracks for Rotation/Scale",
     "when": "use_stabilize_rotation"
    },
    {
     "list": "rotation_tracks",
     "text": "Tracks for Rotation/Scale",
     "active": "active_rotation_track_index",
     "rows": 2,
     "add": "clip.stabilize_2d_rotation_add",
     "remove": "clip.stabilize_2d_rotation_remove",
     "menu": "CLIP_MT_stabilize_2d_rotation_context_menu",
     "when": "use_stabilize_rotation",
     "list_active": "use_2d_stabilization"
    },
    {
     "prop": "use_autoscale",
     "active": "use_2d_stabilization"
    },
    {
     "prop": "scale_max",
     "slider": true,
     "text": "Max",
     "active": "use_2d_stabilization and use_autoscale"
    },
    {
     "prop": "target_position",
     "text": "Target",
     "active": "use_2d_stabilization"
    },
    {
     "prop": "target_rotation",
     "active": "use_2d_stabilization"
    },
    {
     "prop": "target_scale",
     "slider": true,
     "active": "use_2d_stabilization and not use_autoscale"
    },
    {
     "prop": "influence_location",
     "slider": true,
     "active": "use_2d_stabilization"
    },
    {
     "prop": "influence_rotation",
     "slider": true,
     "active": "use_2d_stabilization and use_stabilize_rotation"
    },
    {
     "prop": "influence_scale",
     "slider": true,
     "active": "use_2d_stabilization and use_stabilize_rotation"
    },
    {
     "prop": "filter_type",
     "active": "use_2d_stabilization"
    }
   ]
  },
  {
   "id": "CLIP_PT_proxy",
   "title": "Proxy",
   "closed": true,
   "data": "main_space.clip",
   "when": "main_space.clip and main_space.view == 'CLIP' and ((main_space.mode == 'TRACKING' and category.clip_tracking == 'FOOTAGE') or (main_space.mode == 'MASK' and category.clip_mask == 'FOOTAGE'))",
   "header_prop": "use_proxy",
   "rows": [
    {
     "label": "Build Original:",
     "active": "use_proxy"
    },
    {
     "prop": "proxy.build_25",
     "with": [
      "proxy.build_50",
      "proxy.build_75",
      "proxy.build_100"
     ],
     "labels": [
      "25%",
      "50%",
      "75%",
      "100%"
     ],
     "text": "-",
     "active": "use_proxy"
    },
    {
     "label": "Build Undistorted:",
     "active": "use_proxy"
    },
    {
     "prop": "proxy.build_undistorted_25",
     "with": [
      "proxy.build_undistorted_50",
      "proxy.build_undistorted_75",
      "proxy.build_undistorted_100"
     ],
     "labels": [
      "25%",
      "50%",
      "75%",
      "100%"
     ],
     "text": "-",
     "active": "use_proxy"
    },
    {
     "prop": "proxy.quality",
     "active": "use_proxy"
    },
    {
     "prop": "use_proxy_custom_directory",
     "active": "use_proxy"
    },
    {
     "prop": "proxy.directory",
     "when": "use_proxy_custom_directory",
     "active": "use_proxy"
    },
    {
     "operator": "clip.rebuild_proxy",
     "text": "Build Proxy",
     "active": "use_proxy"
    },
    {
     "separator": true
    },
    {
     "prop": "main_space.clip_user.proxy_render_size",
     "text": "Proxy Size",
     "active": "use_proxy"
    }
   ]
  },
  {
   "id": "CLIP_PT_footage",
   "title": "Footage Settings",
   "data": "main_space",
   "when": "main_space.view == 'CLIP' and (not main_space.clip or ((main_space.mode == 'TRACKING' and category.clip_tracking == 'FOOTAGE') or (main_space.mode == 'MASK' and category.clip_mask == 'FOOTAGE')))",
   "rows": [
    {
     "label": "No active movie clip",
     "icon": "STATUS_INFO",
     "when": "not clip"
    },
    {
     "label": "File Path:",
     "when": "clip"
    },
    {
     "prop": "clip.filepath",
     "text": "-",
     "when": "clip"
    },
    {
     "operator": "clip.reload",
     "icon": "FILE_REFRESH",
     "when": "clip"
    },
    {
     "prop": "clip.frame_start",
     "text": "Start Frame",
     "when": "clip"
    },
    {
     "prop": "clip.frame_offset",
     "text": "Frame Offset",
     "when": "clip"
    },
    {
     "prop": "clip.colorspace_settings.name",
     "text": "Color Space",
     "when": "clip"
    }
   ]
  },
  {
   "id": "CLIP_PT_animation",
   "title": "Animation",
   "data": "main_space.clip",
   "when": "main_space.clip and main_space.view == 'CLIP' and ((main_space.mode == 'TRACKING' and category.clip_tracking == 'FOOTAGE') or (main_space.mode == 'MASK' and category.clip_mask == 'FOOTAGE'))",
   "rows": [
    {
     "prop": "animation_data.action",
     "text": "Action",
     "when": "animation_data"
    },
    {
     "prop": "animation_data.action_slot",
     "text": "Slot",
     "when": "animation_data and animation_data.action"
    },
    {
     "label": "No animation yet: insert a keyframe to make an Action.",
     "when": "not animation_data"
    }
   ]
  },
  {
   "id": "CLIP_PT_2d_cursor",
   "title": "2D Cursor",
   "data": "main_space",
   "when": "main_space.clip and main_space.view == 'CLIP' and ((main_space.mode == 'TRACKING' and category.clip_tracking == 'VIEW') or (main_space.mode == 'MASK' and category.clip_mask == 'VIEW')) and (main_space.pivot_point == 'CURSOR' or main_space.mode == 'MASK')",
   "rows": [
    {
     "prop": "cursor_location",
     "text": "Location"
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_mask_transforms",
   "title": "Transforms",
   "data": "main_space",
   "when": "main_space.mask and main_space.mode == 'MASK' and category.clip_mask in {'', 'MASK'}",
   "rows": [
    {
     "label": "Transform:"
    },
    {
     "operator": "transform.translate"
    },
    {
     "operator": "transform.rotate"
    },
    {
     "operator": "transform.resize",
     "text": "Scale"
    },
    {
     "operator": "transform.transform",
     "text": "Scale Feather",
     "props": {
      "mode": "MASK_SHRINKFATTEN"
     }
    }
   ]
  },
  {
   "id": "CLIP_PT_tools_mask_tools",
   "title": "Mask Tools",
   "data": "main_space",
   "when": "main_space.mask and main_space.mode == 'MASK' and category.clip_mask in {'', 'MASK'}",
   "rows": [
    {
     "label": "Spline:"
    },
    {
     "operator": "mask.delete"
    },
    {
     "operator": "mask.cyclic_toggle"
    },
    {
     "operator": "mask.switch_direction"
    },
    {
     "operator": "mask.handle_type_set",
     "props": {
      "type": "VECTOR"
     }
    },
    {
     "operator": "mask.feather_weight_clear"
    },
    {
     "label": "Parenting:"
    },
    {
     "operator": "mask.parent_set",
     "text": "Parent"
    },
    {
     "operator": "mask.parent_clear",
     "text": "Clear"
    },
    {
     "label": "Animation:"
    },
    {
     "operator": "mask.shape_key_insert",
     "text": "Insert Key"
    },
    {
     "operator": "mask.shape_key_clear",
     "text": "Clear Key"
    },
    {
     "operator": "mask.shape_key_feather_reset",
     "text": "Reset Feather Animation"
    },
    {
     "operator": "mask.shape_key_rekey",
     "text": "Re-Key Shape Points"
    }
   ]
  },
  {
   "id": "CLIP_PT_mask",
   "title": "Mask Settings",
   "closed": true,
   "data": "main_space.mask",
   "when": "main_space.mask and main_space.mode == 'MASK' and category.clip_mask in {'', 'MASK'}",
   "rows": [
    {
     "prop": "frame_start"
    },
    {
     "prop": "frame_end"
    }
   ]
  },
  {
   "id": "CLIP_PT_mask_layers",
   "title": "Mask Layers",
   "data": "main_space.mask",
   "when": "main_space.mask and main_space.mode == 'MASK' and category.clip_mask in {'', 'MASK'}",
   "rows": [
    {
     "list": "layers",
     "text": "Mask Layers",
     "active": "active_layer_index",
     "rows": 4,
     "add": "mask.layer_new",
     "remove": "mask.layer_remove",
     "move": "mask.layer_move",
     "toggles": [
      {
       "prop": "hide",
       "icon_on": "HIDE_ON",
       "icon_off": "HIDE_OFF",
       "name": "Hide"
      },
      {
       "prop": "hide_select",
       "icon_on": "RESTRICT_SELECT_ON",
       "icon_off": "RESTRICT_SELECT_OFF",
       "name": "Restrict Select"
      },
      {
       "prop": "hide_render",
       "icon_on": "RESTRICT_RENDER_ON",
       "icon_off": "RESTRICT_RENDER_OFF",
       "name": "Restrict Render"
      }
     ]
    },
    {
     "prop": "layers.active.alpha",
     "when": "layers.active",
     "trailing": [
      {
       "prop": "layers.active.invert",
       "icon_on": "IMAGE_ALPHA",
       "icon_off": "IMAGE_ALPHA",
       "name": "Invert"
      }
     ]
    },
    {
     "prop": "layers.active.blend",
     "when": "layers.active"
    },
    {
     "prop": "layers.active.falloff",
     "when": "layers.active"
    },
    {
     "prop": "layers.active.fill_solver",
     "when": "layers.active"
    },
    {
     "prop": "layers.active.use_fill_overlap",
     "text": "Overlap",
     "when": "layers.active",
     "active": "layers.active.fill_solver == 'SWEEP_LINE'"
    },
    {
     "prop": "layers.active.use_fill_holes",
     "text": "Holes",
     "when": "layers.active"
    }
   ]
  },
  {
   "id": "CLIP_PT_active_mask_spline",
   "title": "Active Spline",
   "data": "main_space.mask.layers.active.splines.active",
   "when": "main_space.mask and main_space.mode == 'MASK' and main_space.mask.layers.active and main_space.mask.layers.active.splines.active and category.clip_mask in {'', 'MASK'}",
   "rows": [
    {
     "prop": "offset_mode"
    },
    {
     "prop": "weight_interpolation",
     "text": "Interpolation"
    },
    {
     "prop": "use_cyclic"
    },
    {
     "prop": "use_fill"
    },
    {
     "prop": "use_self_intersection_check"
    }
   ]
  },
  {
   "id": "CLIP_PT_active_mask_point",
   "title": "Active Point",
   "data": "main_space.mask.layers.active.splines.active_point",
   "when": "main_space.mask and main_space.mode == 'MASK' and main_space.mask.layers.active and main_space.mask.layers.active.splines.active_point and category.clip_mask in {'', 'MASK'}",
   "rows": [
    {
     "label": "Parent:"
    },
    {
     "id_picker": "parent.id",
     "text": "-"
    },
    {
     "prop": "parent.type",
     "expand": true,
     "when": "parent.id_type == 'MOVIECLIP' and parent.id"
    },
    {
     "prop": "parent.parent",
     "text": "Object",
     "icon": "OBJECT_DATA",
     "search": "parent.id.tracking.objects",
     "when": "parent.id_type == 'MOVIECLIP' and parent.id"
    },
    {
     "prop": "parent.sub_parent",
     "text": "Track",
     "icon": "ANIM_DATA",
     "search": "parent.id.tracking.tracks",
     "when": "parent.id_type == 'MOVIECLIP' and parent.id and parent.type == 'POINT_TRACK'"
    },
    {
     "prop": "parent.sub_parent",
     "text": "Track",
     "icon": "ANIM_DATA",
     "search": "parent.id.tracking.plane_tracks",
     "when": "parent.id_type == 'MOVIECLIP' and parent.id and parent.type != 'POINT_TRACK'"
    }
   ]
  },
  {
   "id": "CLIP_PT_mask_animation",
   "title": "Animation",
   "closed": true,
   "data": "main_space.mask",
   "when": "main_space.mask and main_space.mode == 'MASK' and category.clip_mask in {'', 'MASK'}",
   "rows": [
    {
     "prop": "animation_data.action",
     "text": "Action",
     "when": "animation_data"
    },
    {
     "prop": "animation_data.action_slot",
     "text": "Slot",
     "when": "animation_data and animation_data.action"
    },
    {
     "label": "No animation yet: insert a keyframe to make an Action.",
     "when": "not animation_data"
    }
   ]
  }
 ]
}
)JSON";

StringRef props_drafts_set_builtin(StringRef name)
{
  if (name == "properties_texture") {
    return k_properties_texture;
  }
  if (name == "tooltab_image_editor") {
    return k_tooltab_image_editor;
  }
  if (name == "tooltab_clip_editor") {
    return k_tooltab_clip_editor;
  }
  return "";
}

StringRef freestyle_sections(StringRef tab)
{
  if (tab == "render") {
    return k_freestyle_render;
  }
  if (tab == "view_layer") {
    return k_freestyle_view_layer;
  }
  if (tab == "material") {
    return k_freestyle_material;
  }
  return "";
}

}  // namespace blender::ed::sharit
