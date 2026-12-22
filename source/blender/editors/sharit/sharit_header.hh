/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Described headers of editors other than the 3D view (`sharit_header.mm`).
 */

#pragma once

#ifdef __OBJC__
#  import <UIKit/UIKit.h>

namespace blender {
struct bContext;
struct ScrArea;
struct wmWindow;
}  // namespace blender

/** The described header of the main editor: its glass groups, in two stacks the touch layout
 * places in the floating row (leading from the left, trailing from the right). */
@interface SHEditorHeader : NSObject

@property(nonatomic, readonly) UIStackView *leading;
@property(nonatomic, readonly) UIStackView *trailing;

/** Builds (when the description changed) and updates the groups for `area`; NO when the area's
 * editor has no described header (or its switch is off) or none of its groups shows: Blender's
 * own header then. */
- (BOOL)refreshWithContext:(blender::bContext *)C
                    window:(blender::wmWindow *)win
                      area:(blender::ScrArea *)area;

/** Development: one line per shown item (group/row, kind, property, state, frame). */
- (NSString *)checkSummary;
/** Development: the control of an item ("<group>/<row>", "<group>/<row>/chevron",
 * "<group>/<row>/<segment>"), for a check's tap. */
- (UIControl *)controlForItem:(NSString *)key;
/** Development: an enum item ("<group>/<row>") set to the choice with this identifier, by the
 * same edit its menu's pick makes; NO when there is no such shown enum item or choice. */
- (BOOL)devPickEnum:(NSString *)key identifier:(NSString *)identifier;

@end
#endif
