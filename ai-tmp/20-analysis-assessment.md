# Naming Assessment: `src/overlay101/ov101_021D1A28.c`

## 1. Executive Summary

`ov101_021D1A28.c` is the slots-minigame play logic. It contains:

- A 64-entry play-state table indexed by `Overlay101State.state`.
- A 5-entry reel-task table indexed by `SlotsMinigame_ReelTask.state`.
- A 13-entry animation-state table selected by `SlotsMinigame_SetAnimationState`.
- Six input-sequence variants for the Clefairy skill-stop prompt.
- Reel-window tilemap coordinates.
- Payline palette loading, blending, keyframe animation, and fade tasks.

The inventory in `ai-tmp/18-1A28-functions.txt` has 212 entries. 67 already
appear in `symbols.json` as named functions, leaving 145 inventory entries
without a current name. Most of the remaining code falls into five groups:

1. Play-state functions.
2. Reel-task skill-stop target helpers.
3. Animation-manager step callbacks.
4. Palette/payline helpers and callbacks.
5. Parameters and struct members.

The strongest proposals are the play-state table, reel-task table, input
sequence table, palette helpers, and the file-scope data names. The most
ambiguous proposals are the mid-game play states (`16`-`24`), the bonus-chance
end states (`54`-`58`), and the exact gameplay term for reel symbol `3`.

## 2. Evidence and Constraints

- `Overlay101State` already has descriptive members such as `state`,
  `nextState`, `isBonusSpin`, `remainingBonusSpins`, `bonusPayout`,
  `winChanceThreshold`, `skillStopActive`, and `inputSequenceVariant`.
- `SlotsMinigame_ReelTask` members were already renamed by prior work:
  `state`, `done`, `bounceOffset`, `bounceFrame`, `reelIndex`,
  `targetOffset`, `remainingSteps`, `task`, and `overlayState`.
- `SlotsMinigame_AnimationManager_Context` and
  `SlotsMinigame_PlayTask_AnimationManager_UserData` were already named.
- `symbols.json` already names the reel-task state functions, probability
  helpers, payline checks, input-sequence helpers, and palette data loaders.
- Prior work names are treated as fixed. This report does **not** propose
  changing them, even where a different name might read better.

## 3. Exported Entry Points and File-Scope Data

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `ov101_021D1A28` | `SlotsMinigame_Play_Start` | Initializes reel positions, starts three reel tasks, the play task, the animation-manager task, and loads raw palettes. Called from `SlotsMinigame_Init` in `ov101_021D0D80.c`. | high |
| `ov101_021D1A4C` | `SlotsMinigame_Play_End` | Stops reel tasks, play task, animation-manager task, and releases palette data. Called from `SlotsMinigame_Exit`. | high |
| `ov101_021D1AAC` | `SlotsMinigame_Play_Update` | Dispatches the play-state table until a state returns `2`, then reports exit. Called once per application frame. | high |
| `ov101_021D1A68` | `SlotsMinigame_RandomizeReelPositions` | Chooses a random offset `0..20` per reel and derives the fixed-point reel position. | high |
| `Unk_ov101_021D8838` | `sSlotsMinigame_PlayStateFuncs` | 64-entry table indexed by `overlayState->state`. | high |
| `Unk_ov101_021D86C4` | `sSlotsMinigame_ReelTaskFuncs` | 5-entry table indexed by `reelTask->state`. | high |
| `Unk_ov101_021D87A8` | `sSlotsMinigame_InputSequenceVariants` | Six entries mapping a variant to three button inputs and three Clefairy states. | high |
| `Unk_ov101_021D8740` | `sSlotsMinigame_ReelWindowTilemapCoords` | `[3][2]` coordinates used by `SlotsMinigame_SetReelWindowHighlighted` and `SlotsMinigame_SetReelWindowNormal`. | high |
| `Unk_ov101_021D9E60` | `sSlotsMinigame_PaylinePaletteSlots` | Maps each payline to the BG palette slot used for that payline. | high |
| `Unk_ov101_021D86B0` | `sSlotsMinigame_PaylinePaletteAnimationFuncs` | `OverworldAnimManagerFuncs` for the per-payline highlight animation. | high |
| `Unk_ov101_021D8700` | `sSlotsMinigame_PaylinePaletteKeyframeAnimationFuncs` | `OverworldAnimManagerFuncs` for the long payline keyframe animation. | high |
| `Unk_ov101_021D8938` | `sSlotsMinigame_PaylinePaletteKeyframes` | Keyframe sequence for payline palette highlights. | high |

## 4. Play-State Machine

`ov101_021D1AAC` repeatedly calls
`sSlotsMinigame_PlayStateFuncs[overlayState->state](overlayState)`. A return of
`1` means "run the next state immediately"; `0` means "wait for the next
frame"; `2` means "exit the play loop".

The names below use the `SlotsMinigame_PlayState_` prefix to distinguish state
functions from the existing `SlotsMinigame_Play_*` and
`SlotsMinigame_PlayTask_*` helpers.

