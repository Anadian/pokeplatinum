# Slots Minigame Documentation

## Reels Table

The reel strips are static. `sSlotsMinigame_ReelStrips[3][21]` in
`src/overlay101/ov101_021D94D8.c` defines three fixed 21-symbol strips. Only
each reel's starting offset is randomized once when the minigame starts.

Positions below are 1-based; the source arrays are 0-based. Reel 0 is the left
reel, reel 1 is the centre reel, and reel 2 is the right reel.

| ID | Symbol |
|---:|---|
| 0 | Red7 |
| 1 | Galactic |
| 2 | Replay |
| 3 | Cherry |
| 4 | Pikachu |
| 5 | Rupee |

| Pos | Reel 0 (left) | Reel 1 (centre) | Reel 2 (right) |
|---:|---|---|---|
| 1 | Rupee | Cherry | Pikachu |
| 2 | Cherry | Red7 | Replay |
| 3 | Galactic | Galactic | Galactic |
| 4 | Red7 | Rupee | Red7 |
| 5 | Replay | Pikachu | Replay |
| 6 | Pikachu | Replay | Rupee |
| 7 | Rupee | Cherry | Pikachu |
| 8 | Cherry | Red7 | Replay |
| 9 | Galactic | Rupee | Galactic |
| 10 | Replay | Pikachu | Cherry |
| 11 | Pikachu | Replay | Rupee |
| 12 | Rupee | Cherry | Pikachu |
| 13 | Cherry | Red7 | Replay |
| 14 | Galactic | Rupee | Galactic |
| 15 | Replay | Pikachu | Cherry |
| 16 | Pikachu | Replay | Rupee |
| 17 | Rupee | Cherry | Pikachu |
| 18 | Replay | Galactic | Replay |
| 19 | Red7 | Rupee | Red7 |
| 20 | Replay | Pikachu | Cherry |
| 21 | Pikachu | Replay | Rupee |

## SlotsMingame Control Flow

State numbers are indices into `sSlotsMinigame_PlayStateFuncs`. A state handler
returns:

- `1`: the state changed; run the new state immediately in the same frame.
- `0`: wait for the next frame.
- `2`: leave the minigame.

`SlotsMinigame_Play_Update` keeps dispatching while the current handler returns
`1`, and returns to the caller when it returns `0` or `2`.

1. **Entry and main loop**
   - **1.1** `SlotsMinigame_Play_Start` randomizes each reel's starting offset
     once with `LCRNG_Next() % 21`, initializes the three reel tasks, the play
     task, the animation manager, and the palette data.
   - **1.2** `SlotsMinigame_Play_Update` dispatches
     `sSlotsMinigame_PlayStateFuncs[overlayState->state]`.
   - **1.3** State `0` (`InitRound`) resets the normal round and checks coins.
     - **1.3.1** `coins == 0`: state `60` (no-coins message), then state `63`
       after dismissal.
     - **1.3.2** `coins < 3`: state `59` (need-three-coins message), then state
       `63` after dismissal.
     - **1.3.3** `coins >= 50000`: state `61` (coin-limit message), then state
       `1` after dismissal.
     - **1.3.4** Otherwise: state `1` (normal wager).
