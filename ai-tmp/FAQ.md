# Overlay 101 Slots Minigame FAQ

This FAQ pairs the questions from the last three analysis prompts with the
answers in assessments 31, 32, and 33. Names use the post-transform vocabulary;
the older names from those assessments appear in parentheses where useful.

## Machine variants, reels, and inputs

### What is unique about each machine variant?

There are six variant parameter sets arranged in three pairs. All variants share
the same reel strips, base payouts, symbol-combination table, Clefairy-variant
weights, clapping flag weights, and pointing-round probability table.

The variant-dependent tables are:

- single-coin flag chance;
- high-bit (bonus) versus low-bit (normal) symbol-flag split;
- matching-ball display threshold;
- symbol-combination weights;
- clapping-round flag threshold;
- miss and win thresholds;
- chance-reduction weights.

Variants 0/1 are the least bonus-heavy, 2/3 are the middle pair, and 4/5 are the
most bonus-heavy. Variant 5 is the outlier: its matching-ball display threshold
is 70% instead of 80%, and it has the weakest chance reduction. The physical
machine ID is mapped to a variant through a per-session shuffle, so a physical
machine does not reliably identify the variant.

### Are the reel layouts static or randomly generated?

Static. `sSlotsMinigame_ReelStrips[3][21]` is a constant table of three different
21-symbol strips. Only each reel's starting offset is randomized, once when the
minigame starts. There is no per-spin reel generation and no per-variant reel
layout.

### Does the ball colour affect the matching symbol? What about the Premier Ball?

No. The symbol flag is selected first; the ball is then chosen from that flag.
A Poke Ball means the game already selected a cherry flag, not that the ball
caused cherry to be selected.

Premier is a neutral visual fallback used when the matching-ball display roll
fails. It does not clear the selected symbol flag, does not clear
`fullReelTargetSearch` (formerly `hasWon`), and does not remove the lucky-stop
opportunity. It has no outcome branch.

### What mechanically differs between the Clefairy variants?

Nothing mechanical. Regular, Ditto, and Shiny Clefairy differ only in sprite
tile, palette, cell, and animation resources. `clefairyVariant` is not read by
any bonus, payout, or RNG branch.

There is a statistical correlation: `pointingRoundSymbolTier` (formerly
`reelStopPattern`) chooses both the initial `continueChance` (formerly
`winChanceThreshold`) and the Clefairy-variant weights. A Shiny Clefairy is more
likely to appear with a 90% tier, which can make it look as though the sprite
affects continuation. The tier is the causal variable, not the sprite.

### Does pressing Y/B/A in sync with Clefairy's claps improve the outcome?

No. In the clapping round the accepted order is always `Y, B, A`; the clapping
animation is cosmetic and no frame or clap timing is checked. In the pointing
round the order is random and cued by Clefairy's pointing animations, but the
check is still order-only. Neither round checks rhythm or synchronisation.

### Is there always a desired stop order? Does a correct order guarantee a win? Does a wrong order guarantee a loss? Is timing irrelevant?

- **Desired order:** normal and clapping play always expect `Y, B, A`; only the
  pointing round randomizes the order among six variants. The sequence only
  matters when `symbolSelectionFlags != 0`.
- **Correct order is not a universal win:** it preserves
  `fullReelTargetSearch`, but does not set `luckyStopActive`. A spin with no
  selected flag skips target selection entirely. A previous reel's failed
  target search also clears `luckyStopActive` for later reels. The assisted stop
  can still fail and fall back to a non-winning stop.
- **Wrong order is not always a hard loss:** in normal and clapping play, wrong
  input clears `fullReelTargetSearch` but leaves `luckyStopActive` set, so the
  game still tries a shorter 4-step search. In the pointing round, wrong input
  clears both, and the remaining reels are steered to a non-winning stop, which
  is effectively a forced loss for that spin.
- **Timing:** input validation checks button identity only, not frame timing.
  The reel position at press time still affects the search window. The 21-step
  search makes timing largely irrelevant for reachability; the 4-step search
  makes it more noticeable.

## Search depth and pointing-round continuation

### Do the 21-step and 4-step searches correspond to `luckyStopActive == true/false`?

No. `luckyStopActive` is the outer gate that decides whether target selection is
attempted at all. The search-depth switch is `fullReelTargetSearch` (formerly
`hasWon`):

| `luckyStopActive` | `fullReelTargetSearch` | Behaviour |
|---|---|---|
| 0 | any | No target search; use the non-winning selector. |
| 1 | 0 | 4-step bounded target search. |
| 1 | 1 | 21-step/full-reel target search. |

### Is the 21-step search timing-independent?

Effectively yes for reachability: it can scan the whole 21-symbol reel and wait
for the target. It is not literally timing-irrelevant:

- the reel still has to spin to the target;
- placement-validity rules can still make a target fail;
- wrong input downgrades the search to 4 steps;
- a previous reel's failed target search clears `luckyStopActive`, so later
  reels do not search at all.

The 4-step path is a bounded lookback of up to four steps plus immediate visible
candidates, not a strict four-symbol window.

### How is the pointing-round streak continued or stopped?

A round is 15 paid spins. At round start, `pointingRoundStreak++` and the game
rolls the 50/70/90 `continueChance` check into `continueCheckFailed` (formerly
`bonusChanceFailed`).

At round end, the streak stops only when both of these are true:

