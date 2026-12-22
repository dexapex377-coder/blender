/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The built-in described headers of editors other than the 3D view (`sharit_header.mm`) and the
 * popovers they open, as panel sets: a header's sections are its glass groups (`side`: leading or
 * trailing, Blender's `separator_spacer`), its rows the group's items (`kind`). Replaceable by
 * `Documents/sharit_panels/<name>.json`, as every panel set is.
 */

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

/** The Image Editor's header (`IMAGE_HT_header`, `space_image.py`): the mode, the editor's
 * menus, UV selection (sync, the select modes, island, sticky), pivot, snapping and proportional
 * editing, the image and mask pickers, the pin, gizmos and overlays, the active UV map, the
 * render result's layers and the display channels. */
/* The Timeline's header (`DOPESHEET_HT_header` in Timeline mode, `space_dopesheet.py`, with
 * `playback_controls`, `space_time.py` 40-118, Blender 5.3): its menus, Playback, auto-keying and
 * the keying popover, the transport, playhead snapping, the current frame and the range, the
 * overlays. The transport's `screen.time_jump` buttons are Jump Back / Jump Forward: they move
 * by the scene's Jump Delta (one second by default), not by a frame. The Dope Sheet's other modes
 * (12-08, `DOPESHEET_HT_editor_buttons`): the mode, the menus (`DOPESHEET_MT_editor_menus`), the
 * Action and its slot (`template_action`, Action and Shape Key modes; the picker's New is
 * Blender's template button's, `sk_newActionAt`), Grease Pencil's layer buttons, the channel
 * filters (`dopesheet_filter`), Filters, snapping, proportional editing; the overlays in every
 * mode. -=S=- (interface, 12-10: decision 40) Those modes' playback footer
 * (`DOPESHEET_HT_playback_controls`) as the `ds_` playback groups, the Timeline's own, after the
 * editor's own (they scroll in, as Blender's footer is a row of its own): Touch
 * closes the footer where this header stands in for Blender's (`sharit_screen_frame.cc`). The
 * Filters and Overlays popovers are Blender's. Left out: JACK's audio-sync play
 * button (one play button there, no play-reversed), and the keying popover's icon by the key
 * type (the keyframe icon always). */
/* (editors, 12-09: F5) The Dope Sheet's, Graph Editor's and NLA's channel search: Blender draws it
 * over the channel list (`time_scrub_ui.cc`: `filter_text` and Invert, while the list shows); in
 * Touch it is the header's `text` item, 44 pt, and the native channel list leaves its band empty
 * where this header stands in for Blender's (`frame_area_header_native`). */
