# Debug build failure — assessment

## 1. The call chain

`make debug` is the trigger:

- `Makefile:102-104`
  ```
  .NOTPARALLEL: debug
  debug: setup_debug rom
      $(NINJA) -C $(BUILD) debug.nef overlay.map
  ```
- `Makefile:139-140` (`setup_debug`) reconfigures Meson with
  `-Dgdb_debugging=true -Dlogging_enabled=true`.
- `Makefile:112-113` (`rom`) builds `pokeplatinum.us.nds`.
- The last line explicitly requests the `debug.nef` and `overlay.map` Ninja
  targets.

`debug.nef` is a custom target:

- `meson.build:292-302`
  ```
  nef_fixer = custom_target('debug.nef',
      output: ['debug.nef'],
      input: [main],
      command: [nef_fixer_py, '@INPUT@', '@OUTPUT@']
  )
  ```
- `tools/debug/meson.build:1` finds the script:
  `nef_fixer_py = find_program('nef_fixer.py', native: true)`.

So the execution path is:

```
make debug
  -> meson configure -Dgdb_debugging=true -Dlogging_enabled=true
  -> ninja pokeplatinum.us.nds
  -> ninja debug.nef overlay.map
       -> tools/debug/nef_fixer.py build/main.nef build/debug.nef
            -> debugedit -l sources.txt build/debug.nef
            -> debugedit -b <windows-dir> -d <unix-dir> build/debug.nef
```

`make debug_logging` (`Makefile:106-107`) uses the same last line, so it fails
the same way. `make`/`make release`/`make check` do not request `debug.nef`.

## 2. Why the target is built only for debug builds

The target was originally built by default:

- commit `33ac4aa14` "integrate debugedit tool into meson build process"
  added the target with `build_by_default: true`.
- commit `d43f2c4e6` "add build option to enable or disable debugging code"
  removed `build_by_default: true` from both `debug.nef` and `overlay.map`.

After that change, `debug.nef` is opt-in. It is built only when `make debug` or
`make debug_logging` explicitly asks Ninja for it (or when a user runs
`ninja -C build debug.nef`). A normal `make` / `make release` does not run
`nef_fixer.py`.

## 3. What `nef_fixer.py` is for

The script has three jobs:

1. Copy the linked ELF (`build/main.nef`) to `build/debug.nef`
   (`nef_fixer.py:21-22`).
2. Ask `debugedit -l` for the source-file list embedded in the DWARF
   (`nef_fixer.py:24-25`).
3. For every unique compilation directory it finds, rewrite the Windows-style
   path to a Unix-style path with `debugedit -b <old> -d <new>`
   (`nef_fixer.py:43-47`).

The purpose is stated in the file header (`nef_fixer.py:3-5`): VS Code's
debugger needs the DWARF compilation paths to map to real filesystem paths so
it can open source files during a debugging session. The MetroWerks compiler
runs under Wine/Metroskrew and emits Windows-style paths. `debug.nef` is the
path-fixed copy used by the VS Code launch configuration:

- `.vscode/launch.json:8`:
  `"program": "${workspaceFolder}/build/debug.nef"`.

`INSTALL.md:354-370` documents `make debug` and the custom
`binutils-gdb-nds` fork; `docs/logging.md:5` also points at `make debug` for
logging builds.

The script is **not** part of producing the ROM. `pokeplatinum.us.nds` is built
from `main`, the ROM header, icon, ARM7 binary and NitroFS files
(`meson.build:266-287`); none of those depend on `debug.nef`. `make check`
only runs the SHA-1 tests. Therefore the script only affects the debug-info
side artifact used by GDB/VS Code.

## 4. Why it fails

`debugedit` is not installed:

```
$ command -v debugedit
(no output)
$ apt-cache policy debugedit
  Installed: (none)
  Candidate: 1:5.0-5build2
```

`nef_fixer.py:25` calls `subprocess.run(["debugedit", ...])`. Python raises
`FileNotFoundError` because the executable does not exist, before the script
can read `sources.txt`. Reproduced in `/tmp/opencode/nef-test`:

```
Copying .../build/main.nef to /tmp/opencode/nef-test/out.nef
Retrieving source file list via debugedit
Traceback (most recent call last):
  ...
FileNotFoundError: [Errno 2] No such file or directory: 'debugedit'
```