1. the round-start continuation check failed;
2. no `backupContinueCheck` (formerly `bonusMissFlag`) was rolled during the
   round.

If the round-start check succeeded, the round always continues. If it failed but
a backup check was rolled, the round also continues.
`ResolvePointingRoundContinueChance` only reduces the chance and chooses a
continuation animation; it always returns to the next round. The actual stop is
handled by `EndPointingRoundSpins`.

### Does Clefairy type affect streak continuation?

Not mechanically. It is only used for graphics and animation. It is
statistically correlated with `pointingRoundSymbolTier`, and therefore with the
initial `continueChance`, which can make the claim look true.

### Do `symbolSelectionFlags` determine the outcome?

They are RNG-derived in normal and clapping play and hardcoded to Replay in the
pointing round. They encode the intended target and strongly bias the assist,
but they do not solely determine the final grid or payout:

- target search can fail and fall back to a non-winning stop;
- wrong input can downgrade or disable the assist;
- payline evaluation reads the actual reel positions, not the flags;
- when the flags are zero, the game deliberately selects a non-winning stop.

### Does a correct input sequence guarantee `SelectLuckyStopTarget` runs?

No. `SelectLuckyStopTarget` is only called when `luckyStopActive == 1`. Correct
input preserves `fullReelTargetSearch`; it does not set `luckyStopActive`.

Target selection is skipped when:

- no flags were selected in normal or clapping play;
- a previous reel's target search failed and cleared `luckyStopActive`;
- the pointing round received a wrong input, which clears both
  `fullReelTargetSearch` and `luckyStopActive`;
- `symbolSelectionFlags == 0`, which makes `SelectLuckyStopTarget` return early.

Conversely, wrong input in normal or clapping play does not prevent target
selection; it only downgrades the search to 4 steps.

### Are all rounds 3 coins except free replay spins?

No.

| Path | Coin cost |
|---|---:|
| Normal round | 3 |
| Clapping round | 3 |
| Pointing round | 1 |
| Free replay/free clapping spin | 0 |

Normal and clapping both cost 3 coins, so "three-coin" is a mode name, not a
higher wager. The pointing round is the real paid exception: each spin costs 1
coin, and the payout counter is reduced by 1 when the wager is taken.

## Clapping round, symbol tiers, and naming

### What is "three-coin mode" really?

It is the Clefairy clapping bonus round, not a separate wager tier and not the
pointing bonus.

A normal spin can end in a win-flag state that calls
`SelectPointingRoundSymbolTier` and `SelectClefairyVariant`, then enters the
clapping stage. Inside the clapping stage:

- no win repeats the paid clapping round;
- Replay gives a free clapping spin;
- Galactic/Red7 bonus flags give a big win and escalate to the pointing round;
- any other win repeats the paid clapping round.

The clapping stage uses `isPointingRoundSpin == 0` and the normal
`SelectLuckyStopTarget` path. The pointing round uses `isPointingRoundSpin == 1`
and `SelectPointingRoundLuckyStopTarget`.

### What are the "reel stop patterns" actually?

They are not reel positions. The renamed `pointingRoundSymbolTier` is a weighted
bonus-symbol group selected at bonus setup. It drives:

- the initial `continueChance` (50, 70, or 90);
- the Clefairy-variant weights.

There are three real tiers:

| Tier | Symbols | Initial `continueChance` | Clefairy weights |
|---|---|---|---|
| 0 | Cherry / Red7 | 50 | Ditto 75%, Regular 20%, Shiny 5% |
| 1 | Galactic / Pikachu | 70 | Ditto 20%, Regular 60%, Shiny 20% |
| 2 | Rupee / Replay | 90 | Ditto 5%, Regular 20%, Shiny 75% |

`SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_03` is only the array-size sentinel.
The tier does not set reel positions or paylines.

### Is `hasWon` "won the previous spin"?

No. It has been renamed to `fullReelTargetSearch`. It selects the 4-step versus
21-step target search. It is not the previous spin's result and not a pure
"correct input" flag:

- it can be 1 before any input when Replay/Pikachu flags are selected;
- it can be 0 with correct input when the selected flags are not
  Replay/Pikachu;
- the pointing round starts it at 1 unconditionally;
- wrong input clears it.

### What should the misleading bonus fields be named?

| Old name | New name | Meaning |
|---|---|---|
| `winChanceThreshold` | `continueChance` | Round-start continuation probability, initially 50/70/90. |
| `bonusChanceFailed` | `continueCheckFailed` | Boolean result of the round-start continuation check. |
| `bonusMissFlag` | `backupContinueCheck` | RNG-rolled miss event that can rescue a failed continuation check. |
| `bonusWinFlag` | `pointingRoundWinCheck` | Four-state pointing-round win/check result. |
| `hasWon` | `fullReelTargetSearch` | Enables the 21-step target search. |
| `reelStopPattern` | `pointingRoundSymbolTier` | Bonus symbol tier used for threshold and Clefairy selection. |
| `threeCoin...` | `clappingRound...` | The Clefairy clapping bonus round. |

`pointingRoundWinCheck` values remain:

| Value | Meaning |
|---:|---|
| 0 | No win roll hit. |
| 1 | Win roll hit; payline result is still pending. |
| 2 | Payline hit. |
| 3 | Payline miss. |

Value `1` is transient. `StartPointingRoundSpin` sets it after a successful
win roll, and `BonusPointingRound` resolves it to `2` or `3` after evaluating
the middle line.
