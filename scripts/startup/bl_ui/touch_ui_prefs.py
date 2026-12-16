# SPDX-FileCopyrightText: 2026 Blender Authors
#
# SPDX-License-Identifier: GPL-2.0-or-later

import bpy
from bpy.props import EnumProperty, BoolProperty
import os


def _get_style_file():
    return os.path.expanduser("~/.blender_interface_style")


def _write_style(style):
    try:
        with open(_get_style_file(), "w") as f:
            f.write(style)
    except Exception:
        pass


def _read_style():
    try:
        with open(_get_style_file(), "r") as f:
            return f.read().strip()
    except Exception:
        return "CLASSIC"


def update_interface_style(self, context):
    _write_style(self.touch_ui_interface_style)


bpy.types.Scene.touch_ui_interface_style = EnumProperty(
    name="Interface Style",
    description="Select interface style",
    items=[
        ('CLASSIC', "Classic Desktop", "Blender's standard interface for mouse and keyboard"),
        ('TOUCH', "Touch", "Touch-optimized interface with floating controls, dock and drawer"),
        ('NATIVE_IOS', "Native iOS", "Native iPadOS controls over the 3D Viewport (iOS only)"),
    ],
    default=_read_style(),
    update=update_interface_style,
)

bpy.types.Scene.touch_ui_interface_style_hide_puck = BoolProperty(
    name="Hide Puck",
    default=False,
)

bpy.types.Scene.touch_ui_interface_style_hide_undo_redo = BoolProperty(
    name="Hide Undo/Redo Arrows",
    default=False,
)


class USERPREF_PT_interface_style(bpy.types.Panel):
    bl_label = "Interface Style"
    bl_space_type = 'PREFERENCES'
    bl_region_type = 'WINDOW'
    bl_context = "interface"
    bl_parent_id = "USERPREF_PT_interface_display"

    def draw(self, context):
        layout = self.layout
        view = context.preferences.view
        layout.prop(view, "touch_ui_interface_style", text="")
        sub = layout.column()
        sub.active = view.touch_ui_interface_style == 'TOUCH'
        sub.prop(view, "touch_ui_interface_style_hide_puck", text="Hide Puck (Shift/Ctrl/Alt + Quick Menu)")
        sub.prop(view, "touch_ui_interface_style_hide_undo_redo", text="Hide Undo/Redo Arrows")
