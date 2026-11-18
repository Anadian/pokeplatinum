# Assessment 27 — overlay101 symbol and enum names from `observation.md`

## 1. Executive summary

`observation.md` is mostly consistent with the current overlay101 code. The
strongest proposals are:

- `WinSymbolPopup` → `BallBonusChance`
- `Lever` → `PokeBallEffect`
- `Curtain` → `PikachuRally`
- `hasWin` → `hasWon`
- `bonusPayoutCounter` → `bonusStreak` (with a caveat: there is no exact
  `bonusCounter` symbol in the current tree)
- named members for the two symbol enums, the ball enum, the Clefairy variant
  enum, and the Clefairy animation enum.

Three observations need care:

1. **`ClefairyState` is not `ClefairyPlayState`.** The existing
   `SlotsMinigame_ClefairyState` is a sprite-animation state (0-8). The
   observation's `ClefairyPlayState` values (20-58) are indices into the main
   64-entry slots play-state table.
2. **`SymbolDebugFlags` are symbol-selection masks, not coin payouts.** The
   current field `symbolSelectionFlags` is a better name than the observation's
   `PAYOUT` label. Calling them payouts would collide conceptually with
   `bonusPayout`, `currentPayout`, and `totalPayout`.
3. **There is no current symbol named `bonusCounter`.** The closest field is
   `Overlay101State.bonusPayoutCounter`, whose behaviour is a consecutive
   bonus-round streak, not a coin payout. It must be renamed separately from
   `Overlay101_AnimationManager.bonusPayoutCounter`, which is a display-manager
   pointer.

The highest-value future Transform is therefore a rename-only pass over the
existing identifiers, followed by optional small enums for the ball-bonus
states, the desired input sequence, and the payline mask. The partial
`RoundState` and `ClefairyPlayState` enums should be deferred or reviewed by a
human because they describe only a subset of the 64 play states.

## 2. Scope and evidence

### Files inspected

- `observation.md`
- `src/overlay101/ov101_021D1A28.c`
- `src/overlay101/ov101_021D59AC.c`
- `src/overlay101/ov101_021D94D8.c`
- `src/overlay101/ov101_021D0D80.c`
- `include/enums.h`
- `include/overlay101/struct_ov101_021D13C8.h`
- `include/overlay101/struct_ov101_021D4764.h`
- `include/overlay101/struct_ov101_021D95C8.h`
- `include/overlay101/struct_ov101_021D9784.h`
- `include/overlay101/struct_ov101_021D9934.h`
- `include/overlay101/ov101_021D59AC.h`
- `include/overlay101/const_ov101_021D9784.h`
- `include/overlay101/const_ov101_021D9934.h`
- `symbols.json`
- prior `ai-tmp` reports

### Current state

- Branch: `slots-minigame`.
- `git status --short` was clean before this invocation.
- No observation-derived rename is already present in `symbols.json`:
  searches for `BallBonusChance`, `PokeBallEffect`, `PikachuRally`, `hasWon`,
  `bonusStreak`, `CLEFAIRY_ANIMATION`, `SYMBOL_RED7`, `BALL_POKE`, and
  `DESIRED_SEQUENCE` found nothing.
- The current enum declarations are in `include/enums.h:46-138`.
- The current play-state table is in
  `src/overlay101/ov101_021D1A28.c:1560-1625`.
- The current symbol-flag selection code is in
  `src/overlay101/ov101_021D1A28.c:2900-3116`.
- The flag-to-symbol and flag-to-ball helpers are in
  `src/overlay101/ov101_021D1A28.c:4560-4734`.
- The input-sequence table is in
  `src/overlay101/ov101_021D1A28.c:4827-4852`.
- The ball popup, lever, Clefairy, and curtain managers are in
  `src/overlay101/ov101_021D59AC.c:412-1747`.

## 3. Naming convention decision

`observation.md` writes constants such as `SLOTS_MINIGAME_SYMBOL_PIKACHU`.
The existing project consistently uses `SLOTSMINIGAME_*` without an underscore
between `SLOTS` and `MINIGAME`. The assessment therefore uses the existing
style:

- Type: `SlotsMinigame_*`
- Constants: `SLOTSMINIGAME_*`

This avoids a mass inconsistency in `include/enums.h` and keeps future
`symbols.json` entries mechanical. The observation's spellings should be read
as conceptual names, not literal text.

## 4. High-confidence renames

### 4.1 `WinSymbolPopup` → `BallBonusChance`

**Confidence: high** for the token rename; **medium** for the exact noun.

Evidence:

- `observation.md:2` says `WinSymbolPopup` is the `VariantChance`-triggered
  Poke Ball bonus and recommends `BallBonusChance`.
- `SlotsMinigame_Play_InitWinSymbolPopupManager` takes a
  `SlotsMinigame_SymbolVariant` and loads one of five ball resource sets
  (`ov101_021D59AC.c:415-424`, `810-831`).
- The popup state machine rises, idles, bounces, descends, shakes, and settles
  (`ov101_021D59AC.c:540-807`).
- `SlotsMinigame_Animation_StartSpin_InitWinSymbolPopup` creates it during
  spin start (`ov101_021D1A28.c:3408-3445`).

Proposed token mapping:

