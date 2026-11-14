# Logging not working — investigation plan

## Domain

Build system and logging-related files:

- `Makefile` (`logging`, `setup_logging`, `DEBUG_SLOTS_MINIGAME`)
- `meson.build`, `meson.options`
- `src/meson.build`
- `include/debug.h`, `src/debug.c`
- `src/overlay101/*.c` (the only `EmulatorLog` call sites)
- `build/build.ninja`, `build/main.nef.p/*`, `build/overlay101.sbin`,
  `build/.ninja_log` (read-only inspection)
- `docs/logging.md`

This is a non-destructive probe. Repository files are only read. Experiments
are written to `ai-tmp`.

## Goal

Determine why the logging build (`make logging`) produces no runtime log
output, despite `logging_enabled` being true.

## Steps

1. Read the current `logging` target and `setup_logging` recipe; identify
   which Meson options they change.
2. Read `meson.build` and `meson.options`; identify how `LOGGING_ENABLED` and
   `DEBUG_SLOTS_MINIGAME` are defined.
3. Inspect the current Meson configuration and the generated compile command
   for an overlay101 object.
4. Inspect the overlay101 object and `overlay101.sbin` for `EmulatorLog`
   references and log strings.
5. Read the logging macros in overlay101, `include/debug.h`, and
   `src/debug.c`.
6. Reproduce the overlay compile with `DEBUG_SLOTS_MINIGAME=1` in `ai-tmp`
   (rebuilding the PCH with the same flag) and confirm the log calls are
   emitted.
7. Check the emulator output mechanism (`0x04FFFA14`) and the documented
   emulator support.
8. Record the fix and the traps around `DEBUG_SLOTS_MINIGAME`.
