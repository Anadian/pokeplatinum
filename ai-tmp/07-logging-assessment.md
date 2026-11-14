# Logging not working — assessment

## 1. Current build state

The current `logging` target is (`Makefile:108-109`):

```make
logging: setup_logging rom
	$(NINJA) -C $(BUILD) overlay.map
```

`setup_logging` is (`Makefile:144-145`):

```make
setup_logging: $(BUILD)/build.ninja
	$(MESON) configure $(BUILD) -Dgdb_debugging=false -Dlogging_enabled=true
```

The current Meson configuration is:

```
debug_slots_minigame   0
logging_enabled        true
gdb_debugging          false
```

`meson.options:4` defines the default as `1`:

```meson
option('debug_slots_minigame', type: 'combo', choices: ['0', '1'], value: '1')
```

but the build directory was created with `0`, because the Makefile sets
`DEBUG_SLOTS_MINIGAME ?= 0` (`Makefile:25`) and passes it to `meson setup`
(`Makefile:152`).

## 2. The only logging call sites are gated by `DEBUG_SLOTS_MINIGAME`

The only `EmulatorLog`/`EmulatorPrintf` call sites outside the logger itself
are in overlay101:

- `src/overlay101/ov101_021D0D80.c:42-60`
- `src/overlay101/ov101_021D1A28.c:45-63`
- `src/overlay101/ov101_021D59AC.c:24-39`

Each block has this shape:

```c
#if !defined(DEBUG_SLOTS_MINIGAME_DEFINED)
#if DEBUG_SLOTS_MINIGAME
#include "debug.h"
#define LOG(...) EmulatorLog( __VA_ARGS__ )
#define REC_LOG0() LOG("%s: received", __func__)
...
#else
#define LOG(...)
#define REC_LOG0()
...
#endif
#define DEBUG_SLOTS_MINIGAME_DEFINED 1
#endif
```

So the log calls are compiled only when `DEBUG_SLOTS_MINIGAME` is non-zero.
`LOGGING_ENABLED` only controls whether `EmulatorLog` exists:

- `include/debug.h`: declares `EmulatorLog` under `#ifdef LOGGING_ENABLED`;
  otherwise defines it as an empty macro.
- `src/debug.c`: implements `EmulatorLog` under `#ifdef LOGGING_ENABLED`.

There are no other logging call sites in `src/`. With
`DEBUG_SLOTS_MINIGAME=0`, every existing log call expands to nothing even
though `LOGGING_ENABLED` is defined.

## 3. Evidence from the current build

The generated compile command for overlay101 contains both flags:

```
-DDEBUG_SLOTS_MINIGAME=0 ... -DLOGGING_ENABLED
```

The resulting object has no logging references:

```
$ nm build/main.nef.p/src_overlay101_ov101_021D1A28.c.o | grep -i Emulator
(no output)
$ strings build/main.nef.p/src_overlay101_ov101_021D1A28.c.o | grep GAME_LOG
(no output)
```

`build/overlay101.sbin` also has no log strings. `build/main.nef` has no
`EmulatorLog` symbol, which is expected while nothing references it.

The logger itself is compiled in: `build/main.nef.p/src_debug.c.o` contains
`EmulatorLog` and the `[GAME_LOG] ` string. It is simply unused and removed
from the final link.

## 4. Verification with `DEBUG_SLOTS_MINIGAME=1`

To confirm the gate rather than the logger is the problem, I rebuilt the
precompiled header and the overlay101 object in `ai-tmp` with the same command
line but `-DDEBUG_SLOTS_MINIGAME=1`:

```bash
cd build

# 1. Rebuild the PCH with DEBUG_SLOTS_MINIGAME=1, output to ai-tmp.
pchcmd=$(ninja -t commands main.nef.p/global_pch.h.mch | tail -n 1)
pchcmd=${pchcmd/-DDEBUG_SLOTS_MINIGAME=0/-DDEBUG_SLOTS_MINIGAME=1}
pchcmd=${pchcmd/-precompile main.nef.p\/global_pch.h.mch/-precompile ..\/ai-tmp\/global_pch_test.mch}
eval "$pchcmd"

# 2. Compile overlay101 against that PCH with the same flag.
cmd=$(ninja -t commands main.nef.p/src_overlay101_ov101_021D1A28.c.o | grep -m1 'src_overlay101_ov101_021D1A28.c.o')
cmd=${cmd/-DDEBUG_SLOTS_MINIGAME=0/-DDEBUG_SLOTS_MINIGAME=1}
cmd=${cmd/-prefix global_pch.h.mch/-prefix ..\/ai-tmp\/global_pch_test.mch}
cmd=${cmd/-o main.nef.p\/src_overlay101_ov101_021D1A28.c.o/-o ..\/ai-tmp\/ov101_logging_test.o}
eval "$cmd"
```