static const char *const k_header_dopesheet = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "menus", "side": "leading", "when": "mode == 'TIMELINE'",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "TIME_MT_view", "text": "View"},
          {"menu": "DOPESHEET_MT_marker", "text": "Marker", "when": "show_markers"}
        ]},
        {"kind": "popover", "text": "Playback", "popover": "TIME_PT_playback"}
      ]
    },
    {
      "id": "keying", "side": "leading", "when": "mode == 'TIMELINE'",
      "rows": [
        {"kind": "toggle", "prop": "scene.tool_settings.use_keyframe_insert_auto"},
        {"kind": "popover", "popover": "TIME_PT_keyframing", "icon": "KEYTYPE_KEYFRAME_VEC"}
      ]
    },
    {
      "id": "transport", "side": "leading", "when": "mode == 'TIMELINE'",
      "rows": [
        {"kind": "operator", "operator": "screen.frame_jump", "props": {"end": false}, "icon": "REW", "text": "Jump to Start"},
        {"kind": "operator", "operator": "screen.time_jump", "props": {"backward": true}, "icon": "FRAME_PREV", "text": "Jump Back"},
        {"kind": "operator", "operator": "screen.keyframe_jump", "props": {"next": false}, "icon": "PREV_KEYFRAME", "text": "Previous Keyframe"},
        {"kind": "operator", "operator": "screen.animation_play", "props": {"reverse": true}, "icon": "PLAY_REVERSE", "text": "Play Reversed", "when": "not window.screen.is_animation_playing"},
        {"kind": "operator", "operator": "screen.animation_play", "icon": "PLAY", "text": "Play", "when": "not window.screen.is_animation_playing"},
        {"kind": "operator", "operator": "screen.animation_pause", "icon": "PAUSE", "text": "Pause", "when": "window.screen.is_animation_playing"},
        {"kind": "operator", "operator": "screen.keyframe_jump", "props": {"next": true}, "icon": "NEXT_KEYFRAME", "text": "Next Keyframe"},
        {"kind": "operator", "operator": "screen.time_jump", "props": {"backward": false}, "icon": "FRAME_NEXT", "text": "Jump Forward"},
        {"kind": "operator", "operator": "screen.frame_jump", "props": {"end": true}, "icon": "FF", "text": "Jump to End"},
        {"kind": "popover", "popover": "TIME_PT_playback_options"}
      ]
    },
    {
      "id": "snapping", "side": "leading", "when": "mode == 'TIMELINE'",
      "rows": [
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_snap_playhead", "popover": "TIME_PT_playhead_snapping"}
      ]
    },
    {
      "id": "frame", "side": "trailing", "when": "mode == 'TIMELINE'",
      "rows": [
        {"kind": "number", "prop": "scene.frame_current", "text": "-", "when": "not scene.show_subframe"},
        {"kind": "number", "prop": "scene.frame_float", "text": "-", "when": "scene.show_subframe"},
        {"kind": "toggle", "prop": "scene.use_preview_range"},
        {"kind": "number", "prop": "scene.frame_start", "text": "Start", "when": "not scene.use_preview_range"},
        {"kind": "number", "prop": "scene.frame_end", "text": "End", "when": "not scene.use_preview_range"},
        {"kind": "number", "prop": "scene.frame_preview_start", "text": "Start", "when": "scene.use_preview_range"},
        {"kind": "number", "prop": "scene.frame_preview_end", "text": "End", "when": "scene.use_preview_range"}
      ]
    },
    {
      "id": "ds_menus", "side": "leading", "when": "mode != 'TIMELINE'",
      "rows": [
        {"kind": "enum", "prop": "ui_mode", "show_text": true},
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "DOPESHEET_MT_view", "text": "View"},
          {"menu": "DOPESHEET_MT_select", "text": "Select"},
          {"menu": "DOPESHEET_MT_marker", "text": "Marker", "when": "show_markers"},
          {"menu": "DOPESHEET_MT_channel", "text": "Channel", "when": "mode == 'DOPESHEET' or (mode == 'ACTION' and object and object.animation_data and object.animation_data.action)"},
          {"menu": "DOPESHEET_MT_gpencil_channel", "text": "Channel", "when": "mode == 'GPENCIL'"},
          {"menu": "DOPESHEET_MT_key", "text": "Key"},
          {"menu": "DOPESHEET_MT_action", "text": "Action", "when": "(mode == 'ACTION' and object and object.animation_data and object.animation_data.action) or (mode == 'SHAPEKEY' and object and object.data and object.data.shape_keys and object.data.shape_keys.animation_data and object.data.shape_keys.animation_data.action)"}
        ]}
      ]
    },
    {
      "id": "action", "side": "leading", "when": "mode in {'ACTION', 'SHAPEKEY'} and object",
      "rows": [
        {"kind": "id", "text": "Action", "new": "action.new",
         "enabled": "not (object.animation_data and object.animation_data.use_tweak_mode)", "segments": [
          {"prop": "object.animation_data.action", "new": "action.new", "when": "mode == 'ACTION'"},
          {"prop": "object.data.shape_keys.animation_data.action", "new": "action.new", "when": "mode == 'SHAPEKEY' and object.data and object.data.shape_keys"}
        ]},
        {"kind": "search", "text": "Slot", "icon": "ACTION_SLOT",
         "enabled": "not (object.animation_data and object.animation_data.use_tweak_mode)", "segments": [
          {"prop": "object.animation_data.action_slot", "search": "object.animation_data.action_suitable_slots", "when": "mode == 'ACTION' and object.animation_data and object.animation_data.action"},
          {"prop": "object.data.shape_keys.animation_data.action_slot", "search": "object.data.shape_keys.animation_data.action_suitable_slots", "when": "mode == 'SHAPEKEY' and object.data and object.data.shape_keys and object.data.shape_keys.animation_data and object.data.shape_keys.animation_data.action"}
        ]}
      ]
    },
    {
      "id": "gpencil_layers", "side": "leading", "when": "mode == 'GPENCIL'",
      "rows": [
        {"kind": "operator", "operator": "grease_pencil.layer_add", "icon": "ADD", "text": "Add Layer", "enabled": "object and object.type == 'GREASEPENCIL'"},
        {"kind": "operator", "operator": "grease_pencil.layer_remove", "icon": "REMOVE", "text": "Remove Layer", "enabled": "object and object.type == 'GREASEPENCIL'"},
        {"kind": "operator", "operator": "wm.call_menu", "props": {"name": "GREASE_PENCIL_MT_grease_pencil_add_layer_extra"}, "icon": "DOWNARROW_HLT", "text": "Layer Specials", "enabled": "object and object.type == 'GREASEPENCIL'"},
        {"kind": "operator", "operator": "anim.channels_move", "props": {"direction": "UP"}, "icon": "TRIA_UP", "text": "Move Up", "enabled": "object and object.type == 'GREASEPENCIL'"},
        {"kind": "operator", "operator": "anim.channels_move", "props": {"direction": "DOWN"}, "icon": "TRIA_DOWN", "text": "Move Down", "enabled": "object and object.type == 'GREASEPENCIL'"},
        {"kind": "operator", "operator": "grease_pencil.layer_isolate", "props": {"affect_visibility": true}, "icon": "RESTRICT_VIEW_ON", "text": "Isolate Visibility", "enabled": "object and object.type == 'GREASEPENCIL'"},
        {"kind": "operator", "operator": "grease_pencil.layer_isolate", "props": {"affect_visibility": false}, "icon": "LOCKED", "text": "Isolate Lock", "enabled": "object and object.type == 'GREASEPENCIL'"}
      ]
    },
    {
      "id": "ds_filters", "side": "trailing", "when": "mode != 'TIMELINE'",
      "rows": [
        {"kind": "text", "prop": "dopesheet.filter_text", "text": "Search Channels", "when": "show_region_channels"},
        {"kind": "toggle", "prop": "dopesheet.use_filter_invert", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "show_region_channels"},
        {"kind": "toggle", "prop": "dopesheet.show_only_slot_of_active_object", "when": "mode == 'ACTION'"},
        {"kind": "toggle", "prop": "dopesheet.show_only_selected", "when": "mode in {'DOPESHEET', 'ACTION', 'GPENCIL'}"},
        {"kind": "toggle", "prop": "dopesheet.show_hidden", "when": "mode in {'DOPESHEET', 'ACTION', 'GPENCIL'}"},
        {"kind": "toggle", "prop": "dopesheet.show_only_errors", "when": "mode in {'DOPESHEET', 'ACTION'}"},
        {"kind": "popover", "popover": "DOPESHEET_PT_filters", "icon": "FILTER"}
      ]
    },
    {
      "id": "ds_snapping", "side": "trailing", "when": "mode != 'TIMELINE' and mode != 'GPENCIL'",
      "rows": [
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_snap_anim", "popover": "DOPESHEET_PT_snapping", "popover_set": "popover_anim_snapping", "popover_height": 260}
      ]
    },
    {
      "id": "ds_proportional", "side": "trailing", "when": "mode != 'TIMELINE'",
      "rows": [
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_proportional_action", "icon": "PROP_ON",
         "popover": "DOPESHEET_PT_proportional_edit", "popover_set": "popover_action_proportional", "popover_height": 360, "popover_prop": "scene.tool_settings.proportional_edit_falloff"}
      ]
    },
    {
      "id": "overlays", "side": "trailing",
      "rows": [
        {"kind": "toggle_popover", "prop": "overlays.show_overlays", "icon": "OVERLAY", "popover": "DOPESHEET_PT_overlay"}
      ]
    },
    {
      "id": "ds_keying", "side": "trailing", "when": "mode != 'TIMELINE'",
      "rows": [
        {"kind": "popover", "text": "Playback", "popover": "TIME_PT_playback"},
        {"kind": "toggle", "prop": "scene.tool_settings.use_keyframe_insert_auto"},
        {"kind": "popover", "popover": "TIME_PT_keyframing", "icon": "KEYTYPE_KEYFRAME_VEC"}
      ]
    },
    {
      "id": "ds_transport", "side": "trailing", "when": "mode != 'TIMELINE'",
      "rows": [
        {"kind": "operator", "operator": "screen.frame_jump", "props": {"end": false}, "icon": "REW", "text": "Jump to Start"},
        {"kind": "operator", "operator": "screen.time_jump", "props": {"backward": true}, "icon": "FRAME_PREV", "text": "Jump Back"},
        {"kind": "operator", "operator": "screen.keyframe_jump", "props": {"next": false}, "icon": "PREV_KEYFRAME", "text": "Previous Keyframe"},
        {"kind": "operator", "operator": "screen.animation_play", "props": {"reverse": true}, "icon": "PLAY_REVERSE", "text": "Play Reversed", "when": "not window.screen.is_animation_playing"},
        {"kind": "operator", "operator": "screen.animation_play", "icon": "PLAY", "text": "Play", "when": "not window.screen.is_animation_playing"},
        {"kind": "operator", "operator": "screen.animation_pause", "icon": "PAUSE", "text": "Pause", "when": "window.screen.is_animation_playing"},
        {"kind": "operator", "operator": "screen.keyframe_jump", "props": {"next": true}, "icon": "NEXT_KEYFRAME", "text": "Next Keyframe"},
        {"kind": "operator", "operator": "screen.time_jump", "props": {"backward": false}, "icon": "FRAME_NEXT", "text": "Jump Forward"},
        {"kind": "operator", "operator": "screen.frame_jump", "props": {"end": true}, "icon": "FF", "text": "Jump to End"},
        {"kind": "popover", "popover": "TIME_PT_playback_options"}
      ]
    },
    {
      "id": "ds_playhead_snapping", "side": "trailing", "when": "mode != 'TIMELINE'",
      "rows": [
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_snap_playhead", "popover": "TIME_PT_playhead_snapping"}
      ]
    },
    {
      "id": "ds_frame", "side": "trailing", "when": "mode != 'TIMELINE'",
      "rows": [
        {"kind": "number", "prop": "scene.frame_current", "text": "-", "when": "not scene.show_subframe"},
        {"kind": "number", "prop": "scene.frame_float", "text": "-", "when": "scene.show_subframe"},
        {"kind": "toggle", "prop": "scene.use_preview_range"},
        {"kind": "number", "prop": "scene.frame_start", "text": "Start", "when": "not scene.use_preview_range"},
        {"kind": "number", "prop": "scene.frame_end", "text": "End", "when": "not scene.use_preview_range"},
        {"kind": "number", "prop": "scene.frame_preview_start", "text": "Start", "when": "scene.use_preview_range"},
        {"kind": "number", "prop": "scene.frame_preview_end", "text": "End", "when": "scene.use_preview_range"}
      ]
    }
  ]
}
)JSON";

