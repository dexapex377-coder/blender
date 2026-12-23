/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * The data generations (ported from `sharit_panels.mm` of -=S-=-, where they sit with the native
 * panels): the count of undo, redo and file loads the door's queued actions are checked against
 * (`sharit_door.cc`), so an action holding pointers into data Blender has since replaced is
 * dropped instead of run.
 *
 * The mechanism is plain C++ and portable as it stands. The origin's `file_loaded_cb` — which
 * resets the native panels' open sections through UIKit — is not ported, nor is the callback it
 * registers: that responsibility belongs to the native views (a later phase). The generation
 * count itself needs no such reset.
 */

#include <atomic>

#include "BKE_callbacks.hh"
#include "sharit_internal.hh"

namespace blender::ed::sharit {

/** Counts undo, redo and file loads (Blender's callbacks, as Python's `undo_post` uses). */
static std::atomic<uint64_t> g_data_generation{1};

static void data_reloaded_cb(Main * /*bmain*/, PointerRNA ** /*pointers*/, int /*num*/, void *)
{
  g_data_generation.fetch_add(1);
}

/** Registers the callbacks once (on the first native editor). */
static void data_generation_watch()
{
  static bCallbackFuncStore undo_post = {nullptr, nullptr, data_reloaded_cb, nullptr, 0};
  static bCallbackFuncStore redo_post = {nullptr, nullptr, data_reloaded_cb, nullptr, 0};
  static bCallbackFuncStore load_post = {nullptr, nullptr, data_reloaded_cb, nullptr, 0};
  static bool added = false;
  if (!added) {
    added = true;
    BKE_callback_add(&undo_post, BKE_CB_EVT_UNDO_POST);
    BKE_callback_add(&redo_post, BKE_CB_EVT_REDO_POST);
    BKE_callback_add(&load_post, BKE_CB_EVT_LOAD_POST);
    /* (The origin also registers `file_loaded_cb` here, for the native panels' open sections;
     * that callback is UIKit and not ported — the count above is all the door needs.) */
  }
}

uint64_t data_generation()
{
  data_generation_watch(); /* (Whoever asks first starts the count.) */
  return g_data_generation.load();
}

}  // namespace blender::ed::sharit