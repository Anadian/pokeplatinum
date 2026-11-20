# Overlay 101 slots — three-coin mode, stop patterns, and naming

Analysis only. No source files were modified.

## 1. What “three-coin mode” really is

It is the **Clefairy clapping bonus round**, not a separate wager tier and not the pointing bonus.

The flow is:

1. A normal spin ends in one of the “win flag” outcomes:
   - `NoPaylineWinWithWinFlags` (`src/overlay101/ov101_021D1A28.c:608-619`)
   - `ClefairyFlagWin` (`:644-656`)
   - `SymbolFlagWin` (`:676-687`)
2. Those states call `SelectReelStopPattern` and `SelectClefairyVariant`, then enter the clapping mode:
   - paid entry: `EnterThreeCoinMode` -> `InitThreeCoinRound` (`:707-748`)
   - free entry: `StartFreeThreeCoinSpin` -> `StartThreeCoinSpin` (`:714-720`)
3. `InitThreeCoinRound` sets `state = SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING_WAIT` (`:726`) and requires 3 coins (`:736-745`).
4. `WaitForThreeCoinWager` deducts 3 coins (`:758-768`).
5. `StartThreeCoinSpin` uses `SelectSymbolFlags` and starts the clapping animation (`:789-827`).
6. `BonusClappingRound` evaluates the paylines (`:902-948`):
   - no win -> repeat the paid clapping round (`:931-933` -> state 25)
   - Galactic/Red7 bonus flags -> `ThreeCoinBigWin` -> pointing bonus (`:936-939` -> state 39 -> state 41)
   - Replay -> free clapping spin (`:941-943` -> state 37 -> state 28)
   - any other win -> paid clapping round again (`:946` -> state 35 -> state 25)

So it is a **clapping bonus stage** that can loop on paid clapping spins, give a free replay clapping spin, or escalate into the pointing bonus on a big win.

It is also **not** the pointing bonus:

- Clapping mode uses `isBonusSpin == 0` and the normal `SelectLuckyStopTarget` path.
- The pointing bonus starts at `StartBonus` (`:1059-1075`), sets `isBonusSpin = 1`, and uses `SelectBonusLuckyStopTarget`.
- Clapping spins cost 3 coins; pointing-bonus spins cost 1.

### Naming recommendation

“Three-coin” is not a useful distinction because normal mode also costs 3 coins (`WaitForWager`, `:293-303`). The meaningful distinction is the gameplay stage: Clefairy clapping vs. pointing bonus.

I would rename the `ThreeCoin` family to `ClefairyClapping` or `Clapping`:

| Current | Suggested |
|---|---|
| `EnterThreeCoinMode` | `EnterClefairyClapping` |
| `StartFreeThreeCoinSpin` | `StartFreeClappingSpin` |
| `InitThreeCoinRound` | `InitClappingRound` |
| `WaitForThreeCoinWager` | `WaitForClappingWager` |
| `ConfirmThreeCoinWager` | `ConfirmClappingWager` |
| `StartThreeCoinSpin` | `StartClappingSpin` |
| `WaitForThreeCoinLuckyStop` | `WaitForClappingLuckyStop` |
| `ThreeCoinLuckyStopInput` | `ClappingLuckyStopInput` |
| `WaitForThreeCoinReels` | `WaitForClappingReels` |
| `ThreeCoinNoWin` | `ClappingNoWin` |
| `WaitForThreeCoinNoWin` | `WaitForClappingNoWin` |
| `ThreeCoinWin` | `ClappingWin` |
| `WaitForThreeCoinWinPayout` | `WaitForClappingWinPayout` |
| `ThreeCoinClefairyWin` | `ClappingReplay` |
| `WaitForThreeCoinClefairyBonusSpin` | `WaitForClappingReplaySpin` |
| `ThreeCoinBigWin` | `ClappingBigWin` |
| `WaitForThreeCoinBigWinPayout` | `WaitForClappingBigWinPayout` |
| `threeCoinSpinCount` | `clappingSpinCount` |

Keep `ShowNeedThreeCoinsMessage` — that one really is about the 3-coin requirement.

