# Overlay 101 transform plan

- Timestamp: 2026-11-20T16:00:00Z
- Operation: Transform (destructive)
- Domain: read/write `src`, `include`, `symbols.json`; write `ai-tmp/FAQ.md`, `ai-tmp/docs.md`, and this invocation's plan/assessment files.
- Git state before work: clean (`git status --short` empty), HEAD `25e75300c prompt.md added.`

## Confirmed scope

The user confirmed the transform and approved `bonusWinFlag` handling with the condition that
`bonus` becomes `PointingRound` when the state is pointing-specific. `bonusWinFlag` is used only
by the pointing round, so it becomes `pointingRoundWinCheck`. No new enum will be added; the
existing numeric values 0/1/2/3 remain.

## Rename rules applied

### Clapping round

- `ThreeCoin` / `threeCoin` identifiers -> `ClappingRound` / `clappingRound`, with exact mappings
  to avoid `InitThreeCoinRound` becoming `InitClappingRoundRound`.
- `WaitForClefairyBonusSpin` -> `WaitForClappingRoundEntry`.
- `WaitForThreeCoinClefairyBonusSpin` -> `WaitForClappingRoundReplaySpin`.
- Keep `ShowNeedThreeCoinsMessage`.
- Keep `BonusClappingRound` and `SLOTSMINIGAME_PLAY_ROUND_BONUS_CLAPPING`; `Bonus` is the shared
  category for both bonus rounds.

### Pointing round

- Pointing-specific `bonus` data/functions -> `pointingRound`.
- Keep `BonusPointingRound` and `SLOTSMINIGAME_PLAY_ROUND_BONUS_POINTING`; `Bonus` is the shared
  category for both bonus rounds.
- Keep `BallBonusChance*`, `SLOTSMINIGAME_BALL_BONUS_CHANCE_*`, and
  `SLOTSMINIGAME_PAYLINE_*_BONUS`; these are not pointing-round names.

### Symbol tier

- `ReelStopPattern` -> `PointingRoundSymbolTier`.
- `SLOTSMINIGAME_REEL_STOP_PATTERN_*` -> `SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_*`.
- `reelStopPattern` -> `pointingRoundSymbolTier`.
- `stopPattern` -> `pointingRoundSymbolTier`.

### Target search

- `hasWon` -> `fullReelTargetSearch`.

### Probability names

- `winChanceThreshold` -> `continueChance`.
- `bonusChanceFailed` -> `continueCheckFailed`.
- `bonusMissFlag` -> `backupContinueCheck`.
- `bonusMissFlagCount` -> `backupContinueCheckCount`.
- `sSlotsMinigame_BallBonusChanceThresholds` -> `sSlotsMinigame_BallBonusChance`.
- `sSlotsMinigame_VariantThresholds` -> `sSlotsMinigame_VariantChance`.
- `sSlotsMinigame_CombinationChances` -> `sSlotsMinigame_CombinationChance`.

### `bonusWinFlag`

- `bonusWinFlag` -> `pointingRoundWinCheck`.
- `bonusWinFlagCount` -> `pointingRoundWinCheckCount`.
- Values remain 0/1/2/3:
  - 0 = none
  - 1 = win roll hit, payline result pending
  - 2 = payline hit
  - 3 = payline miss
- No new enum is added.

## `symbols.json` bookkeeping

- Append new entries for every renamed symbol.
- Derive child entries for renamed parent functions/enums/structs (parameters, enum fields, members).
- Copy `declaredIn`/`definedIn` from existing entries where available; add missing `declaredIn` paths for constants.
- Do not rewrite existing entries or reformat the file.

## Documentation

- `ai-tmp/FAQ.md`: paired Q&As from the last three question prompts and assessments 31, 32, 33.
- `ai-tmp/docs.md`: `Reels Table` with a vertical 3-column x 21-row table, then
  `SlotsMingame Control Flow` as a recursive indexed list.

## Verification

- Run `make check` after source changes.
- Do not modify build files or git state.