| Current | Proposed |
|---|---|
| `SlotsMinigame_WinSymbolPopupContext` | `SlotsMinigame_BallBonusChanceContext` |
| `SlotsMinigame_WinSymbolPopupState` | `SlotsMinigame_BallBonusChanceState` |
| `SlotsMinigame_Play_InitWinSymbolPopupManager` | `SlotsMinigame_Play_InitBallBonusChanceManager` |
| `SlotsMinigame_Play_SetWinSymbolPopupState` | `SlotsMinigame_Play_SetBallBonusChanceState` |
| `SlotsMinigame_Play_SetWinSymbolPopupVisible` | `SlotsMinigame_Play_SetBallBonusChanceVisible` |
| `SlotsMinigame_Play_IsWinSymbolPopupDone` | `SlotsMinigame_Play_IsBallBonusChanceDone` |
| `winSymbolPopupManager` | `ballBonusChanceManager` |
| `sSlotsMinigame_Play_WinSymbolPopupFuncs` | `sSlotsMinigame_Play_BallBonusChanceFuncs` |
| `sSlotsMinigame_Play_WinSymbolPopupStateTable` | `sSlotsMinigame_Play_BallBonusChanceStateTable` |
| `SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_*` | `SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_*` |

All internal `SlotsMinigame_Play_WinSymbolPopup_*` functions follow the same
prefix change. `sSlotsMinigame_Animation_WinSymbolPopupSteps` becomes
`sSlotsMinigame_Animation_BallBonusChanceSteps`.

Caveat: the code object is a **popup animation**, while the observation's noun
describes the **chance mechanic** that triggers it. If reviewers prefer a more
literal name, `BallBonusPopup` is defensible for the manager/context and
`BallBonusChanceState` for the state enum. The observation explicitly asks for
`BallBonusChance`, so that is the primary recommendation.

### 4.2 `Lever` → `PokeBallEffect`

**Confidence: high.**

Evidence:

- `observation.md:3` says `Lever` should be `PokeBallEffect`.
- The current manager loads resource indices 44-47 and plays a one-shot
  15-frame sprite effect (`ov101_021D59AC.c:883-969`).
- It is created during win and bonus-chance-success animations
  (`ov101_021D1A28.c:3494-3521`, `3628-3719`).

Proposed mapping:

| Current | Proposed |
|---|---|
| `SlotsMinigame_Play_LeverContext` | `SlotsMinigame_Play_PokeBallEffectContext` |
| `SlotsMinigame_Play_InitLeverManager` | `SlotsMinigame_Play_InitPokeBallEffectManager` |
| `SlotsMinigame_Play_Lever_*` | `SlotsMinigame_Play_PokeBallEffect_*` |
| `sSlotsMinigame_Play_LeverFuncs` | `sSlotsMinigame_Play_PokeBallEffectFuncs` |
| `leverManager` | `pokeBallEffectManager` |
| `SlotsMinigame_Animation_Win_InitLeverAndClefairy` | `SlotsMinigame_Animation_Win_InitPokeBallEffectAndClefairy` |
| `SlotsMinigame_Animation_Win_Finish` (lever use) | keep function name; only the field changes |
| `SlotsMinigame_Animation_WinNoPopup_InitLever` | `SlotsMinigame_Animation_WinNoPopup_InitPokeBallEffect` |
| `SlotsMinigame_Animation_BonusChanceSuccess_InitLeverAndClefairy` | `SlotsMinigame_Animation_BonusChanceSuccess_InitPokeBallEffectAndClefairy` |

`SlotsMinigame_Animation_Win_Finish` does not need a new name just because it
finishes the effect; the field rename is enough.

### 4.3 `Curtain` → `PikachuRally`

**Confidence: high** for the manager, context, and functions; **medium** for
the two sprite fields.

Evidence:

- `observation.md:4` says the curtains are actually `PikachuRally`.
- The current context owns `leftCurtainSprite` and `rightCurtainSprite`
  (`ov101_021D59AC.c:86-97`).
- The animation creates two mirrored sprites, moves them apart, loops their
  motion, and finishes with a teardown
  (`ov101_021D59AC.c:1457-1747`).
- It is used by `SlotsMinigame_Animation_BonusChanceFailed_InitCurtain`
  (`ov101_021D1A28.c:3585-3625`).

Proposed mapping:

| Current | Proposed |
|---|---|
| `SlotsMinigame_Play_CurtainContext` | `SlotsMinigame_Play_PikachuRallyContext` |
| `SlotsMinigame_Play_InitCurtainManager` | `SlotsMinigame_Play_InitPikachuRallyManager` |
| `SlotsMinigame_Play_IsCurtainDone` | `SlotsMinigame_Play_IsPikachuRallyDone` |
| `SlotsMinigame_Play_Curtain_*` | `SlotsMinigame_Play_PikachuRally_*` |
| `sSlotsMinigame_Play_CurtainFuncs` | `sSlotsMinigame_Play_PikachuRallyFuncs` |
| `curtainManager` | `pikachuRallyManager` |
| `SlotsMinigame_Animation_BonusChanceFailed_InitCurtain` | `SlotsMinigame_Animation_BonusChanceFailed_InitPikachuRally` |
| `SlotsMinigame_Animation_BonusChanceFailed_FinishCurtain` | `SlotsMinigame_Animation_BonusChanceFailed_FinishPikachuRally` |

Optional, medium confidence: rename `leftCurtainSprite` / `rightCurtainSprite`
to `leftPikachuSprite` / `rightPikachuSprite`, or to `leftRallySprite` /
`rightRallySprite`. The manager-level rename is safer than asserting exactly
what each sprite depicts.

### 4.4 `hasWin` → `hasWon`

**Confidence: high.**

Evidence:

- `observation.md:5` explicitly requests `hasWon`.
- `Overlay101State.hasWin` is set to 0/1 from symbol flags, cleared when the
  input sequence is wrong, and read by state transitions
  (`include/overlay101/struct_ov101_021D13C8.h:46`;
  `src/overlay101/ov101_021D1A28.c:330-451`, `795-911`, `1185-1348`,
  `1886-2301`).
