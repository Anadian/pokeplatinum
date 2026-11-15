# Transform plan — high-confidence Slots Minigame renames

This invocation implements the high-confidence renames from
`ai-tmp/01-assessment.md`, as authorised by `transform-prompt.md` and the
user's follow-up confirmations.

## Authorised scope

- Edit `src/**`, `include/**`, and `symbols.json`.
- Create/update files under `ai-tmp/`.
- Do not change file names, paths, include directives, build files, libraries,
  subprojects, or build artifacts directly.
- Do not modify Git state.
- Do not fix bugs, remove redundant code/static data, or change behaviour.
- Rename identifiers only.

## Decisions recorded from the user

- **A**: The transform prompt is an explicit exception to `analyse.md`'s
  non-destructive rule for this invocation.
- **B**: `SlotsMinigame_Literal0To6Enum` / `UnkEnum_ov101_021D9934` becomes
  `SlotsMinigame_Symbol`; all of its members use the same root name
  (`SLOTSMINIGAME_SYMBOL_00` … `_06`).
- **C**: `SlotsMinigame_Literal0To3Enum6764` / `UnkEnum_ov101_021D6764`
  becomes `SlotsMinigame_ClefairyVariant`; members become
  `SLOTSMINIGAME_CLEFAIRY_VARIANT_00` … `_03`.
  The user wrote `SlotsMingame_ClefairyVariant`; this plan uses the corrected
  `SlotsMinigame_` prefix used everywhere else in the file.
- **D**: `ov101_021D2B80` is state 63 of the per-play state machine (it tears
  down the play animation managers and returns 2). It becomes
  `SlotsMinigame_Play_Exit`. The overlay-level `SlotsMinigame_Exit` in
  `ov101_021D0D80.c` is unchanged.
- **E**: Include the five `ReelTask` lifecycle functions.
- **F**: Include the related lookup tables where the role is clear.
- **G**: Exclude `SlotsMinigame_ProbEnum_ProbVec3D.probZ` and the
  `SlotsMinigame_RawPalletData` palette field names.
- **H**: Leave the existing `symbols.json` aliases alone.
- **I**: `make check` may be run; build artifacts must not be edited directly.

## Enum plan

All renamed enums keep the existing `typedef enum { ... } Name;` structure.
Only identifiers change. Members use UPPER_SNAKE_CASE with the same root as the
type.

| Current type | New type | Current member root | New member root |
|---|---|---|---|
| `UnkEnum_ov101_021D9688` | `SlotsMinigame_ReelSymbol` | `UnkEnum_ov101_021D9688_` | `SLOTSMINIGAME_REEL_SYMBOL_` |
| `UnkEnum_ov101_021D2BDC` | `SlotsMinigame_ReelIndex` | `UnkEnum_ov101_021D2BDC_` | `SLOTSMINIGAME_REEL_INDEX_` |
| `SlotsMinigame_Play_1_0_Enum` | `SlotsMinigame_Payline` | `UnkEnum_ov101_021D4F58_` | `SLOTSMINIGAME_PAYLINE_` |
| `UnkEnum_ov101_021D394C` | `SlotsMinigame_ButtonState` | `UnkEnum_ov101_021D394C_` | `SLOTSMINIGAME_BUTTON_STATE_` |
| `UnkEnum_ov101_021D5814` | `SlotsMinigame_SymbolVariant` | `UnkEnum_ov101_021D5814_` | `SLOTSMINIGAME_SYMBOL_VARIANT_` |
| `UnkEnum_ov101_021D5D90` | `SlotsMinigame_WinSymbolPopupState` | `UnkEnum_ov101_021D5D90_` | `SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_` |
| `SlotsMinigame_Literal0To3Enum6764` | `SlotsMinigame_ClefairyVariant` | `UnkEnum_ov101_021D6764_` | `SLOTSMINIGAME_CLEFAIRY_VARIANT_` |
| `UnkEnum_ov101_021D679C` | `SlotsMinigame_ClefairyState` | `UnkEnum_ov101_021D679C_` | `SLOTSMINIGAME_CLEFAIRY_STATE_` |
| `UnkEnum_ov101_021D77E4` | `SlotsMinigame_NumberDisplayType` | `UnkEnum_ov101_021D77E4_` | `SLOTSMINIGAME_NUMBER_DISPLAY_TYPE_` |
| `SlotsMinigame_Literal0To6Enum` | `SlotsMinigame_Symbol` | `UnkEnum_ov101_021D9934_` | `SLOTSMINIGAME_SYMBOL_` |
| `SlotsMinigame_Literal0To3Enum` | `SlotsMinigame_ReelStopPattern` | `UnkEnum_ov101_021D9934_1_` | `SLOTSMINIGAME_REEL_STOP_PATTERN_` |

`SlotsMinigame_Literal0To3Enum` and `UnkEnum_ov101_021D9934_1` are the same
enum. The assessment proposed both `SlotsMinigame_ReelStopPattern` and
`SlotsMinigame_ReelVariant`; this plan uses `SlotsMinigame_ReelStopPattern`
because the field it backs is `Overlay101State.unk_4C` (`reelStopPattern`) and
the table dimension is the stop-pattern dimension.

## Struct-field plan

### `Overlay101State` (`include/overlay101/struct_ov101_021D13C8.h`)

