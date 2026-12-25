# SPDX-FileCopyrightText: 2026 Blender Authors
#
# SPDX-License-Identifier: GPL-2.0-or-later

# SHARiT Classic Touch's screen frame (Android port of -=S-, the iPad touch UI).
#
# The frame core (sharit_screen_frame.cc) is portable C++: it rearranges Blender's own editors by
# changing their run-time rectangles, and draws the frame's gaps with Blender's GPU immediate mode.
# The UIKit / sharit_kit / Metal parts of -=S=- are not ported; their responsibilities are taken by
# Blender's own UI, GPU and WindowManager in later phases. sharit_platform_compat.cc provides the two
# internal helpers the frame core needs (documents_dir, trace) with their one Apple-only call
# (CACurrentMediaTime) replaced by a monotonic clock.
#
# The frame core was the first block. Paso 2.1 adds the panel engine's portable data layer: the
# panel descriptions (sharit_panel_desc) and the builtin panel/header definitions (the eight
# sharit_*_builtin.cc files). These are plain C++ data, byte-identical to -=S-=. Paso 2.2B adds
# the panel system's RNA bindings (sharit_panel_bind, with sharit_keys and the door's context,
# sharit_door without its action queue), plus sharit_dialogs.cc: the origin's sharit_dialogs.mm
# (UIKit) counterpart for the one dialogue the bindings need, told through Blender's own popup
# system. The action queue, the native editors and the rendering come after that.

set(INC
  ../include
  ../asset
  ../../asset_system
  ../../windowmanager
  ../../makesrna
  # Paso 2.2B: the bindings' headers (ANIM_*.hh, BPY_extern_run.hh) and the dialogue's
  # (BLF_api.hh).
  ../../animrig
  ../../blenfont
  ../../python
  # RNA_prototypes.hh
  ${CMAKE_BINARY_DIR}/source/blender/makesrna
)

set(INC_SYS
)

set(SRC
  sharit_screen_frame.cc
  sharit_platform_compat.cc
  # Paso 2.1: the panel engine's portable data layer. The descriptions (sharit_panel_desc) and the
  # builtin definitions, a chain panel_set_builtin -> header_set_builtin -> the sections (data,
  # props_more, props_drafts, strip, tooltab, tooltab2). Plain C++ data, byte-identical to -=S-=.
  sharit_panel_desc.cc
  sharit_panel_builtin.cc
  sharit_header_builtin.cc
  sharit_data_builtin.cc
  sharit_props_more_builtin.cc
  sharit_props_drafts_builtin.cc
  sharit_strip_builtin.cc
  sharit_tooltab_builtin.cc
  sharit_tooltab2_builtin.cc
  # Paso 2.2B: the panel system's RNA bindings (sharit_panel_bind), its key resolution
  # (sharit_keys), the door's context (sharit_door, the origin's file minus its action queue,
  # wake and operator helpers), and sharit_dialogs.cc, the Android counterpart of the origin's
  # sharit_dialogs.mm (UIKit) for the one dialogue the bindings need.
  sharit_keys.cc
  sharit_panel_bind.cc
  sharit_door.cc
  sharit_dialogs.cc
  # Paso 2.2C: the portable main-loop lifecycle — the tick's run (sharit_main_tick) and the data
  # generations the door's queued actions are checked against (sharit_data_generation).
  sharit_main_tick.cc
  sharit_data_generation.cc
  # The Touch chrome — its host (the draw and event entry points the frame's hooks call) and the
  # shared machinery the General Mode sectors run on (the main 3D view's context, operators and
  # property edits queued through the door, Blender's own menus and popovers). The 2.3.A1
  # prototype's test control was removed; the sectors plug into the host as they are ported.
  sharit_chrome.cc
  # The General Mode chrome's first sector: the top row (S mark, file menu buttons, the ≡ editor
  # menus, the workspace button and the file's name, Scene/Render/Help/Preferences), from
  # -=S-=-'s sharit_touch_layout.mm.
  sharit_chrome_toprow.cc

  sharit_internal.hh
  sharit_panel_desc.hh
  sharit_header.hh
  sharit_keys.hh
  sharit_panel_bind.hh
  sharit_door.hh
  sharit_chrome.hh
  ../include/ED_sharit_tick.hh
  ../include/ED_sharit_chrome.hh
)

set(LIB
  # Paso 2.2B: the bindings' ANIM_* symbols (animrig), as the origin links them. The bindings'
  # RNA_*, BPY_* and ED_* symbols (beyond the ED_area cycle below) resolve at the final Blender
  # link, as in the origin, whose library lists no makesrna/python library either.
  PRIVATE bf::animrig
  # The chrome's labels are drawn with Blender's own font (BLF), as the origin's library links
  # blenfont too.
  PRIVATE bf::blenfont
  PRIVATE bf::blenkernel
  PRIVATE bf::blenlib
  PRIVATE bf::blenloader
  PRIVATE bf::blentranslation
  PRIVATE bf::dna
  PRIVATE bf::gpu
  PRIVATE bf::windowmanager
  PRIVATE bf::intern::guardedalloc
  # bf_editor_screen is deliberately NOT linked here. sharit_screen_frame.cc calls ED_area_is_global
  # / ED_area_tag_redraw / ED_region_tag_redraw (declared by ED_screen.hh, included via ../include),
  # while the screen/area hooks call back into the frame: a symbol-level cycle that -=S=- also has.
  # Linking bf_editor_screen here would make CMake order it ahead of bf_editor_sharit at the final
  # link, and static archives are resolved in order without going back, leaving those ED_* references
  # unresolved. As in the original, they are satisfied at the final Blender link, where
  # bf_editor_screen is already present (the window manager links it), so no linker group is needed.
  bf_editor_interface
  bf_asset_system
)

blender_add_lib(bf_editor_sharit "${SRC}" "${INC}" "${INC_SYS}" "${LIB}")

add_dependencies(bf_editor_sharit bf_rna)