- The field is a boolean “the current spin has a win”, so `hasWon` is
  grammatically and semantically better.

Rename the field and all `overlayState->hasWin` accesses. The debug string
`"hasWin=%u"` can optionally become `"hasWon=%u"` for consistency; string
literals are not symbols and do not affect the rename.

### 4.5 `bonusCounter` / `bonusPayoutCounter` → `bonusStreak`

**Confidence: high** for the intended count, **medium** for the exact target
because the observation's name does not exist verbatim.

`grep` finds no `bonusCounter` identifier in `src` or `include`. The closest
field is `Overlay101State.bonusPayoutCounter`:

- reset to 0 in `SlotsMinigame_PlayState_StartBonus`
  (`ov101_021D1A28.c:1069`);
- incremented once per bonus round in `SlotsMinigame_PlayState_InitBonusRound`
  (`ov101_021D1A28.c:1079-1086`);
- displayed by `SlotsMinigame_Play_NumberDisplay` type 0
  (`ov101_021D59AC.c:2211`);
- compared with, and used to update, `bonusRounds` in
  `SlotsMinigame_PlayState_FinishBonus` (`ov101_021D1A28.c:1500-1514`);
- `bonusRounds` is stored into the DTO and is used as
  `SystemVars_GetConsecutiveBonusRoundWins`
  (`ov101_021D0D80.c:186`; `unk_0203D1B8.c:1519-1522`).

That is a consecutive-bonus-round streak, so the observation's `bonusStreak`
is a good name for the count.

Proposed scoped mapping:

| Current | Proposed | Notes |
|---|---|---|
| `Overlay101State.bonusPayoutCounter` | `bonusStreak` | The count, not a coin payout. |
| `Overlay101_AnimationManager.bonusPayoutCounter` | `bonusStreakDisplay` | This is an `OverworldAnimManager *`, not the count. |
| `SlotsMinigame_Play_InitBonusPayoutCounter` | `SlotsMinigame_Play_InitBonusStreakDisplay` | Optional; makes the display role explicit. |
| `bonusRounds` | `bestBonusStreak` or `bonusStreakRecord` | Optional, medium confidence; it is the saved record. |

Do **not** rename:

- `bonusPayout` — this is the coin payout accumulated during the bonus
  (`ov101_021D1A28.c:1069-1070`, `3264-3306`).
- `bonusSpinCount` — this is a total bonus-spin statistic used for records
  (`ov101_021D0D80.c:189`).
- `currentPayout` / `totalPayout` — unrelated coin values.

The two `bonusPayoutCounter` members must be renamed with parent scoping. A
global text replacement would collapse the count and the display manager into
one confusing name.

## 5. Enum proposals

### 5.1 Symbol enums: `SlotsMinigame_ReelSymbol` and `SlotsMinigame_Symbol`

**Confidence: high.**

`observation.md:20-26` maps symbol IDs 0-5 to Red7, Galactic, Replay, Cherry,
Pikachu, and Rupee. The current code has two separate 0-6 enums:

- `SlotsMinigame_ReelSymbol` (`include/enums.h:46-54`) is used for reel strips
  and the `winningSymbol` field.
- `SlotsMinigame_Symbol` (`include/enums.h:130-138`) is used for
  `winningSymbolIndex` and the symbol-combination tables.

They are redundant in shape but **must not be merged** in a rename operation.
Use distinct prefixes to avoid C enum-constant collisions:

| Value | Observation | Current `ReelSymbol` | Proposed `ReelSymbol` | Current `Symbol` | Proposed `Symbol` |
|---:|---|---|---|---|---|
| 0 | Red7 | `SLOTSMINIGAME_REEL_SYMBOL_00` | `SLOTSMINIGAME_REEL_SYMBOL_RED7` | `SLOTSMINIGAME_SYMBOL_00` | `SLOTSMINIGAME_SYMBOL_RED7` |
| 1 | Galactic | `..._01` | `..._GALACTIC` | `..._01` | `..._GALACTIC` |
| 2 | Replay | `..._02` | `..._REPLAY` | `..._02` | `..._REPLAY` |
| 3 | Cherry | `..._03` | `..._CHERRY` | `..._03` | `..._CHERRY` |
| 4 | Pikachu | `..._04` | `..._PIKACHU` | `..._04` | `..._PIKACHU` |
| 5 | Rupee | `..._05` | `..._RUPEE` | `..._05` | `..._RUPEE` |
| 6 | not listed | `..._06` | `..._NONE` | `..._06` | `..._COUNT` |

The sentinel distinction is supported by usage:

- `SlotsMinigame_GetSymbolFromFlags` returns 6 for “no symbol”, and payline
  checks compare against 6 (`ov101_021D1A28.c:4560-4586`, `4589-4696`), so
  `SlotsMinigame_ReelSymbol` value 6 is `_NONE`.
- `SlotsMinigame_Symbol` value 6 is used as a loop bound and assertion limit
  (`ov101_021D1A28.c:709`, `716`, `2990`), so `_COUNT` is more accurate.

This also resolves the prior report's “symbol 3” ambiguity: symbol 3 is
**Cherry**, not a generic special symbol. The special payline behaviour of a
single Cherry is separate from the symbol's identity.

The observation's example `SLOTS_MINIGAME_SYMBOL_PIKACHU` corresponds to the
`SlotsMinigame_Symbol` prefix. The reel-strip enum keeps its existing
`REEL_SYMBOL` prefix.

