# Transform + Logging plan 24 — apply medium+ renames from assessment 20, LuckyStop rename, and diagnostic logging

## Operation, domain, and goal

- Operation: `Transform` plus `Logging` (both destructive).
- Goal: apply the medium-confidence-or-higher rename proposals from
  `ai-tmp/20-analysis-assessment.md`, rename all `SkillStop`/`skillStop`
  derivatives to `LuckyStop`/`luckyStop`, and add the visible-grid diagnostic
  logging described in `ai-tmp/22-skillstop-assessment.md` section 5.2 B.
- Domain proposed for writes:
  - `symbols.json`
  - `ai-tmp/logging.json`
  - `src/overlay101/ov101_021D1A28.c`
  - `src/overlay101/ov101_021D59AC.c`
  - `src/overlay101/ov101_021D0D80.c`
  - `src/overlay101/ov101_021D94D8.c`
  - `include/overlay101/ov101_021D1A28.h`
  - `include/overlay101/struct_ov101_021D13C8.h`
  - `include/overlay101/struct_ov101_021D2D88.h`
  - `include/overlay101/struct_ov101_021D4F58.h`
  - `include/overlay101/struct_ov101_021D95C8.h`
  - `include/overlay101/struct_ov101_021D95C8_sub1.h`
  - `include/overlay101/struct_ov101_021D9784.h`
  - `include/overlay101/const_ov101_021D95C8.h`
  - `include/overlay101/const_ov101_021D9784.h`
- No build files, NARC data, binaries, or unrelated source files will be
  written.

## Current repository state

- Branch: `slots-minigame`
- HEAD: `e545677d9 Reel Symbols.`
- No tracked source/header changes are present.
- The only untracked file is `ai-tmp/23-rename-map.json`, created while parsing
  assessment 20. The Transform rules require a clean tree before destructive
  work. This file must either be committed by the human or explicitly accepted
  as an untracked planning artifact before I write to `src`, `include`, or
  `symbols.json`.
- `ai-tmp/24-transform-plan.md` is this plan and will also be untracked until
  committed.

## Scope of the rename

### 1. Assessment 20, medium confidence or higher

`ai-tmp/23-rename-map.json` contains 216 deduplicated proposals with explicit
`medium`, `medium-high`, or `high` confidence:

- 178 top-level symbols (functions, local/global struct types, file-scope
  tables, and constants).
- 38 parent-scoped struct fields.

The map already applies the requested `SkillStop` → `LuckyStop` substitution to
the proposed names. It excludes the low-confidence proposals:

- animation state `4` / `Unk_ov101_021D86EC` / `WinNoPopup` array name;
- `ov101_021D4EA4` / `FreeRawPaletteData` or `NoOp`;
- the ambiguous items in section 11 of assessment 20.

The map includes the optional related-header proposals in section 10 because
they are medium confidence or higher:

- `Struct_u16x2x4` → `SlotsMinigame_SymbolFlagWeights`;
- `Struct_u16x2` → `SlotsMinigame_WeightPair`;
- `UnkStruct_ov101_021D9784` → `SlotsMinigame_ClefairyVariantWeight`.

### 2. Section 9 parameter renames

Section 9 proposes descriptive parameter names (`param0` → `overlayState`,
`param1` → `reelIndex`, etc.) but does **not** assign confidence ratings to
those rows. I am therefore treating section 9 as a separate decision:

- Option A: include section 9 in this patch, applying only the listed
  function-scoped parameter renames. This is mechanical but expands the diff.
- Option B: exclude section 9 from this patch and leave parameter names for a
  later pass. The 216-entry map does not include them.

My recommendation is **Option A** only if the human wants the full assessment
20 cleanup in one patch. Otherwise Option B keeps the review focused on the
medium+ confidence list.

### 3. LuckyStop rename

The following existing and proposed identifiers will use `LuckyStop` /
`luckyStop`:

- `Overlay101State.skillStopActive` → `Overlay101State.luckyStopActive`.
- `SlotsMinigame_PlayState_WaitForLuckyStop`
- `SlotsMinigame_PlayState_LuckyStopInput`
- `SlotsMinigame_PlayState_WaitForThreeCoinLuckyStop`
- `SlotsMinigame_PlayState_ThreeCoinLuckyStopInput`
- `SlotsMinigame_PlayState_WaitForBonusLuckyStop`
- `SlotsMinigame_PlayState_BonusLuckyStopInput`
- `SlotsMinigame_ReelTask_SelectLuckyStopTarget`
- `SlotsMinigame_ReelTask_SelectBonusLuckyStopTarget`
- `SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel0`
- `SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel1`
- `SlotsMinigame_ReelTask_SelectLuckyStopTargetForReel2`

Comments that refer to “skill stop” in the touched source/header files will be
updated to “lucky stop” where they describe this mechanic. Historical
`ai-tmp` reports will not be rewritten.

### 4. Symbols.json bookkeeping

For every applied rename:

- Add a `changeType: "rename"` entry.
- Set `original` to the current source name.
- Set `current` to the new name.
- Set `symbolType` to `subroutine`, `struct`, `member`, `constant`, or `field`.
- Add `declaredIn` and, where different, `definedIn`.
- Set `enabled: true` after the source edit is applied.