If “three-coin mode” is official game terminology, an alternative is to keep the name but add a comment that it is the clapping bonus stage, not a cost tier. For decomp clarity, I would prefer `ClefairyClapping`.

## 2. What the “reel stop patterns” actually are

There are **three real patterns**, 0/1/2. `SLOTSMINIGAME_REEL_STOP_PATTERN_03` is only the array-size sentinel (`include/enums.h:184-188`).

As implemented, `reelStopPattern` is **not an actual reel-stop position**. It is a bonus symbol group used to select:

- the initial bonus `winChanceThreshold`
- the Clefairy variant weights

It is only read in two places:

- `SelectClefairyVariant` indexes `sSlotsMinigame_ClefairyVariantWeights[slotMachineVariant][reelStopPattern]` (`:3021-3046`).
- The stats counters `reelStopPatternCount0/1/2` (`:2996-3006`).

It does not set reel positions or paylines. A better name would be `bonusSymbolGroup`, `clefairyVariantGroup`, or `symbolGroup`.

### Pattern meanings

| Pattern | Symbols | Initial `winChanceThreshold` | Clefairy weights |
|---|---|---|---|
| 0 | Cherry / Red7 | 50 | Ditto 75%, Regular 20%, Shiny 5% |
| 1 | Galactic / Pikachu | 70 | Ditto 20%, Regular 60%, Shiny 20% |
| 2 | Rupee / Replay | 90 | Ditto 5%, Regular 20%, Shiny 75% |

The threshold comes from `sSlotsMinigame_CombinationChances` (`src/overlay101/ov101_021D94D8.c:224-231`): Red7/Cherry = 50, Galactic/Pikachu = 70, Rupee/Replay = 90.

The Clefairy weights are identical for all six machine variants (`src/overlay101/ov101_021D94D8.c:233-336`).

### How the pattern is chosen

`SelectReelStopPattern` (`src/overlay101/ov101_021D1A28.c:2984-3019`) does:

```c
v1 = RandMod100();
v2 = sSlotsMinigame_SymbolCombinationWeights[slotMachineVariant];

for (v0 = 0; v0 < SLOTSMINIGAME_SYMBOL_COUNT; v0++) {
    if (UnderflowRandByWeight(v2[v0].probability5To50, &v1) == 1) {
        winningSymbolIndex = v2[v0].symbol;
        reelStopPattern = v2[v0].stopPattern;
        winChanceThreshold = CombinationChances[winningSymbolIndex];
        return;
    }
}
```

It is a weighted random choice of `(symbol, pattern)`. The weights are percentages and sum to 100 per machine variant.

| Machine variant | Cherry (P0) | Galactic (P1) | Rupee (P2) | Replay (P2) | Pikachu (P1) | Red7 (P0) |
|---|---:|---:|---:|---:|---:|---:|
| 0, 1 | 5 | 10 | 10 | 10 | 15 | 50 |
| 2, 3 | 5 | 15 | 10 | 15 | 15 | 40 |
| 4, 5 | 5 | 20 | 15 | 20 | 10 | 30 |

Pattern totals:

| Machine variant | P0 total | P1 total | P2 total |
|---|---:|---:|---:|
| 0, 1 | 55 | 25 | 20 |
| 2, 3 | 45 | 30 | 25 |
| 4, 5 | 35 | 30 | 35 |

`SelectReelStopPattern` is called only when a bonus is being set up, from the three win-flag states (`:611-612`, `:651-652`, `:683-684`). It is not called on every normal spin.

So the clean description is:

> The “reel stop pattern” is a weighted bonus-symbol group. It selects the initial bonus continuation threshold and the Clefairy variant distribution. It does not describe where the reels stop.

## 3. `hasWon` is not “won the previous spin”

`hasWon` has nothing to do with the previous spin's result. Its only reads are the target-search depth switches:

- `FindTargetSymbolForReel0` (`:1886`)
- `FindTargetSymbolWithStopOrderForReel0` (`:1956`)
- `FindTargetSymbolForReel1Or2` (`:2102`)
- `FindTargetSymbolWithStopOrderForReel1Or2` (`:2159`)
- `FindBonusTargetSymbol` (`:2301`)

Its writes are all about the current spin:

- Normal `StartSpin`: reset to 0, set to 1 for Replay/Pikachu flags (`:330-334`).
- Three-coin/clapping `StartThreeCoinSpin`: same (`:795-799`).
- Bonus `StartBonusSpin`: set to 1 unconditionally (`:1185`).
- Wrong input clears it (`:393`, `:405`, `:416`, `:854`, `:865`, `:876`, `:1261`, `:1282`, `:1303`).

It is **not** exactly `isCorrectInputSequence`:

- It can be 1 before any input, because Replay/Pikachu flags set it at spin start.
- It can be 0 even with correct input, if the spin's flags are not Replay/Pikachu.
- In the bonus it starts at 1 regardless of input.

It really means “allow the full-reel target search” or “the lucky-stop target search may use the whole reel.” Good names:

- `fullReelTargetSearch`
- `allowFullReelTargetSearch`
- `luckyStopFullSearch`
- `targetSearchMode` as an enum: `SHORT` / `FULL`

I would not use `isCorrectInputSequence`. If you want an enum, that makes the 4-vs-21 behavior explicit and avoids the “hasWon” ambiguity entirely.

## 4. Naming review for the bonus fields

| Current | What it actually is | Suggested |
|---|---|---|
| `winChanceThreshold` | The bonus round-start continuation probability (initially 50/70/90, reduced each continued round). Also seeds the outcome-animation table. | `bonusContinueChance` or `bonusRoundContinueChance` |
| `bonusChanceFailed` | A boolean: the round-start continuation check failed. It is not a chance value. | `bonusContinueCheckFailed` or `bonusRoundStartCheckFailed` |
| `bonusMissFlag` | An RNG-rolled “miss” event during the round; can rescue a failed continuation check and force the Pikachu rally. It is not the player missing the input. | `bonusMissRolled` or `bonusMissEvent` |
| `bonusWinFlag` | A 4-state value, not a boolean: 0 = none, 1 = win roll hit, 2 = win roll hit + middle line won, 3 = win roll hit + middle line lost. | `bonusWinState` with an enum |
| `hasWon` | Full-reel target search enable, not previous-spin win and not pure input correctness. | `fullReelTargetSearch` or `targetSearchMode` |
| `reelStopPattern` | A bonus symbol group used for threshold/variant selection, not an actual reel stop. | `bonusSymbolGroup` or `clefairyVariantGroup` |
| `threeCoin...` | The Clefairy clapping bonus round, not a cost tier. | `clapping...` or `clefairyClapping...` |

For `bonusWinFlag`, an enum would be clearer:

```c
typedef enum {
    BONUS_WIN_NONE = 0,
    BONUS_WIN_ROLL_HIT = 1,
    BONUS_WIN_PAYLINE_HIT = 2,
    BONUS_WIN_PAYLINE_MISS = 3,
} BonusWinState;
```

Then `bonusWinFlag` becomes `bonusWinState`. The `== 2` check in `ReduceChanceThreshold` (`:3160`) becomes `bonusWinState == BONUS_WIN_PAYLINE_HIT`.

## 5. Vertical 3x21 reel table

Source: `sSlotsMinigame_ReelStrips` (`src/overlay101/ov101_021D94D8.c:26-96`). Positions are 1-based; the source arrays are 0-based.

| Pos | Reel 0 (left) | Reel 1 (center) | Reel 2 (right) |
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

## Bottom line

- **Three-coin mode = Clefairy clapping bonus round.** It is a real gameplay stage, not a cost tier. Rename the `ThreeCoin` family to `Clapping`/`ClefairyClapping`.
- **Reel stop pattern = bonus symbol group.** There are three: low (Cherry/Red7, 50), medium (Galactic/Pikachu, 70), high (Rupee/Replay, 90). It is chosen by weighted RNG at bonus setup and drives Clefairy variant weights. Rename it.
- **`hasWon` = full-reel search enable.** It is not previous-spin win and not pure input correctness. Rename it to `fullReelTargetSearch` or a `targetSearchMode` enum.
- **The bonus field names are misleading.** `winChanceThreshold` is a continuation chance; `bonusChanceFailed` is a check-failed boolean; `bonusMissFlag` is an RNG miss event; `bonusWinFlag` is a 4-state machine.
