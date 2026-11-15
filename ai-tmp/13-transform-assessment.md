# Transform assessment 13 — Slots Minigame naming

## Result

The high / medium-high naming transform from `ai-tmp/10-naming-plan.md`,
`ai-tmp/11-naming-assessment.md`, and `ai-tmp/12-transform-plan.md` was applied.
Only the seven authorised files were written:

- `src/overlay101/ov101_021D59AC.c`
- `include/overlay101/ov101_021D59AC.h`
- `include/overlay101/struct_ov101_021D93D4.h`
- `include/overlay101/struct_ov101_021D13C8.h`
- `include/overlay101/ov101_021D1A28.h`
- `src/overlay101/ov101_021D1A28.c`
- `symbols.json`

`git status` shows no other tracked source changes. The `ai-tmp` plan, map,
script, previews, and this assessment are untracked working notes.

## Applied renames

- 94 function renames, including all 16 animation-manager callback sets and the
  win-symbol-popup state steps.
- 10 type renames, including `UnkStruct_ov101_021D93D4` →
  `SlotsMinigame_SpriteResourceIndices` and `SlotsMinigame_Play_State` →
  `SlotsMinigame_Play_WinLineAnimationState`.
- 40 table / constant renames: 16 `*Funcs` tables, 7 win-symbol-popup state
  tables plus the dispatch table, 9 Clefairy state tables plus the dispatch
  table, and 6 data tables.
- 64 struct-member renames across 17 struct groups.
- `Overlay101State.randOf6` → `Overlay101State.inputSequenceVariant`.
- 197 parameter renames across 122 function groups, including the exported
  declarations and their definitions.
- `symbols.json` gained 406 enabled rename entries. No existing entry was
  removed or rewritten.

## Deliberate exclusions preserved

- Clefairy states 4–8 remain `ov101_021D6AC8`, `ov101_021D6B3C`,
  `ov101_021D6BA4`, `ov101_021D6C0C`, `ov101_021D6C74`, and
  `ov101_021D6CE0`.
- `SlotsMinigame_WinSymbolPopupContext.endPosition` is unchanged.
- The broader `BonusPayoutCounter` / `BonusPayoutNumber` churn is unchanged.
- Enums and unrelated overlays are unchanged.
- The wrong type in `SlotsMinigame_Play_PayoutCounterDigit_DummyRender`
  (`SlotsMinigame_Play_CoinCounterDigit *v0`) is preserved.
- The wrong `sizeof(SlotsMinigame_Play_CoinCounterDigit)` in
  `sSlotsMinigame_Play_RemainingSpinsCounterFuncs` is preserved.

## Validation performed

- `git diff --check` passes.
- No include directive was added, removed, reordered, or rewritten.
- The pre-format preview and the original files have identical non-identifier
  token streams (numbers, string literals, operators, and punctuation) for all
  six C/H files. The transform changed identifiers and comments only.
- All 125 function definitions in the target source map exactly through the
  function rename list.
- Every renamed struct has the expected field list; no old member access
  remains for any renamed struct type.
- Every renamed function signature uses the expected new parameter names, and
  no old parameter name remains in the relevant declarations/definitions.
- The current formatted files are byte-identical to running clang-format on the
  pre-format previews with the style described below.
- `symbols.json` parses successfully: 1,070 entries, 406 added, 0 removed, no
  duplicate keys, and every added entry is `enabled: true` with a
  `declaredIn`. Entries whose declaration and definition differ include
  `definedIn`.
- The `SlotsMinigame_Play_WinLineAnimation_Init` key is already occupied by the
  historical entry. The new `ov101_021D7B34` → `SlotsMinigame_Play_WinLineAnimation_Init`
  entry is therefore keyed by `ov101_021D7B34`, following the existing
  historical-chain convention.

## Formatting

The repository CI and pre-commit configuration use clang-format 19.1.7. The
transform was formatted with clang-format 19.1.7 (installed from PyPI) using a
copy of the repository `.clang-format` with:

- `SortIncludes: false`
- `IncludeBlocks: Preserve`

Those overrides keep the include directives untouched, as required by the
transform scope. The formatter changed tabs to spaces, comment spacing, and
other whitespace/style details. It did not change any numeric or string
literal, and it did not reorder includes.

## `make check` outcome

`make check` compiles and links the current logging build successfully, but the
SHA tests fail. The affected objects were deleted and rebuilt after the
transformed files were restored, so the final build artifacts match the
transformed source:

- `SBIN Checksums - Shared`: 116 failures, including `overlay101.sbin` and many
  unrelated overlays.
- `SBIN Checksums - For Revision`: `gts_application.sbin` fails.
- `ROM Checksum`: `pokeplatinum.us.nds` fails.
- ARM7 and filesystem checks pass.

This is pre-existing and environmental. The active `build` directory is
configured with `logging_enabled=True` and `debug_slots_minigame=1`, which
changes generated code from the expected release SHA. To confirm, the six
transformed files were temporarily restored from `HEAD`, the same `make check`
was run, and it failed with the same three tests and the same 116 shared-sbin
failures. The transformed files were then restored.

A separate release check was attempted with:

```sh
make BUILD=/tmp/opencode/build-release setup_release check
```

That build reaches the final link and then fails with a pre-existing branch
issue:

```text
Undefined : "LOG"
Referenced from "ov101_021D1A4C" in src_overlay101_ov101_021D1A28.c.o
```

`HEAD` already contains the unguarded `LOG` calls in
`src/overlay101/ov101_021D1A28.c`, while `include/cno_debug.h` defines `LOG`
only when `DEBUG_SLOTS_MINIGAME` is enabled. A release configuration
(`DEBUG_SLOTS_MINIGAME=0`) therefore cannot link. This is unrelated to the
naming transform and was not fixed, per the scope rules.

## Follow-up observations

- The missing `LOG` fallback in the `#else` branch of `include/cno_debug.h`
  prevents a release build on this branch. Fixing it is outside this transform.
- `SlotsMinigame_Play_RightIndicator_Init` still uses the
  `SlotsMinigame_Play_LeftIndicatorSprite` type. This pre-existing oddity was
  preserved.
- The historical `SlotsMinigame_Play_WinLineAnimation_Init` symbol entry now
  points at the function that was renamed to
  `SlotsMinigame_Play_BonusPayoutNumber_Init`. The new actual win-line init
  entry is keyed by `ov101_021D7B34`.