2. **Normal round**
   - **2.1** State `1` (`WaitForWager`).
     - **2.1.1** `START`: state `63` (exit).
     - **2.1.2** `X`: deduct 3 coins, add 3 to `coinsSpent`, state `2`.
     - **2.1.3** Otherwise: wait.
   - **2.2** State `2` (`ConfirmWager`).
     - **2.2.1** `START`: refund 3 coins, state `63`.
     - **2.2.2** `X` or down: state `3` (start normal spin).
   - **2.3** State `3` (`StartSpin`) selects the spin's symbol flags from LCRNG
     and increments `spinCount` and `singleCoinSpinCount`.
     - **2.3.1** `fullReelTargetSearch` starts at `0`; it becomes `1` when the
       flags contain Replay, Replay-bonus, Pikachu, or Pikachu-bonus.
     - **2.3.2** `luckyStopActive` starts at `0`.
     - **2.3.3** If `symbolSelectionFlags != 0`:
       - **2.3.3.1** Roll the variant matching-ball threshold. On failure the
         ball is `SLOTSMINIGAME_BALL_PREMIER`; otherwise the ball is derived
         from the flags and `ballBonusChanceRollCount` increments.
       - **2.3.3.2** Set `luckyStopActive = 1` and animation state `1`.
     - **2.3.4** Start all three reel-stop tasks, clear the input sequence, set
       all button states to ready, and go to state `4`.
   - **2.4** State `4` (`WaitForLuckyStop`) waits 8 frames, then goes to state
     `5`.
   - **2.5** State `5` (`LuckyStopInput`) accepts one press per reel:
     - **2.5.1** `Y` stops reel 0, `B` stops reel 1, and `A` stops reel 2.
     - **2.5.2** Each press appends to `inputSequence`. If the sequence is no
       longer the fixed `Y, B, A` order, `fullReelTargetSearch` is cleared to
       `0`. The lucky-stop gate is not cleared here.
     - **2.5.3** When all three buttons have been pressed, go to state `6`.
   - **2.6** State `6` (`WaitForReels`) waits until all three reel tasks finish,
     restores the normal payline palettes, and goes to state `7`.
   - **2.7** State `7` (`NormalRound`) evaluates all paylines with
     `GetWinningLines`.
     - **2.7.1** No win (`winningSymbol == 6`):
       - **2.7.1.1** If the flags contain a bonus bit, go to state `16`
         (`NoPaylineWinWithWinFlags`).
       - **2.7.1.2** Otherwise, if any flag is set, go to state `10`
         (`NoWinWithSymbolFlags`).
       - **2.7.1.3** Otherwise go to state `8` (`NoWin`).
     - **2.7.2** A non-empty bonus flag set goes to state `21`
       (`SymbolFlagWin`) for Replay-bonus, or state `19` (`ClefairyFlagWin`)
       for the other bonus flags.
     - **2.7.3** A Replay win (`winningSymbol == 2`) goes to state `14`
       (`ClefairyWin`).
     - **2.7.4** Any other win goes to state `12` (`Win`).
   - **2.8** State `8` (`NoWin`) restores palettes, sets a short timer, and goes
     to state `9` (`WaitForNoWin`); state `9` returns to state `0` after 8
     frames.
   - **2.9** State `10` (`NoWinWithSymbolFlags`) starts the no-win animation and
     goes to state `11` (`WaitForNoWinAnimation`); state `11` returns to state
     `0` when the animation finishes.
   - **2.10** State `12` (`Win`) computes the payout, starts payout collection,
     and goes to state `13` (`WaitForWinPayout`). State `13` returns to state
     `0` after the payout and animation finish.
   - **2.11** State `14` (`ClefairyWin`) is the free normal replay-spin path. It
     clears the immediate payout, starts the Clefairy animation, and goes to
     state `15` (`WaitForNormalRoundReplaySpin`).
     - **2.11.1** State `15` waits for the payout and animation, then goes to
       state `3` (`StartSpin`) for a free normal spin.
   - **2.12** State `16` (`NoPaylineWinWithWinFlags`) selects the
     `pointingRoundSymbolTier` and Clefairy variant, then goes to state `17`
     (`StartWinFlagsAnimation`) and state `18`
     (`WaitForWinFlagsAnimation`).
     - **2.12.1** State `18` goes to state `23` (`EnterClappingRound`) when the
       win-flags animation finishes.
   - **2.13** State `19` (`ClefairyFlagWin`) computes the payout, selects the
     `pointingRoundSymbolTier` and Clefairy variant, and goes to state `20`
     (`WaitForClefairyFlagWin`).
     - **2.13.1** State `20` goes to state `23` (`EnterClappingRound`) when the
       payout and animation finish.
   - **2.14** State `21` (`SymbolFlagWin`) selects the
     `pointingRoundSymbolTier` and Clefairy variant and goes to state `22`
     (`WaitForSymbolFlagWin`).
     - **2.14.1** State `22` goes to state `24` (`StartFreeClappingRound`) when
       the payout and animation finish.