/** The Graph Editor's and the Drivers editor's header (`GRAPH_HT_header`, `space_graph.py`): the
 * menus, Normalize, the channel filters (`dopesheet_filter`, `space_dopesheet.py`), the ghost
 * curves, Filters, the pivot, snapping (the Drivers' own) and proportional editing. */
static const char *const k_header_graph = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "menus", "side": "leading",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "GRAPH_MT_view", "text": "View"},
          {"menu": "GRAPH_MT_select", "text": "Select"},
          {"menu": "GRAPH_MT_marker", "text": "Marker", "when": "mode != 'DRIVERS' and show_markers"},
          {"menu": "GRAPH_MT_channel", "text": "Channel"},
          {"menu": "GRAPH_MT_key", "text": "Key"}
        ]}
      ]
    },
    {
      "id": "normalize", "side": "leading",
      "rows": [
        {"kind": "toggle", "prop": "use_normalization", "icon": "NORMALIZE_FCURVES", "text": "Normalize"},
        {"kind": "toggle", "prop": "use_auto_normalization", "icon": "FILE_REFRESH", "active": "use_normalization"}
      ]
    },
    {
      "id": "filters", "side": "trailing",
      "rows": [
        {"kind": "text", "prop": "dopesheet.filter_text", "text": "Search Channels", "when": "show_region_channels"},
        {"kind": "toggle", "prop": "dopesheet.use_filter_invert", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "show_region_channels"},
        {"kind": "toggle", "prop": "dopesheet.show_only_selected"},
        {"kind": "toggle", "prop": "dopesheet.show_hidden"},
        {"kind": "toggle", "prop": "dopesheet.show_only_errors"},
        {"kind": "operator", "operator": "graph.ghost_curves_clear", "icon": "X", "text": "Clear Ghost Curves", "when": "has_ghost_curves"},
        {"kind": "operator", "operator": "graph.ghost_curves_create", "icon": "FCURVE_SNAPSHOT", "text": "Create Ghost Curves", "when": "not has_ghost_curves"},
        {"kind": "popover", "popover": "GRAPH_PT_filters", "icon": "FILTER"}
      ]
    },
    {
      "id": "transform", "side": "trailing",
      "rows": [
        {"kind": "enum", "prop": "pivot_point"},
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_snap_driver", "popover": "GRAPH_PT_driver_snapping", "popover_set": "popover_driver_snapping", "popover_height": 120, "when": "mode == 'DRIVERS'"},
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_snap_anim", "popover": "GRAPH_PT_snapping", "popover_set": "popover_anim_snapping", "popover_height": 260, "when": "mode != 'DRIVERS'"},
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_proportional_fcurve", "icon": "PROP_ON",
         "popover": "GRAPH_PT_proportional_edit", "popover_set": "popover_fcurve_proportional", "popover_height": 360, "popover_prop": "scene.tool_settings.proportional_edit_falloff"}
      ]
    }
  ]
}
)JSON";

/** The Nonlinear Animation editor's header (`NLA_HT_header`, `space_nla.py`): the menus, the
 * channel filters, Filters and snapping. */
static const char *const k_header_nla = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "menus", "side": "leading",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "NLA_MT_view", "text": "View"},
          {"menu": "NLA_MT_select", "text": "Select"},
          {"menu": "NLA_MT_marker", "text": "Marker", "when": "show_markers"},
          {"menu": "NLA_MT_add", "text": "Add"},
          {"menu": "NLA_MT_tracks", "text": "Track"},
          {"menu": "NLA_MT_strips", "text": "Strip"}
        ]}
      ]
    },
    {
      "id": "filters", "side": "trailing",
      "rows": [
        {"kind": "text", "prop": "dopesheet.filter_text", "text": "Search Channels", "when": "show_region_channels"},
        {"kind": "toggle", "prop": "dopesheet.use_filter_invert", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "show_region_channels"},
        {"kind": "toggle", "prop": "dopesheet.show_only_selected"},
        {"kind": "toggle", "prop": "dopesheet.show_hidden"},
        {"kind": "toggle", "prop": "dopesheet.show_missing_nla"},
        {"kind": "popover", "popover": "NLA_PT_filters", "icon": "FILTER"}
      ]
    },
    {
      "id": "snapping", "side": "trailing",
      "rows": [
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_snap_anim", "popover": "NLA_PT_snapping", "popover_set": "popover_anim_snapping", "popover_height": 260}
      ]
    }
  ]
}
)JSON";

/** The Text Editor's header (`TEXT_HT_header`, `space_text.py`): its menus
 * (`TEXT_MT_editor_menus`: Edit, Select and Format only with a Text), the Text picker
 * (`template_ID`: New, Open), Resolve Conflict while the file changed on disk, Run Script (dimmed
 * where Blender can't highlight the text) or, for an OSL shader, Update Shader; line numbers, word
 * wrap, syntax highlighting. */