### 5.2 Ball enum: `SlotsMinigame_SymbolVariant` → `SlotsMinigame_Ball`

**Confidence: high.**

`observation.md:58-63` lists five Poke Ball variants in this order:

| Value | Observation | Current | Proposed |
|---:|---|---|---|
| 0 | Poke Ball | `SLOTSMINIGAME_SYMBOL_VARIANT_00` | `SLOTSMINIGAME_BALL_POKE` |
| 1 | Great Ball | `..._01` | `..._GREAT` |
| 2 | Ultra Ball | `..._02` | `..._ULTRA` |
| 3 | Safari Ball | `..._03` | `..._SAFARI` |
| 4 | Premier Ball | `..._04` | `..._PREMIER` |
| 5 | count | `..._05` | `..._COUNT` |

Evidence:

- `SlotsMinigame_SymbolVariant` is declared in `include/enums.h:78-85`.
- `sSlotsMinigame_Play_SymbolVariantResourceIndices` has exactly five entries
  (`ov101_021D59AC.c:2652-2658`), and the loader asserts
  `symbolVariant < SLOTSMINIGAME_SYMBOL_VARIANT_05`
  (`ov101_021D59AC.c:817`).
- The popup that displays the ball is the `WinSymbolPopup` discussed in 4.1.

Proposed accompanying renames:

| Current | Proposed |
|---|---|
| `SlotsMinigame_SymbolVariant` | `SlotsMinigame_Ball` |
| `symbolVariant` (fields/parameters) | `ball` |
| `SlotsMinigame_GetSymbolVariantFromFlags` | `SlotsMinigame_GetBallFromFlags` |
| `sSlotsMinigame_Play_SymbolVariantResourceIndices` | `sSlotsMinigame_Play_BallResourceIndices` |
| `SLOTSMINIGAME_SYMBOL_VARIANT_*` | `SLOTSMINIGAME_BALL_*` |

`SlotsMinigame_Ball` is the observation's table name. If reviewers find it too
generic, `SlotsMinigame_BallType` is a clear alternative.

**Important caveat:** the observation's flag descriptions and
`SlotsMinigame_GetSymbolVariantFromFlags` do not line up cleanly. The helper
maps bit pairs to variants 1, 0, 2, 3, 4, while the observation describes some
masks as “-Poke”, “-Great”, “-Safari”, etc. Do not encode those ball-specific
claims into the flag enum without runtime confirmation. The ball enum itself
is still strongly supported by the popup resource table.

### 5.3 Clefairy variant enum: `SlotsMinigame_ClefairyVariant`

**Confidence: high.**

`observation.md:65-68` lists Regular, Ditto, and Shiny Clefairy.

| Value | Observation | Current | Proposed |
|---:|---|---|---|
| 0 | Regular | `SLOTSMINIGAME_CLEFAIRY_VARIANT_00` | `SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR` |
| 1 | Ditto | `..._01` | `..._DITTO` |
| 2 | Shiny Clefairy | `..._02` | `..._SHINY` |
| 3 | count | `..._03` | `..._COUNT` |

Evidence:

- `include/enums.h:98-103`.
- `sSlotsMinigame_Play_ClefairyVariantResourceIndices` has exactly three entries
  (`ov101_021D59AC.c:2660-2664`).
- `sSlotsMinigame_AnimationVariants` selects one of these variants by weight
  (`ov101_021D94D8.c:233-336`; `ov101_021D1A28.c:3021-3050`).

Optional, medium confidence: rename
`sSlotsMinigame_AnimationVariants` → `sSlotsMinigame_ClefairyVariantWeights`.
The current name is generic and does not say what the variants are.

### 5.4 Clefairy animation enum: `SlotsMinigame_ClefairyState` → `SlotsMinigame_ClefairyAnimation`

**Confidence: high.**

`observation.md:70-79` is an exact match for the current nine-state animation
table:

| Value | Observation | Current | Proposed |
|---:|---|---|---|
| 0 | Blank | `SLOTSMINIGAME_CLEFAIRY_STATE_00` | `SLOTSMINIGAME_CLEFAIRY_ANIMATION_UNSET` |
| 1 | Initialising | `..._01` | `..._INIT` |
| 2 | Exiting | `..._02` | `..._EXIT` |
| 3 | ReadyAndWaiting | `..._03` | `..._WAITING` |
| 4 | Clapping | `..._04` | `..._CLAPPING` |
| 5 | Centre | `..._05` | `..._POINTING_UP` |
| 6 | Left | `..._06` | `..._POINTING_LEFT` |
| 7 | Right | `..._07` | `..._POINTING_RIGHT` |
| 8 | CelebratingWin | `..._08` | `..._CELEBRATING` |
| 9 | count | `..._09` | `..._COUNT` |

Evidence:

- `include/enums.h:105-116`.
- `sSlotsMinigame_Play_ClefairyStateTable[9]` dispatches exactly these states
  (`ov101_021D59AC.c:1020`, `1453-1455`).
- State 1 grows the sprite and plays the cry; state 2 shrinks it; state 3
  idles; state 4 uses animation 2 (clapping); states 5/6/7 use animations
  5/4/3; state 8 uses animation 5 and loops
  (`ov101_021D59AC.c:1164-1451`).
- The input-sequence table stores these values as the Clefairy reaction after
  each button (`ov101_021D1A28.c:4827-4852`).

Proposed accompanying renames:

| Current | Proposed |
|---|---|
| `SlotsMinigame_ClefairyState` | `SlotsMinigame_ClefairyAnimation` |
| `SlotsMinigame_Play_SetClefairyState` | `SlotsMinigame_Play_SetClefairyAnimation` |
| `SlotsMinigame_Play_ClefairyContext.state` | `animation` |
| `SlotsMinigame_InputSequenceVariant.clefairyStates[3]` | `clefairyAnimations[3]` |
| `sSlotsMinigame_Play_ClefairyStateTable` | `sSlotsMinigame_Play_ClefairyAnimationTable` |
| `sSlotsMinigame_Play_ClefairyState0` … `State8` | `...ClefairyAnimation0` … `Animation8` |
| `SLOTSMINIGAME_CLEFAIRY_STATE_*` | `SLOTSMINIGAME_CLEFAIRY_ANIMATION_*` |

This rename is especially valuable because it removes the collision with the
observation's `ClefairyPlayState` concept.

### 5.5 Ball-bonus state enum: `SlotsMinigame_WinSymbolPopupState`

**Confidence: medium-high.**

The observation only mandates the prefix rename from `WinSymbolPopup` to
`BallBonusChance`. The current state table has seven real states plus a count,
and the code supports descriptive member names:

| Value | Current array | Proposed member |
|---:|---|---|
| 0 | `sSlotsMinigame_Play_WinSymbolPopupState0` | `SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_INIT` |
| 1 | `...State1` | `..._RISE` |
| 2 | `...State2` | `..._IDLE` |
| 3 | `...State3` | `..._BOUNCE` |
| 4 | `...State4` | `..._DESCEND` |
| 5 | `...State5` | `..._SHAKE` |
| 6 | `...State6` | `..._SETTLE` |
| 7 | table count | `..._COUNT` |

Evidence:

- `sSlotsMinigame_Play_WinSymbolPopupStateTable[SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_07]`
  (`ov101_021D59AC.c:413`, `806-807`).
- State 0 loads resources, waits for VBlank, and creates the sprite.
- State 1 rises; state 2 idles; state 3 bounces; state 4 descends; state 5
  shakes; state 6 settles (`ov101_021D59AC.c:540-807`).
- The observation's “set to 1 then 5 repeatedly” note matches the start-spin
  steps that set state 1 and then state 5 (`ov101_021D1A28.c:3418-3445`).

If the team wants a strictly mechanical rename, keep the numeric suffixes and
only change `WIN_SYMBOL_POPUP` to `BALL_BONUS_CHANCE`. The descriptive names
above are better if a human is reviewing the animation.

### 5.6 Desired input sequence: `SlotsMinigame_DesiredSequence`

**Confidence: high** for the mapping, **medium** for adding a new enum.

`observation.md:81-87` matches `sSlotsMinigame_InputSequenceVariants[6]`
exactly:

| Value | Observation | Buttons (`Y/B/A`) | Proposed member |
|---:|---|---|---|
| 0 | LCR | `Y, B, A` | `SLOTSMINIGAME_DESIRED_SEQUENCE_LEFT_CENTRE_RIGHT` |
| 1 | LRC | `Y, A, B` | `..._LEFT_RIGHT_CENTRE` |
| 2 | CLR | `B, Y, A` | `..._CENTRE_LEFT_RIGHT` |
| 3 | CRL | `B, A, Y` | `..._CENTRE_RIGHT_LEFT` |
| 4 | RLC | `A, Y, B` | `..._RIGHT_LEFT_CENTRE` |
| 5 | RCL | `A, B, Y` | `..._RIGHT_CENTRE_LEFT` |
| 6 | count | — | `..._COUNT` |

Evidence:

- `sSlotsMinigame_InputSequenceVariants` is defined in
  `ov101_021D1A28.c:4827-4852`.
- `Overlay101State_SetNextRandOf6` sets `inputSequenceVariant = LCRNG_Next() % 6`
  (`ov101_021D1A28.c:3202-3205`).
- `SlotsMinigame_IsInputSequenceCorrectForRandom` indexes the table with that
  field (`ov101_021D1A28.c:4778-4792`).
- The Clefairy states in the table are 5/6/7, i.e. the pointing directions.

This is a small, closed enum and a good candidate for a future addition. The
current field name `inputSequenceVariant` could become `desiredSequence`, and
the struct `SlotsMinigame_InputSequenceVariant` could become
`SlotsMinigame_InputSequence`. Because no enum currently exists, this is an
**add-and-rename** step rather than a pure member rename.

### 5.7 Symbol-selection masks: `SymbolDebugFlags`

**Confidence: high** for the masks; **medium** for the enum name.

`observation.md:47-56` records observed `symbolSelectionFlags` values:

| Mask | Observation | Proposed enum member | Code meaning |
|---:|---|---|---|
| `0x000` | No Lines | `SLOTSMINIGAME_SYMBOL_SELECTION_FAILURE` | no symbol flag |
| `0x001` | Replay line -Premier -Great | `..._REPLAY` | bits 0/1 → symbol 2 (Replay) |
| `0x002` | Replay +Premier=DittoClefairy | `..._REPLAY_BONUS` | bits 0/1 → Replay |
| `0x004` | Cherry Line -Poke | `..._CHERRY` | bits 2/3 → symbol 3 (Cherry) |
| `0x010` | Pikachu line | `..._PIKACHU` | bits 4/5 → symbol 4 (Pikachu) |
| `0x020` | Pikachu Line -Ultra +Safari Ditto Clefairy | `..._PIKACHU_BONUS` | bits 4/5 → Pikachu |
| `0x040` | Rupee line | `..._RUPEE` | bits 6/7 → symbol 5 (Rupee) |
| `0x080` | Rupee Line -Safari +Premier Shiny Clefairy | `..._RUPEE_BONUS` | bits 6/7 → Rupee |
| `0x200` | Red7s Line | `..._RED7_BONUS` | bit 9 → symbol 0 (Red7) |