| State | Current | Proposed | Confidence | Evidence |
|---:|---|---|---|---|
| 0 | `ov101_021D1AD0` | `SlotsMinigame_PlayState_InitRound` | high | Resets payout, reel speed, symbol flags, and bonus flag; sets reel windows normal; resets paylines; starts payline animation; branches to message states for `coins == 0`, `coins < 3`, or `coins >= 50000`; otherwise state `1`. |
| 1 | `ov101_021D1B40` | `SlotsMinigame_PlayState_WaitForWager` | high | START exits; X deducts 3 coins, records spend, stops payline animation, highlights paylines, state `2`. |
| 2 | `ov101_021D1B9C` | `SlotsMinigame_PlayState_ConfirmWager` | high | START refunds 3 and exits; DOWN or X confirms and goes to state `3`. |
| 3 | `ov101_021D1BD0` | `SlotsMinigame_PlayState_StartSpin` | high | Selects symbol flags from LCRNG, increments spin counters, sets `hasWin`, chooses symbol variant, starts reel stop, clears input, sets button states, state `4`. |
| 4 | `ov101_021D1C9C` | `SlotsMinigame_PlayState_WaitForSkillStop` | high | Eight-frame delay, then state `5`. |
| 5 | `ov101_021D1CBC` | `SlotsMinigame_PlayState_SkillStopInput` | high | Y/B/A stop reels 0/1/2, append input sequence, highlight reel window, update reel task state; all three pressed -> state `6`. |
| 6 | `ov101_021D1DB4` | `SlotsMinigame_PlayState_WaitForReels` | high | Waits until all reel tasks are done; resets paylines; state `7`. |
| 7 | `ov101_021D1DEC` | `SlotsMinigame_PlayState_EvaluatePaylines` | high | Calls `SlotsMinigame_GetWinningLines`; branches to states `8`, `10`, `12`, `14`, `16`, `19`, or `21` based on winning symbol and symbol flags. |
| 8 | `ov101_021D1E54` | `SlotsMinigame_PlayState_NoWin` | high | Resets paylines, clears timer, state `9`. |
| 9 | `ov101_021D1E68` | `SlotsMinigame_PlayState_WaitForNoWin` | high | Eight-frame wait, then state `0`. |
| 10 | `ov101_021D1E84` | `SlotsMinigame_PlayState_NoWinWithSymbolFlags` | medium | No payline win, but `symbolSelectionFlags != 0`; resets paylines, animation state `2`, state `11`. |
| 11 | `ov101_021D1E9C` | `SlotsMinigame_PlayState_WaitForNoWinAnimation` | high | Waits for animation done, resets animation to `0`, state `0`. |
| 12 | `ov101_021D1EBC` | `SlotsMinigame_PlayState_Win` | high | Computes payout, adds to total, starts payout collection, animation state `11`, state `13`. |
| 13 | `ov101_021D1EEC` | `SlotsMinigame_PlayState_WaitForWinPayout` | high | At 30 frames sets animation `2`; after payout and animation done, state `0`. |
| 14 | `ov101_021D1F34` | `SlotsMinigame_PlayState_ClefairyWin` | high | Winning symbol is Clefairy; payout zero, starts payout collection, animation `11`, state `15`. |
| 15 | `ov101_021D1F54` | `SlotsMinigame_PlayState_WaitForClefairyBonusSpin` | high | At 15 frames sets animation `2`; after payout and animation done, state `3` for a free respin. |
| 16 | `ov101_021D1FA0` | `SlotsMinigame_PlayState_NoPaylineWinWithWinFlags` | medium | No payline win but high symbol flags present; resets paylines, selects reel stop pattern and Clefairy variant, animation `11`, state `17`. |
| 17 | `ov101_021D1FC8` | `SlotsMinigame_PlayState_StartWinFlagsAnimation` | medium | Eight-frame wait, animation `3`, BGM `BGM_ATARI`, state `18`. |
| 18 | `ov101_021D1FF4` | `SlotsMinigame_PlayState_WaitForWinFlagsAnimation` | medium | Waits for animation done, state `23`. |
| 19 | `ov101_021D200C` | `SlotsMinigame_PlayState_ClefairyFlagWin` | medium | High flag includes bit 1 (Clefairy pair); payout, reel stop pattern, Clefairy variant, animation `11`, state `20`. |
| 20 | `ov101_021D203C` | `SlotsMinigame_PlayState_WaitForClefairyFlagWin` | medium | At 30 frames animation `3`, BGM `BGM_ATARI`; after payout and animation done, state `23`. |
| 21 | `ov101_021D2088` | `SlotsMinigame_PlayState_SymbolFlagWin` | medium | High flags without bit 1; payout, reel stop pattern, Clefairy variant, animation `11`, state `22`. |
| 22 | `ov101_021D20B0` | `SlotsMinigame_PlayState_WaitForSymbolFlagWin` | medium | At 8 frames animation `3`, BGM `BGM_ATARI`; after payout and animation done, state `24`. |
| 23 | `ov101_021D20FC` | `SlotsMinigame_PlayState_EnterThreeCoinMode` | high | Sets state `25`, the three-coin round initializer. |
| 24 | `ov101_021D2114` | `SlotsMinigame_PlayState_StartFreeThreeCoinSpin` | medium | Sets state `28`, skipping the three-coin wager states. |
| 25 | `ov101_021D212C` | `SlotsMinigame_PlayState_InitThreeCoinRound` | high | Three-coin analogue of state `0`: resets windows/paylines, starts payline animation, animation `7`, coin checks, state `26`. |
| 26 | `ov101_021D2198` | `SlotsMinigame_PlayState_WaitForThreeCoinWager` | high | START exits; X deducts 3 coins, state `27`. |
| 27 | `ov101_021D21F4` | `SlotsMinigame_PlayState_ConfirmThreeCoinWager` | high | START refunds 3 and exits; DOWN or X confirms, state `28`. |
| 28 | `ov101_021D2228` | `SlotsMinigame_PlayState_StartThreeCoinSpin` | high | Selects symbol flags, sets `hasWin`, starts reels, clears input, animation `9`, state `29`. |
| 29 | `ov101_021D22D0` | `SlotsMinigame_PlayState_WaitForThreeCoinSkillStop` | high | Eight-frame wait, state `30`. |
| 30 | `ov101_021D22F0` | `SlotsMinigame_PlayState_ThreeCoinSkillStopInput` | high | Y/B/A stop reels, append input, highlight windows; all pressed -> state `31`. |
| 31 | `ov101_021D23E8` | `SlotsMinigame_PlayState_WaitForThreeCoinReels` | high | Waits for reel tasks, resets paylines, state `32`. |
| 32 | `ov101_021D2420` | `SlotsMinigame_PlayState_EvaluateThreeCoinPaylines` | high | Calls `SlotsMinigame_GetWinningLines`; branches to `33`, `35`, `37`, or `39`. |
| 33 | `ov101_021D2464` | `SlotsMinigame_PlayState_ThreeCoinNoWin` | high | Resets paylines, animation `7`, state `34`. |
| 34 | `ov101_021D2480` | `SlotsMinigame_PlayState_WaitForThreeCoinNoWin` | high | Eight-frame wait, state `25`. |
| 35 | `ov101_021D24A0` | `SlotsMinigame_PlayState_ThreeCoinWin` | high | Computes payout, starts payout collection, animation `10`, state `36`. |
| 36 | `ov101_021D24D0` | `SlotsMinigame_PlayState_WaitForThreeCoinWinPayout` | high | After payout, animation `7`, state `25`. |
| 37 | `ov101_021D24F0` | `SlotsMinigame_PlayState_ThreeCoinClefairyWin` | high | Clefairy win; payout zero, animation `10`, state `38`. |
| 38 | `ov101_021D2510` | `SlotsMinigame_PlayState_WaitForThreeCoinClefairyBonusSpin` | high | After 15 frames and payout, animation `7`, resets paylines, state `28` for a free spin. |
| 39 | `ov101_021D254C` | `SlotsMinigame_PlayState_ThreeCoinBigWin` | medium-high | Flags bits 8/9; payout, animation `10`, reel-window fade-in, BGM `BGM_00ATARI`, starts win-line animation, state `40`. |
| 40 | `ov101_021D2598` | `SlotsMinigame_PlayState_WaitForThreeCoinBigWinPayout` | high | After payout, finishes win-line animation, animation `7`, state `41`. |
| 41 | `ov101_021D25C4` | `SlotsMinigame_PlayState_StartBonus` | high | Initializes bonus displays, resets bonus counters, `isBonusSpin = 1`, state `42`. |
| 42 | `ov101_021D25DC` | `SlotsMinigame_PlayState_InitBonusRound` | high | Sets remaining bonus spins to 16, clears bonus flags, rolls the 50/70/90 chance, state `43`. |
| 43 | `ov101_021D2628` | `SlotsMinigame_PlayState_InitBonusSpin` | high | Decrements remaining spins, resets windows/paylines, starts payline animation, animation `7`, state `44`; coin checks. |
| 44 | `ov101_021D269C` | `SlotsMinigame_PlayState_WaitForBonusWager` | high | START exits; X spends 1 coin, state `45`. |
| 45 | `ov101_021D2704` | `SlotsMinigame_PlayState_ConfirmBonusWager` | high | START refunds 1 and exits; DOWN or X confirms, state `46`. |
| 46 | `ov101_021D2738` | `SlotsMinigame_PlayState_StartBonusSpin` | high | Sets `symbolSelectionFlags = 1`, starts reels, clears input, state `47`; rolls bonus win/miss flags and flashes palette. |
| 47 | `ov101_021D2828` | `SlotsMinigame_PlayState_WaitForBonusSkillStop` | high | Eight-frame wait, animation `6`, state `48`. |
| 48 | `ov101_021D2850` | `SlotsMinigame_PlayState_BonusSkillStopInput` | high | Y/B/A stop reels, append input, validate against random sequence; all pressed -> state `49`. |
| 49 | `ov101_021D2950` | `SlotsMinigame_PlayState_WaitForBonusReels` | high | Waits for reel tasks, resets paylines, state `50`. |
| 50 | `ov101_021D2988` | `SlotsMinigame_PlayState_EvaluateBonusPayline` | high | Checks only the middle payline; no win -> state `51`; win -> state `52`. |
| 51 | `ov101_021D29C0` | `SlotsMinigame_PlayState_BonusNoWin` | high | Resets paylines, animation `7`; if last spin -> state `54`, else state `43`. |
| 52 | `ov101_021D29E4` | `SlotsMinigame_PlayState_BonusWin` | high | Uses `sSlotsMinigame_BonusLinePayouts`, starts payout, animation `10`, state `53`. |
| 53 | `ov101_021D2A18` | `SlotsMinigame_PlayState_WaitForBonusPayout` | high | After payout, animation `7`; if last spin -> state `54`, else state `43`. |
| 54 | `ov101_021D2A44` | `SlotsMinigame_PlayState_EndBonusSpins` | high | Decrements remaining spins to zero; if chance failed and no miss, animation `8`, state `58`; otherwise state `55`. |
| 55 | `ov101_021D2A78` | `SlotsMinigame_PlayState_ResolveBonusChance` | medium-high | Reduces threshold and selects a probability outcome; no underflow -> animation `5`, state `56`; weight-1 underflow -> animation `12`, state `57`; otherwise Clefairy cry and state `42`. |
| 56 | `ov101_021D2AC8` | `SlotsMinigame_PlayState_WaitForBonusChanceFailure` | medium | Waits for animation done, then state `42`. |
| 57 | `ov101_021D2AE0` | `SlotsMinigame_PlayState_WaitForBonusChanceSuccess` | medium | Waits for animation done, then state `42`. |
| 58 | `ov101_021D2AF8` | `SlotsMinigame_PlayState_FinishBonus` | high | Updates best bonus rounds, changes BGM to `BGM_FIELD`, fades out, state `0`. |
| 59 | `ov101_021D2B28` | `SlotsMinigame_PlayState_ShowNeedThreeCoinsMessage` | medium-high | Reached when `coins < 3`; draws message box `0`; state `62`. Exact message text was not read. |
| 60 | `ov101_021D2B3C` | `SlotsMinigame_PlayState_ShowNoCoinsMessage` | medium-high | Reached when `coins == 0`; draws message box `2`; state `62`. |
| 61 | `ov101_021D2B50` | `SlotsMinigame_PlayState_ShowCoinLimitMessage` | medium-high | Reached when `coins >= 50000`; draws message box `1`; state `62`. |
| 62 | `ov101_021D2B64` | `SlotsMinigame_PlayState_WaitForMessageDismiss` | high | Waits for A/B, frees message box, jumps to `nextState`. |
| 63 | `SlotsMinigame_Play_Exit` | *(already named)* | — | Finishes payline animation and returns `2` to exit. Do not rename. |

