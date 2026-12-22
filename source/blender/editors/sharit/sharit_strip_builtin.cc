/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The Video Sequencer's Strip and Strip Modifiers Properties tabs (`properties_strip.py`,
 * `properties_strip_modifier.py` and the strip modifiers' C panels, Blender 5.3), generated from
 * `tools/sharit/strip_drafts` by `tools/sharit/gen_strip_builtin.py`: edit the drafts, not this
 * file.
 */

#include "sharit_panel_desc.hh"

namespace blender::ed::sharit {

static const char *const k_properties_strip = R"JSON(
{
  "root": "workspace",
  "needs": "workspace.sequencer_scene.sequence_editor.active_strip",
  "sections": [
    {
      "id": "STRIP_PT_strip",
      "title": "",
      "hide_header": true,
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "rows": [
        {"prop": "name", "text": "-"},
        {"prop": "color_tag", "text": "-"},
        {"prop": "mute", "text": "-", "toggle": true}
      ]
    },
    {
      "id": "STRIP_PT_effect",
      "title": "Effect Strip",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type in {'ADD', 'SUBTRACT', 'ALPHA_OVER', 'ALPHA_UNDER', 'CROSS', 'GAMMA_CROSS', 'COMPOSITOR', 'MULTIPLY', 'WIPE', 'GLOW', 'COLOR', 'SPEED', 'MULTICAM', 'GAUSSIAN_BLUR', 'TEXT', 'COLORMIX'}",
      "header_preset": {"subdir": "sequencer/text_style", "menu": "STRIP_PT_effect_text_style_presets", "add": "sequencer.text_strip_style_preset_add", "when": "type == 'TEXT'"},
      "rows": [
        {"id_picker": "node_group", "new": "node.new_compositor_sequencer_node_group", "when": "type == 'COMPOSITOR'", "active": "not mute"},
        {"prop": "input_1", "when": "input_count > 0", "active": "not mute"},
        {"operator": "sequencer.swap_inputs", "text": "-", "icon": "SORT_ASC", "when": "input_count > 1 and type not in {'CROSS', 'GAMMA_CROSS', 'WIPE', 'COMPOSITOR'}", "active": "not mute"},
        {"prop": "input_2", "when": "input_count > 1", "active": "not mute"},
        {"operator": "sequencer.swap_inputs", "text": "-", "icon": "SORT_DESC", "when": "input_count > 1 and type not in {'CROSS', 'GAMMA_CROSS', 'WIPE', 'COMPOSITOR'}", "active": "not mute"},
        {"prop": "color", "text": "-", "wheel": true, "cubic": true, "when": "type == 'COLOR'", "active": "not mute"},
        {"prop": "transition_type", "when": "type == 'WIPE'", "active": "not mute"},
        {"prop": "direction", "expand": true, "when": "type == 'WIPE'", "active": "not mute"},
        {"prop": "blur_width", "slider": true, "when": "type == 'WIPE'", "active": "not mute"},
        {"prop": "angle", "when": "type == 'WIPE' and transition_type in {'SINGLE', 'DOUBLE'}", "active": "not mute"},
        {"prop": "threshold", "slider": true, "when": "type == 'GLOW'", "active": "not mute"},
        {"prop": "clamp", "slider": true, "when": "type == 'GLOW'", "active": "not mute"},
        {"prop": "boost_factor", "when": "type == 'GLOW'", "active": "not mute"},
        {"prop": "blur_radius", "when": "type == 'GLOW'", "active": "not mute"},
        {"prop": "quality", "slider": true, "when": "type == 'GLOW'", "active": "not mute"},
        {"prop": "use_only_boost", "when": "type == 'GLOW'", "active": "not mute"},
        {"prop": "speed_control", "when": "type == 'SPEED'", "active": "not mute"},
        {"prop": "speed_factor", "text": "-", "when": "type == 'SPEED' and speed_control == 'MULTIPLY'", "active": "not mute"},
        {"prop": "speed_length", "text": "-", "when": "type == 'SPEED' and speed_control == 'LENGTH'", "active": "not mute"},
        {"prop": "speed_frame_number", "text": "-", "when": "type == 'SPEED' and speed_control == 'FRAME_NUMBER'", "active": "not mute"},
        {"prop": "use_frame_interpolate", "heading": "Interpolation", "text": "-", "when": "type == 'SPEED'", "active": "not mute"},
        {"prop": "multicam_source", "text": "Source Channel", "when": "type == 'MULTICAM'", "active": "not mute"},
        {"label": "Cut To", "when": "type == 'MULTICAM' and channel > 2"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "1", "props": {"camera": 1}, "when": "channel > 1", "enabled": "multicam_source != 1"}, {"operator": "sequencer.split_multicam", "text": "2", "props": {"camera": 2}, "when": "channel > 2", "enabled": "multicam_source != 2"}, {"operator": "sequencer.split_multicam", "text": "3", "props": {"camera": 3}, "when": "channel > 3", "enabled": "multicam_source != 3"}, {"operator": "sequencer.split_multicam", "text": "4", "props": {"camera": 4}, "when": "channel > 4", "enabled": "multicam_source != 4"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 1)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "5", "props": {"camera": 5}, "when": "channel > 5", "enabled": "multicam_source != 5"}, {"operator": "sequencer.split_multicam", "text": "6", "props": {"camera": 6}, "when": "channel > 6", "enabled": "multicam_source != 6"}, {"operator": "sequencer.split_multicam", "text": "7", "props": {"camera": 7}, "when": "channel > 7", "enabled": "multicam_source != 7"}, {"operator": "sequencer.split_multicam", "text": "8", "props": {"camera": 8}, "when": "channel > 8", "enabled": "multicam_source != 8"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 5)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "9", "props": {"camera": 9}, "when": "channel > 9", "enabled": "multicam_source != 9"}, {"operator": "sequencer.split_multicam", "text": "10", "props": {"camera": 10}, "when": "channel > 10", "enabled": "multicam_source != 10"}, {"operator": "sequencer.split_multicam", "text": "11", "props": {"camera": 11}, "when": "channel > 11", "enabled": "multicam_source != 11"}, {"operator": "sequencer.split_multicam", "text": "12", "props": {"camera": 12}, "when": "channel > 12", "enabled": "multicam_source != 12"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 9)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "13", "props": {"camera": 13}, "when": "channel > 13", "enabled": "multicam_source != 13"}, {"operator": "sequencer.split_multicam", "text": "14", "props": {"camera": 14}, "when": "channel > 14", "enabled": "multicam_source != 14"}, {"operator": "sequencer.split_multicam", "text": "15", "props": {"camera": 15}, "when": "channel > 15", "enabled": "multicam_source != 15"}, {"operator": "sequencer.split_multicam", "text": "16", "props": {"camera": 16}, "when": "channel > 16", "enabled": "multicam_source != 16"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 13)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "17", "props": {"camera": 17}, "when": "channel > 17", "enabled": "multicam_source != 17"}, {"operator": "sequencer.split_multicam", "text": "18", "props": {"camera": 18}, "when": "channel > 18", "enabled": "multicam_source != 18"}, {"operator": "sequencer.split_multicam", "text": "19", "props": {"camera": 19}, "when": "channel > 19", "enabled": "multicam_source != 19"}, {"operator": "sequencer.split_multicam", "text": "20", "props": {"camera": 20}, "when": "channel > 20", "enabled": "multicam_source != 20"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 17)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "21", "props": {"camera": 21}, "when": "channel > 21", "enabled": "multicam_source != 21"}, {"operator": "sequencer.split_multicam", "text": "22", "props": {"camera": 22}, "when": "channel > 22", "enabled": "multicam_source != 22"}, {"operator": "sequencer.split_multicam", "text": "23", "props": {"camera": 23}, "when": "channel > 23", "enabled": "multicam_source != 23"}, {"operator": "sequencer.split_multicam", "text": "24", "props": {"camera": 24}, "when": "channel > 24", "enabled": "multicam_source != 24"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 21)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "25", "props": {"camera": 25}, "when": "channel > 25", "enabled": "multicam_source != 25"}, {"operator": "sequencer.split_multicam", "text": "26", "props": {"camera": 26}, "when": "channel > 26", "enabled": "multicam_source != 26"}, {"operator": "sequencer.split_multicam", "text": "27", "props": {"camera": 27}, "when": "channel > 27", "enabled": "multicam_source != 27"}, {"operator": "sequencer.split_multicam", "text": "28", "props": {"camera": 28}, "when": "channel > 28", "enabled": "multicam_source != 28"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 25)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "29", "props": {"camera": 29}, "when": "channel > 29", "enabled": "multicam_source != 29"}, {"operator": "sequencer.split_multicam", "text": "30", "props": {"camera": 30}, "when": "channel > 30", "enabled": "multicam_source != 30"}, {"operator": "sequencer.split_multicam", "text": "31", "props": {"camera": 31}, "when": "channel > 31", "enabled": "multicam_source != 31"}, {"operator": "sequencer.split_multicam", "text": "32", "props": {"camera": 32}, "when": "channel > 32", "enabled": "multicam_source != 32"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 29)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "33", "props": {"camera": 33}, "when": "channel > 33", "enabled": "multicam_source != 33"}, {"operator": "sequencer.split_multicam", "text": "34", "props": {"camera": 34}, "when": "channel > 34", "enabled": "multicam_source != 34"}, {"operator": "sequencer.split_multicam", "text": "35", "props": {"camera": 35}, "when": "channel > 35", "enabled": "multicam_source != 35"}, {"operator": "sequencer.split_multicam", "text": "36", "props": {"camera": 36}, "when": "channel > 36", "enabled": "multicam_source != 36"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 33)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "37", "props": {"camera": 37}, "when": "channel > 37", "enabled": "multicam_source != 37"}, {"operator": "sequencer.split_multicam", "text": "38", "props": {"camera": 38}, "when": "channel > 38", "enabled": "multicam_source != 38"}, {"operator": "sequencer.split_multicam", "text": "39", "props": {"camera": 39}, "when": "channel > 39", "enabled": "multicam_source != 39"}, {"operator": "sequencer.split_multicam", "text": "40", "props": {"camera": 40}, "when": "channel > 40", "enabled": "multicam_source != 40"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 37)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "41", "props": {"camera": 41}, "when": "channel > 41", "enabled": "multicam_source != 41"}, {"operator": "sequencer.split_multicam", "text": "42", "props": {"camera": 42}, "when": "channel > 42", "enabled": "multicam_source != 42"}, {"operator": "sequencer.split_multicam", "text": "43", "props": {"camera": 43}, "when": "channel > 43", "enabled": "multicam_source != 43"}, {"operator": "sequencer.split_multicam", "text": "44", "props": {"camera": 44}, "when": "channel > 44", "enabled": "multicam_source != 44"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 41)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "45", "props": {"camera": 45}, "when": "channel > 45", "enabled": "multicam_source != 45"}, {"operator": "sequencer.split_multicam", "text": "46", "props": {"camera": 46}, "when": "channel > 46", "enabled": "multicam_source != 46"}, {"operator": "sequencer.split_multicam", "text": "47", "props": {"camera": 47}, "when": "channel > 47", "enabled": "multicam_source != 47"}, {"operator": "sequencer.split_multicam", "text": "48", "props": {"camera": 48}, "when": "channel > 48", "enabled": "multicam_source != 48"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 45)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "49", "props": {"camera": 49}, "when": "channel > 49", "enabled": "multicam_source != 49"}, {"operator": "sequencer.split_multicam", "text": "50", "props": {"camera": 50}, "when": "channel > 50", "enabled": "multicam_source != 50"}, {"operator": "sequencer.split_multicam", "text": "51", "props": {"camera": 51}, "when": "channel > 51", "enabled": "multicam_source != 51"}, {"operator": "sequencer.split_multicam", "text": "52", "props": {"camera": 52}, "when": "channel > 52", "enabled": "multicam_source != 52"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 49)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "53", "props": {"camera": 53}, "when": "channel > 53", "enabled": "multicam_source != 53"}, {"operator": "sequencer.split_multicam", "text": "54", "props": {"camera": 54}, "when": "channel > 54", "enabled": "multicam_source != 54"}, {"operator": "sequencer.split_multicam", "text": "55", "props": {"camera": 55}, "when": "channel > 55", "enabled": "multicam_source != 55"}, {"operator": "sequencer.split_multicam", "text": "56", "props": {"camera": 56}, "when": "channel > 56", "enabled": "multicam_source != 56"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 53)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "57", "props": {"camera": 57}, "when": "channel > 57", "enabled": "multicam_source != 57"}, {"operator": "sequencer.split_multicam", "text": "58", "props": {"camera": 58}, "when": "channel > 58", "enabled": "multicam_source != 58"}, {"operator": "sequencer.split_multicam", "text": "59", "props": {"camera": 59}, "when": "channel > 59", "enabled": "multicam_source != 59"}, {"operator": "sequencer.split_multicam", "text": "60", "props": {"camera": 60}, "when": "channel > 60", "enabled": "multicam_source != 60"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 57)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "61", "props": {"camera": 61}, "when": "channel > 61", "enabled": "multicam_source != 61"}, {"operator": "sequencer.split_multicam", "text": "62", "props": {"camera": 62}, "when": "channel > 62", "enabled": "multicam_source != 62"}, {"operator": "sequencer.split_multicam", "text": "63", "props": {"camera": 63}, "when": "channel > 63", "enabled": "multicam_source != 63"}, {"operator": "sequencer.split_multicam", "text": "64", "props": {"camera": 64}, "when": "channel > 64", "enabled": "multicam_source != 64"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 61)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "65", "props": {"camera": 65}, "when": "channel > 65", "enabled": "multicam_source != 65"}, {"operator": "sequencer.split_multicam", "text": "66", "props": {"camera": 66}, "when": "channel > 66", "enabled": "multicam_source != 66"}, {"operator": "sequencer.split_multicam", "text": "67", "props": {"camera": 67}, "when": "channel > 67", "enabled": "multicam_source != 67"}, {"operator": "sequencer.split_multicam", "text": "68", "props": {"camera": 68}, "when": "channel > 68", "enabled": "multicam_source != 68"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 65)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "69", "props": {"camera": 69}, "when": "channel > 69", "enabled": "multicam_source != 69"}, {"operator": "sequencer.split_multicam", "text": "70", "props": {"camera": 70}, "when": "channel > 70", "enabled": "multicam_source != 70"}, {"operator": "sequencer.split_multicam", "text": "71", "props": {"camera": 71}, "when": "channel > 71", "enabled": "multicam_source != 71"}, {"operator": "sequencer.split_multicam", "text": "72", "props": {"camera": 72}, "when": "channel > 72", "enabled": "multicam_source != 72"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 69)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "73", "props": {"camera": 73}, "when": "channel > 73", "enabled": "multicam_source != 73"}, {"operator": "sequencer.split_multicam", "text": "74", "props": {"camera": 74}, "when": "channel > 74", "enabled": "multicam_source != 74"}, {"operator": "sequencer.split_multicam", "text": "75", "props": {"camera": 75}, "when": "channel > 75", "enabled": "multicam_source != 75"}, {"operator": "sequencer.split_multicam", "text": "76", "props": {"camera": 76}, "when": "channel > 76", "enabled": "multicam_source != 76"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 73)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "77", "props": {"camera": 77}, "when": "channel > 77", "enabled": "multicam_source != 77"}, {"operator": "sequencer.split_multicam", "text": "78", "props": {"camera": 78}, "when": "channel > 78", "enabled": "multicam_source != 78"}, {"operator": "sequencer.split_multicam", "text": "79", "props": {"camera": 79}, "when": "channel > 79", "enabled": "multicam_source != 79"}, {"operator": "sequencer.split_multicam", "text": "80", "props": {"camera": 80}, "when": "channel > 80", "enabled": "multicam_source != 80"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 77)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "81", "props": {"camera": 81}, "when": "channel > 81", "enabled": "multicam_source != 81"}, {"operator": "sequencer.split_multicam", "text": "82", "props": {"camera": 82}, "when": "channel > 82", "enabled": "multicam_source != 82"}, {"operator": "sequencer.split_multicam", "text": "83", "props": {"camera": 83}, "when": "channel > 83", "enabled": "multicam_source != 83"}, {"operator": "sequencer.split_multicam", "text": "84", "props": {"camera": 84}, "when": "channel > 84", "enabled": "multicam_source != 84"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 81)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "85", "props": {"camera": 85}, "when": "channel > 85", "enabled": "multicam_source != 85"}, {"operator": "sequencer.split_multicam", "text": "86", "props": {"camera": 86}, "when": "channel > 86", "enabled": "multicam_source != 86"}, {"operator": "sequencer.split_multicam", "text": "87", "props": {"camera": 87}, "when": "channel > 87", "enabled": "multicam_source != 87"}, {"operator": "sequencer.split_multicam", "text": "88", "props": {"camera": 88}, "when": "channel > 88", "enabled": "multicam_source != 88"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 85)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "89", "props": {"camera": 89}, "when": "channel > 89", "enabled": "multicam_source != 89"}, {"operator": "sequencer.split_multicam", "text": "90", "props": {"camera": 90}, "when": "channel > 90", "enabled": "multicam_source != 90"}, {"operator": "sequencer.split_multicam", "text": "91", "props": {"camera": 91}, "when": "channel > 91", "enabled": "multicam_source != 91"}, {"operator": "sequencer.split_multicam", "text": "92", "props": {"camera": 92}, "when": "channel > 92", "enabled": "multicam_source != 92"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 89)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "93", "props": {"camera": 93}, "when": "channel > 93", "enabled": "multicam_source != 93"}, {"operator": "sequencer.split_multicam", "text": "94", "props": {"camera": 94}, "when": "channel > 94", "enabled": "multicam_source != 94"}, {"operator": "sequencer.split_multicam", "text": "95", "props": {"camera": 95}, "when": "channel > 95", "enabled": "multicam_source != 95"}, {"operator": "sequencer.split_multicam", "text": "96", "props": {"camera": 96}, "when": "channel > 96", "enabled": "multicam_source != 96"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 93)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "97", "props": {"camera": 97}, "when": "channel > 97", "enabled": "multicam_source != 97"}, {"operator": "sequencer.split_multicam", "text": "98", "props": {"camera": 98}, "when": "channel > 98", "enabled": "multicam_source != 98"}, {"operator": "sequencer.split_multicam", "text": "99", "props": {"camera": 99}, "when": "channel > 99", "enabled": "multicam_source != 99"}, {"operator": "sequencer.split_multicam", "text": "100", "props": {"camera": 100}, "when": "channel > 100", "enabled": "multicam_source != 100"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 97)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "101", "props": {"camera": 101}, "when": "channel > 101", "enabled": "multicam_source != 101"}, {"operator": "sequencer.split_multicam", "text": "102", "props": {"camera": 102}, "when": "channel > 102", "enabled": "multicam_source != 102"}, {"operator": "sequencer.split_multicam", "text": "103", "props": {"camera": 103}, "when": "channel > 103", "enabled": "multicam_source != 103"}, {"operator": "sequencer.split_multicam", "text": "104", "props": {"camera": 104}, "when": "channel > 104", "enabled": "multicam_source != 104"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 101)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "105", "props": {"camera": 105}, "when": "channel > 105", "enabled": "multicam_source != 105"}, {"operator": "sequencer.split_multicam", "text": "106", "props": {"camera": 106}, "when": "channel > 106", "enabled": "multicam_source != 106"}, {"operator": "sequencer.split_multicam", "text": "107", "props": {"camera": 107}, "when": "channel > 107", "enabled": "multicam_source != 107"}, {"operator": "sequencer.split_multicam", "text": "108", "props": {"camera": 108}, "when": "channel > 108", "enabled": "multicam_source != 108"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 105)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "109", "props": {"camera": 109}, "when": "channel > 109", "enabled": "multicam_source != 109"}, {"operator": "sequencer.split_multicam", "text": "110", "props": {"camera": 110}, "when": "channel > 110", "enabled": "multicam_source != 110"}, {"operator": "sequencer.split_multicam", "text": "111", "props": {"camera": 111}, "when": "channel > 111", "enabled": "multicam_source != 111"}, {"operator": "sequencer.split_multicam", "text": "112", "props": {"camera": 112}, "when": "channel > 112", "enabled": "multicam_source != 112"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 109)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "113", "props": {"camera": 113}, "when": "channel > 113", "enabled": "multicam_source != 113"}, {"operator": "sequencer.split_multicam", "text": "114", "props": {"camera": 114}, "when": "channel > 114", "enabled": "multicam_source != 114"}, {"operator": "sequencer.split_multicam", "text": "115", "props": {"camera": 115}, "when": "channel > 115", "enabled": "multicam_source != 115"}, {"operator": "sequencer.split_multicam", "text": "116", "props": {"camera": 116}, "when": "channel > 116", "enabled": "multicam_source != 116"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 113)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "117", "props": {"camera": 117}, "when": "channel > 117", "enabled": "multicam_source != 117"}, {"operator": "sequencer.split_multicam", "text": "118", "props": {"camera": 118}, "when": "channel > 118", "enabled": "multicam_source != 118"}, {"operator": "sequencer.split_multicam", "text": "119", "props": {"camera": 119}, "when": "channel > 119", "enabled": "multicam_source != 119"}, {"operator": "sequencer.split_multicam", "text": "120", "props": {"camera": 120}, "when": "channel > 120", "enabled": "multicam_source != 120"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 117)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "121", "props": {"camera": 121}, "when": "channel > 121", "enabled": "multicam_source != 121"}, {"operator": "sequencer.split_multicam", "text": "122", "props": {"camera": 122}, "when": "channel > 122", "enabled": "multicam_source != 122"}, {"operator": "sequencer.split_multicam", "text": "123", "props": {"camera": 123}, "when": "channel > 123", "enabled": "multicam_source != 123"}, {"operator": "sequencer.split_multicam", "text": "124", "props": {"camera": 124}, "when": "channel > 124", "enabled": "multicam_source != 124"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 121)", "active": "not mute"},
        {"buttons": [{"operator": "sequencer.split_multicam", "text": "125", "props": {"camera": 125}, "when": "channel > 125", "enabled": "multicam_source != 125"}, {"operator": "sequencer.split_multicam", "text": "126", "props": {"camera": 126}, "when": "channel > 126", "enabled": "multicam_source != 126"}, {"operator": "sequencer.split_multicam", "text": "127", "props": {"camera": 127}, "when": "channel > 127", "enabled": "multicam_source != 127"}], "columns": 4, "when": "type == 'MULTICAM' and (channel > 2 and channel > 125)", "active": "not mute"},
        {"label": "Two or more channels are needed below this strip", "icon": "STATUS_INFO", "when": "type == 'MULTICAM' and channel <= 2"},
        {"prop": "text", "text": "-", "when": "type == 'TEXT'", "active": "not mute"},
        {"prop": "wrap_width", "when": "type == 'TEXT'", "active": "not mute"},
        {"prop": "use_default_fade", "text": "Default Fade", "when": "type in {'CROSS', 'GAMMA_CROSS', 'WIPE', 'ALPHA_OVER', 'ALPHA_UNDER', 'COMPOSITOR'}", "active": "not mute"},
        {"prop": "effect_fader", "text": "Effect Fader", "when": "type in {'CROSS', 'GAMMA_CROSS', 'WIPE', 'ALPHA_OVER', 'ALPHA_UNDER', 'COMPOSITOR'} and not use_default_fade", "active": "not mute"},
        {"prop": "size_x", "when": "type == 'GAUSSIAN_BLUR'", "active": "not mute"},
        {"prop": "size_y", "text": "Y", "when": "type == 'GAUSSIAN_BLUR'", "active": "not mute"},
        {"prop": "blend_effect", "text": "Blend Mode", "when": "type == 'COLORMIX'", "active": "not mute"},
        {"prop": "factor", "slider": true, "when": "type == 'COLORMIX'", "active": "not mute"},
        {"auto": "compositor_inputs", "when": "type == 'COMPOSITOR'", "active": "not mute"}
      ],
      "children": [
        {
          "id": "STRIP_PT_effect_text_style",
          "title": "Style",
          "when": "type == 'TEXT'",
          "rows": [
            {"id_picker": "font", "open": "font.open", "unlink": "font.unlink"},
            {"prop": "use_bold", "with": ["use_italic"], "labels": ["-", "-"], "icons": ["BOLD", "ITALIC"]},
            {"prop": "font_size"},
            {"prop": "abs_space_line", "text": "Line Spacing", "when": "use_absolute_line_spacing", "trailing": [{"prop": "use_absolute_line_spacing", "icon_on": "FIXED_SIZE", "icon_off": "FIXED_SIZE", "name": "Absolute Line Spacing"}]},
            {"prop": "space_line", "when": "not use_absolute_line_spacing", "trailing": [{"prop": "use_absolute_line_spacing", "icon_on": "FIXED_SIZE", "icon_off": "FIXED_SIZE", "name": "Absolute Line Spacing"}]},
            {"prop": "color"}
          ],
          "children": [
            {
              "id": "STRIP_PT_effect_text_outline",
              "title": "Outline",
              "when": "type == 'TEXT'",
              "closed": true,
              "header_prop": "use_outline",
              "rows": [
                {"prop": "outline_color", "text": "Color", "active": "use_outline and not mute"},
                {"prop": "outline_width", "text": "Width", "active": "use_outline and not mute"}
              ]
            },
            {
              "id": "STRIP_PT_effect_text_shadow",
              "title": "Shadow",
              "when": "type == 'TEXT'",
              "closed": true,
              "header_prop": "use_shadow",
              "rows": [
                {"prop": "shadow_color", "text": "Color", "active": "use_shadow and not mute"},
                {"prop": "shadow_angle", "text": "Angle", "active": "use_shadow and not mute"},
                {"prop": "shadow_offset", "text": "Offset", "active": "use_shadow and not mute"},
                {"prop": "shadow_blur", "text": "Blur", "active": "use_shadow and not mute"}
              ]
            },
            {
              "id": "STRIP_PT_effect_text_box",
              "title": "Box",
              "when": "type == 'TEXT'",
              "closed": true,
              "header_prop": "use_box",
              "rows": [
                {"prop": "box_color", "text": "Color", "active": "use_box and not mute"},
                {"prop": "box_margin", "text": "Margin", "active": "use_box and not mute"},
                {"prop": "box_roundness", "text": "Roundness", "active": "use_box and not mute"}
              ]
            }
          ]
        },
        {
          "id": "STRIP_PT_effect_text_layout",
          "title": "Layout",
          "when": "type == 'TEXT'",
          "rows": [
            {"prop": "location"},
            {"prop": "alignment_x", "text": "Alignment X"},
            {"prop": "anchor_x"},
            {"prop": "anchor_y", "text": "Y"}
          ]
        }
      ]
    },
    {
      "id": "STRIP_PT_scene",
      "title": "Scene",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type == 'SCENE'",
      "rows": [
        {"id_picker": "scene", "new": "scene.new_sequencer", "active": "not mute"}
      ],
      "children": [
        {
          "id": "STRIP_PT_scene_view_layer",
          "title": "",
          "hide_header": true,
          "data": "workspace.sequencer_scene.sequence_editor.active_strip.scene",
          "rows": [
            {"prop": "workspace.sequencer_scene.sequence_editor.active_strip.view_layer", "search": "view_layers", "enabled": "workspace.sequencer_scene.sequence_editor.active_strip.scene_input == 'CAMERA'", "active": "not workspace.sequencer_scene.sequence_editor.active_strip.mute"}
          ]
        },
        {
          "id": "STRIP_PT_scene_input",
          "title": "",
          "hide_header": true,
          "data": "workspace.sequencer_scene.sequence_editor.active_strip",
          "rows": [
            {"prop": "scene_input", "active": "not mute"},
            {"id_picker": "scene_camera", "text": "Camera", "when": "scene_input == 'CAMERA'", "active": "not mute"},
            {"prop": "use_annotations", "heading": "Show", "text": "Annotations", "when": "scene_input == 'CAMERA'", "active": "not mute"}
          ]
        },
        {
          "id": "STRIP_PT_scene_film",
          "title": "",
          "hide_header": true,
          "data": "workspace.sequencer_scene.sequence_editor.active_strip.scene",
          "when": "workspace.sequencer_scene.sequence_editor.active_strip.scene_input == 'CAMERA'",
          "rows": [
            {"prop": "render.film_transparent", "active": "not workspace.sequencer_scene.sequence_editor.active_strip.mute"}
          ]
        }
      ]
    },
    {
      "id": "STRIP_PT_scene_sound",
      "title": "Sound",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type == 'SCENE'",
      "rows": [
        {"prop": "volume", "text": "Strip Volume", "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_mask",
      "title": "Mask",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type == 'MASK'",
      "rows": [
        {"id_picker": "mask", "active": "not mute"},
        {"value_label": "'{:d}-{:d} ({:d})'.format(D.mask.frame_start, D.mask.frame_end, D.mask.frame_end - D.mask.frame_start + 1)", "text": "Original frame range", "from": "properties_strip.py:738", "when": "mask", "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_movie_clip",
      "title": "Movie Clip",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type == 'MOVIECLIP'",
      "rows": [
        {"id_picker": "clip", "active": "not mute"},
        {"prop": "stabilize2d", "heading": "Use", "text": "2D Stabilized Clip", "active": "not mute"},
        {"prop": "undistort", "text": "Undistorted Clip", "active": "not mute"},
        {"value_label": "'{:d}-{:d} ({:d})'.format(D.clip.frame_start, D.clip.frame_start + D.clip.frame_duration, D.clip.frame_duration + 1)", "text": "Original frame range", "from": "properties_strip.py:636", "when": "clip", "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_adjust_comp",
      "title": "Compositing",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type != 'SOUND'",
      "rows": [
        {"prop": "blend_type", "text": "Blend", "active": "not mute"},
        {"prop": "blend_alpha", "text": "Opacity", "slider": true, "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_adjust_transform",
      "title": "Transform",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type != 'SOUND'",
      "rows": [
        {"prop": "transform.filter", "active": "not mute"},
        {"prop": "transform.offset_x", "text": "Position X", "active": "not mute"},
        {"prop": "transform.offset_y", "text": "Y", "active": "not mute"},
        {"prop": "width", "when": "type == 'COLOR'", "active": "not mute"},
        {"prop": "height", "when": "type == 'COLOR'", "active": "not mute"},
        {"prop": "transform.scale_x", "active": "not mute"},
        {"prop": "transform.scale_y", "text": "Y", "active": "not mute"},
        {"prop": "transform.rotation", "active": "not mute"},
        {"prop": "transform.origin", "active": "not mute"},
        {"prop": "use_flip_x", "heading": "Mirror", "text": "X", "toggle": true, "active": "not mute"},
        {"prop": "use_flip_y", "text": "Y", "toggle": true, "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_adjust_crop",
      "title": "Crop",
      "closed": true,
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type != 'SOUND'",
      "rows": [
        {"prop": "crop.min_x", "active": "not mute"},
        {"prop": "crop.max_x", "active": "not mute"},
        {"prop": "crop.max_y", "active": "not mute"},
        {"prop": "crop.min_y", "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_adjust_video",
      "title": "Video",
      "closed": true,
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type in {'MOVIE', 'IMAGE', 'SCENE', 'MOVIECLIP', 'MASK', 'META'}",
      "rows": [
        {"prop": "strobe", "active": "not mute"},
        {"prop": "use_reverse_frames", "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_adjust_color",
      "title": "Color",
      "closed": true,
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type in {'MOVIE', 'IMAGE', 'SCENE', 'MOVIECLIP', 'MASK', 'META', 'ADD', 'SUBTRACT', 'ALPHA_OVER', 'ALPHA_UNDER', 'CROSS', 'GAMMA_CROSS', 'MULTIPLY', 'COMPOSITOR', 'WIPE', 'GLOW', 'COLOR', 'MULTICAM', 'SPEED', 'ADJUSTMENT', 'COLORMIX'}",
      "rows": [
        {"prop": "color_saturation", "active": "not mute"},
        {"prop": "color_multiply", "text": "Multiply", "active": "not mute"},
        {"prop": "multiply_alpha", "active": "not mute"},
        {"prop": "use_float", "text": "Convert to Float", "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_adjust_sound",
      "title": "Sound",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type in {'SOUND', 'META'}",
      "rows": [
        {"prop": "volume", "when": "sound or type == 'META'", "active": "not mute"},
        {"prop": "sound.use_mono", "when": "sound", "active": "not mute"},
        {"prop": "pan", "when": "sound", "enabled": "sound.use_mono and workspace.sequencer_scene.render.ffmpeg.audio_channels != 'MONO'", "active": "not mute"},
        {"value_label": "'{:.2f}\u00b0'.format(D.pan * 90.0)", "text": "Pan Angle", "from": "properties_strip.py:958", "enabled": "sound.use_mono and workspace.sequencer_scene.render.ffmpeg.audio_channels != 'MONO'", "when": "sound and workspace.sequencer_scene.render.ffmpeg.audio_channels not in {'MONO', 'STEREO'}", "active": "not mute"},
        {"prop": "pitch_correction", "when": "sound", "active": "not mute"},
        {"prop": "show_waveform", "when": "sound", "active": "not mute"}
      ]
    },
    {
      "id": "STRIP_PT_time",
      "title": "Time",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "header_prop": "lock",
      "rows": [
        {"prop": "channel", "active": "not mute", "enabled": "not lock"},
        {"prop": "left_handle", "active": "not mute", "enabled": "not lock"},
        {"prop": "duration", "active": "not mute", "enabled": "not lock"},
        {"prop": "right_handle", "text": "Right Handle", "active": "not mute", "enabled": "not lock"},
        {"prop": "content_start", "when": "type not in {'ADD', 'SUBTRACT', 'ALPHA_OVER', 'ALPHA_UNDER', 'CROSS', 'GAMMA_CROSS', 'COMPOSITOR', 'MULTIPLY', 'WIPE', 'GLOW', 'COLOR', 'SPEED', 'MULTICAM', 'GAUSSIAN_BLUR', 'TEXT', 'COLORMIX', 'ADJUSTMENT'}", "active": "not mute", "enabled": "not lock"},
        {"prop": "content_duration", "text": "Duration", "when": "type not in {'ADD', 'SUBTRACT', 'ALPHA_OVER', 'ALPHA_UNDER', 'CROSS', 'GAMMA_CROSS', 'COMPOSITOR', 'MULTIPLY', 'WIPE', 'GLOW', 'COLOR', 'SPEED', 'MULTICAM', 'GAUSSIAN_BLUR', 'TEXT', 'COLORMIX', 'ADJUSTMENT'}", "active": "not mute", "enabled": "not lock"},
        {"prop": "content_end", "text": "End", "when": "type not in {'ADD', 'SUBTRACT', 'ALPHA_OVER', 'ALPHA_UNDER', 'CROSS', 'GAMMA_CROSS', 'COMPOSITOR', 'MULTIPLY', 'WIPE', 'GLOW', 'COLOR', 'SPEED', 'MULTICAM', 'GAUSSIAN_BLUR', 'TEXT', 'COLORMIX', 'ADJUSTMENT'}", "active": "not mute", "enabled": "not lock"},
        {"prop": "content_trim_start", "when": "type not in {'ADD', 'SUBTRACT', 'ALPHA_OVER', 'ALPHA_UNDER', 'CROSS', 'GAMMA_CROSS', 'COMPOSITOR', 'MULTIPLY', 'WIPE', 'GLOW', 'COLOR', 'SPEED', 'MULTICAM', 'GAUSSIAN_BLUR', 'TEXT', 'COLORMIX', 'ADJUSTMENT'}", "active": "not mute", "enabled": "not lock"},
        {"prop": "content_trim_end", "text": "End", "when": "type not in {'ADD', 'SUBTRACT', 'ALPHA_OVER', 'ALPHA_UNDER', 'CROSS', 'GAMMA_CROSS', 'COMPOSITOR', 'MULTIPLY', 'WIPE', 'GLOW', 'COLOR', 'SPEED', 'MULTICAM', 'GAUSSIAN_BLUR', 'TEXT', 'COLORMIX', 'ADJUSTMENT'}", "active": "not mute", "enabled": "not lock"},
        {"prop": "sound_offset", "when": "type == 'SOUND'", "active": "not mute", "enabled": "not lock"},
        {"value_label": "'{}  {}'.format(smpte_from_frame(C.sequencer_scene.frame_current - D.left_handle).strip(), C.sequencer_scene.frame_current - D.left_handle)", "text": "Playhead Offset", "from": "properties_strip.py:878", "active": "not mute", "enabled": "not lock"},
        {"value_label": "'{:d}-{:d} ({:d})'.format(D.scene.frame_start, D.scene.frame_end, D.scene.frame_end - D.scene.frame_start + 1)", "text": "Scene Frame Range", "from": "properties_strip.py:892", "when": "type == 'SCENE' and scene", "active": "not mute", "enabled": "not lock"},
        {"prop": "show_retiming_keys", "when": "type not in {'ADD', 'SUBTRACT', 'ALPHA_OVER', 'ALPHA_UNDER', 'CROSS', 'GAMMA_CROSS', 'COMPOSITOR', 'MULTIPLY', 'WIPE', 'GLOW', 'COLOR', 'SPEED', 'MULTICAM', 'GAUSSIAN_BLUR', 'TEXT', 'COLORMIX', 'ADJUSTMENT'}", "active": "not mute", "enabled": "not lock"}
      ]
    },
    {
      "id": "STRIP_PT_source",
      "title": "Source",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "when": "type in {'MOVIE', 'IMAGE', 'SOUND'}",
      "rows": [
        {"id_picker": "sound", "open": "sound.open", "when": "type == 'SOUND'", "active": "not mute"},
        {"prop": "sound.filepath", "text": "-", "when": "type == 'SOUND' and (sound)", "active": "not mute"},
        {"operator": "sound.unpack", "text": "Unpack", "icon": "PACKAGE", "when": "type == 'SOUND' and (sound and sound.packed_file)", "active": "not mute"},
        {"operator": "sound.pack", "text": "Pack", "icon": "UGLYPACKAGE", "when": "type == 'SOUND' and (sound and not sound.packed_file)", "active": "not mute"},
        {"prop": "sound.use_memory_cache", "when": "type == 'SOUND' and (sound)", "active": "not mute"},
        {"value_label": "'{:d} Hz'.format(D.sound.samplerate) if D.sound.samplerate > 0 else 'Unknown'", "text": "Sample Rate", "from": "properties_strip.py:530", "when": "type == 'SOUND' and (sound)", "active": "not mute"},
        {"value_label": "D.sound.bl_rna.properties['channels'].enum_items[D.sound.channels].name", "text": "Channels", "from": "properties_strip.py:539", "when": "type == 'SOUND' and (sound)", "active": "not mute"},
        {"prop": "directory", "text": "-", "when": "type == 'IMAGE'", "active": "not mute"}
      ],
      "children": [
        {
          "id": "STRIP_PT_source_element",
          "title": "",
          "hide_header": true,
          "data": "py:(lambda s, e: (s, 'elements', [x.as_pointer() for x in s.elements].index(e.as_pointer())) if e else None)(C.active_strip, C.active_strip.strip_elem_from_frame(C.sequencer_scene.frame_current)) if C.active_strip and C.active_strip.type == 'IMAGE' else None",
          "data_type": "StripElement",
          "from": "properties_strip.py:547",
          "when": "workspace.sequencer_scene.sequence_editor.active_strip.type == 'IMAGE'",
          "rows": [
            {"prop": "filename", "text": "-", "active": "not workspace.sequencer_scene.sequence_editor.active_strip.mute"}
          ]
        },
        {
          "id": "STRIP_PT_source_image",
          "title": "",
          "hide_header": true,
          "data": "workspace.sequencer_scene.sequence_editor.active_strip",
          "when": "type == 'IMAGE'",
          "rows": [
            {"prop": "colorspace_settings.name", "text": "Color Space", "active": "not mute"},
            {"prop": "alpha_mode", "text": "Alpha", "active": "not mute"},
            {"operator": "sequencer.change_path", "text": "Change Data/Files", "icon": "FILEBROWSER", "props": {"filter_image": true}, "active": "not mute"}
          ]
        },
        {
          "id": "STRIP_PT_source_movie",
          "title": "",
          "hide_header": true,
          "data": "workspace.sequencer_scene.sequence_editor.active_strip",
          "when": "type == 'MOVIE'",
          "rows": [
            {"prop": "filepath", "text": "-", "active": "not mute"},
            {"prop": "colorspace_settings.name", "text": "Color Space", "active": "not mute"},
            {"prop": "stream_index", "active": "not mute"},
            {"prop": "use_deinterlace", "active": "not mute"}
          ]
        },
        {
          "id": "STRIP_PT_source_multiview",
          "title": "",
          "hide_header": true,
          "data": "workspace.sequencer_scene.sequence_editor.active_strip",
          "when": "type in {'MOVIE', 'IMAGE'} and workspace.sequencer_scene.render.use_multiview",
          "rows": [
            {"prop": "use_multiview", "active": "not mute"},
            {"prop": "views_format", "expand": true, "active": "(use_multiview) and (not mute)"},
            {"prop": "stereo_3d_format.display_mode", "active": "(use_multiview and views_format == 'STEREO_3D') and (not mute)"},
            {"prop": "stereo_3d_format.anaglyph_type", "when": "stereo_3d_format.display_mode == 'ANAGLYPH'", "active": "(use_multiview and views_format == 'STEREO_3D') and (not mute)"},
            {"prop": "stereo_3d_format.interlace_type", "when": "stereo_3d_format.display_mode == 'INTERLACE'", "active": "(use_multiview and views_format == 'STEREO_3D') and (not mute)"},
            {"prop": "stereo_3d_format.use_interlace_swap", "when": "stereo_3d_format.display_mode == 'INTERLACE'", "active": "(use_multiview and views_format == 'STEREO_3D') and (not mute)"},
            {"prop": "stereo_3d_format.use_sidebyside_crosseyed", "when": "stereo_3d_format.display_mode == 'SIDEBYSIDE'", "active": "(use_multiview and views_format == 'STEREO_3D') and (not mute)"},
            {"prop": "stereo_3d_format.use_squeezed_frame", "when": "stereo_3d_format.display_mode in {'SIDEBYSIDE', 'TOPBOTTOM'}", "active": "(use_multiview and views_format == 'STEREO_3D') and (not mute)"}
          ]
        },
        {
          "id": "STRIP_PT_source_size",
          "title": "",
          "hide_header": true,
          "data": "workspace.sequencer_scene.sequence_editor.active_strip",
          "when": "type in {'MOVIE', 'IMAGE'}",
          "rows": [
            {"value_label": "(lambda e: '{:d}x{:d}'.format(e.orig_width, e.orig_height) if e and e.orig_width and e.orig_height else 'None')((D.strip_elem_from_frame(C.sequencer_scene.frame_current) if D.type == 'IMAGE' else D.elements[0]))", "text": "Resolution", "from": "properties_strip.py:594", "active": "not mute"},
            {"value_label": "(lambda e: '{:.2f}'.format(e.orig_fps) if e and e.orig_fps else None)((D.strip_elem_from_frame(C.sequencer_scene.frame_current) if D.type == 'IMAGE' else D.elements[0]))", "text": "FPS", "from": "properties_strip.py:603", "active": "not mute"}
          ]
        }
      ]
    },
    {
      "id": "STRIP_PT_custom_props",
      "title": "Custom Properties",
      "closed": true,
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "rows": [
        {"operator": "wm.properties_add", "text": "New", "icon": "ADD", "props": {"data_path": "active_strip"}},
        {"auto": "custom"}
      ]
    }
  ]
}
)JSON";

static const char *const k_properties_strip_modifier = R"JSON(
{
  "root": "workspace",
  "needs": "workspace.sequencer_scene.sequence_editor.active_strip",
  "sections": [
    {
      "id": "STRIP_PT_modifiers",
      "title": "",
      "hide_header": true,
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "rows": [
        {"operator": "wm.call_menu", "text": "Add Modifier", "icon": "ADD", "props": {"name": "SEQUENCER_MT_modifier_add"}}
      ]
    },
    {
      "id": "STRIP_PT_modifier",
      "title": "Modifier",
      "data": "workspace.sequencer_scene.sequence_editor.active_strip",
      "each": "modifiers",
      "each_context": "modifier",
      "header": "strip_modifier",
      "rows": [
        {"prop": "bright", "when": "type == 'BRIGHT_CONTRAST'"},
        {"prop": "contrast", "when": "type == 'BRIGHT_CONTRAST'"},
        {"prop": "color_multiply", "when": "type == 'COLOR_BALANCE'"},
        {"prop": "color_balance.correction_method", "when": "type == 'COLOR_BALANCE'"},
        {"label": "Lift", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"prop": "color_balance.lift", "text": "-", "wheel": true, "cubic": true, "lock_luminosity": false, "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"prop": "color_balance.invert_lift", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"label": "Gamma", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"prop": "color_balance.gamma", "text": "-", "wheel": true, "cubic": true, "lock_luminosity": true, "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"prop": "color_balance.invert_gamma", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"label": "Gain", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"prop": "color_balance.gain", "text": "-", "wheel": true, "cubic": true, "lock_luminosity": true, "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"prop": "color_balance.invert_gain", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'LIFT_GAMMA_GAIN'"},
        {"label": "Offset", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"prop": "color_balance.offset", "text": "-", "wheel": true, "cubic": true, "lock_luminosity": false, "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"prop": "color_balance.invert_offset", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"label": "Power", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"prop": "color_balance.power", "text": "-", "wheel": true, "cubic": true, "lock_luminosity": false, "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"prop": "color_balance.invert_power", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"label": "Slope", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"prop": "color_balance.slope", "text": "-", "wheel": true, "cubic": true, "lock_luminosity": false, "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"prop": "color_balance.invert_slope", "text": "Invert", "icon": "ARROW_LEFTRIGHT", "when": "type == 'COLOR_BALANCE' and color_balance.correction_method == 'OFFSET_POWER_SLOPE'"},
        {"id_picker": "node_group", "new": "node.new_compositor_sequencer_node_group", "when": "type == 'COMPOSITOR' and (show_group_selector and not node_group)"},
        {"id_picker": "node_group", "new": "node.duplicate_compositing_modifier_node_group", "when": "type == 'COMPOSITOR' and (show_group_selector and node_group)"},
        {"auto": "compositor_inputs", "when": "type == 'COMPOSITOR'"},
        {"curve": "curve_mapping", "when": "type in {'CURVES', 'HUE_CORRECT'}"},
        {"prop": "input_mask_type", "expand": true, "when": "type == 'MASK'"},
        {"prop": "input_mask_strip", "text": "Mask", "search": "workspace.sequencer_scene.sequence_editor.strips_all", "when": "type == 'MASK' and (input_mask_type == 'STRIP')"},
        {"prop": "input_mask_id", "when": "type == 'MASK' and (input_mask_type != 'STRIP')"},
        {"prop": "mask_time", "expand": true, "when": "type == 'MASK' and (input_mask_type != 'STRIP')"},
        {"prop": "tonemap_type", "when": "type == 'TONEMAP'"},
        {"prop": "intensity", "when": "type == 'TONEMAP' and (tonemap_type == 'RD_PHOTORECEPTOR')"},
        {"prop": "contrast", "when": "type == 'TONEMAP' and (tonemap_type == 'RD_PHOTORECEPTOR')"},
        {"prop": "adaptation", "when": "type == 'TONEMAP' and (tonemap_type == 'RD_PHOTORECEPTOR')"},
        {"prop": "correction", "when": "type == 'TONEMAP' and (tonemap_type == 'RD_PHOTORECEPTOR')"},
        {"prop": "key", "when": "type == 'TONEMAP' and (tonemap_type == 'RH_SIMPLE')"},
        {"prop": "offset", "when": "type == 'TONEMAP' and (tonemap_type == 'RH_SIMPLE')"},
        {"prop": "gamma", "when": "type == 'TONEMAP' and (tonemap_type == 'RH_SIMPLE')"},
        {"prop": "white_value", "when": "type == 'WHITE_BALANCE'"},
        {"prop": "mode", "when": "type == 'PITCH'"},
        {"prop": "semitones", "when": "type == 'PITCH' and (mode == 'SEMITONES')"},
        {"prop": "cents", "when": "type == 'PITCH' and (mode == 'SEMITONES')"},
        {"prop": "ratio", "when": "type == 'PITCH' and (mode == 'RATIO')"},
        {"prop": "preserve_formant", "when": "type == 'PITCH'"},
        {"prop": "quality", "when": "type == 'PITCH'"},
        {"prop": "delay", "when": "type == 'ECHO'"},
        {"prop": "feedback", "when": "type == 'ECHO'"},
        {"prop": "mix", "when": "type == 'ECHO'"}
      ],
      "children": [
        {
          "id": "STRIP_PT_modifier_equalizer",
          "title": "",
          "hide_header": true,
          "each": "graphics",
          "rows": [
            {"curve": "curve_mapping"},
            {"label": "dB"}
          ]
        },
        {
          "id": "STRIP_PT_modifier_mask_input",
          "title": "Mask Input",
          "closed": true,
          "when": "type in {'BRIGHT_CONTRAST', 'COLOR_BALANCE', 'COMPOSITOR', 'CURVES', 'HUE_CORRECT', 'TONEMAP', 'WHITE_BALANCE'}",
          "rows": [
            {"prop": "input_mask_type", "expand": true},
            {"prop": "input_mask_strip", "text": "Mask", "search": "workspace.sequencer_scene.sequence_editor.strips_all", "when": "input_mask_type == 'STRIP'"},
            {"prop": "input_mask_id", "when": "input_mask_type != 'STRIP'"},
            {"prop": "mask_time", "expand": true, "when": "input_mask_type != 'STRIP'"}
          ]
        }
      ]
    }
  ]
}
)JSON";

StringRef strip_set_builtin(StringRef name)
{
  if (name == "properties_strip") {
    return k_properties_strip;
  }
  if (name == "properties_strip_modifier") {
    return k_properties_strip_modifier;
  }
  return "";
}

}  // namespace blender::ed::sharit
