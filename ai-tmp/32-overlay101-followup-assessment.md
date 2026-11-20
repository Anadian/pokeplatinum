# Overlay 101 slots minigame — follow-up assessment

Analysis only. No source files were modified.

## Quick answers

| Question | Answer |
|---|---|
| Do the 21-step and 4-step searches correspond to `luckyStopActive == true/false`? | **No.** The depth switch is `hasWon`. `luckyStopActive` is the outer gate that decides whether target selection is attempted at all. |
| Is the 21-step search timing-independent? | Effectively yes for reachability: it can scan the whole 21-symbol reel and wait for the target. It is not literally timing-irrelevant: the reel still has to spin to the target, and input order must be correct. |
| How is the pointing-bonus streak continued or stopped? | A round is 15 paid spins. At round start, `bonusStreak++` and the game rolls the 50/70/90 check into `bonusChanceFailed`. At round end, a failed check stops the streak unless at least one `bonusMissFlag` was rolled during the round. `ResolveBonusChance` only chooses an animation and always returns to the next round. |
| Does Clefairy type affect streak continuation? | **Not mechanically.** `clefairyVariant` is only used for graphics/animation. It is, however, statistically correlated with `winChanceThreshold` through `reelStopPattern`, which can make the claim look true. |
| Do `symbolSelectionFlags` determine the outcome? | They are RNG-derived in normal/three-coin play and strongly bias the spin, but they do not solely determine the final grid or payout. Payline evaluation reads the actual reel positions, not the flags. In the bonus, the flags are hardcoded to Replay, not RNG-derived. |
| Does a correct input sequence guarantee `SelectLuckyStopTarget` runs? | **No.** Correct input preserves `hasWon`; it does not set `luckyStopActive`. `luckyStopActive == 0` skips target selection entirely. A prior target-search failure also clears `luckyStopActive` for later reels. |
| Are all rounds 3 coins except free replay spins? | **No.** Normal mode costs 3, three-coin mode costs 3, bonus mode costs 1, and free spins cost 0. So bonus is an exception besides free spins. |

## 1. 21-step vs 4-step: it is `hasWon`, not `luckyStopActive`

The outer gate is in `SlotsMinigame_ReelTask_Stop` (`src/overlay101/ov101_021D1A28.c:1689-1716`):

```c
if (overlayState->luckyStopActive == 1) {
    if (overlayState->isBonusSpin == 0) {
        if (SlotsMinigame_ReelTask_SelectLuckyStopTarget(...) == 0) {
            SlotsMinigame_ReelTask_SelectNonWinningStop(...);
            overlayState->luckyStopActive = 0;
        }
    } else {
        if (SlotsMinigame_ReelTask_SelectBonusLuckyStopTarget(...) == 0) {
            SlotsMinigame_ReelTask_SelectNonWinningBonusStop(...);
            overlayState->luckyStopActive = 0;
        }
    }
} else {
    /* non-winning stop only */
}
```

The actual search-depth switch is `hasWon`:

- `FindTargetSymbolForReel0`: `v2 = 4; if (hasWon == 1) v2 = 21;` (`:1884-1888`).
- `FindTargetSymbolWithStopOrderForReel0`: same switch (`:1954-1958`).
- `FindTargetSymbolForReel1Or2`: same switch (`:2100-2104`).
- `FindTargetSymbolWithStopOrderForReel1Or2`: same switch (`:2157-2161`).
- `FindBonusTargetSymbol`: `v2 = 4; if (hasWon == 1) v2 = 21;` (`:2299-2303`).

So the correct mapping is:

| `luckyStopActive` | `hasWon` | What happens |
|---|---|---|
| 0 | any | No target search. `SelectNonWinningStop` / `SelectNonWinningBonusStop` is used. |
| 1 | 0 | 4-step bounded target search. |
| 1 | 1 | 21-step/full-reel target search. |

`luckyStopActive` is set at spin start when `symbolSelectionFlags != 0`:

- Normal: `:330-348`.
- Three-coin: `:795-805`.
- Bonus: `:1183-1185` (always set to 1).

`hasWon` is set to 1 at spin start only for replay/Pikachu flags in normal/three-coin (`:330-334`, `:795-799`), and unconditionally in the bonus (`:1185`). Wrong input can clear it:

- Normal/three-coin: wrong order clears only `hasWon` (`:392-394`, `:404-406`, `:415-417`; three-coin `:853-855`, `:864-866`, `:875-877`).
- Bonus: wrong order clears both `hasWon` and `luckyStopActive` (`:1260-1262`, `:1281-1283`, `:1302-1304`).

That is why `luckyStopActive == false` is **not** the 4-step path. It is the no-target-search path. The 4-step path is `luckyStopActive == true` with `hasWon == false`.

