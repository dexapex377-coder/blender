/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The main loop's part of the lifecycle (see `ED_sharit_tick.hh`): the portable subset of
 * -=S-=-'s `main_loop_tick` (`sharit_panels.mm`), called from `WM_main_loop_body` where the
 * origin calls its own under `WITH_APPLE_CROSSPLATFORM`.
 *
 * Not ported — their responsibilities are UIKit native views or development checks, and they
 * come with the panels' rendering (a later phase): the popover and icon-preview ticks, the tick
 * counter and its GCD/mach watchdog, the eyedropper's bar, stepping aside for Blender's popups,
 * `back_to_touch_register`, the check ticks, the touch layout's native ticks, and the
 * outliner/sculpt/number-pad/files/workspaces/dock/poll subsystems' ticks. The queue's wake
 * (`GHOST_iosPerfWake`) is not ported either: the Android main loop polls (~5 ms), so a queued
 * action is picked up by the next iteration without one.
 */

#include "BLI_listbase_iterator.hh"
#include "BLI_sharit_dev_switch.hh"
#include "BKE_global.hh"
#include "BKE_main.hh"
#include "DNA_screen_types.h"
#include "DNA_space_types.h"
#include "DNA_windowmanager_types.h"
#include "ED_screen.hh"
#include "WM_api.hh"
#include "ED_sharit_frame.hh"
#include "ED_sharit_tick.hh"
#include "sharit_chrome.hh"
#include "sharit_door.hh"
#include "sharit_internal.hh"

namespace blender::ed::sharit {

/** Whether the panels are on: the frame's own state, or the development switch. (The origin's
 * `switch_on` also gated on iPadOS 26's availability; Android has no such gate.) */
static bool switch_on()
{
  return frame_active() || SHARIT_DEV_SWITCH("sharit_panels_");
}

/** Redraw every window's areas of one space type, so what replaces them rebuilds at once. */
static void tag_editors_redraw(short spacetype)
{
  wmWindowManager *wm = static_cast<wmWindowManager *>(G_MAIN->wm.first());
  if (wm == nullptr) {
    return;
  }
  for (wmWindow &win : wm->windows) {
    bScreen *screen = WM_window_get_active_screen(&win);
    for (ScrArea &area : screen->areabase) {
      if (area.spacetype == spacetype) {
        ED_area_tag_redraw(&area);
      }
    }
  }
}

void main_loop_tick(bContext *C)
{
  door::context_set(C);
  /* A switch turned on: redraw so the native versions appear without waiting for a change.
   * (The origin's panels' rising edge; its Outliner's has no native counterpart on Android.) */
  static bool panels_were_on = false;
  const bool panels_on = switch_on();
  if (panels_on && !panels_were_on) {
    trace("tick: panels switch on, redrawing Properties");
    tag_editors_redraw(SPACE_PROPERTIES);
  }
  panels_were_on = panels_on;
  frame_register();
  frame_tick();
  /* The chrome's part: what it reserves at the window's top, and a redraw when a label's state
   * changed (the file's name, the workspace). */
  chrome_tick(C);
  /* (The actions' notifiers redraw the region, which refreshes the native panel.) */
  door::drain(C);
}

}  // namespace blender::ed::sharit