Evidence for the bit-to-symbol mapping:

- `SlotsMinigame_GetSymbolFromFlags` (`ov101_021D1A28.c:4560-4586`):
  - bits 0/1 → Replay
  - bits 2/3 → Cherry
  - bits 4/5 → Pikachu
  - bits 6/7 → Rupee
  - bit 8 → Galactic
  - bit 9 → Red7
- `SlotsMinigame_GetSymbolVariantFromFlags`
  (`ov101_021D1A28.c:4714-4734`) maps the same pairs to ball variants.

Naming caution: the observation calls the table `PAYOUT`, but these masks are
not coin payouts. The existing field `symbolSelectionFlags` is already a good
name. If an enum is added, prefer:

- `SlotsMinigame_SymbolSelection` with `SLOTSMINIGAME_SYMBOL_SELECTION_*`, or
- `SlotsMinigame_SymbolOutcome` with `SLOTSMINIGAME_SYMBOL_OUTCOME_*`.

Do not use `SlotsMinigame_Payout`; that would conflict with the real payout
fields and functions.

Also note that the observation table is incomplete: masks `0x008`, `0x100`,
and combinations are not listed. The enum should document only the observed
masks and should not claim to enumerate every valid bit combination.

### 5.8 Round state and Clefairy play state

These two observation tables are **not** direct renames of existing enums.
They are views of the 64-entry `Overlay101State.state` machine.

#### `SymbolDebugState` → possible `SlotsMinigame_RoundState`

**Confidence: medium** for the mapping, **low** for adding the enum.

| Observed value | Observation | Current play-state function |
|---:|---|---|
| 7 | NormalSlots | `SlotsMinigame_PlayState_EvaluatePaylines` |
| 32 | ClefairyClapping | `SlotsMinigame_PlayState_EvaluateThreeCoinPaylines` |
| 50 | ClefairyPointingBonus | `SlotsMinigame_PlayState_EvaluateBonusPayline` |

Evidence: the `sSlotsMinigame_PlayStateFuncs[64]` table
(`ov101_021D1A28.c:1560-1625`) places those functions at exactly those
indices. The observed labels describe the round phase at the moment the
symbol-debug log is emitted, not the function's only responsibility.

Candidate enum if the team wants it:

```c
typedef enum {
    SLOTSMINIGAME_ROUND_STATE_NORMAL = 7,
    SLOTSMINIGAME_ROUND_STATE_BONUS_CLAPPING = 32,
    SLOTSMINIGAME_ROUND_STATE_BONUS_POINTING = 50,
} SlotsMinigame_RoundState;
```

Recommendation: **defer**. Only three of 64 states are covered, and the values
are state-machine indices, not a complete round-type domain. The existing
`SlotsMinigame_PlayState_*` names already describe the functions at those
indices. If a human wants a complete solution, a full `SlotsMinigame_PlayState`
enum for all 64 states is the cleaner refactor, but that is beyond a rename
operation.

#### `ClefairyPlayState` → possible `SlotsMinigame_ClefairyPlayState`

**Confidence: medium** for the value mapping, **low** for using it as an enum.

| Observed value | Observation | Current play-state function |
|---:|---|---|
| 20 | Initialising Clefairy | `SlotsMinigame_PlayState_WaitForClefairyFlagWin` |
| 22 | SkipWaitingToClapFromReplay | `SlotsMinigame_PlayState_WaitForSymbolFlagWin` |
| 26 | WaitingToClap | `SlotsMinigame_PlayState_WaitForThreeCoinWager` |
| 29 | Clapping | `SlotsMinigame_PlayState_WaitForThreeCoinLuckyStop` |
| 34 | ClappingFailure | `SlotsMinigame_PlayState_WaitForThreeCoinNoWin` |
| 40 | ApplaudingTriple7ToPointingBonus | `SlotsMinigame_PlayState_WaitForThreeCoinBigWinPayout` |
| 42 | PointingRoundStreakContinues | `SlotsMinigame_PlayState_InitBonusRound` |
| 43 | DirectionsIgnored | `SlotsMinigame_PlayState_InitBonusSpin` |
| 44 | WaitingToPoint | `SlotsMinigame_PlayState_WaitForBonusWager` |
| 48 | Pointing | `SlotsMinigame_PlayState_BonusLuckyStopInput` |
| 53 | Payout/Celebrating | `SlotsMinigame_PlayState_WaitForBonusPayout` |
| 56 | PikachuRally | `SlotsMinigame_PlayState_WaitForBonusChanceFailure` |
| 58 | BonusRoundStreakEnd | `SlotsMinigame_PlayState_FinishBonus` |

These are behavioural labels observed while the main play state was at those
indices. Some are close to the function names, but several are not literal:
state 20 is a wait-for-Clefairy-flag-win state, state 22 is a
wait-for-symbol-flag-win state, state 26 is a three-coin wager state, and state
43 is the bonus-spin initializer. Naming them `CLEFAIRY_PLAY_STATE_INIT`, etc.
would create a second, partial vocabulary alongside the existing play-state
function names.

Recommendation: **defer**. If the team wants these labels, add them as a
documented “observed phase” enum rather than a replacement for
`Overlay101State.state`, and make clear that they are not the Clefairy sprite
animation states. The more valuable Clefairy rename is 5.4
(`ClefairyState` → `ClefairyAnimation`), which removes the ambiguity.

### 5.9 Payline mask and payline enum

