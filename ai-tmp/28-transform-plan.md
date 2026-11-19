# Overlay101 naming transform plan

## Operation

Destructive transform / symbol rename, approved by the user after reviewing
`ai-tmp/27-overlay101-naming-assessment.md`.

## Domain

Writable source and symbol files:

- `include/enums.h`
- `include/overlay101/**`
- `src/overlay101/**`
- `include/struct_defs/struct_0203E348.h`
- `src/unk_0203D1B8.c`
- `symbols.json`

Bookkeeping files under `ai-tmp/` are also writable. Git state is not modified.

## Scope

Tier A and Tier B from assessment 27, plus these amendments:

- Merge round and Clefairy play states into `SlotsMinigame_PlayState`.
  - `SLOTSMINIGAME_PLAY_ROUND_NORMAL = 7`
  - `SLOTSMINIGAME_PLAY_ROUND_BONUS_CLAPPING = 32`
  - `SLOTSMINIGAME_PLAY_ROUND_BONUS_POINTING = 50`
  - `SLOTSMINIGAME_PLAY_CLEFAIRY_*` for the observed Clefairy play states.
- Rename state functions 7/32/50 to
  `SlotsMinigame_PlayState_NormalRound`,
  `SlotsMinigame_PlayState_BonusClappingRound`, and
  `SlotsMinigame_PlayState_BonusPointingRound`.
- Rename the old payline-index enum to `SlotsMinigame_PaylineIndex` and its
  constants to `SLOTSMINIGAME_PAYLINE_INDEX_*`.
- Use `SlotsMinigame_Payline` for the symbol-outcome flags. Add the observed
  masks and the two bit-pair companions inferred by the code:
  `CHERRY_BONUS` and `GALACTIC_BONUS`.
- Rename `IsVariantChanceHit`, `VariantChances`,
  `VariantChanceThresholds`, and `IsLowThresholdHit` to
  `BallBonusChance` forms, with `Chance` before `Hit`.

Skipped from scope:

- Curtain sprite field renames (`leftCurtainSprite`, `rightCurtainSprite`).
- Structural refactors that are not symbol renames.

## Important corrections

- `Overlay101State.bonusPayoutCounter` is the bonus streak count and becomes
  `bonusStreak`.
- `Overlay101_AnimationManager.bonusPayoutCounter` is a display manager for
  `bonusPayout` (coins), not for the streak. It is intentionally left alone.
- `SlotsMinigame_Play_BonusPayoutCounter` and its functions display
  `bonusPayout`, so they are intentionally left alone.

## Verification

- `clang-format` the touched C/header files.
- Run `make check`.
- Inspect `git diff` and `git status`; no generated or unrelated files should
  change.
