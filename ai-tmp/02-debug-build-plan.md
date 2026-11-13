# Debug build failure — investigation plan

## Domain

Build system and debug tooling:

- `Makefile`
- `meson.build`, `meson.options`
- `tools/debug/meson.build`, `tools/debug/nef_fixer.py`,
  `tools/debug/overlay_mapper.py`
- `docs/logging.md`, `INSTALL.md`
- `.vscode/launch.json`
- git history for the above

No source file will be modified. All experiments run against copies in
`/tmp/opencode` or the generated `build/` directory in read-only fashion.

## Goal

Explain why `nef_fixer.py` runs during a debug build, what it is for, and how
the `debugedit` failure can be avoided safely.

## Steps

1. Trace `make debug` from the Makefile into Meson/Ninja.
2. Read the `debug.nef` custom target and `nef_fixer.py`.
3. Check when the target is built by default and how that changed in git.
4. Reproduce the failure in a temporary directory.
5. Test the script with a temporary `debugedit` extraction to see what it
   actually rewrites.
6. Determine which build targets depend on `debug.nef` and which do not.
7. Record safe workarounds and their trade-offs.
