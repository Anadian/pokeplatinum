# `make debug_logging` still failing — investigation plan

## Domain

Build system and generated build state:

- `Makefile` (current `debug`, `debug_logging`, `setup_debug`,
  `setup_logging` targets)
- `meson.build` (`debug.nef` and `overlay.map` custom targets)
- `tools/debug/nef_fixer.py`, `tools/debug/overlay_mapper.py`
- `build/.ninja_log` and `build/build.ninja` (read-only inspection)
- git history of `Makefile`

No repository file will be modified. Any reproduction runs in `/tmp/opencode`.

## Goal

Determine why `make debug_logging` still fails after the recent Makefile
change (`setup_logging` + `cp build/main.nef build/debug.nef`) and identify
the safe fix.

## Steps

1. Read the current `debug_logging` recipe and compare it with `debug`.
2. Check whether `debugedit` is installed.
3. Ask Ninja why it wants to rebuild `debug.nef` (`-d explain -n`).
4. Inspect `.ninja_log` for `debug.nef` and `overlay.map`.
5. Reproduce `nef_fixer.py` failure against the current `main.nef`.
6. Determine which parts of the target are actually needed for a logging
   build.
7. Record safe fixes.
