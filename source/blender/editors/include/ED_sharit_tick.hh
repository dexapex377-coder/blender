/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup editors
 *
 * Classic Touch's main-loop lifecycle (port of -=S-=-, where `main_loop_tick` lives in
 * `sharit_panels.mm` and `WM_main_loop_body` calls it under `WITH_APPLE_CROSSPLATFORM`): the
 * portable subset that sets the door's main context, runs the frame's per-tick work and runs
 * the edits native controls queued. The rendering of the panels themselves is a later phase.
 */

#pragma once

namespace blender {
struct bContext;
}  // namespace blender

namespace blender::ed::sharit {

/**
 * Called once per main-loop iteration with a valid context (from `WM_main_loop_body`, after the
 * events are processed and before the handlers run): sets the door's main context, runs the
 * frame's per-tick work, and runs the edits the door's queue holds.
 *
 * Contract (as the origin's `ED_sharit_panels.hh`):
 * - It runs from a valid main-loop iteration.
 * - It requires the corresponding Blender context.
 * - It runs on the main thread.
 * - It must not be called from arbitrary callbacks, nor from another thread.
 */
void main_loop_tick(bContext *C);

}  // namespace blender::ed::sharit