`state`, `nextState`, `isBonusSpin`, `bonusSpinCount`, `remainingBonusSpins`,
`bonusPayout`, `winChanceThreshold`, `bonusPayoutCounter`, `bonusRounds`,
`bonusMissFlag`, `bonusWinFlag`, `bonusChanceFailed`, `skillStopActive`,
`reserved_38`, `reserved_3C`, `reserved_40`, `winningSymbol`, `winningLines`,
`reelStopPattern`, `winningSymbolIndex`, `inputSequence`, `currentPayout`,
`unused_68`, `stateTimer`, `hasWin`, `symbolSelectionFlags`, `reserved_78`,
`buttonStates`, `reelSpeed`, `reelPositions`, `reelYOffsets`, `reelOffsets`,
`reelTasks`, `playTaskArgs`, `animationManager`, `rawPaletteData`,
`messageBox`, `narc`, `bgConfig`, `screenData`, `characterData`,
`paletteData`, `spriteResourceManager`, `totalPayout`, `coinsSpent`,
`spinCount`, `singleCoinSpinCount`, `threeCoinSpinCount`,
`bonusSpinStatCount`, `symbolFlagRollCount`, `lowThresholdMissCount`,
`reelStopPatternCount0/1/2`,
`animationVariantCount1/0/2`, `symbolVariantRollCount`,
`symbolFlagBit0Count` … `symbolFlagBit9Count`, `bonusMissFlagCount`,
`bonusWinFlagCount`.

### Per-reel task (`UnkStruct_ov101_021D2D88`)

`state`, `done`, `bounceOffset`, `bounceFrame`, `reelIndex`, `targetOffset`,
`remainingSteps`, `task`, `overlayState`.

### `SlotsMinigame_Play_TaskArgs`

`payoutCollected`, `payoutFrameCounter`.

### `Overlay101_AnimationManager`

`animationState`, `step`, `done`, `hideDisplays`, `frameCounter`,
`inputIndex`, `symbolVariant`, `clefairyVariant`, `winSymbolPopupManager`,
`leverManager`, `clefairyManager`, `curtainManager`, `leftIndicatorManager`,
`rightIndicatorManager`, `remainingSpinsCounter`, `bonusPayoutCounter`.

### `SlotsMinigame_SpriteResourceManager` (`ov101_021D7E48.c`)

`charCapacity`, `paletteCapacity`, `cellCapacity`, `animationCapacity`,
`charFreeID`, `paletteFreeID`, `cellFreeID`, `animationFreeID`, `renderer`,
`cellTransferState`.

`SlotsMinigame_SpriteResourceManager_Create` parameters `param7` … `param10`
become `charFreeID`, `paletteFreeID`, `cellFreeID`, `animationFreeID`.
`CreateSprite` parameters `priority` and `param10` become
`resourcePriority` and `spritePriority`.

### Animation-manager local structs

`UnkStruct_ov101_021D630C` → `SlotsMinigame_WinSymbolPopupContext`:
`state`, `step`, `done`, `vblankFlag`, `symbolVariant`, `startPosition`,
`endPosition`, `moveFrame`, `frameCounter`, `unused`, `overlayState`, `sprite`.

`UnkStruct_ov101_021D5A0C` → `SlotsMinigame_ReelSymbolContext`:
`overlayState`, `yOffset`, `reelIndex`.

`SlotsMinigame_Play_State`: `state`, `done`, `vblankStage`, `frameCounter`,
`blinkCount`, `finished`, `winningSymbol`, `winningLine`.

`SlotsMinigame_PlayTask_AnimationManager_UserData`: `payline`, `payout`.

`SlotsMinigame_AnimationManager_Context`: `state`, `step`, `done`,
`vblankStage`, `payline`, `payout`, `yOffset`, `rawPaletteData`.

## Function / table plan

Use the names in `ai-tmp/01-assessment.md` §5.1, §6, §7.1–§7.3, with these
explicit resolutions:

- `ov101_021D2B80` → `SlotsMinigame_Play_Exit`.
- The five reel-task functions are
  `SlotsMinigame_ReelTask_Idle`, `_Spin`, `_Stop`, `_Bounce`, `_Done`
  in table order.
- `SlotsMinigame_Literal0To3Enum` → `SlotsMinigame_ReelStopPattern` (not
  `SlotsMinigame_ReelVariant`).
- `SlotsMinigame_Play_1_0_Enum` → `SlotsMinigame_Payline`.
- The five `definedIn` tables and the related tables in §6 are renamed.

## `symbols.json`

For every applied rename, append a new entry keyed by the new `current` name.
Use `original` = the identifier present in the source immediately before this
rename, `current` = the new identifier, `changeType: "rename"`,
`symbolType` from the existing vocabulary, `enabled: true`, and
`declaredIn`/`definedIn` where applicable. Existing entries are not edited.

## Verification

1. Apply field renames with a libclang-based pass over preprocessed overlay101
   translation units so only fields of the correct parent are changed.
2. Apply global identifier renames for enum types/members, struct type names,
   functions, and tables, skipping `#include` lines.
3. Append `symbols.json` entries and validate the JSON.
4. Run `make check`.
5. Review `git diff --check` and the final diff for accidental changes.
