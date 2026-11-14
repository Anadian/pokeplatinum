# `make debug_logging` still failing — assessment

## 1. What changed

The current `debug_logging` recipe is (`Makefile:106-108`):

```make
debug_logging: setup_logging rom
	cp build/main.nef build/debug.nef
	$(NINJA) -C $(BUILD) debug.nef overlay.map
```

Compared with the original (`git show 72d9ae4b8`), the target now:

- uses `setup_logging` instead of `setup_debug`, and
- copies `main.nef` to `debug.nef` before invoking Ninja.

That change does **not** remove the `debug.nef` target from the Ninja
invocation. The last line still asks Ninja to build `debug.nef`, so
`nef_fixer.py` still runs.

## 2. Why the copy does not prevent the rebuild

Ninja tracks custom commands in `build/.ninja_log`. A custom target is only
considered up to date when:

1. the output exists and is newer than its inputs, **and**
2. the build log contains a successful entry for that output with the same
   command hash.

`debug.nef` has no entry in `.ninja_log`:

```
$ grep -n 'debug.nef' build/.ninja_log
(no output)
$ grep -n 'overlay.map' build/.ninja_log
4053:496	568	1794552469711834748	overlay.map	a863bfaeb9c31da4
```

Ninja says exactly that:

```
$ ninja -C build -d explain -n debug.nef
ninja explain: command line not found in log for debug.nef
[1/1] Generating debug.nef with a custom command
```

Because the command has never succeeded, Ninja treats the target as dirty on
every run, regardless of the `cp`-provided output. `ninja -t restat` does not
help either: it can update mtimes for existing log entries, but it cannot
create the missing successful entry.

## 3. Why it still fails

`debugedit` is still not installed:

```
$ command -v debugedit
(no output)
```

So Ninja reruns `tools/debug/nef_fixer.py`, which copies `main.nef` to
`debug.nef` and then calls `debugedit` (`nef_fixer.py:21-25`). Reproduced
against the current build in `/tmp/opencode/nef-current`:

```
Copying .../build/main.nef to /tmp/opencode/nef-current/out.nef
Retrieving source file list via debugedit
Traceback (most recent call last):
  ...
FileNotFoundError: [Errno 2] No such file or directory: 'debugedit'
```

`overlay.map` is already up to date (it has a `.ninja_log` entry), so it is
not the failing part of the recipe.

## 4. Additional semantic issue

`setup_logging` (`Makefile:143-144`) configures:

```
-Dgdb_debugging=false -Dlogging_enabled=true
```

With `gdb_debugging=false`, Meson compiles with `-O4,p` instead of `-O1,p`
and does **not** define `GDB_DEBUGGING` (`meson.build:60-67`, `:88-90`). So the
`debug.nef` produced by the new `debug_logging` target is a logging-enabled
release-style ELF, not a GDB-debuggable one. The name `debug.nef` is therefore
misleading for this target. If the goal is only `EmulatorLog` output, the file
is not needed at all; if the goal is GDB + logging, `setup_debug` is required
and `debugedit` must be installed.

## 5. Safe fixes

### A. Stop requesting `debug.nef` in `debug_logging`

The `cp` already creates the file. Only `overlay.map` is still needed for GDB
overlay support. The recipe should be:

```make
debug_logging: setup_logging rom
	cp build/main.nef build/debug.nef
	$(NINJA) -C $(BUILD) overlay.map
```

This avoids `nef_fixer.py` entirely and keeps the logging build. It is a
one-line Makefile change.

### B. Install `debugedit`

```bash
sudo apt install debugedit
```

Then the existing recipe succeeds once; Ninja records the successful
`debug.nef` command in `.ninja_log` and later runs are clean. This is the
right fix if the path-remapping behavior is wanted. It is a system change, so
do it deliberately.

### C. Manual equivalent (no Makefile edit)

```bash
make setup_logging rom
cp build/main.nef build/debug.nef
ninja -C build overlay.map
```

This is the same as fix A without editing the repository.

### D. If GDB + logging is the actual goal

```bash
make setup_debug rom
sudo apt install debugedit
ninja -C build debug.nef overlay.map
```

or simply `make debug` after installing `debugedit`.

## 6. Why not just `touch`/`cp`

`cp build/main.nef build/debug.nef` only changes the filesystem mtime. Ninja's
custom-command bookkeeping is in `.ninja_log`; without a successful entry the
target remains dirty. A fake `debugedit` shim is also unsafe: the script would
then fail opening `sources.txt`, or silently skip path rewriting if the shim
creates an empty file.

## 7. Recommendation

- For a logging-only build: remove `debug.nef` from the `debug_logging` Ninja
  line (fix A), or run fix C manually.
- For a GDB-debuggable build with logging: install `debugedit` and keep
  `setup_debug` (fix B/D).
- The current `debug_logging` combines `setup_logging` with a `debug.nef`
  target that assumes `debugedit`; those two choices are inconsistent.
