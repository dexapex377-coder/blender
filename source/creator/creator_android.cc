/* SPDX-FileCopyrightText: 2026 Blender Authors
 *
 * SPDX-License-Identifier: GPL-2.0-or-later */

/** \file
 * \ingroup creator
 *
 * Android-specific creator entry point, used when Blender runs inside an APK.
 *
 * Blender is built as a shared library (libblender.so) which SDLActivity loads at startup,
 * calling the main entry point defined below.
 */

#include <cstdio>
#include <cstdlib>
#include <time.h>
#include <string>
#include <thread>

#include <android/log.h>
#include <pthread.h>
#include <unistd.h>

#include <SDL3/SDL_main.h>

#include "creator_intern.h"

#define BLENDER_LOG_TAG "blender"

/* -------------------------------------------------------------------- */
/** \name Startup Diagnostics
 * \{ */

/* Temporary diagnostic instrumentation for startup crash investigation.
 * Prefix: BLENDER_STARTUP_DIAG. Logs timestamp, thread ID, phase, entry/exit,
 * and result to stderr (redirected to logcat by redirect_stdio_to_logcat). */
#define BLENDER_DIAG(phase, msg) \
  do { \
    struct timespec __diag_ts = {0, 0}; \
    if (clock_gettime(CLOCK_MONOTONIC, &__diag_ts) != 0) { \
      __diag_ts.tv_sec = 0; \
      __diag_ts.tv_nsec = 0; \
    } \
    fprintf(stderr, "BLENDER_STARTUP_DIAG [%ld.%09ld] [%lu] %s %s\n", \
            (long)__diag_ts.tv_sec, (long)__diag_ts.tv_nsec, \
            (unsigned long)pthread_self(), phase, msg); \
  } while (0)

/** \} */

/* -------------------------------------------------------------------- */
/** \name Standard Output Redirection to the System Log
 * \{ */

static void stdio_logcat_pump_fn(int read_fd)
{
  char buffer[1024];
  ssize_t size;

  while ((size = read(read_fd, buffer, sizeof(buffer) - 1)) > 0) {
    buffer[size] = '\0';
    __android_log_write(ANDROID_LOG_INFO, BLENDER_LOG_TAG, buffer);
  }

  close(read_fd);
}

static bool redirect_stdio_to_logcat()
{
  int fds[2];
  if (pipe(fds) == -1) {
    return false;
  }

  setvbuf(stdout, nullptr, _IOLBF, 0);
  setvbuf(stderr, nullptr, _IONBF, 0);
  dup2(fds[1], STDOUT_FILENO);
  dup2(fds[1], STDERR_FILENO);
  close(fds[1]);

  std::thread(stdio_logcat_pump_fn, fds[0]).detach();
  return true;
}

/** \} */

/* -------------------------------------------------------------------- */
/** \name Entry Point
 * \{ */

/* Renamed to SDL_main by <SDL3/SDL_main.h>, called by SDLActivity. */
int main(int argc, char *argv[])
{
  BLENDER_DIAG("SDL_main", "entry");

  if (!redirect_stdio_to_logcat()) {
    __android_log_write(ANDROID_LOG_WARN,
                        BLENDER_LOG_TAG,
                        "creator: Failed to redirect stdio to Android system log.");
  }

  /* Root of the extracted install tree, set by BlenderActivity. */
  const char *extract_dir = getenv("BLENDER_ANDROID_EXTRACT_DIR");
  if (extract_dir == nullptr) {
    printf("creator: BLENDER_ANDROID_EXTRACT_DIR is not set.\n");
    BLENDER_DIAG("SDL_main", "exit: BLENDER_ANDROID_EXTRACT_DIR not set");
    return EXIT_FAILURE;
  }

  /* Override argv[0] (the theorical program name) with a fake <install>/blender for
   * appdir.cc to be able to infer the program_dirname and find the extracted install. */
  const std::string argv0 = std::string(extract_dir) + "/blender";
  argv[0] = const_cast<char *>(argv0.c_str());

  printf("creator: entering Blender main().\n");

  BLENDER_DIAG("SDL_main", "exit: calling creator_main");
  int result = creator_main(argc, const_cast<const char **>(argv));
  BLENDER_DIAG("SDL_main", "exit: creator_main returned");
  return result;
}

/** \} */