static const char *const k_header_text = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "menus", "side": "leading",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "TEXT_MT_view", "text": "View"},
          {"menu": "TEXT_MT_text", "text": "Text"},
          {"menu": "TEXT_MT_edit", "text": "Edit", "when": "text"},
          {"menu": "TEXT_MT_select", "text": "Select", "when": "text"},
          {"menu": "TEXT_MT_format", "text": "Format", "when": "text"},
          {"menu": "TEXT_MT_templates", "text": "Templates"}
        ]}
      ]
    },
    {
      "id": "text", "side": "trailing",
      "rows": [
        {"kind": "operator", "operator": "text.resolve_conflict", "icon": "QUESTION", "text": "Resolve Conflict", "when": "text and text.is_modified"},
        {"kind": "id", "prop": "text", "new": "text.new", "open": "text.open"},
        {"kind": "operator", "operator": "text.update_shader", "icon": "FILE_REFRESH", "text": "Update Shader", "when": "text and text_is_osl"},
        {"kind": "operator", "operator": "text.run_script", "icon": "PLAY", "text": "Run Script", "when": "text and not text_is_osl", "active": "text_syntax_supported"}
      ]
    },
    {
      "id": "file", "side": "leading", "when": "text",
      "rows": [
        {"kind": "label", "text": "File: *{} (unsaved)", "prop": "text.filepath", "when": "text.filepath and text.is_dirty"},
        {"kind": "label", "text": "File: {}", "prop": "text.filepath", "when": "text.filepath and not text.is_dirty"},
        {"kind": "label", "text": "Text: External", "when": "not text.filepath and text.library"},
        {"kind": "label", "text": "Text: Internal", "when": "not text.filepath and not text.library"}
      ]
    },
    {
      "id": "display", "side": "trailing",
      "rows": [
        {"kind": "toggle", "prop": "show_line_numbers"},
        {"kind": "toggle", "prop": "show_word_wrap"},
        {"kind": "toggle", "prop": "show_syntax_highlight", "active": "text_syntax_supported"}
      ]
    }
  ]
}
)JSON";

/** The Python Console's header (`CONSOLE_HT_header`, `space_console.py`): its menus. */
static const char *const k_header_console = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "menus", "side": "leading",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "CONSOLE_MT_view", "text": "View"},
          {"menu": "CONSOLE_MT_console", "text": "Console"}
        ]}
      ]
    }
  ]
}
)JSON";

/** The Info editor's header (`INFO_HT_header`, `space_info.py`): its menus. */
static const char *const k_header_info = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "menus", "side": "leading",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "INFO_MT_view", "text": "View"},
          {"menu": "INFO_MT_info", "text": "Info"}
        ]}
      ]
    }
  ]
}
)JSON";

/** The File Browser's header (`FILEBROWSER_HT_header`, `space_filebrowser.py`), both its modes:
 * the File Browser's menus; -=S=- (interface, 12-10: decision 40) its path, search and display
 * buttons, Blender's `UI` region's Directory Path panel (`FILEBROWSER_PT_directory_path`), which
 * Touch closes where this header stands in for Blender's (`sharit_screen_frame.cc`); the Asset
 * Browser's menus, Import Settings (not for the Current
 * File and Essentials libraries), the display popover, the search, Filters, and the Asset
 * Details region (Blender's `screen.region_toggle` for `TOOL_PROPS`, shown pressed while that
 * region shows). */
static const char *const k_header_file_browser = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "menus", "side": "leading", "when": "browse_mode == 'FILES'",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "FILEBROWSER_MT_view", "text": "View"},
          {"menu": "FILEBROWSER_MT_select", "text": "Select"}
        ]}
      ]
    },
    {
      "id": "path", "side": "leading", "when": "browse_mode == 'FILES' and params",
      "rows": [
        {"kind": "operator", "operator": "file.previous", "icon": "BACK", "text": "Back"},
        {"kind": "operator", "operator": "file.next", "icon": "FORWARD", "text": "Forward"},
        {"kind": "operator", "operator": "file.parent", "icon": "FILE_PARENT", "text": "Parent Folder"},
        {"kind": "operator", "operator": "file.refresh", "icon": "FILE_REFRESH", "text": "Refresh"},
        {"kind": "operator", "operator": "file.directory_new", "props": {"confirm": false}, "icon": "NEWFOLDER", "text": "New Folder"},
        {"kind": "text", "prop": "params.directory", "text": "Folder", "icon": "FILE_FOLDER"}
      ]
    },
    {
      "id": "file_view", "side": "trailing", "when": "browse_mode == 'FILES' and params",
      "rows": [
        {"kind": "text", "prop": "params.filter_search", "text": "Search"},
        {"kind": "enum", "prop": "params.display_type", "text": "Display Mode"},
        {"kind": "popover", "popover": "FILEBROWSER_PT_display", "icon": "IMGDISPLAY", "text": "Display Settings"},
        {"kind": "toggle_popover", "prop": "params.use_filter", "popover": "FILEBROWSER_PT_filter", "text": "Filter"},
        {"kind": "toggle", "prop": "show_region_tool_props", "text": "Options", "icon": "PREFERENCES", "when": "active_operator"}
      ]
    },
    {
      "id": "asset_menus", "side": "leading", "when": "browse_mode == 'ASSETS'",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "ASSETBROWSER_MT_view", "text": "View"},
          {"menu": "ASSETBROWSER_MT_select", "text": "Select"},
          {"menu": "ASSETBROWSER_MT_library", "text": "Library"},
          {"menu": "ASSETBROWSER_MT_catalog", "text": "Catalog"},
          {"menu": "ASSETBROWSER_MT_asset", "text": "Asset"}
        ]}
      ]
    },
    {
      "id": "asset_import", "side": "trailing", "when": "browse_mode == 'ASSETS' and params and params.asset_library_reference not in {'LOCAL', 'ESSENTIALS'}",
      "rows": [
        {"kind": "popover", "popover": "ASSETBROWSER_PT_import_settings", "text": "Import Settings"}
      ]
    },
    {
      "id": "asset_view", "side": "trailing", "when": "browse_mode == 'ASSETS' and params",
      "rows": [
        {"kind": "popover", "popover": "ASSETBROWSER_PT_display", "icon": "IMGDISPLAY"},
        {"kind": "text", "prop": "params.filter_search", "text": "Search"},
        {"kind": "popover", "popover": "ASSETBROWSER_PT_filter", "icon": "FILTER"},
        {"kind": "toggle", "prop": "show_region_tool_props", "text": "Asset Details", "icon": "PREFERENCES"}
      ]
    }
  ]
}
)JSON";

/** The Spreadsheet's header (`SPREADSHEET_HT_header`, `space_spreadsheet.py`): View; Show Only
 * Selected (active where Blender's selection filter applies) and the row filters. -=S=-
 * (interface, 12-10: decision 40) The dataset, as pickers: the evaluation state, the geometry
 * component and the domain (Blender's dataset tree, its `TOOLS` region, is closed in Touch until
 * the Editors list's "Blender's Toolbar" opens it; `sharit_screen_frame.cc`). */