### 4.1 Notes on ambiguous play states

- States `16`-`24` depend on `symbolSelectionFlags` bits that represent intended
  symbol outcomes rather than the final payline result. The proposed names
  describe the observed flow, not necessarily the original designer's term.
- State `19` is called "ClefairyFlagWin" because it is selected when bit `1`
  is set; `GetSymbolFromFlags` maps bits `0/1` to symbol `2`, which is
  Clefairy in this minigame.
- State `24` is called "StartFreeThreeCoinSpin" because it jumps directly to
  state `28`, bypassing the three-coin wager states `25`-`27`.
- States `56`/`57` both return to state `42`; they differ only in which
  animation (`5` or `12`) must finish. The failure/success labels come from the
  animation and probability branches, not from a named enum.
- States `59`-`61` are message states. The condition-to-message mapping is
  clear, but the actual message strings live in a message bank and were not
  read. If exact wording matters, verify the bank before applying the names.

## 5. Reel-Task State Machine and Skill-Stop Helpers

`UnkStruct_ov101_021D2D88` is the per-reel task context. Its members are
already named, so only the struct name changes.

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `UnkStruct_ov101_021D2D88` | `SlotsMinigame_ReelTask` | Per-reel context with state, done flag, bounce fields, reel index, target offset, remaining steps, task, and overlay state. | high |