### Is the 21-step search timing-independent?

Your intuition is basically right. The 21-step loop can walk the whole reel and pick a target, setting `remainingSteps` to the distance. The reel then continues until the target is under the payline. The exact frame at which the player pressed the reel button no longer limits whether the target can be reached.

It is not literally irrelevant:

- The reel still has to spin to the target.
- The target search can still fail due to placement-validity rules (for example, reel 0 avoids putting Cherry in the window when the target is not Cherry; `:2632-2643`).
- If `hasWon` was cleared by wrong input, the search is downgraded to 4 steps.
- If a previous reel's target search failed, `luckyStopActive` is cleared and later reels do not search at all.

The 4-step path is a bounded lookback of up to 4 steps (plus immediate visible candidates), not a strict four-symbol window. If the target is not in that short range, target selection fails and falls back to a non-winning stop.

## 2. How and when the pointing-bonus streak continues or stops

The streak is a count of **bonus rounds survived**, not a count of individual pointing hits. Each round is a 16-value counter initialized to 16, but only 15 spins are actually played because the game decrements to 1 and ends the round at `<= 1`.

### Round start

`SlotsMinigame_PlayState_InitBonusRound` (`:1077-1100`):

```c
bonusSpinCount++;
bonusStreak++;
if (bonusStreak > 999) bonusStreak = 999;
InitBonusPayoutNumber(overlayState, bonusStreak);
remainingBonusSpins = 15 + 1;
isBonusSpin = 1;
bonusMissFlag = 0;
bonusWinFlag = 0;
bonusChanceFailed = 0;
if (IsChance50_70_90Hit(overlayState) == 0) {
    bonusChanceFailed = 1;
}
state = CLEFAIRY_POINTING_IGNORED;
```

`IsChance50_70_90Hit` is `rand % 100 < winChanceThreshold` (`:3142-3152`). So `bonusChanceFailed == 1` means the round-start 50/70/90 check failed.

### Per-spin flags

`StartBonusSpin` (`:1183-1233`) hardcodes `symbolSelectionFlags = REPLAY`, `luckyStopActive = 1`, `hasWon = 1`, then rolls:

1. If neither flag is set, roll the win chance `IsChance3_5_7Hit` (3/5/7% by machine variant). On hit, `bonusWinFlag = 1`.
2. If still neither flag is set, roll the miss chance `IsChance1_3_5Hit` (1/3/5%). On hit, `bonusMissFlag = 1`.

So a round can end up with at most one of these flags: a win flag, a miss flag, or neither. The names are slightly misleading: `bonusMissFlag` is an RNG-rolled flag during the spin, not a direct record of the player pressing the wrong button. Wrong input affects `hasWon`/`luckyStopActive`, not `bonusMissFlag`.

`bonusWinFlag` is later refined by `BonusPointingRound` (`:1339-1384`):

- If the middle line is a win, `bonusWinFlag` goes from 1 to 2.
- If the middle line is not a win, it goes from 1 to 3.

`ReduceChanceThreshold` (`:3154-3175`) subtracts 10 from `winChanceThreshold` unconditionally when `bonusWinFlag == 2`; otherwise it randomly subtracts 10 or 5 by weight. The threshold is clamped at 0.

### Round end

`SlotsMinigame_PlayState_EndBonusSpins` (`:1431-1444`):

```c
remainingBonusSpins--;
GF_ASSERT(remainingBonusSpins == 0);

if (bonusChanceFailed == 1 && bonusMissFlag == 0) {
    SetAnimationState(8);
    state = CLEFAIRY_POINTING_STREAK_END;   // -> FinishBonus
    return 0;
}

state = 55;  // -> ResolveBonusChance
```

So the actual stop condition is:

> **The round-start 50/70/90 check failed, and no `bonusMissFlag` was rolled during the round.**

If the round-start check succeeded, the round always continues. If it failed but a miss flag was rolled, the round also continues.

`ResolveBonusChance` (`:1446-1478`) is the continuation animation resolver:

- `NO_UNDERFLOW` -> Pikachu-rally animation state 56 -> `InitBonusRound`.
- `UNDERFLOWED_BY_WEIGHT_1` -> success animation state 57 -> `InitBonusRound`.
- `UNDERFLOWED_BY_WEIGHT_2` -> immediate `InitBonusRound`.

All three branches return to `InitBonusRound` (`:1480-1497`, `:1475-1477`). `ResolveBonusChance` does not itself end the streak. It only reduces the threshold and picks the animation.

`FinishBonus` (`:1500-1521`) updates `bestBonusStreak` and returns to state 0.

### Summary of the streak logic