static const char *const k_header_spreadsheet = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "menus", "side": "leading",
      "rows": [
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "SPREADSHEET_MT_view", "text": "View"}
        ]}
      ]
    },
    {
      "id": "dataset", "side": "leading",
      "rows": [
        {"kind": "enum", "prop": "object_eval_state", "text": "Evaluation State", "show_text": true},
        {"kind": "enum", "prop": "geometry_component_type", "text": "Component", "show_text": true},
        {"kind": "enum", "prop": "attribute_domain", "text": "Domain", "show_text": true}
      ]
    },
    {
      "id": "filters", "side": "trailing",
      "rows": [
        {"kind": "toggle", "prop": "show_only_selected", "active": "spreadsheet_selection_filter"},
        {"kind": "toggle", "prop": "use_filter", "icon_when": [["use_filter", "FILTER_FILLED"], ["not use_filter", "FILTER"]]}
      ]
    }
  ]
}
)JSON";

/** `DOPESHEET_PT_snapping`, `GRAPH_PT_snapping`, `NLA_PT_snapping` (the same three lines). */
static const char *const k_popover_anim_snapping = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "anim_snapping", "title": "Snapping", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "Snap To"},
        {"prop": "snap_anim_element", "text": "-", "expand": true},
        {"prop": "use_snap_time_absolute", "when": "snap_anim_element != 'MARKER'"}
      ]
    }
  ]
}
)JSON";

/** `GRAPH_PT_driver_snapping`. */
static const char *const k_popover_driver_snapping = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "GRAPH_PT_driver_snapping", "title": "Snapping", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"prop": "use_snap_driver_absolute"}
      ]
    }
  ]
}
)JSON";

/** `DOPESHEET_PT_proportional_edit`. */
static const char *const k_popover_action_proportional = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "DOPESHEET_PT_proportional_edit", "title": "Proportional Editing", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"prop": "proportional_edit_falloff", "text": "-", "expand": true, "active": "use_proportional_action"},
        {"prop": "proportional_size", "active": "use_proportional_action"}
      ]
    }
  ]
}
)JSON";

/** `GRAPH_PT_proportional_edit`. */
static const char *const k_popover_fcurve_proportional = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "GRAPH_PT_proportional_edit", "title": "Proportional Editing", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"prop": "proportional_edit_falloff", "text": "-", "expand": true, "active": "use_proportional_fcurve"},
        {"prop": "proportional_size", "active": "use_proportional_fcurve"}
      ]
    }
  ]
}
)JSON";

static const char *const k_header_image = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "mode", "side": "leading",
      "rows": [
        {"kind": "enum", "prop": "ui_mode", "show_text": true, "when": "mode != 'UV'"},
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "IMAGE_MT_view", "text": "View"},
          {"menu": "IMAGE_MT_select", "text": "Select", "when": "show_uvedit"},
          {"menu": "MASK_MT_select", "text": "Select", "when": "show_maskedit"},
          {"menu": "IMAGE_MT_image", "text": "* Image", "when": "image and image.is_dirty"},
          {"menu": "IMAGE_MT_image", "text": "Image", "when": "not (image and image.is_dirty)"},
          {"menu": "IMAGE_MT_uvs", "text": "UV", "when": "show_uvedit"},
          {"menu": "MASK_MT_add", "text": "Add", "when": "show_maskedit"},
          {"menu": "MASK_MT_mask", "text": "Mask", "when": "show_maskedit"}
        ]}
      ]
    },
    {
      "id": "uv_select", "side": "leading", "when": "show_uvedit",
      "rows": [
        {"kind": "toggle", "prop": "scene.tool_settings.use_uv_select_sync"},
        {"kind": "segments", "when": "scene.tool_settings.use_uv_select_sync", "segments": [
          {"operator": "mesh.select_mode", "props": {"type": "VERT"}, "icon": "VERTEXSEL", "text": "Vertex", "depress": "scene.tool_settings.mesh_select_mode[0]"},
          {"operator": "mesh.select_mode", "props": {"type": "EDGE"}, "icon": "EDGESEL", "text": "Edge", "depress": "scene.tool_settings.mesh_select_mode[1]"},
          {"operator": "mesh.select_mode", "props": {"type": "FACE"}, "icon": "FACESEL", "text": "Face", "depress": "scene.tool_settings.mesh_select_mode[2]"}
        ]},
        {"kind": "segments", "when": "not scene.tool_settings.use_uv_select_sync", "segments": [
          {"operator": "uv.select_mode", "props": {"type": "VERTEX"}, "icon": "UV_VERTEXSEL", "text": "Vertex", "depress": "scene.tool_settings.uv_select_mode == 'VERTEX'"},
          {"operator": "uv.select_mode", "props": {"type": "EDGE"}, "icon": "UV_EDGESEL", "text": "Edge", "depress": "scene.tool_settings.uv_select_mode == 'EDGE'"},
          {"operator": "uv.select_mode", "props": {"type": "FACE"}, "icon": "UV_FACESEL", "text": "Face", "depress": "scene.tool_settings.uv_select_mode == 'FACE'"}
        ]},
        {"kind": "toggle", "prop": "scene.tool_settings.use_uv_select_island"},
        {"kind": "enum", "prop": "scene.tool_settings.uv_sticky_select_mode"}
      ]
    },
    {
      "id": "uv_transform", "side": "leading", "when": "show_uvedit",
      "rows": [
        {"kind": "enum", "prop": "pivot_point"},
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_snap_uv", "popover": "IMAGE_PT_snapping", "popover_set": "popover_image_snapping", "popover_height": 320},
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_proportional_edit", "icon": "PROP_ON",
         "icon_when": [["scene.tool_settings.use_proportional_connected", "PROP_CON"]],
         "popover": "IMAGE_PT_proportional_edit", "popover_set": "popover_image_proportional", "popover_height": 300, "popover_prop": "scene.tool_settings.proportional_edit_falloff"}
      ]
    },
    {
      "id": "image", "side": "leading",
      "rows": [
        {"kind": "id", "prop": "image", "new": "image.new", "open": "image.open"},
        {"kind": "toggle", "prop": "use_image_pin", "when": "not show_render"}
      ]
    },
    {
      "id": "mask", "side": "leading", "when": "show_maskedit",
      "rows": [
        {"kind": "id", "prop": "mask", "new": "mask.new"},
        {"kind": "enum", "prop": "pivot_point"},
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_proportional_edit_mask", "icon": "PROP_ON",
         "popover": "IMAGE_PT_proportional_edit", "popover_set": "popover_image_proportional", "popover_height": 300, "popover_prop": "scene.tool_settings.proportional_edit_falloff"}
      ]
    },
    {
      "id": "display", "side": "trailing",
      "rows": [
        {"kind": "toggle_popover", "prop": "show_gizmo", "icon": "GIZMO", "popover": "IMAGE_PT_gizmo_display", "popover_set": "popover_image_gizmos", "popover_height": 160},
        {"kind": "toggle_popover", "prop": "overlay.show_overlays", "icon": "OVERLAY", "popover": "IMAGE_PT_overlay", "popover_set": "popover_image_overlays", "popover_height": 480}
      ]
    },
    {
      "id": "uv_map", "side": "trailing", "when": "show_uvedit and object and object.type == 'MESH'",
      "rows": [
        {"kind": "search", "prop": "object.data.uv_layers.active", "search": "object.data.uv_layers", "icon": "GROUP_UVS", "text": "UV Map"}
      ]
    },
    {
      "id": "render", "side": "trailing", "when": "image",
      "rows": [
        {"kind": "toggle", "prop": "show_sequencer_scene", "when": "show_render and sequencer_scene_differs"},
        {"kind": "toggle", "prop": "show_stereo_3d", "when": "image.is_stereo_3d"},
        {"kind": "template", "template": "image_layers", "when": "image.type == 'RENDER_RESULT' or image.type == 'MULTILAYER'"},
        {"kind": "enum", "prop": "display_channels"}
      ]
    }
  ]
}
)JSON";