### 5.1 Reel-task dispatch and target selection

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `ov101_021D2D88` | `SlotsMinigame_ReelTask_SelectSkillStopTarget` | Dispatches to per-reel normal-spin target selection based on `reelIndex`. | high |
| `ov101_021D2DC0` | `SlotsMinigame_ReelTask_SelectBonusSkillStopTarget` | Bonus-spin analogue; selects a target symbol and calls the shared middle-line finder. | high |
| `ov101_021D2DE0` | `SlotsMinigame_ReelTask_SelectSkillStopTargetForReel0` | Reel 0 normal-spin selection; chooses visible-window or stop-order search. | high |
| `ov101_021D2E1C` | `SlotsMinigame_ReelTask_SelectSkillStopTargetForReel1` | Reel 1 normal-spin selection; same structure as reel 2. | high |
| `ov101_021D2E58` | `SlotsMinigame_ReelTask_SelectSkillStopTargetForReel2` | Reel 2 normal-spin selection; identical to reel 1. | high |
| `ov101_021D2E94` | `SlotsMinigame_ReelTask_FindTargetSymbolForReel0` | Searches the visible window first, then ahead; used when the other reels are still spinning. | medium-high |
| `ov101_021D2FAC` | `SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel0` | Uses `GetCandidateTargetOffsets` and searches candidate offsets in a stop-order-dependent sequence. | medium |
| `ov101_021D32EC` | `SlotsMinigame_ReelTask_FindTargetSymbolForReel1Or2` | Visible-window search for reels 1/2; chooses a target offset and remaining steps. | medium-high |
| `ov101_021D3394` | `SlotsMinigame_ReelTask_FindTargetSymbolWithStopOrderForReel1Or2` | Candidate-offset search for reels 1/2. | medium |
| `ov101_021D3738` | `SlotsMinigame_ReelTask_FindBonusTargetSymbol` | Searches for the target symbol on the middle line (offset `2`) during bonus spins. | high |
| `ov101_021D3780` | `SlotsMinigame_ReelTask_SelectNonWinningStop` | Finds a stop that does **not** produce a payline win; used for normal spins. | high |
| `ov101_021D3830` | `SlotsMinigame_ReelTask_SelectNonWinningBonusStop` | Finds a stop that does not produce a middle-line win; used for bonus spins. | high |
| `ov101_021D38E4` | `SlotsMinigame_CountStoppedReels` | Counts `buttonStates[i] != 1`, i.e. reels that are no longer waiting for input. | high |
| `ov101_021D38FC` | `SlotsMinigame_ReelTask_AreOtherReelsSpinning` | Returns true only when the other two `buttonStates` are still `1` (still spinning). | high |
| `ov101_021D394C` | `SlotsMinigame_ReelTask_GetCandidateTargetOffsets` | Computes up to three candidate target offsets from the other reels' target offsets. | high |
| `ov101_021D3AF0` | `SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window` | Returns true if symbol `3` appears at the shifted offsets in reel 0's window. | medium-high |
| `ov101_021D3B34` | `SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid` | Returns true if the target symbol is `3`, or if reel 0's window has no `3`; used to accept a candidate stop. | medium |
| `ov101_021D3B50` | `SlotsMinigame_ReelTask_WouldReel0StopWin` | Checks all five paylines for a win if reel 0 stops at a candidate offset. | medium-high |
| `ov101_021D3C9C` | `SlotsMinigame_ReelTask_WouldReel1StopWin` | Same check for reel 1. | medium-high |
| `ov101_021D3DD4` | `SlotsMinigame_ReelTask_WouldReel2StopWin` | Same check for reel 2. | medium-high |
| `ov101_021D3F0C` | `SlotsMinigame_ReelTask_WouldReel0StopWinMiddleLine` | Checks only the middle line for reel 0. | medium-high |
| `ov101_021D3F58` | `SlotsMinigame_ReelTask_WouldReel1StopWinMiddleLine` | Checks only the middle line for reel 1. | medium-high |
| `ov101_021D3FA0` | `SlotsMinigame_ReelTask_WouldReel2StopWinMiddleLine` | Checks only the middle line for reel 2. | medium-high |
| `ov101_021D3FE8` | `SlotsMinigame_AdvanceReelPosition` | Adds a fixed-point delta to `reelPositions`, wraps at `21 * 32` symbols, and recomputes `reelOffsets`. | high |
| `ov101_021D4024` | `SlotsMinigame_AdvanceReelToSymbolBoundary` | Advances by at most the requested delta until the next 32-unit symbol boundary; returns the remaining sub-symbol offset. | high |

### 5.2 Symbol `3`

Symbol `3` is treated specially throughout the payline checks: a single `3` on
a payline counts as a win, and `SlotsMinigame_GetWinningLines` does not treat it
as an ordinary three-of-a-kind. The exact in-game name (for example "seven",
"scatter", or "bonus") is not present in the source. The proposed names use
"SpecialSymbol" to avoid inventing a gameplay term. If the team knows the
symbol's official name, replace "SpecialSymbol" with that term.

## 6. Animation-Manager State Tables and Step Callbacks

`SlotsMinigame_SetAnimationState` selects an entry from
`SlotsMinigame_PointerToPointerToAnimationFunction[13]`. Each entry is an array
of step functions; the animation manager advances `step` until a function
returns nonzero or the step array reaches `SlotsMinigame_ReturnZero`.

The existing table name `SlotsMinigame_PointerToPointerToAnimationFunction` is
already established by prior work and is not renamed here.

### 6.1 Animation-state arrays

| State | Current array | Proposed array | Current step callbacks | Confidence |
|---:|---|---|---|---|
| 0 | `Unk_ov101_021D8648` | `sSlotsMinigame_Animation_IdleSteps` | `SlotsMinigame_ReturnZero` | high |
| 1 | `Unk_ov101_021D8690` | `sSlotsMinigame_Animation_StartSpinSteps` | `ov101_021D4844`, `ov101_021D485C`, `ov101_021D4880` | medium-high |
| 2 | `Unk_ov101_021D8678` | `sSlotsMinigame_Animation_HideWinPopupSteps` | `Overlay101_AnimationManager_SetPopupState4`, `SlotsMinigame_FinishAnimationManagerOnPopupDone` | high |
| 3 | `Unk_ov101_021D8714` | `sSlotsMinigame_Animation_WinSteps` | `ov101_021D48E8`, `ov101_021D4900`, `ov101_021D492C`, `ov101_021D4954` | high |
| 4 | `Unk_ov101_021D86EC` | `sSlotsMinigame_Animation_WinNoPopupSteps` | `ov101_021D4978`, `ov101_021D4998`, `ov101_021D49CC`, `ov101_021D49EC` | low (unused state) |
| 5 | `Unk_ov101_021D86A0` | `sSlotsMinigame_Animation_BonusChanceFailedSteps` | `ov101_021D4A10`, `ov101_021D4A30`, `ov101_021D4A5C` | high |
| 6 | `Unk_ov101_021D8684` | `sSlotsMinigame_Animation_BonusInputSequenceSteps` | `ov101_021D4A8C`, `ov101_021D4AB8` | high |
| 7 | `Unk_ov101_021D8654` | `sSlotsMinigame_Animation_IdleClefairySteps` | `ov101_021D4AFC` | high |
| 8 | `Unk_ov101_021D8728` | `sSlotsMinigame_Animation_FinishBonusSteps` | `ov101_021D4B14`, `ov101_021D4B38`, `ov101_021D4B6C`, `ov101_021D4BA0`, `ov101_021D4BC4` | medium-high |
| 9 | `Unk_ov101_021D8664` | `sSlotsMinigame_Animation_ThreeCoinSpinStartSteps` | `ov101_021D4BE8` | high |
| 10 | `Unk_ov101_021D865C` | `sSlotsMinigame_Animation_ThreeCoinWinSteps` | `ov101_021D4C04` | high |
| 11 | `Unk_ov101_021D864C` | `sSlotsMinigame_Animation_WinSymbolPopupSteps` | `ov101_021D4C20` | high |
| 12 | `Unk_ov101_021D8758` | `sSlotsMinigame_Animation_BonusChanceSuccessSteps` | `ov101_021D4C3C`, `ov101_021D4C60`, `ov101_021D4C98`, `ov101_021D4CBC`, `ov101_021D4CEC`, `ov101_021D4D14` | medium-high |