3. **Clapping round**
   - **3.1** State `23` (`EnterClappingRound`) asserts a valid winning symbol
     and goes to state `25` (`InitClappingRound`).
   - **3.2** State `24` (`StartFreeClappingRound`) asserts a valid winning
     symbol and goes to state `28` (`StartClappingRoundSpin`), skipping the
     wager.
   - **3.3** State `25` (`InitClappingRound`) resets the clapping round, starts
     the clapping animation, and checks coins.
     - **3.3.1** `coins == 0`: state `60`, then state `63`.
     - **3.3.2** `coins < 3`: state `59`, then state `63`.
     - **3.3.3** `coins >= 50000`: state `61`, then state `26`.
     - **3.3.4** Otherwise: state `26` (`WaitForClappingRoundWager`).
   - **3.4** State `26` (`WaitForClappingRoundWager`).
     - **3.4.1** `START`: state `63` (exit).
     - **3.4.2** `X`: deduct 3 coins, add 3 to `coinsSpent`, state `27`.
     - **3.4.3** Otherwise: wait.
   - **3.5** State `27` (`ConfirmClappingRoundWager`).
     - **3.5.1** `START`: refund 3 coins, state `63`.
     - **3.5.2** `X` or down: state `28` (`StartClappingRoundSpin`).
   - **3.6** State `28` (`StartClappingRoundSpin`) selects the clapping symbol
     flags with `SelectSymbolFlags`, increments `spinCount` and
     `clappingRoundSpinCount`, and starts the clapping spin.
     - **3.6.1** `fullReelTargetSearch` becomes `1` for Replay, Replay-bonus,
       Pikachu, or Pikachu-bonus flags; otherwise it is `0`.
     - **3.6.2** `luckyStopActive` becomes `1` whenever any flag was selected.
     - **3.6.3** Start all reel-stop tasks, clear the input sequence, set the
       clapping animation, and go to state `29`.
   - **3.7** State `29` (`WaitForClappingRoundLuckyStop`) waits 8 frames, then
     goes to state `30` (`ClappingRoundLuckyStopInput`).
   - **3.8** State `30` (`ClappingRoundLuckyStopInput`) accepts one press per
     reel in the fixed `Y, B, A` order.
     - **3.8.1** Wrong order clears `fullReelTargetSearch` but leaves
       `luckyStopActive` set.
     - **3.8.2** When all three buttons have been pressed, go to state `31`
       (`WaitForClappingRoundReels`).
   - **3.9** State `31` (`WaitForClappingRoundReels`) waits for the reels,
     restores normal palettes, and goes to state `32`
     (`BonusClappingRound`).
   - **3.10** State `32` (`BonusClappingRound`) evaluates all paylines.
     - **3.10.1** No win (`winningSymbol == 6`): state `33`
       (`ClappingRoundNoWin`).
     - **3.10.2** Galactic-bonus or Red7-bonus flags: state `39`
       (`ClappingRoundBigWin`).
     - **3.10.3** Replay win (`winningSymbol == 2`): state `37`
       (`ClappingRoundClefairyWin`).
     - **3.10.4** Any other win: state `35` (`ClappingRoundWin`).
   - **3.11** State `33` (`ClappingRoundNoWin`) starts the failure animation and
     goes to state `34` (`WaitForClappingRoundNoWin`); state `34` returns to
     state `25` (`InitClappingRound`) for another paid clapping spin.
   - **3.12** State `35` (`ClappingRoundWin`) computes the payout and goes to
     state `36` (`WaitForClappingRoundWinPayout`); state `36` returns to state
     `25` for another paid clapping spin.
   - **3.13** State `37` (`ClappingRoundClefairyWin`) clears the immediate
     payout and goes to state `38` (`WaitForClappingRoundReplaySpin`); state
     `38` returns to state `28` (`StartClappingRoundSpin`) for a free clapping
     replay spin.
   - **3.14** State `39` (`ClappingRoundBigWin`) computes the payout, starts the
     big-win presentation, and goes to state `40`
     (`WaitForClappingRoundBigWinPayout`); state `40` goes to state `41`
     (`StartPointingRound`).