Result:

```
$ nm ../ai-tmp/ov101_logging_test.o | grep -i Emulator
         U EmulatorLog
$ strings ../ai-tmp/ov101_logging_test.o | grep -E 'received|returned'
%s: received %u
%s: returned %u
%s: received %u %u
%s: returned
```

This proves that `DEBUG_SLOTS_MINIGAME=1` emits the calls and references
`EmulatorLog`; the linker will then retain `src/debug.c.o` in `main.nef`.

## 5. Why `make DEBUG_SLOTS_MINIGAME=1 logging` does not help

`DEBUG_SLOTS_MINIGAME` is only used in the `$(BUILD)/build.ninja` rule
(`Makefile:149-156`), which runs `meson setup` only when `build.ninja` is
missing or out of date. If `build/` already exists, changing the variable on
the `make` command line does not reconfigure the existing build directory.
`setup_logging` also does not pass `-Ddebug_slots_minigame`, so the existing
option remains `0`.

The reliable options are therefore:

## 6. Fixes

### A. Reconfigure the existing build (recommended, no source edit)

```bash
./subprojects/meson-1.12.0/meson.py configure build -Ddebug_slots_minigame=1
make logging
```

or, after reconfiguring:

```bash
ninja -C build pokeplatinum.us.nds
```

Meson regenerates `build.ninja`; `meson.build:49-58` then adds both
`-DLOGGING_ENABLED=1` and `-DDEBUG_SLOTS_MINIGAME=1`. All affected objects are
rebuilt.

### B. Make `setup_logging` self-contained (Makefile edit)

If `make logging` should always enable the slots logs, add the option to
`setup_logging`:

```make
setup_logging: $(BUILD)/build.ninja
	$(MESON) configure $(BUILD) -Dgdb_debugging=false -Dlogging_enabled=true -Ddebug_slots_minigame=1
```

If GDB debugging plus logging is wanted, add the same flag to `setup_debug`.

### C. Fresh build

```bash
make distclean
make DEBUG_SLOTS_MINIGAME=1 logging
```

This removes `build/` and lets `meson setup` receive the value. It is slower
than option A.

## 7. Emulator output

`src/debug.c:7-13` writes to `0x04FFFA14`, the No$GBA debug print address.
`docs/logging.md:3` says the logger works with MelonDS and No$GBA. If you are
using DeSmuME, hardware, or an emulator that does not emulate that register,
there will be no output even after the compile-time fix. Make sure the
emulator's console/debug output view is visible.

After enabling `DEBUG_SLOTS_MINIGAME=1`, `SlotsMinigame_Init` also logs the
flag values (`src/overlay101/ov101_021D0D80.c:97`), so the first line should
show `LOGGING_ENABLED=1`, `DEBUG_SLOTS_MINIGAME=1`,
`DEBUG_SLOTS_MINIGAME_DEFINED=1`.

All existing log calls are in overlay101, so they only run when the slots
minigame is entered. Booting to the title screen will not produce any
`[GAME_LOG]` output.

## 8. Relation to the earlier `debug.nef` failure

The new `logging` target no longer requests `debug.nef`, so it avoids
`nef_fixer.py` and the missing `debugedit` dependency. `make debug` still
requests `debug.nef` and still needs `debugedit`; that is a separate issue.

## 8.1 Additional build-system caveats

- The `logging` target has no `.NOTPARALLEL: logging` directive (unlike
  `release` and `debug`). With `make -j logging`, `setup_logging` and `rom`
  are independent prerequisites and can race, so the ROM could be built
  before the reconfiguration finishes. Use `make logging` without `-j`, or
  add `.NOTPARALLEL: logging`.
- `debug_slots_minigame` is sticky in the build directory. `setup_release`,
  `setup_debug`, and `setup_logging` do not reset it. After reconfiguring to
  `1`, a later `make release` would still get `-DLOGGING_ENABLED=1` and
  `-DDEBUG_SLOTS_MINIGAME=1` from `meson.build:49-58`, because the option is
  still `1`. For a clean release, `setup_release` should also pass
  `-Ddebug_slots_minigame=0`, or the build directory should be reconfigured
  explicitly.
- The `overlay.map` step in the `logging` target is for GDB overlay mapping,
  not for logging. It is harmless, but it is not needed just to get
  `EmulatorLog` output.

## 9. Conclusion

Logging is not working because the only log call sites are compiled out by
`DEBUG_SLOTS_MINIGAME=0`. `logging_enabled=true` / `LOGGING_ENABLED` is
necessary but not sufficient. Reconfigure with
`-Ddebug_slots_minigame=1` (or make `setup_logging` pass it) and rebuild.