**Confidence: medium-high.**

The observation's “supposed win lines” section (`observation.md:93-99`) and the
payline checks support naming the five paylines and the `winningLines` mask.

Current `SlotsMinigame_Payline` is an index enum with values 0-5
(`include/enums.h:63-70`). `SlotsMinigame_GetWinningLines` sets bits in this
order:

| Bit | Current payline index | Proposed member |
|---:|---:|---|
| 0 | `SLOTSMINIGAME_PAYLINE_00` | `SLOTSMINIGAME_PAYLINE_MIDDLE` |
| 1 | `..._01` | `..._TOP` |
| 2 | `..._02` | `..._BOTTOM` |
| 3 | `..._03` | `..._DIAGONAL_DOWN` |
| 4 | `..._04` | `..._DIAGONAL_UP` |
| 5 | `..._05` | `..._COUNT` |

Evidence:

- `SlotsMinigame_GetWinningLines` sets bit 1 for top, bit 0 for middle, bit 2
  for bottom, bit 3 for diagonal down, and bit 4 for diagonal up
  (`ov101_021D1A28.c:4654-4697`).
- `SlotsMinigame_GetPayout` loops from payline 0 and shifts `winningLines`
  (`ov101_021D1A28.c:4810-4824`), confirming the index/bit correspondence.
- The individual checks are `CheckTopPayline`, `CheckMiddlePayline`,
  `CheckBottomPayline`, `CheckDiagonalDownPayline`, and
  `CheckDiagonalUpPayline`.

Also propose `Overlay101State.winningLines` → `winningPaylineMask` (medium-high).
This is not in the observation tables but follows directly from the code and
makes the bit-mask role explicit.

## 6. Additional code-evidence renames

These are not required by `observation.md`, but the observation's symbol and
flag tables expose them.

### 6.1 `symbol2Weights` … `symbol5Weights`

**Confidence: medium-high.**

`SlotsMinigame_SymbolFlagWeights` currently has four fields named by an
apparent symbol number (`include/overlay101/struct_ov101_021D95C8.h:6-11`).
`SlotsMinigame_SelectSymbolFlagsFromLCRNG` uses them in this order:

| Current field | Bits set | Symbol selected by `GetSymbolFromFlags` | Proposed |
|---|---:|---|---|
| `symbol2Weights` | 3/2 | symbol 3, Cherry | `cherryWeights` |
| `symbol3Weights` | 7/6 | symbol 5, Rupee | `rupeeWeights` |
| `symbol4Weights` | 5/4 | symbol 4, Pikachu | `pikachuWeights` |
| `symbol5Weights` | 1/0 | symbol 2, Replay | `replayWeights` |

Evidence: `ov101_021D1A28.c:2921-2964` and
`ov101_021D1A28.c:4560-4586`. This is a genuine misname: the field numbers do
not match the symbol IDs they produce. Apply it with parent scoping because
`symbol2Weights` etc. also appear in the `sSlotsMinigame_SymbolFlagPairs`
initializers in `ov101_021D94D8.c:125-162`.

### 6.2 `sSlotsMinigame_AnimationVariants`

**Confidence: medium-high.**

The table is a `[slotMachineVariant][reelStopPattern][clefairyVariant]` weight
table (`include/overlay101/const_ov101_021D9784.h:8`;
`ov101_021D94D8.c:233-336`). `sSlotsMinigame_ClefairyVariantWeights` is more
descriptive. This is optional and should be grouped with the Clefairy variant
rename.

### 6.3 `SlotsMinigame_5To50x7x4` and `sSlotsMinigame_SymbolCombinationWeights`

**Confidence: medium.**

The struct holds a probability, a symbol, and a reel-stop pattern
(`include/overlay101/struct_ov101_021D9934.h:6-10`). The name
`SlotsMinigame_5To50x7x4` describes the table dimensions, not the record.
Possible names:

- `SlotsMinigame_SymbolCombinationWeight`
- `sSlotsMinigame_SymbolCombinationWeights` → `sSlotsMinigame_ReelStopPatternWeights`

This is outside the observation's core tables and can be deferred.

## 7. What not to rename

1. **`SlotsMinigame_LoadPalette`.** The observation says it is used for light
   flashing, but the function is a general palette upload helper
   (`ov101_021D1A28.c:3973`). Renaming it to `FlashLights` would hide its
   general role. A comment or a call-site wrapper would be better.
2. **`SlotsMinigame_StopPaylinePaletteKeyframeAnimation`.** The observation says
   it is called when inserting coins, but the name accurately describes what
   it does. This is a call-site observation, not a misname.
3. **`SlotsMinigame_PlayState_*` names.** These are prior-work names for the
   64-state machine. The observation's `ClefairyPlayState` labels are
   behavioural and partial; do not replace the existing function names without
   a full state-machine naming review.
4. **`symbolSelectionFlags`.** The observation calls the debug table
   `SymbolDebugFlags`, but the current field name is better. Do not rename it
   to `Payout` or `DebugFlags`.
5. **`bonusPayout`, `bonusSpinCount`, `currentPayout`, `totalPayout`.**
   These are real coin or statistics values. Only `bonusPayoutCounter` is the
   streak candidate.
6. **The two symbol enums.** `SlotsMinigame_ReelSymbol` and
   `SlotsMinigame_Symbol` are redundant but separate. Do not merge them in a
   rename operation; the rules explicitly forbid merging redundant enums.
7. **`SlotsMinigame_GetSymbolFromFlags`.** Keep it. Only the variant helper
   should become `GetBallFromFlags` when the ball enum is renamed.

## 8. Risks and implementation notes