4. **Pointing round**
   - **4.1** State `41` (`StartPointingRound`) initializes the pointing-round
     displays, resets `pointingRoundStreak` and `pointingRoundPayout`, sets
     `isPointingRoundSpin = 1`, and goes to state `42`
     (`InitPointingRound`).
   - **4.2** State `42` (`InitPointingRound`) starts a new round.
     - **4.2.1** Increment `pointingRoundSpinCount` and `pointingRoundStreak`
       (clamped to 999).
     - **4.2.2** Set `remainingPointingRoundSpins = 16`.
     - **4.2.3** Reset `backupContinueCheck`, `pointingRoundWinCheck`, and
       `continueCheckFailed`.
     - **4.2.4** Roll `IsChance50_70_90Hit`. On failure set
       `continueCheckFailed = 1`.
     - **4.2.5** Go to state `43` (`InitPointingRoundSpin`).
   - **4.3** State `43` (`InitPointingRoundSpin`) decrements
     `remainingPointingRoundSpins`, asserts it is at least 1, resets the reels
     and palettes, and checks coins.
     - **4.3.1** `coins == 0` or `coins < 1`: state `60`, then state `63`.
     - **4.3.2** `coins >= 50000`: state `61`, then state `44`.
     - **4.3.3** Otherwise: state `44` (`WaitForPointingRoundWager`).
   - **4.4** State `44` (`WaitForPointingRoundWager`).
     - **4.4.1** `START`: state `63` (exit).
     - **4.4.2** `X`: deduct 1 coin, decrement `pointingRoundPayout` (clamped at
       0), add 1 to `coinsSpent`, state `45`.
     - **4.4.3** Otherwise: wait.
   - **4.5** State `45` (`ConfirmPointingRoundWager`).
     - **4.5.1** `START`: refund 1 coin, state `63`.
     - **4.5.2** `X` or down: state `46` (`StartPointingRoundSpin`).
   - **4.6** State `46` (`StartPointingRoundSpin`) starts a pointing spin.
     - **4.6.1** Set `symbolSelectionFlags = REPLAY`, `luckyStopActive = 1`,
       and `fullReelTargetSearch = 1`.
     - **4.6.2** Start all reel-stop tasks, clear the input sequence, and choose
       a random desired sequence with `Overlay101State_SetNextRandOf6`.
     - **4.6.3** If neither `backupContinueCheck` nor `pointingRoundWinCheck` is
       set, roll `IsChance3_5_7Hit`. On a hit set
       `pointingRoundWinCheck = 1` and increment
       `pointingRoundWinCheckCount`; start the win palette flash.
     - **4.6.4** If both checks are still unset, roll `IsChance1_3_5Hit`. On a
       hit set `backupContinueCheck = 1` and increment
       `backupContinueCheckCount`; start the miss palette flash.
     - **4.6.5** Go to state `47` (`WaitForPointingRoundLuckyStop`).
   - **4.7** State `47` (`WaitForPointingRoundLuckyStop`) waits 8 frames, then
     goes to state `48` (`PointingRoundLuckyStopInput`).
   - **4.8** State `48` (`PointingRoundLuckyStopInput`) accepts one press per
     reel in the randomly chosen order.
     - **4.8.1** Each press appends to `inputSequence`.
     - **4.8.2** Wrong input clears both `fullReelTargetSearch` and
       `luckyStopActive`, so later reels use the non-winning pointing-round
       selector.
     - **4.8.3** When all three buttons have been pressed, go to state `49`
       (`WaitForPointingRoundReels`).
   - **4.9** State `49` (`WaitForPointingRoundReels`) waits for the reels,
     restores normal palettes, and goes to state `50`
     (`BonusPointingRound`).
   - **4.10** State `50` (`BonusPointingRound`) evaluates the middle line.
     - **4.10.1** No win (`winningSymbol == 6`): if
       `pointingRoundWinCheck == 1`, change it to `3`; go to state `51`
       (`PointingRoundNoWin`).
     - **4.10.2** Win: if `pointingRoundWinCheck == 1`, change it to `2`; go to
       state `52` (`PointingRoundWin`).
   - **4.11** State `51` (`PointingRoundNoWin`) restores palettes and starts the
     pointing animation.
     - **4.11.1** If `remainingPointingRoundSpins <= 1`, go to state `54`
       (`EndPointingRoundSpins`).
     - **4.11.2** Otherwise go to state `43` (`InitPointingRoundSpin`) for the
       next paid spin.
   - **4.12** State `52` (`PointingRoundWin`) pays
       `sSlotsMinigame_PointingRoundLinePayouts[winningSymbol]`, starts payout
       collection, and goes to state `53`
       (`WaitForPointingRoundPayout`).
     - **4.12.1** State `53` waits for payout collection, then applies the same
       `remainingPointingRoundSpins <= 1` branch as state `51`.
   - **4.13** State `54` (`EndPointingRoundSpins`) decrements
     `remainingPointingRoundSpins` and asserts it is zero.
     - **4.13.1** If `continueCheckFailed == 1` and
       `backupContinueCheck == 0`, start the streak-end animation and go to
       state `58` (`FinishPointingRound`).
     - **4.13.2** Otherwise go to state `55`
       (`ResolvePointingRoundContinueChance`).
   - **4.14** State `55` (`ResolvePointingRoundContinueChance`) reduces the
     continuation chance and chooses an animation.
     - **4.14.1** `backupContinueCheck == 1` forces the outcome to
       `SLOTSMINIGAME_NO_UNDERFLOW` (Pikachu rally).
     - **4.14.2** `NO_UNDERFLOW`: animation `5`, state `56`
       (`WaitForPointingRoundContinueCheckFailure`).
     - **4.14.3** `UNDERFLOWED_BY_WEIGHT_1`: animation `12`, state `57`
       (`WaitForPointingRoundContinueCheckSuccess`).
     - **4.14.4** Otherwise: play the Clefairy cry and go directly to state
       `42` (`InitPointingRound`).
     - **4.14.5** States `56` and `57` both return to state `42` when their
       animations finish. The resolver itself never ends the streak.
   - **4.15** State `58` (`FinishPointingRound`) waits for the animation, then
     updates `bestPointingRoundStreak` if the current streak is larger. It
     restores the field BGM, fades out the reel window palette, and returns to
     state `0`.
