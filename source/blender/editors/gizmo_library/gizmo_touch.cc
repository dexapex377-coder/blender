/* SPDX-FileCopyrightText: 2024 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edgizmolib
 *
 * Android touch-specific gizmo adaptations.
 */

#include "gizmo_library_intern.hh"

#include "WM_api.hh"
#include "WM_types.hh"

#include "BKE_context.hh"

#include "DNA_userdef_types.h"

namespace blender {

float WM_gizmo_select_bias_touch(const bContext *C, bool select)
{
#ifdef __ANDROID__
  if (select && U.touch_ui_gizmo_touch) {
    wmWindow *win = CTX_wm_window(C);
    if (win && WM_window_is_touch_interaction(win)) {
      /* Use touch target size for easier selection with finger. */
      const float touch_target_px = WM_window_touch_target_px(win);
      return touch_target_px * 0.5f;  /* Half the touch target as selection bias */
    }
  }
#endif
  return WM_gizmo_select_bias(select);
}

}  // namespace blender