### 8.1 Token-wide renames

`WinSymbolPopup`, `Lever`, and `Curtain` appear in many identifiers and in
comments or debug strings. Use token-boundary replacement and inspect the diff.
Do not replace substrings inside unrelated words.

### 8.2 Parent-scoped field renames

`hasWin`, `bonusPayoutCounter`, `symbolVariant`, `clefairyState`, and the
weight fields are struct members. Rename them with parent-type or
variable scoping. In particular:

- `Overlay101State.bonusPayoutCounter` is a count.
- `Overlay101_AnimationManager.bonusPayoutCounter` is an animation-manager
  pointer.
- `SlotsMinigame_Play_ClefairyContext.state` is an animation state, not the
  main play state.
- `SlotsMinigame_Play_WinSymbolPopupContext.state` is the popup animation
  state.

### 8.3 Enum-constant collisions

Do not rename both symbol enums to the same `SLOTSMINIGAME_SYMBOL_*` prefix.
Keep `SLOTSMINIGAME_REEL_SYMBOL_*` for `SlotsMinigame_ReelSymbol` and
`SLOTSMINIGAME_SYMBOL_*` for `SlotsMinigame_Symbol`.

### 8.4 Observation/code conflicts

- `SymbolDebugFlags` descriptions of ball bonuses do not match
  `GetSymbolVariantFromFlags` cleanly. Treat the observation's ball claims as
  runtime observations, not as a specification for the flag enum.
- `ClefairyPlayState` values are play-state indices, not Clefairy animation
  states.
- `SymbolDebugState` covers only three of the 64 play states.
- `bonusCounter` has no exact identifier in the current tree.

### 8.5 Scope of a rename-only Transform

A future Transform should not add large new enums or convert all `state`
literals to enum constants. That would be a structural change, not a rename.
The safe subset is the token and member renames in section 9.

## 9. Suggested subset for a future Transform

### Tier A — high-confidence, low-risk renames

1. `WinSymbolPopup` → `BallBonusChance` across overlay101.
2. `Lever` → `PokeBallEffect` across overlay101.
3. `Curtain` → `PikachuRally` for the manager/context/functions; leave the two
   sprite fields for a separate review.
4. `Overlay101State.hasWin` → `hasWon`.
5. `Overlay101State.bonusPayoutCounter` → `bonusStreak`.
6. Symbol enum members in both symbol enums (section 5.1).
7. `SlotsMinigame_SymbolVariant` → `SlotsMinigame_Ball` plus ball members and
   `symbolVariant` fields (section 5.2).
8. `SlotsMinigame_ClefairyVariant` members (section 5.3).
9. `SlotsMinigame_ClefairyState` → `SlotsMinigame_ClefairyAnimation` plus
   members, setter, context field, and input-sequence field (section 5.4).

### Tier B — medium-confidence, still rename-shaped

10. Descriptive `BallBonusChanceState` members (section 5.5).
11. `SlotsMinigame_DesiredSequence` enum and `inputSequenceVariant` →
    `desiredSequence` (section 5.6).
12. `symbol2Weights` … `symbol5Weights` → symbol-name weights (section 6.1).
13. `winningLines` → `winningPaylineMask` and descriptive payline members
    (section 5.9).
14. `bonusRounds` → `bestBonusStreak` (optional, section 4.5).
15. `sSlotsMinigame_AnimationVariants` →
    `sSlotsMinigame_ClefairyVariantWeights` (optional).

### Tier C — defer or review separately

16. `SlotsMinigame_RoundState` partial enum.
17. `SlotsMinigame_ClefairyPlayState` partial enum.
18. `SlotsMinigame_SymbolSelection` outcome enum.
19. Any merge of `SlotsMinigame_ReelSymbol` and `SlotsMinigame_Symbol`.
20. Renaming `LoadPalette` or `StopPaylinePaletteKeyframeAnimation`.
21. Renaming the curtain sprite fields without confirming the sprite identity.

## 10. Open questions for the human reviewer

1. Should the popup be `BallBonusChance` exactly, or is `BallBonusPopup` a
   better description of the animation object?
2. Should `bonusPayoutCounter` become `bonusStreak`, and should
   `Overlay101_AnimationManager.bonusPayoutCounter` become
   `bonusStreakDisplay` in the same change?
3. Should `bonusRounds` become `bestBonusStreak` or remain as the
   DTO/save-facing name?
4. Should the two symbol enums stay separate (required by the rules) with
   distinct prefixes, or should `SlotsMinigame_Symbol` become
   `SlotsMinigame_SymbolIndex` to make the distinction explicit?
5. Should the `SymbolDebugFlags` enum use `SymbolSelection` rather than the
   observation's `Payout` label?
6. Are the `Curtain` sprites actually Pikachu, or should only the manager and
   functions be renamed to `PikachuRally`?
7. Are the partial `RoundState` and `ClefairyPlayState` enums worth adding, or
   should the existing play-state function names remain the only vocabulary?

## 11. Verification

- No source, header, `symbols.json`, `logging.json`, build file, or Git state
  was modified.
- Only new files were created under `ai-tmp`:
  - `ai-tmp/26-overlay101-naming-plan.md`
  - `ai-tmp/27-overlay101-naming-assessment.md`
- `git status --short` should show only these untracked files.
- No `make check` was run because no source or build input changed. A future
  destructive rename must run `clang-format` and `make check`, and must pass
  SHA-sum verification before review.

Per `AGENTS.md`, a human must understand and be able to explain every rename
before any of this is submitted. Do not publish AI-written PR descriptions,
commit messages, issue comments, or reviewer responses.