1. `bonusStreak` increments once per 15-spin round (`:1080`).
2. The round-start 50/70/90 check is rolled once per round (`:1094-1096`).
3. A failed check is survivable if at least one miss flag is rolled during the round.
4. A successful check means automatic continuation.
5. Each continuation reduces `winChanceThreshold` (`:1456`, `:3154-3175`), making later round-start checks harder.
6. The only stop path is `EndBonusSpins` -> `FinishBonus` when the round-start check failed and no miss flag occurred.

## 3. Clefairy variant and the Bulbapedia claim

The claim is **not mechanically true** in this code. `clefairyVariant` is only passed to the graphics/animation manager:

- `SlotsMinigame_SelectClefairyVariant` stores it (`:3021-3046`).
- `SlotsMinigame_Play_InitClefairyManager(..., clefairyVariant)` consumes it (`src/overlay101/ov101_021D59AC.c:1071-1077`).
- It is used at `src/overlay101/ov101_021D1A28.c:3498` and `:3825`.

No bonus/streak calculation reads `clefairyVariant`. The continuation logic reads `winChanceThreshold`, `bonusChanceFailed`, `bonusMissFlag`, and `bonusWinFlag`, not the sprite type.

There is, however, a real **statistical correlation**:

- `SelectReelStopPattern` chooses a `(winningSymbolIndex, reelStopPattern)` pair and sets `winChanceThreshold = CombinationChances[winningSymbolIndex]` (`:2984-3019`).
- `SelectClefairyVariant` chooses the variant from `reelStopPattern` (`:3021-3046`).
- The combination weights tie stop pattern to symbol (`src/overlay101/ov101_021D94D8.c:173-222`).
- `CombinationChances` maps Red7/Cherry -> 50, Galactic/Pikachu -> 70, Rupee/Replay -> 90 (`:224-231`).

The result is:

| Stop pattern | Symbols | Initial `winChanceThreshold` | Clefairy weights |
|---|---|---|---|
| 0 | Cherry / Red7 | 50 | Ditto 75%, Regular 20%, Shiny 5% |
| 1 | Galactic / Pikachu | 70 | Ditto 20%, Regular 60%, Shiny 20% |
| 2 | Rupee / Replay | 90 | Ditto 5%, Regular 20%, Shiny 75% |

The weights are identical for all six slot-machine variants (`src/overlay101/ov101_021D94D8.c:233-336`). So a shiny Clefairy is much more likely to be attached to a 90% threshold, which makes the first continuation check more likely to pass. That can look like "shiny Clefairy continues more often," but the causal variable is the threshold, not the sprite.

A good phrasing: **the Clefairy sprite does not affect the streak; the stop pattern does, and the sprite is correlated with the stop pattern.**

## 4. `symbolSelectionFlags`: RNG-derived bias, not sole outcome

In normal and three-coin play, the flags are RNG-derived:

- Normal: `SlotsMinigame_SelectSymbolFlagsFromLCRNG` (`:2910-2970`).
- Three-coin: `SlotsMinigame_SelectSymbolFlags` (`:3064-3116`).
- Bonus: **not RNG-derived**; `StartBonusSpin` hardcodes `SLOTSMINIGAME_PAYLINE_REPLAY` (`:1183`).

The flags encode a target symbol via `SlotsMinigame_GetSymbolFromFlags` (`:4560-4587`):

| Flag bits | Target |
|---|---|
| bit 0 / bit 1 | Replay |
| bit 2 / bit 3 | Cherry |
| bit 4 / bit 5 | Pikachu |
| bit 6 / bit 7 | Rupee |
| bit 8 | Galactic |
| bit 9 | Red7 |
| 0 | no target (non-winning stop) |

The odd bits are the "bonus" variants of the same symbols. They also drive post-spin state transitions: replay gives a free spin, bonus bits enter the three-coin/bonus paths, etc.

But the flags do not solely determine the final outcome:

- The target search can fail, fall back to a non-winning stop, and clear `luckyStopActive` (`:1695-1712`).
- Wrong input can clear `hasWon` and downgrade the search to 4 steps (normal/three-coin), or clear both `hasWon` and `luckyStopActive` (bonus).
- Payline evaluation reads the actual reel positions, not the flags. `GetWinningLines` and `GetMiddleLineWin` accept `symbolFlags` but do not use it (`:4654-4712`).
- If flags are 0, the game deliberately chooses a non-winning stop, so that spin is forced to no-win. That is the one case where the flags strongly determine the result.

So "the flags basically determine the outcome" is too strong. They determine the **intended target and assist**, and they bias the outcome heavily, but the final grid is the product of the target search, input, and payline evaluation.

