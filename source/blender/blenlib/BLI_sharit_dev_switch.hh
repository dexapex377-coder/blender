/* SPDX-FileCopyrightText: 2026 SHARiT
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup bli
 *
 * SHARiT (F6, on or out): a development switch. `SHARIT_DEV_SWITCH("prefix_")` is on while the
 * newest file `Documents/prefix_<n>` holds "on" (read off the main thread by the GPU module's
 * watcher, `mtl_ios_shader_stats.mm`). Bench builds only: in the iPad app (`WITH_SHARIT_IPAD`,
 * the root CMakeLists' WITH_SHARIT_BENCH off) it is `false`, so the compiler leaves out what it
 * guards. A switch is one of:
 * - a measure, a log, a self-check or a test hook (on only for a test);
 * - the kill switch of a feature that is on (the feature stays; in the iPad app the old path is
 *   gone);
 * - a feature still being proven, "out" of the iPad app until its owner says "on" (then the
 *   switch goes).
 * Every switch uses this macro; once every owner's files do, the reader itself is in bench builds
 * only (`tools/sharit/checks/check_ipad_symbols.py`).
 *
 * Android port: the iOS dev-switch reader (`GPU_ios_dev_switch`, backed by `mtl_ios_shader_stats.mm`)
 * is not ported. As in the iPad app (`WITH_SHARIT_IPAD`), every switch is `false` here, so the
 * compiler leaves out everything the guards protect; the production behaviour is kept.
 */

#pragma once

#ifndef __cplusplus
#  include <stdbool.h>
#endif

#if defined(WITH_SHARIT_IPAD) || defined(WITH_SHARIT_TOUCH)
/* iPad app and Android port: no development switches, every switch is off (production). */
#  define SHARIT_DEV_SWITCH(prefix) false
#else
#  ifdef __cplusplus
extern "C" bool GPU_ios_dev_switch(const char *prefix);
#  else
bool GPU_ios_dev_switch(const char *prefix);
#  endif
#  define SHARIT_DEV_SWITCH(prefix) GPU_ios_dev_switch(prefix)
#endif