### 6.2 Step callback names

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `ov101_021D4844` | `SlotsMinigame_Animation_StartSpin_InitWinSymbolPopup` | Creates the win-symbol popup manager using `symbolVariant`. | high |
| `ov101_021D485C` | `SlotsMinigame_Animation_StartSpin_SetPopupState1` | Waits for popup, then sets popup state `01`. | high |
| `ov101_021D4880` | `SlotsMinigame_Animation_StartSpin_SetPopupState5` | Waits for popup, then sets popup state `05` and marks done. | high |
| `ov101_021D48E8` | `SlotsMinigame_Animation_Win_SetPopupState2` | Sets popup state `02`. | high |
| `ov101_021D4900` | `SlotsMinigame_Animation_Win_InitLeverAndClefairy` | Creates lever and Clefairy managers after popup done. | high |
| `ov101_021D492C` | `SlotsMinigame_Animation_Win_SetClefairyState1` | Waits for Clefairy, sets state `01`, shows popup. | high |
| `ov101_021D4954` | `SlotsMinigame_Animation_Win_Finish` | Finishes lever and marks done after Clefairy done. | high |
| `ov101_021D4978` | `SlotsMinigame_Animation_WinNoPopup_InitLever` | Creates lever and sets Clefairy state `02`. | medium |
| `ov101_021D4998` | `SlotsMinigame_Animation_WinNoPopup_FinishLeverAndClefairy` | Finishes Clefairy/lever, hides popup, sets popup state `03`. | medium |
| `ov101_021D49CC` | `SlotsMinigame_Animation_WinNoPopup_SetPopupState4` | Waits for popup, sets popup state `04`. | medium |
| `ov101_021D49EC` | `SlotsMinigame_Animation_WinNoPopup_FinishPopup` | Finishes popup and marks done. | medium |
| `ov101_021D4A10` | `SlotsMinigame_Animation_BonusChanceFailed_InitCurtain` | Sets Clefairy state `03`, creates curtain, resets frame counter. | high |
| `ov101_021D4A30` | `SlotsMinigame_Animation_BonusChanceFailed_WaitForCry` | After 48 frames, plays Clefairy cry and sets Clefairy state `04`. | high |
| `ov101_021D4A5C` | `SlotsMinigame_Animation_BonusChanceFailed_FinishCurtain` | When curtain done, sets Clefairy state `03`, finishes curtain, marks done. | high |
| `ov101_021D4A8C` | `SlotsMinigame_Animation_BonusInputSequence_Init` | Sets initial Clefairy state from the input-sequence variant. | high |
| `ov101_021D4AB8` | `SlotsMinigame_Animation_BonusInputSequence_Update` | Updates Clefairy state as the player presses reel buttons. | high |
| `ov101_021D4AFC` | `SlotsMinigame_Animation_IdleClefairy_SetClefairyState3` | Sets Clefairy state `03` and advances. | high |
| `ov101_021D4B14` | `SlotsMinigame_Animation_FinishBonus_FinishDisplays` | Finishes bonus displays, creates lever, sets Clefairy state `02`. | high |
| `ov101_021D4B38` | `SlotsMinigame_Animation_FinishBonus_FinishLeverAndClefairy` | Finishes Clefairy/lever, hides popup, sets popup state `03`. | high |
| `ov101_021D4B6C` | `SlotsMinigame_Animation_FinishBonus_InitTextAndDisplays` | Initializes win/bonus text and both number displays. | high |
| `ov101_021D4BA0` | `SlotsMinigame_Animation_FinishBonus_WaitForPopup` | After 45 frames, sets popup state `04`. | high |
| `ov101_021D4BC4` | `SlotsMinigame_Animation_FinishBonus_FinishPopup` | Finishes popup and marks done. | high |
| `ov101_021D4BE8` | `SlotsMinigame_Animation_ThreeCoinSpinStart_SetClefairyState4` | Sets Clefairy state `04` and marks done. | high |
| `ov101_021D4C04` | `SlotsMinigame_Animation_ThreeCoinWin_SetClefairyState8` | Sets Clefairy state `08` and marks done. | high |
| `ov101_021D4C20` | `SlotsMinigame_Animation_WinSymbolPopup_SetPopupState6` | Sets popup state `06`, marks done. | high |
| `ov101_021D4C3C` | `SlotsMinigame_Animation_BonusChanceSuccess_InitLeverAndClefairy` | Creates lever, sets Clefairy state `02`, hides displays. | medium-high |
| `ov101_021D4C60` | `SlotsMinigame_Animation_BonusChanceSuccess_FinishLeverAndClefairy` | Finishes lever/Clefairy, hides popup, sets popup state `03`. | medium-high |
| `ov101_021D4C98` | `SlotsMinigame_Animation_BonusChanceSuccess_WaitForPopup` | After 30 frames, sets popup state `02`. | medium-high |
| `ov101_021D4CBC` | `SlotsMinigame_Animation_BonusChanceSuccess_InitLeverAndClefairyAgain` | Recreates lever and Clefairy, shows displays. | medium-high |
| `ov101_021D4CEC` | `SlotsMinigame_Animation_BonusChanceSuccess_SetClefairyState1` | Sets Clefairy state `01`, shows popup. | medium-high |
| `ov101_021D4D14` | `SlotsMinigame_Animation_BonusChanceSuccess_Finish` | Finishes lever, marks done. | medium-high |

### 6.3 Animation-state notes

- State `1` is called "StartSpin" because it is set in
  `SlotsMinigame_PlayState_StartSpin` when a skill-stop target exists. It
  displays the target/win symbol popup while the reels spin. A more literal
  name would be `ShowSpinTargetPopup`, but `StartSpin` is shorter and fits the
  state table.
- State `4` has no `SlotsMinigame_SetAnimationState(..., 4)` call in this file.
  It appears to be dead code. The proposed `WinNoPopup` name describes its
  behavior but should be treated as low confidence until a caller is found.
- State `8` is called "FinishBonus" because it is set in
  `SlotsMinigame_PlayState_EndBonusSpins` when the bonus chance failed without a
  miss; it tears down bonus displays and runs the final popup sequence.
- State `12` is called "BonusChanceSuccess" because it is set when
  `SlotsMinigame_SelectProbabilityOutcome` returns
  `SLOTSMINIGAME_UNDERFLOWED_BY_WEIGHT_1`. The animation is elaborate and
  resembles a win/upgrade sequence. If the team calls this event "bonus
  upgrade" or "chance success", prefer that term.

## 7. Palette, Payline, and Fade Helpers