## 5. Does a correct sequence guarantee `SelectLuckyStopTarget` runs?

No. `SelectLuckyStopTarget` is only called from `ReelTask_Stop` when `luckyStopActive == 1` (`:1695-1712`). Correct input does not set `luckyStopActive`; it only preserves `hasWon` in normal/three-coin, and in bonus it preserves both (because the bonus starts with both set).

Cases where the correct sequence still does **not** guarantee target selection:

- **No flags in normal/three-coin:** `luckyStopActive` stays 0, so target selection is skipped entirely.
- **A previous reel's target search failed:** `ReelTask_Stop` clears `luckyStopActive` (`:1699`, `:1704`), so later reels skip target selection even if the sequence is correct.
- **Bonus wrong input:** clears `luckyStopActive` (`:1262`, `:1283`, `:1304`).
- **`symbolSelectionFlags == 0`:** `SelectLuckyStopTarget` itself returns 0 early (`:1793-1795`), even if called.

Conversely, in normal/three-coin, a **wrong** input does not necessarily prevent target selection: wrong input clears `hasWon` but leaves `luckyStopActive` set (`:392-394`, `:404-406`, `:415-417`). The target search still runs, just in 4-step mode. So correct input is neither necessary nor sufficient for `SelectLuckyStopTarget` to run in normal play. It is a search-depth modifier, not the gate.

## 6. Coin costs: normal 3, three-coin 3, bonus 1, free 0

The code has three separate wager paths:

| Path | Coin deduction | Code |
|---|---|---|
| Normal mode | 3 | `WaitForWager` (`:293-303`) |
| Three-coin mode | 3 | `WaitForThreeCoinWager` (`:758-768`) |
| Bonus mode | 1 | `WaitForBonusWager` (`:1142-1151`) |
| Free replay spin | 0 | `ClefairyWin` -> `WaitForClefairyBonusSpin` -> `StartSpin` (`:578-606`) |
| Free three-coin spin | 0 | `StartFreeThreeCoinSpin` -> `StartThreeCoinSpin` (`:714-720`) |

So normal and three-coin both cost 3 coins. The "three-coin" label is a mode name, not a higher wager. The normal mode's `singleCoinSpinCount` field name is misleading; the normal wager still deducts 3.

The bonus is the real exception: each bonus spin costs 1 coin (`:1143`), and `InitBonusSpin` requires at least 1 coin (`:1121-1126`). The bonus wager path also decrements the `bonusPayout` display by 1 (`:1144`), which is why the bonus payout counter can be clamped at 0 (`:1147-1149`).

Free spins are not only from replay: `StartFreeThreeCoinSpin` also enters the three-coin spin without a wager (`:714-720`). So the complete answer is:

> Normal and three-coin rounds cost 3 coins; bonus rounds cost 1; replay/free spins cost 0. Not all rounds are 3 coins.

## 7. 3x21 reel table

Source: `sSlotsMinigame_ReelStrips` (`src/overlay101/ov101_021D94D8.c:26-96`). Positions are 1-based here; the source arrays are 0-based. Reel 0 is left, reel 1 is center, reel 2 is right.

| Reel \ Pos | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 (left) | Rupee | Cherry | Galactic | Red7 | Replay | Pikachu | Rupee | Cherry | Galactic | Replay | Pikachu | Rupee | Cherry | Galactic | Replay | Pikachu | Rupee | Replay | Red7 | Replay | Pikachu |
| 1 (center) | Cherry | Red7 | Galactic | Rupee | Pikachu | Replay | Cherry | Red7 | Rupee | Pikachu | Replay | Cherry | Red7 | Rupee | Pikachu | Replay | Cherry | Galactic | Rupee | Pikachu | Replay |
| 2 (right) | Pikachu | Replay | Galactic | Red7 | Replay | Rupee | Pikachu | Replay | Galactic | Cherry | Rupee | Pikachu | Replay | Galactic | Cherry | Rupee | Pikachu | Replay | Red7 | Cherry | Rupee |

## Bottom line

The important corrections to the earlier mental model are:

1. **Search depth is `hasWon`, not `luckyStopActive`.** `luckyStopActive` is the gate; `hasWon` selects 4-step vs full-reel.
2. **The bonus streak is round-based.** A round is 15 paid spins; the round-start 50/70/90 check plus the in-round miss flag decide continuation.
3. **Clefairy type is cosmetic, but correlated with the stop pattern and therefore with the initial threshold.**
4. **`symbolSelectionFlags` are RNG-derived in normal/three-coin play and bias the target, but do not solely determine the grid.**
5. **A correct sequence does not guarantee target selection.**
6. **Normal/three-coin cost 3 coins; bonus costs 1; free spins cost 0.**
