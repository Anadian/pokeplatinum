# Overlay101 naming transform assessment

## Outcome

Applied the approved Tier A and Tier B renames from
`ai-tmp/27-overlay101-naming-assessment.md` plus the amendments in
`ai-tmp/28-transform-plan.md`. The change set is limited to source, headers,
`symbols.json`, and `ai-tmp/` bookkeeping. No include paths, file names, or Git
state were changed.

## Applied scope

- Merged the round and Clefairy play states into `SlotsMinigame_PlayState`:
  - `SLOTSMINIGAME_PLAY_ROUND_NORMAL = 7`
  - `SLOTSMINIGAME_PLAY_ROUND_BONUS_CLAPPING = 32`
  - `SLOTSMINIGAME_PLAY_ROUND_BONUS_POINTING = 50`
  - `SLOTSMINIGAME_PLAY_CLEFAIRY_*` for the observed Clefairy states.
- Renamed the state functions at 7, 32, and 50 to
  `SlotsMinigame_PlayState_NormalRound`,
  `SlotsMinigame_PlayState_BonusClappingRound`, and
  `SlotsMinigame_PlayState_BonusPointingRound`.
- Resolved the `SlotsMinigame_Payline` collision by renaming the index enum to
  `SlotsMinigame_PaylineIndex` and using `SlotsMinigame_Payline` for the
  symbol-outcome flags.
- Added `SLOTSMINIGAME_PAYLINE_FAILURE` and the observed mask values. The
  `CHERRY_BONUS` and `GALACTIC_BONUS` masks are inferred from the code's bit
  pairs and are not present in the observation table.
- Renamed `WinSymbolPopup` to `BallBonusChance`, `Lever` to `PokeBallEffect`,
  and overlay101 `Curtain` identifiers to `PikachuRally`.
- Renamed the reel-symbol and ball enums, Clefairy animation identifiers,
  weight-table fields, payline members, bonus-streak fields, and
  `BallBonusChance` chance identifiers.
- Added `SlotsMinigame_DesiredSequence` for the input-sequence variants.

## Intentionally preserved

- `Overlay101_AnimationManager.bonusPayoutCounter` remains unchanged because it
  manages the `bonusPayout` display, not the bonus streak.
- `SlotsMinigame_Play_BonusPayoutCounter` and its related functions remain
  payout-display names.
- `SlotsMinigame_Play_PikachuRallyContext.leftCurtainSprite` and
  `rightCurtainSprite` remain unchanged, as the curtain sprite field renames
  were explicitly deferred.

## symbols.json

- Total entries: 1,863.
- New rename records: 288.
- Historical entries skipped because the old member no longer exists in the
  current `HEAD` source:
  - `SlotsMinigame_WinSymbolPopupContext.vblankFlag`
  - `SlotsMinigame_WinSymbolPopupContext.moveFrame`
- `declaredIn` was inferred for every new record. `definedIn` was added for
  subroutines and constants where a definition exists. The three static const
  function tables use the existing static-constant convention and have
  `declaredIn` only:
  - `sSlotsMinigame_Play_BallBonusChanceFuncs`
  - `sSlotsMinigame_Play_PokeBallEffectFuncs`
  - `sSlotsMinigame_Play_PikachuRallyFuncs`
- The new `SlotsMinigame_Payline`, `SlotsMinigame_PlayState`, and
  `SlotsMinigame_DesiredSequence` enums are additions rather than renames, so
  they are not recorded as rename entries.

## Verification

- Formatted the touched C and header files with clang-format 19.1.0, matching
  the version used by the repository's lint workflow.
- Reverted 117 formatting-only lines that had been introduced by an initial
  clang-format 23 pass; the final diff contains no formatting-only changes.
- `make check` passes all five checks:
  - SBIN checksums, shared
  - SBIN checksums, revision
  - SBIN checksums, ARM7
  - filesystem checksums
  - ROM checksum
- The release build must be configured with `logging_enabled=false` and
  `debug_slots_minigame=0`; a build with logging or slots-minigame debug enabled
  intentionally fails the checksum tests.
- `git status` shows only the intended source/header, `symbols.json`, and
  `ai-tmp/` files. No generated files are tracked.