Chained entries will preserve history for symbols that already have enabled
renames:

- `Overlay101State.luckyStopActive` (original:
  `Overlay101State.skillStopActive`).
- `SlotsMinigame_SymbolFlagWeights` (original: `Struct_u16x2x4`).
- `SlotsMinigame_WeightPair` (original: `Struct_u16x2`).
- `SlotsMinigame_ReelTask` (original: `UnkStruct_ov101_021D2D88`).
- Nine `SlotsMinigame_ReelTask.<member>` chain entries for the already-named
  reel-task members whose parent type is being renamed.

Prior enabled entries will not be deleted or rewritten.

## Rename application method

The rename will be applied in a parent-scoped way:

1. Top-level function, type, table, and constant names are replaced with
   word-boundary matches across `src` and `include`. Include directives and
   file paths are never changed.
2. Struct field names are replaced only inside references whose parent type or
   variable is the target parent. Generic field names such as `state`, `step`,
   `unused`, `red`, `green`, `blue`, `weight`, `unk_00`, and `unk_04` are not
   replaced globally.
3. Parameters (if section 9 is approved) are replaced only inside the named
   function's signature and body.
4. `SkillStop`/`skillStop` replacements are limited to identifiers and
   comments in the touched source/header files, not to `ai-tmp` reports or
   unrelated text.

A dry-run preview will be written under `ai-tmp/preview_24/` before the real
edit. The preview diff will be reviewed for accidental changes to unrelated
structs and functions.

## Logging scope

### 1. Visible-grid dump

Use direct `LOG` calls with the `SYMBOLDBG` prefix at the start of:

- `SlotsMinigame_PlayState_EvaluatePaylines`
- `SlotsMinigame_PlayState_EvaluateThreeCoinPaylines`
- `SlotsMinigame_PlayState_EvaluateBonusPayline`

Each site will emit one header line and three reel lines:

```c
LOG("SYMBOLDBG GRID spin=%u state=%u flags=0x%X lucky=%u hasWin=%u bonus=%u",
    overlayState->spinCount, overlayState->state,
    overlayState->symbolSelectionFlags, overlayState->luckyStopActive,
    overlayState->hasWin, overlayState->isBonusSpin);
LOG("SYMBOLDBG GRID spin=%u reel=0 top=%u mid=%u bot=%u", ...);
LOG("SYMBOLDBG GRID spin=%u reel=1 top=%u mid=%u bot=%u", ...);
LOG("SYMBOLDBG GRID spin=%u reel=2 top=%u mid=%u bot=%u", ...);
```

The reel lines use `SlotsMinigame_GetVisibleReelSymbol(overlayState, reel, 1..3)`.
This is once per spin. It does not log inside the per-frame reel-symbol
getter.

### 2. Bonus and Clefairy transition logs

Add descriptive `LOG` lines at the following transition points:

- `SlotsMinigame_Play_SetClefairyState` in `ov101_021D59AC.c`:
  old state, new state, Clefairy variant, play state, bonus spin, bonus win
  flag, and bonus miss flag.
- `SlotsMinigame_PlayState_StartBonus`: bonus rounds, remaining bonus spins,
  payout counter.
- `SlotsMinigame_PlayState_InitBonusSpin`: remaining bonus spins, bonus
  payout, payout counter.
- `SlotsMinigame_PlayState_StartBonusSpin`: bonus win/miss flags, input
  sequence variant, symbol-selection flags, lucky-stop flag.
- `SlotsMinigame_PlayState_BonusLuckyStopInput`: log when the input sequence
  becomes incorrect and the target is cleared.
- `SlotsMinigame_PlayState_ResolveBonusChance`: chance threshold,
  `bonusChanceFailed`, bonus win/miss flags.
- `SlotsMinigame_PlayState_FinishBonus`: final payout, rounds, remaining
  spins.

The existing `LOG("%s/...")` entry logs on the play-state functions remain.
These new lines add the fields that are not visible from `__func__` alone.

### 3. Logging bookkeeping

Every new `LOG` call will be recorded in `ai-tmp/logging.json` with:

- `file`
- final `line`
- `function`
- `macro: "LOG"`
- `added` timestamp in UTC

Existing `REC_LOG`/`RET_LOG` entries will not be removed.

## Validation

After applying the renames and logging:

1. Run `clang-format` on all changed `.c` and `.h` files.
2. Run `make check` and report the SHA-sum result.
3. Inspect `git diff --stat` and `git diff` for:
   - accidental field renames in unrelated structs;
   - include-directive or path changes;
   - unrelated formatting churn.
4. Verify every new `symbols.json` entry is `enabled: true` and has
   `declaredIn`.
5. Verify `ai-tmp/logging.json` line numbers match the formatted source.
6. Do not commit, stage, reset, or otherwise modify Git state.

## Confirmation needed

Before any destructive edit, please confirm:

1. The writable domain listed above is acceptable.
2. Whether section 9 parameter renames are included (Option A) or excluded
   (Option B).
3. Whether direct `LOG` calls are preferred over new logging helper functions.
4. Whether the untracked `ai-tmp/23-rename-map.json` and this plan may remain
   untracked, or whether you will commit them so the Transform clean-tree rule
   is satisfied.
