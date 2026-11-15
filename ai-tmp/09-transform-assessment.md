# Transform assessment — high-confidence Slots Minigame renames

This invocation applied the high-confidence Slots Minigame renames from
`ai-tmp/01-assessment.md`, using the scope and decisions recorded in
`ai-tmp/08-transform-plan.md`. Only identifiers were changed; no behaviour,
layout, control flow, include path, build file, or file name was changed.

## Applied renames

The authoritative mapping is `ai-tmp/rename_map.py`. In total this added 323
new `symbols.json` entries; the cumulative log now has 654 entries, all with
`"enabled": true`.

### Enums — 11 types, 61 members

All declarations are in `include/enums.h`.

| Current type | New type | New member root | Members |
|---|---|---|---|
| `UnkEnum_ov101_021D9688` | `SlotsMinigame_ReelSymbol` | `SLOTSMINIGAME_REEL_SYMBOL_` | 7 |
| `UnkEnum_ov101_021D2BDC` | `SlotsMinigame_ReelIndex` | `SLOTSMINIGAME_REEL_INDEX_` | 4 |
| `SlotsMinigame_Play_1_0_Enum` | `SlotsMinigame_Payline` | `SLOTSMINIGAME_PAYLINE_` | 6 |
| `UnkEnum_ov101_021D394C` | `SlotsMinigame_ButtonState` | `SLOTSMINIGAME_BUTTON_STATE_` | 3 |
| `UnkEnum_ov101_021D5814` | `SlotsMinigame_SymbolVariant` | `SLOTSMINIGAME_SYMBOL_VARIANT_` | 6 |
| `UnkEnum_ov101_021D5D90` | `SlotsMinigame_WinSymbolPopupState` | `SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_` | 8 |
| `SlotsMinigame_Literal0To3Enum6764` | `SlotsMinigame_ClefairyVariant` | `SLOTSMINIGAME_CLEFAIRY_VARIANT_` | 4 |
| `UnkEnum_ov101_021D679C` | `SlotsMinigame_ClefairyState` | `SLOTSMINIGAME_CLEFAIRY_STATE_` | 10 |
| `UnkEnum_ov101_021D77E4` | `SlotsMinigame_NumberDisplayType` | `SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_` | 2 |
| `SlotsMinigame_Literal0To6Enum` | `SlotsMinigame_Symbol` | `SLOTSMINIGAME_SYMBOL_` | 7 |
| `SlotsMinigame_Literal0To3Enum` | `SlotsMinigame_ReelStopPattern` | `SLOTSMINIGAME_REEL_STOP_PATTERN_` | 4 |

`SlotsMinigame_Literal0To3Enum` / `UnkEnum_ov101_021D9934_1` is named
`SlotsMinigame_ReelStopPattern`, not `SlotsMinigame_ReelVariant`, because it
backs `Overlay101State.reelStopPattern` and the stop-pattern dimension of
`sSlotsMinigame_AnimationVariants`.

### Struct/type renames — 8

| Current | New |
|---|---|
| `UnkStruct_ov101_021D630C` | `SlotsMinigame_WinSymbolPopupContext` |
| `UnkStruct_ov101_021D5A0C` | `SlotsMinigame_ReelSymbolContext` |
| `SlotsMinigame_Play_SpriteReference0` | `SlotsMinigame_Play_LeftIndicatorSprite` |
| `SlotsMinigame_Play_SpriteReference1` | `SlotsMinigame_Play_RightIndicatorSprite` |
| `SlotsMinigame_Play_SuperSpriteReference0` | `SlotsMinigame_Play_WinTextEffectSprite` |
| `SlotsMinigame_Play_SuperSpriteReference1` | `SlotsMinigame_Play_BonusTextEffectSprite` |
| `SlotsMinigame_Play_DoubleSpriteReference` | `SlotsMinigame_Play_RemainingSpinsCounter` |
| `SlotsMinigame_Play_PentupleSpriteReference` | `SlotsMinigame_Play_BonusPayoutCounter` |

### Struct fields — 10 groups, 140 fields

| Parent | Fields | Declared in |
|---|---:|---|
| `Overlay101State` | 70 | `include/overlay101/struct_ov101_021D13C8.h` |
| `UnkStruct_ov101_021D2D88` | 9 | `include/overlay101/struct_ov101_021D2D88.h` |
| `SlotsMinigame_Play_TaskArgs` | 2 | `include/overlay101/struct_ov101_021D4714.h` |
| `Overlay101_AnimationManager` | 16 | `include/overlay101/struct_ov101_021D4764.h` |
| `SlotsMinigame_SpriteResourceManager` | 10 | `src/overlay101/ov101_021D7E48.c` |
| `SlotsMinigame_WinSymbolPopupContext` | 12 | `src/overlay101/ov101_021D59AC.c` |
| `SlotsMinigame_ReelSymbolContext` | 3 | `src/overlay101/ov101_021D59AC.c` |
| `SlotsMinigame_Play_State` | 8 | `src/overlay101/ov101_021D59AC.c` |
| `SlotsMinigame_PlayTask_AnimationManager_UserData` | 2 | `src/overlay101/ov101_021D1A28.c` |
| `SlotsMinigame_AnimationManager_Context` | 8 | `src/overlay101/ov101_021D1A28.c` |

All field declarations and every in-scope access were changed together,
including chained accesses such as `reelTasks[i].state`,
`animationManager.clefairyVariant`, and `playTaskArgs.payoutCollected`.

### Functions and function table — 82

- 29 renames in `src/overlay101/ov101_021D59AC.c`, including the exported
  animation-manager functions, the win-line animation callbacks, and the
  function table `SlotsMinigame_Play_WinLineAnimationFunctions`.