5. **Messages and exit**
   - **5.1** State `59` (`ShowNeedThreeCoinsMessage`) draws message 0 and goes
     to state `62`.
   - **5.2** State `60` (`ShowNoCoinsMessage`) draws message 2 and goes to state
     `62`.
   - **5.3** State `61` (`ShowCoinLimitMessage`) draws message 1 and goes to
     state `62`.
   - **5.4** State `62` (`WaitForMessageDismiss`) waits for `A` or `B`, frees
     the message box, and goes to `nextState`.
   - **5.5** State `63` (`SlotsMinigame_Play_Exit`) stops the payline palette
     animation and returns `2`, ending the minigame.
6. **Reel-task stop decision**
   - **6.1** The reel task runs `Idle -> Spin -> Stop -> Bounce -> Done`.
   - **6.2** `SlotsMinigame_ReelTask_Stop` resets the target offset and remaining
     steps, then chooses a stop target.
     - **6.2.1** If `luckyStopActive == 0`, choose a non-winning stop directly.
       Use `SelectNonWinningStop` for normal/clapping play and
       `SelectNonWinningPointingRoundStop` for the pointing round.
     - **6.2.2** If `luckyStopActive == 1` and `isPointingRoundSpin == 0`, call
       `SelectLuckyStopTarget`. On failure, call `SelectNonWinningStop` and
       clear `luckyStopActive`.
     - **6.2.3** If `luckyStopActive == 1` and `isPointingRoundSpin == 1`, call
       `SelectPointingRoundLuckyStopTarget`. On failure, call
       `SelectNonWinningPointingRoundStop` and clear `luckyStopActive`.
   - **6.3** `SelectLuckyStopTarget` returns failure immediately when
     `symbolSelectionFlags == 0`.
7. **Target-search depth and fallback**
   - **7.1** The target selectors use `fullReelTargetSearch` to choose their
     search bound: `4` steps normally, `21` steps when it is `1`.
   - **7.2** The switch appears in the reel-0, reel-1/2, stop-order, and
     pointing-round target-search functions.
   - **7.3** A failed target search falls back to a non-winning stop and clears
     `luckyStopActive`, so later reels skip target selection.
8. **Pointing-round continuation arithmetic**
   - **8.1** `continueChance` starts at 50, 70, or 90 from the selected
     `pointingRoundSymbolTier`.
   - **8.2** `ReduceChanceThreshold` subtracts 10 unconditionally when
     `pointingRoundWinCheck == 2`; otherwise it subtracts 10 or 5 according to
     the variant's reduction weights.
   - **8.3** `ResolvePointingRoundContinueChance` then chooses an animation
     outcome. `backupContinueCheck` forces the Pikachu-rally branch.
   - **8.4** The only streak stop is the state `54` condition: the round-start
     check failed and no backup check was rolled during the round.