/** `IMAGE_PT_snapping`. */
static const char *const k_popover_image_snapping = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "IMAGE_PT_snapping", "title": "Snapping", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"label": "Snap Target"},
        {"prop": "snap_uv_element", "text": "-", "expand": true},
        {"label": "Snap Base"},
        {"prop": "snap_target", "text": "-", "expand": true, "active": "'VERTEX' in snap_uv_element"},
        {"separator": true},
        {"label": "Affect"},
        {"prop": "use_snap_translate", "with": ["use_snap_rotate", "use_snap_scale"], "labels": ["Move", "Rotate", "Scale"], "text": "-"},
        {"label": "Rotation Increment"},
        {"prop": "snap_angle_increment_2d", "text": "-"},
        {"prop": "snap_angle_increment_2d_precision", "text": "-"}
      ]
    }
  ]
}
)JSON";

/** `IMAGE_PT_proportional_edit`. */
static const char *const k_popover_image_proportional = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "IMAGE_PT_proportional_edit", "title": "Proportional Editing", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"prop": "use_proportional_connected"},
        {"separator": true},
        {"prop": "proportional_edit_falloff", "text": "-", "expand": true},
        {"prop": "proportional_size"}
      ]
    }
  ]
}
)JSON";

/** `IMAGE_PT_gizmo_display`. */
static const char *const k_popover_image_gizmos = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "IMAGE_PT_gizmo_display", "title": "Gizmos", "closed": false, "hide_header": true, "data": "space",
      "rows": [
        {"label": "Viewport Gizmos", "active": "show_gizmo"},
        {"separator": true},
        {"prop": "show_gizmo_navigate", "text": "Navigate", "active": "show_gizmo"},
        {"prop": "show_gizmo_active_node", "active": "show_gizmo", "when": "image and image.type == 'COMPOSITING' and ui_mode in {'VIEW', 'MASK'}"}
      ]
    }
  ]
}
)JSON";

/** `IMAGE_PT_overlay` and its sub-panels (Guides, UV Stretch, Geometry for UV editing or for
 * the UVs shown in Paint, Image, the compositor's render guides, Mask Display), each greyed while
 * overlays are off, as Blender's `layout.active = overlay.show_overlays`. */
static const char *const k_popover_image_overlays = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "IMAGE_PT_overlay_guides", "title": "Guides", "closed": false, "data": "space",
      "rows": [
        {"prop": "overlay.show_grid_background", "text": "Grid", "active": "overlay.show_overlays"},
        {"prop": "uv_editor.show_grid_over_image", "text": "Over Image", "when": "overlay.show_grid_background", "active": "overlay.show_overlays and image"},
        {"prop": "uv_editor.grid_shape_source", "text": "-", "expand": true, "when": "overlay.show_grid_background", "active": "overlay.show_overlays"},
        {"prop": "uv_editor.custom_grid_subdivisions", "text": "Fixed Subdivisions", "when": "overlay.show_grid_background", "active": "overlay.show_overlays and uv_editor.grid_shape_source == 'FIXED'"},
        {"prop": "uv_editor.tile_grid_shape", "text": "Tiles", "when": "overlay.show_grid_background", "active": "overlay.show_overlays"}
      ]
    },
    {
      "id": "IMAGE_PT_overlay_uv_stretch", "title": "UV Stretch", "closed": false, "data": "space", "when": "show_uvedit",
      "rows": [
        {"prop": "uv_editor.display_stretch_type", "text": "Stretch", "leading": "uv_editor.show_stretch", "active": "overlay.show_overlays"},
        {"prop": "uv_editor.stretch_opacity", "text": "Opacity", "active": "overlay.show_overlays and uv_editor.show_stretch"}
      ]
    },
    {
      "id": "IMAGE_PT_overlay_uv_edit_geometry", "title": "Geometry", "closed": false, "data": "space", "when": "show_uvedit",
      "rows": [
        {"prop": "uv_editor.uv_opacity", "active": "overlay.show_overlays"},
        {"prop": "uv_editor.edge_display_type", "text": "-", "active": "overlay.show_overlays"},
        {"prop": "uv_editor.show_modified_edges", "text": "Modified Edges", "active": "overlay.show_overlays"},
        {"prop": "uv_editor.show_faces", "text": "Faces", "active": "overlay.show_overlays and not uv_editor.show_stretch"}
      ]
    },
    {
      "id": "IMAGE_PT_overlay_uv_display", "title": "Geometry", "closed": false, "data": "space", "when": "mode in {'UV', 'PAINT'} and not (show_uvedit or show_render)",
      "rows": [
        {"prop": "uv_editor.uv_face_opacity", "text": "Faces", "leading": "uv_editor.show_uv", "active": "overlay.show_overlays"},
        {"prop": "uv_editor.uv_edge_opacity", "text": "Edges", "active": "overlay.show_overlays and uv_editor.show_uv"}
      ]
    },
    {
      "id": "IMAGE_PT_overlay_image", "title": "Image", "closed": false, "data": "space",
      "rows": [
        {"prop": "uv_editor.show_metadata", "active": "overlay.show_overlays"}
      ]
    },
    {
      "id": "IMAGE_PT_overlay_render_guides", "title": "Guides", "closed": false, "data": "space", "when": "mode in {'MASK', 'VIEW'} and image and image.source == 'VIEWER' and image.type == 'COMPOSITING'",
      "rows": [
        {"prop": "overlay.show_text_info", "active": "overlay.show_overlays"},
        {"prop": "overlay.show_render_size", "active": "overlay.show_overlays"},
        {"prop": "overlay.passepartout_alpha", "text": "Passepartout", "active": "overlay.show_overlays and overlay.show_render_size"}
      ]
    },
    {
      "id": "IMAGE_PT_overlay_mask", "title": "Mask Display", "closed": false, "data": "space", "when": "mode == 'MASK' and mask",
      "rows": [
        {"prop": "mask_display_type", "text": "Spline", "leading": "show_mask_spline"},
        {"prop": "mask_overlay_mode", "text": "Overlay", "leading": "show_mask_overlay"},
        {"prop": "blend_factor", "text": "Blending Factor", "active": "show_mask_overlay and mask_overlay_mode == 'COMBINED'"}
      ]
    }
  ]
}
)JSON";