- 53 renames in `src/overlay101/ov101_021D1A28.c`, including the probability
  helpers, reel/symbol helpers, task helpers, and the five reel-task
  callbacks (`SlotsMinigame_ReelTask_Idle` … `_Done`).
- `ov101_021D2B80` is `SlotsMinigame_Play_Exit`. The overlay-level
  `SlotsMinigame_Exit` in `src/overlay101/ov101_021D0D80.c` was not changed.

### Lookup tables — 15

All are defined in `src/overlay101/ov101_021D94D8.c` and declared in the
corresponding `include/overlay101/const_ov101_021D*.h` headers. The five
`definedIn` tables from assessment §6 plus the ten related tables were renamed
to the `sSlotsMinigame_*` names in `ai-tmp/rename_map.py`.

### Parameters — 6

In `include/overlay101/ov101_021D7E48.h` and
`src/overlay101/ov101_021D7E48.c`:

- `SlotsMinigame_SpriteResourceManager_Create`: `param7` … `param10` became
  `charFreeID`, `paletteFreeID`, `cellFreeID`, `animationFreeID`.
- `SlotsMinigame_SpriteResourceManager_CreateSprite`: `priority` and
  `param10` became `resourcePriority` and `spritePriority`.

## Corrections to the assessment

### Duplicate `bonusSpinCount`

Assessment §3.2 proposed `bonusSpinCount` for both `Overlay101State.unk_0C`
and `Overlay101State.unk_46C`. Two fields in one struct cannot share a name.
The applied split is:

- `Overlay101State.unk_0C` → `bonusSpinCount` (the runtime bonus-spin counter
  added to `RECORD_UNK_014` in `ov101_021D0D80.c:209`).
- `Overlay101State.unk_46C` → `bonusSpinStatCount` (the debug/statistics
  counter incremented at `ov101_021D1A28.c:1139`).

`symbols.json` records the second rename as
`Overlay101State.unk_46C` → `Overlay101State.bonusSpinStatCount`.

### Other recorded resolutions

- `SlotsMingame_ReduceProbability_44FC` was corrected to the
  `SlotsMinigame_` prefix and became `SlotsMinigame_ReduceChanceThreshold`.
- `SlotsMinigame_Literal0To3Enum` became
  `SlotsMinigame_ReelStopPattern`, as decided before the transform.
- `ov101_021D2B80` became `SlotsMinigame_Play_Exit`, not
  `SlotsMinigame_Exit`.

## Exclusions

The following were intentionally not changed:

- `SlotsMinigame_ProbEnum_ProbVec3D.probZ`.
- The `SlotsMinigame_RawPalletData` palette fields (`unk_04`, `unk_24`,
  `unk_44`, `unk_64`, `unk_84`, `unk_A4`, `unk_144`, `unk_1E4`).
- The three out-of-bounds loop-bound bugs in
  `SlotsMinigame_SpriteResourceManager_LoadPalettes`, `LoadCells`, and
  `LoadAnimations`. The old `unk_04` loop bounds were renamed to
  `charCapacity` without changing the loop behaviour.
- `SlotsMinigame_SpriteResourceReference.unk_02` (write-only; no
  high-confidence name).
- `symbols.json` alias cleanup.
- `SlotsMinigame_Exit` (the overlay exit function) remains unchanged.

## Verification

- `git diff --check`: clean.
- Diff audit: every changed token is an identifier pair present in
  `ai-tmp/rename_map.py`; no numeric literal, string, operator, or
  control-flow changes were introduced. The audit covered 2,551 changed
  tokens.
- `symbols.json`: valid JSON, 654 entries, every entry `"enabled": true`.
- The existing `build` directory is configured with
  `logging_enabled=true` and `debug_slots_minigame=1`. `make check` there
  compiles successfully but the checksum tests fail because that configuration
  is not the release configuration. The existing build configuration was not
  modified.
- Release verification used a temporary separate build directory:
  `make BUILD=build-release setup_release && make BUILD=build-release check`.
  All five checks passed (`SBIN Checksums - Shared`, `SBIN Checksums - For
  Revision`, `SBIN Checksums - ARM7`, `Filesystem Checksums`, `ROM Checksum`).
  The resulting ROM SHA-1 was
  `0862ec35b24de5c7e2dcb88c9eea0873110d755c`, matching
  `platinum.us/rom_rev1.sha1`. The temporary build directory was removed after
  verification.

## Files changed

30 tracked `src`/`include` files plus `symbols.json`. The source changes are
confined to:

- `include/enums.h`
- `include/overlay101/const_ov101_021D94D8.h` … `const_ov101_021D9AE4.h`
- `include/overlay101/ov101_021D1A28.h`
- `include/overlay101/ov101_021D59AC.h`
- `include/overlay101/ov101_021D7E48.h`
- `include/overlay101/struct_ov101_021D13C8.h`
- `include/overlay101/struct_ov101_021D2D88.h`
- `include/overlay101/struct_ov101_021D4714.h`
- `include/overlay101/struct_ov101_021D4764.h`
- `include/overlay101/struct_ov101_021D9784.h`
- `include/overlay101/struct_ov101_021D9934.h`
- `src/overlay101/ov101_021D0D80.c`
- `src/overlay101/ov101_021D1A28.c`
- `src/overlay101/ov101_021D59AC.c`
- `src/overlay101/ov101_021D7E48.c`
- `src/overlay101/ov101_021D94D8.c`

New helper files under `ai-tmp/`: `08-transform-plan.md`, `rename_map.py`,
`apply_field_renames.py`, `apply_global_renames.py`,
`apply_local_member_renames.py`, and this assessment.