The copy in step 1 has already happened at that point. The current
`build/debug.nef` is a byte-for-byte copy of `build/main.nef` (both
29,963,092 bytes), i.e. the script's first step succeeded and the debug-path
rewrite never ran.

`ninja -C build -n debug.nef` confirms the target is dirty and is the only
pending work:

```
[1/1] Generating debug.nef with a custom command
```

## 5. What the script would do if `debugedit` were installed

I extracted the Ubuntu `debugedit` package into `/tmp/opencode` (no system
install) and ran the script against `main.nef`:

- `debugedit -l` succeeds and writes a NUL-separated list.
- The script identifies **14 unique source directories** and remaps them:
  `D:\NitroWiFi\...`, `C:\NitroDWC_2_2_branch\...`, `C:\AOSS\...`,
  `C:\Project\DS\atermsetw\...`.
- It does **not** remap the local project paths. Those appear as
  `\home\cameron\dev\pokeplatinum\build\..\src\...` and have no drive-letter
  colon, so `source.split(":")` yields one part and the `len(...) != 3` check
  at `nef_fixer.py:35` skips them.
- The remapped SDK targets (`/NitroWiFi/...`, `/NitroDWC/...`, `/AOSS/...`,
  `/Project/...`) do not exist on this machine, but those sources are not in
  the repository anyway.
- `debugedit` prints `Unknown debugging section .debug_overlay` for the
  custom overlay section, but still returns 0 and processes
  `.debug_info`/`.debug_line`.

So installing `debugedit` makes the build pass, but the script is only a
partial path fixer on this system. It is not needed for the ROM or for
`make check`.

## 6. Safe ways to circumvent the failure

### A. Install `debugedit` (intended fix)

```bash
sudo apt install debugedit
```

Then `make debug` proceeds. This is the only option that keeps the script's
intended behavior. It is a system change, so it should be done deliberately.

### B. Skip the `debug.nef` target (no system change)

Build a debug-enabled ROM without the path-fixed ELF:

```bash
make setup_debug rom
# or: ninja -C build pokeplatinum.us.nds
```

`make setup_debug` still configures `gdb_debugging=true` and
`logging_enabled=true`; it simply does not request `debug.nef`. The resulting
`build/main.nef` is the same ELF the script would copy. If VS Code insists on
`build/debug.nef`, make a plain copy of the generated artifact:

```bash
cp build/main.nef build/debug.nef
```

That is exactly what `nef_fixer.py:21-22` does before it calls `debugedit`; it
does not touch any source file.

### C. Use `build/main.nef` directly in the debugger

Point the debugger at `build/main.nef` instead of `build/debug.nef` (for VS
Code, that means a local override of `.vscode/launch.json`). The ELF is the
same file; only the optional path rewrite is missing.

### D. Logging-only build (no GDB debug info)

If the goal is `EmulatorLog` output rather than GDB:

```bash
make setup_logging rom
```

`Makefile:142-143` configures `gdb_debugging=false`,
`logging_enabled=true`. This avoids `debug.nef` entirely. Note that
`make debug_logging` does **not** avoid it, because it still requests
`debug.nef`.

### E. Do not use `make debug` for ordinary builds

`make` / `make release` / `make check` never build `debug.nef`. The failure is
specific to the explicit debug target.

## 7. Why not "fix" it with a fake `debugedit`

A shim that exits 0 would let the script continue, but `sources.txt` would not
exist and `nef_fixer.py:27` would fail. A shim that also creates an empty
`sources.txt` would silently skip all path rewriting. Neither is better than
option B/C, and both hide the real dependency. Use the real package or skip
the target.

## 8. Recommendation

- If you want the VS Code/GDB path-fixing workflow: install `debugedit`
  (`sudo apt install debugedit`), then `make debug`.
- If you only need a debug-enabled ROM or logging: use
  `make setup_debug rom` or `make setup_logging rom` and skip `debug.nef`.
- The `nef_fixer.py` script itself has two known limitations worth a separate
  follow-up (not part of this assessment):
  1. it does not check `debugedit`'s exit status (`subprocess.run` without
     `check=True`);
  2. its parser only handles paths whose compilation directory contains a
     drive-letter colon, so the local `\home\...` paths are never remapped.