### 7.1 Structs and members

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `UnkStruct_ov101_021D4EC0` | `SlotsMinigame_Color555` | Bitfield view of a 5-5-5 RGB555 color. | high |
| `UnkStruct_ov101_021D4EC0.unk_00_0` | `red` | Bits 0-4 are blended as the first channel and shifted back by 0. | high |
| `UnkStruct_ov101_021D4EC0.unk_00_5` | `green` | Bits 5-9 are blended as the second channel and shifted by 5. | high |
| `UnkStruct_ov101_021D4EC0.unk_00_10` | `blue` | Bits 10-14 are blended as the third channel and shifted by 10. | high |
| `UnkStruct_ov101_021D4EC0.unk_00_15` | `unused` | Bit 15 is not read by the blend code. | high |
| `UnkStruct_ov101_021D5388` | `SlotsMinigame_PaylinePaletteAnimationContext` | Context for the long payline keyframe animation. | high |
| `UnkStruct_ov101_021D5388.unk_00` | `unused_00` | Never referenced in this file. | medium |
| `UnkStruct_ov101_021D5388.unk_04` | `keyframeIndex` | Index into `sSlotsMinigame_PaylinePaletteKeyframes`. | high |
| `UnkStruct_ov101_021D5388.unk_08` | `initialized` | First update copies start values instead of stepping; set to `1` afterward. | high |
| `UnkStruct_ov101_021D5388.unk_0C` | `waitTimer` | Accumulates fixed-point frames for `LB_WAIT_DATA` keyframes. | high |
| `UnkStruct_ov101_021D5388.unk_10` | `unusedPayline` | Typed as a payline but never referenced. | medium |
| `UnkStruct_ov101_021D5388.unk_14` | `blendAmounts[5]` | Per-payline fixed-point blend amount. | high |
| `UnkStruct_ov101_021D5388.unk_28` | `overlayState` | Set from animation-manager user data. | high |
| `UnkStruct_ov101_021D5388.unk_2C` | `rawPaletteData` | Points at `overlayState->rawPaletteData`. | high |
| `UnkStruct_ov101_021D8938` | `SlotsMinigame_PaylinePaletteKeyframe` | One keyframe in the payline palette sequence. | high |
| `UnkStruct_ov101_021D8938.unk_00` | `paylineMask` | Bits 0-4 select paylines; bit 5 means wait; bit 6 means end. | high |
| `UnkStruct_ov101_021D8938.unk_04` | `startValue` | Start blend value for fade keyframes; frame count for wait keyframes. | high |
| `UnkStruct_ov101_021D8938.unk_08` | `endValue` | End blend value for fade keyframes. | high |
| `UnkStruct_ov101_021D8938.unk_0C` | `step` | Per-frame blend increment. | high |
| `UnkStruct_ov101_021D53B0` | `SlotsMinigame_PaletteFadeTask` | Context for reel-window palette fade/flash SysTasks. | high |
| `UnkStruct_ov101_021D53B0.unk_00` | `state` | `0` fade in, `1` fade out in the flash task. | high |
| `UnkStruct_ov101_021D53B0.unk_04` | `blendAmount` | Fixed-point blend amount. | high |
| `UnkStruct_ov101_021D53B0.unk_08` | `flashPaletteIndex` | `0` selects `bonusMissPalette`, `1` selects `bonusWinPalette`. | medium-high |
| `UnkStruct_ov101_021D53B0.unk_0C` | `overlayState` | Owner state used to read palettes and check exit. | high |

### 7.2 `SlotsMinigame_RawPalletData` members

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `SlotsMinigame_RawPalletData.unk_04` | `reelWindowNormalPalette` | Loaded from archive 3 bank 1; source for fade-in and target for fade-out. | medium-high |
| `SlotsMinigame_RawPalletData.unk_24` | `reelWindowHighlightedPalette` | Loaded from archive 5; target for fade-in and source for fade-out. | medium-high |
| `SlotsMinigame_RawPalletData.unk_44` | `bonusMissPalette` | Selected by `flashPaletteIndex == 0`; flash is started with `param1 == 0` on `bonusMissFlag`. | medium-high |
| `SlotsMinigame_RawPalletData.unk_64` | `bonusWinPalette` | Selected by `flashPaletteIndex == 1`; flash is started with `param1 == 1` on `bonusWinFlag`. | medium-high |
| `SlotsMinigame_RawPalletData.unk_84` | `reelWindowBlendedPalette` | Output buffer for the reel-window palette fade/flash. | high |
| `SlotsMinigame_RawPalletData.unk_A4` | `paylineNormalPalettes` | Normal palette for each of the five paylines. | high |
| `SlotsMinigame_RawPalletData.unk_144` | `paylineHighlightedPalettes` | Highlighted palette for each payline. | high |
| `SlotsMinigame_RawPalletData.unk_1E4` | `paylineBlendedPalettes` | Output buffer for each payline blend. | high |