/** The Movie Clip editor's header (`CLIP_HT_header`, `space_clip.py`): the mode and, in Tracking,
 * the view (Clip, Graph, Dopesheet); the editor's menus; the clip and mask pickers, the pivot and
 * the mask's proportional editing; in the Graph and Dopesheet views the tracking buttons, the
 * graph's filters and curves, the dopesheet's filters and sort; in the Clip view the solve
 * error, the selection lock and Clip Display; gizmos and overlays. */
static const char *const k_header_clip = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "mode", "side": "leading",
      "rows": [
        {"kind": "enum", "prop": "mode", "show_text": true},
        {"kind": "enum", "prop": "view", "show_text": true, "when": "mode == 'TRACKING'"},
        {"kind": "menus", "text": "Menus", "icon": "COLLAPSEMENU", "segments": [
          {"menu": "CLIP_MT_view", "text": "View"},
          {"menu": "CLIP_MT_select", "text": "Select", "when": "mode == 'TRACKING' and view == 'CLIP' and clip"},
          {"menu": "CLIP_MT_select_graph", "text": "Select", "when": "mode == 'TRACKING' and view == 'GRAPH'"},
          {"menu": "MASK_MT_select", "text": "Select", "when": "mode == 'MASK' and clip"},
          {"menu": "CLIP_MT_clip", "text": "Clip", "when": "mode == 'MASK' or view == 'CLIP'"},
          {"menu": "CLIP_MT_track", "text": "Track", "when": "mode == 'TRACKING' and view == 'CLIP' and clip"},
          {"menu": "CLIP_MT_reconstruction", "text": "Reconstruction", "when": "mode == 'TRACKING' and view == 'CLIP' and clip"},
          {"menu": "MASK_MT_add", "text": "Add", "when": "mode == 'MASK' and clip"},
          {"menu": "MASK_MT_mask", "text": "Mask", "when": "mode == 'MASK' and clip"}
        ]}
      ]
    },
    {
      "id": "clip", "side": "leading", "when": "mode == 'MASK' or view == 'CLIP'",
      "rows": [
        {"kind": "id", "prop": "clip", "open": "clip.open"},
        {"kind": "id", "prop": "mask", "new": "mask.new", "when": "mode == 'MASK' and clip"},
        {"kind": "enum", "prop": "pivot_point", "when": "mode == 'TRACKING' or clip"},
        {"kind": "toggle_popover", "prop": "scene.tool_settings.use_proportional_edit_mask", "icon": "PROP_ON", "when": "mode == 'MASK' and clip",
         "popover": "CLIP_PT_proportional_edit", "popover_set": "popover_clip_proportional", "popover_height": 300, "popover_prop": "scene.tool_settings.proportional_edit_falloff"}
      ]
    },
    {
      "id": "tracking", "side": "leading", "when": "mode == 'TRACKING' and view != 'CLIP'",
      "rows": [
        {"kind": "operator", "operator": "clip.refine_markers", "props": {"backwards": true}, "icon": "TRACKING_REFINE_BACKWARDS", "text": "Refine Backwards"},
        {"kind": "operator", "operator": "clip.clear_track_path", "props": {"action": "UPTO"}, "icon": "TRACKING_CLEAR_BACKWARDS", "text": "Clear Track Path Before"},
        {"kind": "operator", "operator": "clip.track_markers", "props": {"backwards": true, "sequence": false}, "icon": "TRACKING_BACKWARDS_SINGLE", "text": "Track Backwards One Frame"},
        {"kind": "operator", "operator": "clip.track_markers", "props": {"backwards": true, "sequence": true}, "icon": "TRACKING_BACKWARDS", "text": "Track Backwards"},
        {"kind": "operator", "operator": "clip.track_markers", "props": {"backwards": false, "sequence": true}, "icon": "TRACKING_FORWARDS", "text": "Track Forwards"},
        {"kind": "operator", "operator": "clip.track_markers", "props": {"backwards": false, "sequence": false}, "icon": "TRACKING_FORWARDS_SINGLE", "text": "Track Forwards One Frame"},
        {"kind": "operator", "operator": "clip.clear_track_path", "props": {"action": "REMAINED"}, "icon": "TRACKING_CLEAR_FORWARDS", "text": "Clear Track Path After"},
        {"kind": "operator", "operator": "clip.refine_markers", "props": {"backwards": false}, "icon": "TRACKING_REFINE_FORWARDS", "text": "Refine Forwards"}
      ]
    },
    {
      "id": "solve", "side": "trailing",
      "when": "mode == 'TRACKING' and view == 'CLIP' and clip and clip.tracking.objects.active.reconstruction.is_valid",
      "rows": [
        {"kind": "label", "text": "Solve error: {:.2f} px", "prop": "clip.tracking.objects.active.reconstruction.average_error"}
      ]
    },
    {
      "id": "lock", "side": "trailing", "when": "clip and (mode == 'MASK' or view == 'CLIP')",
      "rows": [
        {"kind": "segments", "when": "lock_selection", "segments": [
          {"operator": "clip.lock_selection_toggle", "icon": "LOCKED", "text": "Lock Selection", "depress": "lock_selection"}
        ]},
        {"kind": "segments", "when": "not lock_selection", "segments": [
          {"operator": "clip.lock_selection_toggle", "icon": "UNLOCKED", "text": "Lock Selection"}
        ]},
        {"kind": "popover", "text": "Clip Display", "popover": "CLIP_PT_display", "popover_set": "popover_clip_display", "popover_height": 330}
      ]
    },
    {
      "id": "graph", "side": "trailing", "when": "clip and mode == 'TRACKING' and view == 'GRAPH'",
      "rows": [
        {"kind": "toggle", "prop": "show_graph_only_selected"},
        {"kind": "toggle", "prop": "show_graph_hidden"},
        {"kind": "toggle", "prop": "show_graph_frames", "icon": "SEQUENCE", "active": "clip.tracking.reconstruction.is_valid"},
        {"kind": "toggle", "prop": "show_graph_tracks_motion", "icon": "GRAPH"},
        {"kind": "toggle", "prop": "show_graph_tracks_error", "icon": "ANIM"}
      ]
    },
    {
      "id": "dopesheet", "side": "trailing", "when": "clip and mode == 'TRACKING' and view == 'DOPESHEET'",
      "rows": [
        {"kind": "toggle", "prop": "clip.tracking.dopesheet.show_only_selected"},
        {"kind": "toggle", "prop": "clip.tracking.dopesheet.show_hidden"},
        {"kind": "enum", "prop": "clip.tracking.dopesheet.sort_method", "show_text": true},
        {"kind": "toggle", "prop": "clip.tracking.dopesheet.use_invert_sort", "icon": "SORT_ASC",
         "icon_when": [["clip.tracking.dopesheet.use_invert_sort", "SORT_DESC"]]}
      ]
    },
    {
      "id": "display", "side": "trailing",
      "rows": [
        {"kind": "toggle_popover", "prop": "show_gizmo", "icon": "GIZMO", "popover": "CLIP_PT_gizmo_display", "popover_set": "popover_clip_gizmos", "popover_height": 160},
        {"kind": "toggle_popover", "prop": "overlay.show_overlays", "icon": "OVERLAY", "when": "mode == 'MASK' or view == 'CLIP'",
         "popover": "CLIP_PT_overlay", "popover_set": "popover_clip_overlays", "popover_height": 480}
      ]
    }
  ]
}
)JSON";

