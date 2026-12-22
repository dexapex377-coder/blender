/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup edsharit
 *
 * Android port of -=S=-: platform compatibility for the two SHARiT internal helpers that
 * `sharit_screen_frame.cc` (the Classic Touch frame core) depends on.
 *
 * In the original both live in `sharit_panels.mm` (Objective-C++, not ported in this phase).
 * Their behaviour is kept; only the one Apple-only call is replaced:
 * - `documents_dir()`: unchanged (`$HOME/Documents`; portable C++).
 * - `trace()`: the original timestamps each line with `CACurrentMediaTime()` (Apple). Replaced by
 *   a monotonic clock (`std::chrono::steady_clock`) so the trace keeps the same ordering and the
 *   same `%.3f` seconds format, with no Apple dependency. The log path is unchanged.
 *
 * These are development/diagnostic helpers (the frame's land check reads `documents_dir()`); they
 * are not part of the frame's layout behaviour, which stays exactly as the original.
 */

#include <chrono>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <string>

#include "sharit_internal.hh"

namespace blender::ed::sharit {

std::string documents_dir()
{
  const char *home = getenv("HOME");
  return home ? std::string(home) + "/Documents" : std::string();
}

void trace(const char *fmt, ...)
{
  static FILE *file = nullptr;
  if (file == nullptr) {
    const std::string path = documents_dir() + "/run/sharit_trace.log";
    file = fopen(path.c_str(), "a");
    if (file == nullptr) {
      return;
    }
  }
  /* Monotonic seconds, the Android replacement for CACurrentMediaTime(). */
  const double now = std::chrono::duration<double>(
                         std::chrono::steady_clock::now().time_since_epoch())
                         .count();
  fprintf(file, "%.3f ", now);
  va_list args;
  va_start(args, fmt);
  vfprintf(file, fmt, args);
  va_end(args);
  fputc('\n', file);
  fflush(file);
}

}  // namespace blender::ed::sharit