### 7.3 Palette functions

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `ov101_021D4D38` | `SlotsMinigame_LoadRawPaletteData` | Loads all raw palettes from archives 3, 5, 6, 7, 74, 75, and 76. | high |
| `ov101_021D4EA4` | `SlotsMinigame_FreeRawPaletteData` | Paired with `LoadRawPaletteData` in start/end; currently a no-op. | low (name is honest, but function does nothing) |
| `ov101_021D4EA8` | `SlotsMinigame_CopyPaletteBank` | Copies 16 colors from a palette bank into a destination. | high |
| `ov101_021D4EC0` | `SlotsMinigame_BlendColor555` | Blends two RGB555 colors by `blend/16`. | high |
| `ov101_021D4F18` | `SlotsMinigame_BlendPalette` | Blends 16 colors pairwise. | high |
| `ov101_021D4F40` | `SlotsMinigame_LoadPalette` | Wraps `Bg_LoadPalette` with the minigame's palette size and offset. | high |
| `ov101_021D4F58` | `SlotsMinigame_LoadPaylinePaletteNormal` | Loads the normal palette for one payline. | high |
| `ov101_021D4F78` | `SlotsMinigame_LoadPaylinePaletteHighlighted` | Blends normal/highlighted at 10/16 and loads it. | high |
| `ov101_021D4FB8` | `SlotsMinigame_LoadPaylinePaletteBonus` | Blends normal/highlighted at 12/16 and loads it; used for the bonus payline. | medium-high |
| `ov101_021D4FF8` | `SlotsMinigame_LoadAllPaylinePalettesNormal` | Loops over all five paylines and calls the normal loader. | high |
| `ov101_021D5010` | `SlotsMinigame_LoadAllPaylinePalettesHighlighted` | Loops over all five paylines and calls the highlighted loader. | high |
| `ov101_021D505C` | `SlotsMinigame_PaylinePaletteAnimation_IsDone` | Returns the context's `vblankStage` flag. | high |
| `ov101_021D5068` | `SlotsMinigame_PaylinePaletteAnimation_Init` | Copies user data into the animation context. | high |
| `ov101_021D508C` | `SlotsMinigame_PaylinePaletteAnimation_Exit` | Restores the normal palette for the payline. | high |
| `ov101_021D5098` | `SlotsMinigame_PaylinePaletteAnimation_Tick` | Runs the four-stage highlight in/out animation. | high |
| `ov101_021D5200` | `SlotsMinigame_StartPaylinePaletteKeyframeAnimation` | Creates the keyframe animation manager with `sSlotsMinigame_PaylinePaletteKeyframeAnimationFuncs`. | high |
| `ov101_021D5244` | `SlotsMinigame_StopPaylinePaletteKeyframeAnimation` | Finishes the keyframe manager and resets all payline palettes. | high |
| `ov101_021D5268` | `SlotsMinigame_PaylinePaletteKeyframeAnimation_Update` | Processes one keyframe: fades selected paylines or waits. | high |
| `ov101_021D5388` | `SlotsMinigame_PaylinePaletteKeyframeAnimation_Init` | Stores overlay state and palette pointer in the context. | high |
| `ov101_021D53A0` | `SlotsMinigame_PaylinePaletteKeyframeAnimation_Exit` | No-op exit callback. | high |
| `ov101_021D53A4` | `SlotsMinigame_PaylinePaletteKeyframeAnimation_Tick` | Calls the keyframe update. | high |
| `ov101_021D53B0` | `SlotsMinigame_StartReelWindowPaletteFadeIn` | Starts `ReelWindowPaletteFadeInTask`. | high |
| `ov101_021D53D4` | `SlotsMinigame_StartReelWindowPaletteFadeOut` | Starts `ReelWindowPaletteFadeOutTask`. | high |
| `ov101_021D53F8` | `SlotsMinigame_StartReelWindowPaletteFlash` | Starts `ReelWindowPaletteFlashTask` with a win/miss palette selector and plays a sound. | high |
| `ov101_021D542C` | `SlotsMinigame_ReelWindowPaletteFadeInTask` | Blends `reelWindowNormalPalette` to `reelWindowHighlightedPalette`. | high |
| `ov101_021D548C` | `SlotsMinigame_ReelWindowPaletteFadeOutTask` | Blends `reelWindowHighlightedPalette` back to `reelWindowNormalPalette`. | high |
| `ov101_021D54EC` | `SlotsMinigame_ReelWindowPaletteFlashTask` | Flashes from highlighted palette to the selected win/miss palette and back. | high |

## 8. Input-Sequence and Reel-Window Data

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `UnkStruct_ov101_021D87A8` | `SlotsMinigame_InputSequenceVariant` | Pairs a three-button input sequence with three Clefairy states. | high |
| `UnkStruct_ov101_021D87A8.unk_00` | `buttons[3]` | Button masks `Y`, `B`, `A` in a variant-specific order. | high |
| `UnkStruct_ov101_021D87A8.unk_0C` | `clefairyStates[3]` | Clefairy state to show after each input step. | high |
| `Unk_ov101_021D87A8` | `sSlotsMinigame_InputSequenceVariants` | Six permutations of `Y/B/A`; indexed by `inputSequenceVariant`. | high |
| `Unk_ov101_021D8740` | `sSlotsMinigame_ReelWindowTilemapCoords` | `[reel][axis]` tilemap coordinates used by the reel-window highlight/normal helpers. | high |

The six input-sequence entries are:

1. `Y, B, A` with Clefairy states `5, 6, 7`.
2. `Y, A, B` with states `5, 7, 6`.
3. `B, Y, A` with states `6, 5, 7`.
4. `B, A, Y` with states `6, 7, 5`.
5. `A, Y, B` with states `7, 5, 6`.
6. `A, B, Y` with states `7, 6, 5`.

This confirms the table is a permutation table, not six unrelated sequences.

## 9. Parameter Naming Conventions

The following proposals apply to parameters that are still literally named
`param*`. They do not rename any function that prior work already named.

| Function group | Current | Proposed |
|---|---|---|
| Play-state functions | `param0` | `overlayState` |
| Reel-task callbacks | `param0` / `param1` | `reelTask` / `overlayState` |
| Target-symbol helpers | `param2` | `symbol` |
| Candidate-offset outputs | `param2`, `param3`, `param4` | `offset0`, `offset1`, `offset2` |
| Reel-position helpers | `param2` | `delta` or `maxDelta` |
| Animation step callbacks | `param0` | `animationManager` |
| Overworld animation callbacks | `param0` / `param1` | `animManager` / `context` |
| SysTask callbacks | `param0` / `param1` | `task` / `context` (or `fadeTask`) |
| `SlotsMinigame_GetButtonPressState` | `param0` | `buttonMask` |
| `SlotsMinigame_GetSymbolFromFlags` | `param0` | `symbolFlags` |
| `SlotsMinigame_GetSymbolVariantFromFlags` | `param0` | `symbolFlags` |
| `SlotsMinigame_AppendInputSequence` | `param1` | `button` |
| `SlotsMinigame_SetReelWindowHighlighted` | `param1` | `reelIndex` |
| `SlotsMinigame_SetReelWindowNormal` | `param1` | `reelIndex` |
| `SlotsMinigame_GetWinningLines` | `param1` / `param2` | `symbolFlags` / `winningLines` |
| `SlotsMinigame_GetMiddleLineWin` | `param1` / `param2` | `symbolFlags` / `winningLines` |
| `SlotsMinigame_SetAnimationState` | `param1` | `animationState` |
| `SlotsMinigame_PlayTask_InitOverworldAnimationManager` | `param2` | `payout` |
| `SlotsMinigame_GetPayout` | `param0` | `overlayState` |
| `SlotsMinigame_Check*Payline` | `param0` | `overlayState` |
| `SlotsMinigame_ClearInputSequence` | `param0` | `overlayState` |
| `SlotsMinigame_IsInputSequenceCorrect` | `param0` | `overlayState` |
| `SlotsMinigame_IsInputSequenceCorrectForRandom` | `param0` | `overlayState` |
| `ov101_021D4EA8` | `param0` / `param1` / `param2` | `paletteData` / `bank` / `outPalette` |
| `ov101_021D4EC0` | `param0` / `param1` / `param2` / `param3` | `colorA` / `colorB` / `blend` / `outColor` |
| `ov101_021D4F18` | `param0` / `param1` / `param2` / `param3` | `paletteA` / `paletteB` / `blend` / `outPalette` |
| `ov101_021D4F40` | `param0` / `param1` / `param2` / `param3` | `overlayState` / `paletteSlot` / `vramOffset` / `palette` |
| `ov101_021D4F58`, `4F78`, `4FB8` | `param0` / `param1` | `overlayState` / `payline` |
| `ov101_021D53F8` | `param1` | `flashPaletteIndex` (or `isWinPalette`) |

### 9.1 Parameters on already-named functions

Some functions already have names but still use `param0` or `param1`. Renaming
those parameters is safe and does not rename the function. Examples:

- `SlotsMinigame_Play_Exit`: `param0` -> `overlayState`.
- `SlotsMinigame_InitReelTasks`, `DoneReelTasks`: `param0` -> `overlayState`.
- `SlotsMinigame_StartReelStop`, `SetReelTaskState`,
  `IsReelTaskDone`: `param0` -> `overlayState`, `param1` -> `reelIndex`.
- `SlotsMinigame_ReelTaskCallback`: `param0` -> `task`,
  `param1` -> `reelTask`.
- `SlotsMinigame_ReelTask_Idle` through `_Done`: `param0` -> `reelTask`,
  `param1` -> `overlayState`.
- `SlotsMinigame_PlayTask_StartPayoutCollection`,
  `IsPayoutCollected`, `DoneTask`: `param0` -> `overlayState`.
- `SlotsMinigame_InitAnimationManagerTask`,
  `DoneAnimationManagerTask`: `param0` -> `overlayState`.
- `SlotsMinigame_IsAnimationDone`, `InitBonusDisplays`,
  `FinishBonusDisplays`: `param0` -> `overlayState`.
- `SlotsMinigame_GetButtonPressState`: `param0` -> `buttonMask`.
- `SlotsMinigame_GetSymbolFromFlags`: `param0` -> `symbolFlags`.
- `SlotsMinigame_GetSymbolVariantFromFlags`: `param0` -> `symbolFlags`.
- `SlotsMinigame_AppendInputSequence`: `param1` -> `button`.
- `SlotsMinigame_SetReelWindowHighlighted` / `Normal`: `param1` ->
  `reelIndex`.
- `SlotsMinigame_GetPayout`: `param0` -> `overlayState`.

## 10. Optional Related-Header Proposals

These are outside the primary file but are used by it. They are optional
follow-ups, not part of the core `ov101_021D1A28.c` rename.

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `Struct_u16x2x4` | `SlotsMinigame_SymbolFlagWeights` | Four `u16` pairs used as symbol-flag weights in `SlotsMinigame_SelectSymbolFlagsFromLCRNG`. | medium |
| `Struct_u16x2x4.unk_00` | `symbol2Weights` | Bits `0/1` map to symbol `2` (Clefairy). | medium |
| `Struct_u16x2x4.unk_04` | `symbol3Weights` | Bits `2/3` map to symbol `3` (the special symbol). | medium |
| `Struct_u16x2x4.unk_08` | `symbol4Weights` | Bits `4/5` map to symbol `4`. | medium |
| `Struct_u16x2x4.unk_0C` | `symbol5Weights` | Bits `6/7` map to symbol `5`. | medium |
| `Struct_u16x2` | `SlotsMinigame_WeightPair` | Pair of weights for the high/low bit of one symbol. | medium |
| `Struct_u16x2.unk_00` | `highBitWeight` | Weight for the odd bit of the symbol pair. | medium |
| `Struct_u16x2.unk_02` | `lowBitWeight` | Weight for the even bit of the symbol pair. | medium |
| `UnkStruct_ov101_021D9784` | `SlotsMinigame_ClefairyVariantWeight` | Pairs a weight with a `SlotsMinigame_ClefairyVariant`. | medium-high |
| `UnkStruct_ov101_021D9784.unk_00` | `weight` | Weight consumed by `UnderflowRandByWeight`. | high |
| `UnkStruct_ov101_021D9784.unk_04` | `clefairyVariant` | Variant stored into `animationManager.clefairyVariant`. | high |

## 11. Ambiguous and Low-Confidence Items

1. **States `16`-`24`.** The code distinguishes intended symbol flags from the
   actual payline result. The proposed names describe the flow but may not use
   the original gameplay terminology. Review with someone familiar with the
   slots minigame before applying.
2. **States `54`-`58`.** The bonus-chance end sequence is split between
   animation states `5`, `8`, and `12` and play states `54`-`58`. The
   failure/success labels are inferred from the probability outcome and the
   animation contents. They are plausible but not proven by an enum.
3. **Animation state `4`.** No setter was found in this file. It may be dead
   code. The `WinNoPopup` name is a placeholder.
4. **`unk_44` / `unk_64` palettes.** The miss/win mapping is inferred from the
   call to `StartReelWindowPaletteFlash` with `param1` set by `bonusMissFlag`
   and `bonusWinFlag`. The palette archives themselves were not inspected.
5. **`ov101_021D4EA4`.** It is a no-op. `FreeRawPaletteData` is a reasonable
   paired name, but the function currently does nothing, so a `NoOp` name is
   equally defensible.
6. **Symbol `3`.** The source does not name it. "SpecialSymbol" is a
   deliberately neutral term. If the official name is known, use it.
7. **Message states `59`-`61`.** The condition-to-message mapping is clear, but
   the actual message strings were not read. Verify the message bank before
   finalizing the wording.
8. **`SlotsMinigame_ReelTask_AreOtherReelsSpinning`.** The code returns true
   when the other `buttonStates` are `1`, which means they have not been
   stopped. The name is accurate, but it is the opposite of a naive
   "are other reels stopped" reading.
9. **`SlotsMinigame_PaylinePaletteKeyframe.unk_04`.** It is a start value for
   fade keyframes but a frame count for wait keyframes. `startValue` is a
   compromise; `value` or `durationOrStart` may be clearer if the team prefers
   explicit dual-purpose naming.

## 12. Non-Destructive Verification

- No source or header files were edited.
- No tracked file was modified.
- Only new files were created under `ai-tmp/`:
  - `ai-tmp/19-analysis-plan.md`
  - `ai-tmp/20-analysis-assessment.md`
- The pre-existing untracked inventory `ai-tmp/18-1A28-functions.txt` was not
  modified.
- `git diff --stat` is expected to be empty for tracked files.
- `git status --short` is expected to show only untracked `ai-tmp` files.
- `make check` was not run because no source changed. A future rename patch must
  run `clang-format` and `make check`, and must pass SHA-sum verification
  before review.

## 13. Suggested Application Order for a Future Rename

If a human contributor decides to apply these names:

1. Rename high-confidence file-scope tables and structs.
2. Rename exported entry points and update
   `include/overlay101/ov101_021D1A28.h`, `ov101_021D0D80.c`, and
   `ov101_021D59AC.c` call sites.
3. Rename the 64 play-state functions and the play-state table.
4. Rename reel-task target helpers and reel-position helpers.
5. Rename animation arrays and step callbacks.
6. Rename palette helpers, fade tasks, and struct members.
7. Rename parameters in a separate mechanical pass.
8. Run `clang-format` and `make check`.
9. Have a human reviewer confirm the gameplay-specific names, especially
   states `16`-`24`, `54`-`58`, symbol `3`, and the bonus-chance animations.

Per `AGENTS.md`, do not publish AI-written PR descriptions, commit messages,
issue comments, or reviewer responses. A human must understand and explain
every rename before it is submitted.