/** `CLIP_PT_proportional_edit` (the mask's: greyed while proportional editing is off). */
static const char *const k_popover_clip_proportional = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "CLIP_PT_proportional_edit", "title": "Proportional Editing", "closed": false, "hide_header": true, "data": "scene.tool_settings",
      "rows": [
        {"prop": "use_proportional_connected", "active": "use_proportional_edit_mask"},
        {"separator": true},
        {"prop": "proportional_edit_falloff", "text": "-", "expand": true, "active": "use_proportional_edit_mask"},
        {"prop": "proportional_size", "active": "use_proportional_edit_mask"}
      ]
    }
  ]
}
)JSON";

/** `CLIP_PT_display` (its one sub-panel, `CLIP_PT_clip_display`): the channels, black and white,
 * muted footage; undistorted render, the stable view, calibration; the clip's aspect. */
static const char *const k_popover_clip_display = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "CLIP_PT_clip_display", "title": "Clip Display", "closed": false, "hide_header": true, "data": "space",
      "rows": [
        {"prop": "show_red_channel", "with": ["show_green_channel", "show_blue_channel"], "labels": ["R", "G", "B"], "text": "-"},
        {"prop": "use_grayscale_preview", "text": "B/W"},
        {"prop": "use_mute_footage", "text": "Mute Footage"},
        {"separator": true},
        {"prop": "clip_user.use_render_undistorted", "text": "Render Undistorted"},
        {"prop": "show_stable", "text": "Show Stable"},
        {"prop": "use_manual_calibration", "text": "Calibration"},
        {"separator": true, "when": "clip"},
        {"prop": "clip.display_aspect", "text": "Aspect Ratio", "when": "clip"}
      ]
    }
  ]
}
)JSON";

/** `CLIP_PT_gizmo_display`. */
static const char *const k_popover_clip_gizmos = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "CLIP_PT_gizmo_display", "title": "Gizmos", "closed": false, "hide_header": true, "data": "space",
      "rows": [
        {"label": "Viewport Gizmos", "active": "show_gizmo"},
        {"separator": true},
        {"prop": "show_gizmo_navigate", "text": "Navigate", "active": "show_gizmo"}
      ]
    }
  ]
}
)JSON";

/** `CLIP_PT_overlay` and its sub-panels (Marker Display, Mask Display in Mask mode, Guides). */
static const char *const k_popover_clip_overlays = R"JSON(
{
  "root": "space",
  "sections": [
    {
      "id": "CLIP_PT_overlay_display", "title": "Marker Display", "closed": false, "data": "space",
      "rows": [
        {"prop": "show_marker_pattern", "text": "Pattern"},
        {"prop": "show_marker_search", "text": "Search"},
        {"prop": "show_track_path", "text": "Path"},
        {"prop": "path_length", "text": "Length", "active": "show_track_path"},
        {"prop": "show_disabled", "text": "Show Disabled"},
        {"prop": "show_names", "text": "Info"},
        {"prop": "show_bundles", "text": "3D Markers", "when": "mode != 'MASK'"},
        {"prop": "show_tiny_markers", "text": "Display Thin"}
      ]
    },
    {
      "id": "CLIP_PT_overlay_mask", "title": "Mask Display", "closed": false, "data": "space", "when": "mode == 'MASK' and mask",
      "rows": [
        {"prop": "mask_display_type", "text": "Spline", "leading": "show_mask_spline"},
        {"prop": "mask_overlay_mode", "text": "Overlay", "leading": "show_mask_overlay"},
        {"prop": "blend_factor", "text": "Blending Factor", "active": "show_mask_overlay and mask_overlay_mode == 'COMBINED'"}
      ]
    },
    {
      "id": "CLIP_PT_overlay_guides", "title": "Guides", "closed": false, "data": "space",
      "rows": [
        {"prop": "show_grid", "text": "Distortion Grid"},
        {"prop": "overlay.show_cursor", "text": "Cursor"},
        {"prop": "show_annotation", "text": "Annotations"}
      ]
    }
  ]
}
)JSON";

StringRef header_set_builtin(StringRef name)
{
  if (name == "header_clip_editor") {
    return k_header_clip;
  }
  if (name == "popover_clip_proportional") {
    return k_popover_clip_proportional;
  }
  if (name == "popover_clip_display") {
    return k_popover_clip_display;
  }
  if (name == "popover_clip_gizmos") {
    return k_popover_clip_gizmos;
  }
  if (name == "popover_clip_overlays") {
    return k_popover_clip_overlays;
  }
  if (name == "header_image_editor") {
    return k_header_image;
  }
  if (name == "header_dopesheet_editor") {
    return k_header_dopesheet;
  }
  if (name == "header_graph_editor") {
    return k_header_graph;
  }
  if (name == "header_nla_editor") {
    return k_header_nla;
  }
  if (name == "header_text_editor") {
    return k_header_text;
  }
  if (name == "header_console") {
    return k_header_console;
  }
  if (name == "header_info") {
    return k_header_info;
  }
  if (name == "header_file_browser") {
    return k_header_file_browser;
  }
  if (name == "header_spreadsheet") {
    return k_header_spreadsheet;
  }
  if (name == "popover_anim_snapping") {
    return k_popover_anim_snapping;
  }
  if (name == "popover_driver_snapping") {
    return k_popover_driver_snapping;
  }
  if (name == "popover_action_proportional") {
    return k_popover_action_proportional;
  }
  if (name == "popover_fcurve_proportional") {
    return k_popover_fcurve_proportional;
  }
  if (name == "popover_image_snapping") {
    return k_popover_image_snapping;
  }
  if (name == "popover_image_proportional") {
    return k_popover_image_proportional;
  }
  if (name == "popover_image_gizmos") {
    return k_popover_image_gizmos;
  }
  if (name == "popover_image_overlays") {
    return k_popover_image_overlays;
  }
  const StringRef tool_tab2 = tooltab2_set_builtin(name);
  if (!tool_tab2.is_empty()) {
    return tool_tab2;
  }
  const StringRef tool_tab = tooltab_set_builtin(name);
  if (!tool_tab.is_empty()) {
    return tool_tab;
  }
  const StringRef more = props_more_set_builtin(name);
  if (!more.is_empty()) {
    return more;
  }
  const StringRef drafts = props_drafts_set_builtin(name);
  if (!drafts.is_empty()) {
    return drafts;
  }
  const StringRef strip = strip_set_builtin(name);
  return strip.is_empty() ? data_set_builtin(name) : strip;
}

}  // namespace blender::ed::sharit
