# Overlay101 slots analysis assessment

- Timestamp: 2026-11-20T08:10:00Z
- Operation: Analyse (non-destructive)
- Scope: `src/overlay101`, `include/overlay101`, related shared enums/structs,
  and the machine-ID mapping in `src/unk_0203D1B8.c`.
- Source was not modified. This file is the only new output.

## Terminology

There are three different "rounds" in the code, and they behave differently:

- **Single-coin normal spin** — `SlotsMinigame_PlayState_StartSpin`
  (`src/overlay101/ov101_021D1A28.c:324`).
- **Three-coin clapping spin** — `SlotsMinigame_PlayState_StartThreeCoinSpin`
  (`src/overlay101/ov101_021D1A28.c:789`). Clefairy claps while the reels are
  stopped.
- **Bonus pointing spin** — `SlotsMinigame_PlayState_StartBonusSpin`
  (`src/overlay101/ov101_021D1A28.c:1179`). Clefairy points a random sequence,
  and the player repeats it.

The word "bonus" in the question can mean either the three-coin clapping round
or the later pointing round. They are not the same code path.

## Short answers

1. **Machine variants** are six probability parameter sets arranged in three
   pairs. They share the same reel strips and base payouts, but differ in
   single-coin flag chance, bonus/normal flag weighting, symbol-combination
   weights, bonus win/miss thresholds, and chance-reduction weights. Variant 5
   is the outlier: it has a 70% matching-ball display threshold instead of 80%,
   and the weakest chance reduction. The physical machine ID to variant mapping
   is shuffled per session.
2. **Reel layouts** are static: three fixed 21-symbol strips. Only each reel's
   starting offset is randomized once per play session. There is no per-spin
   random reel generation and no per-variant reel layout.
3. **The ball does not cause the matching symbol.** The symbol flag is selected
   first; the ball is then chosen from that flag. Seeing a Poke Ball means the
   game already selected a cherry flag. The Premier Ball is the fallback when
   the matching-ball display roll fails; it does not clear the flag or the
   lucky-stop opportunity and has no outcome effect.
4. **Clefairy variants have no mechanical difference.** Regular, Ditto, and
   Shiny differ only in sprite tile/palette/cell/animation resources. The
   variant is selected by `reelStopPattern` weights, not by the ball, and no
   outcome branch reads `clefairyVariant`.
5. **Clap-sync is bunk.** In the three-coin clapping round the accepted input
   order is always `Y, B, A`; the clapping animation is cosmetic and no frame
   or clap timing is checked. In the bonus pointing round the order is random
   and is cued by Clefairy's pointing animations, but it is still order-only.
6. **There is no universal "correct order always wins" rule.** In normal and
   three-coin play the accepted order is fixed `Y, B, A`, but it only matters
   when a symbol flag was selected. Even then the game tries an assisted stop
   and can fall back to a non-winning stop. The deep (21-step) search is only
   enabled for replay/pikachu flags; cherry/rupee flags start with `hasWon = 0`
   and only get a 4-step search. Wrong order is not an instant hard loss in
   normal play, but it weakens the assist; in the bonus pointing round it also
   clears `luckyStopActive` and steers to a non-winning stop. Timing is not
   checked, but the reel position at press time affects the search window.

## 1. What is unique about each machine variant?

### Variant selection is shuffled

Twelve physical machine IDs map to six variants through
`SlotsMinigame_GetShuffledMachineVariant`
(`src/unk_0203D1B8.c:1568-1606`). The base mapping is:

```text
machine 0 -> variant 0
machine 1 -> variant 5
machine 2 -> variant 1
machine 3 -> variant 1
machine 4 -> variant 4
machine 5 -> variant 4
machine 6 -> variant 2
machine 7 -> variant 2
machine 8 -> variant 2
machine 9 -> variant 3
machine 10 -> variant 3
machine 11 -> variant 3
```

That array is then shuffled with `LCRNG_Next() % SLOT_MACHINE_COUNT`
(`src/unk_0203D1B8.c:1590-1605`). So a physical machine ID does not reliably
mean a particular variant across sessions.

### What is shared

All six variants use:

- the same three reel strips (`sSlotsMinigame_ReelStrips`,
  `src/overlay101/ov101_021D94D8.c:26-96`);
- the same normal and bonus payouts
  (`src/overlay101/ov101_021D94D8.c:98-114`);
- the same combination-chance table
  (`sSlotsMinigame_CombinationChances`,
  `src/overlay101/ov101_021D94D8.c:224-231`);
- the same Clefairy variant weights
  (`src/overlay101/ov101_021D94D8.c:233-336`);
- the same three-coin flag-weight table `{5, 15, 30, 50}`
  (`src/overlay101/ov101_021D94D8.c:347-354`). Note: `SelectSymbolFlags`
  currently reads index 1 for both rupee and pikachu
  (`src/overlay101/ov101_021D1A28.c:3101-3111`), so the effective sequence is
  5/15/15/remainder. This quirk is identical for all six variants, so it does
  not change the variant comparison.
- the same bonus probability-outcome table
  (`src/overlay101/ov101_021D94D8.c:383-450`).

### What differs

The variant-dependent tables are:

- `sSlotsMinigame_BallBonusChanceThresholds`
  (`src/overlay101/ov101_021D94D8.c:116-123`) — chance to select a symbol flag
  in single-coin play: 25/25/30/30/35/35%.
- `sSlotsMinigame_SymbolFlagPairs`
  (`src/overlay101/ov101_021D94D8.c:125-162`) — high-bit (bonus) vs low-bit
  (normal) split for cherry, rupee, pikachu, and replay. The total per symbol is
  constant (cherry 5%, rupee 15%, pikachu 40%, replay 40%); higher variants
  shift weight from normal to bonus bits.
- `sSlotsMinigame_VariantThresholds`
  (`src/overlay101/ov101_021D94D8.c:164-171`) — matching-ball display gate:
  80% for variants 0-4, 70% for variant 5. This is visual, not an outcome roll.
- `sSlotsMinigame_SymbolCombinationWeights`
  (`src/overlay101/ov101_021D94D8.c:173-222`) — weights for the symbol/stop
  pattern used by the bonus/win-flag path. Higher variants reduce Red7 and
  increase Galactic/Replay.
- `sSlotsMinigame_BallBonusChances`
  (`src/overlay101/ov101_021D94D8.c:338-345`) — the three-coin branch threshold:
  25/25/30/30/35/35%. In three-coin play a flag is always selected; a roll below
  this threshold uses the normal flag weights, while a roll at/above it selects
  a Galactic/Red7 bonus flag (`SelectSymbolFlags`,
  `src/overlay101/ov101_021D1A28.c:3064-3116`).
- `sSlotsMinigame_MissChanceThresholds`
  (`src/overlay101/ov101_021D94D8.c:356-363`) — 1/1/3/3/5/5%.
- `sSlotsMinigame_WinChanceThresholds`
  (`src/overlay101/ov101_021D94D8.c:365-372`) — 3/3/5/5/7/7%.
- `sSlotsMinigame_ChanceReductionWeights`
  (`src/overlay101/ov101_021D94D8.c:374-381`) — how much the bonus chance
  threshold is reduced: `{25,20}`, `{20,15}`, `{15,15}`, `{15,15}`, `{10,15}`,
  `{5,10}`. Lower weights mean less reduction, i.e. a better bonus chance.

A compact view:

| Variant | Single-coin flag chance | Flag split (cherry / rupee / pikachu / replay, high+low) | Combo weights, separate roll (Cherry / Galactic / Rupee / Replay / Pikachu / Red7) | Miss / Win | Reduction | Matching-ball display |
|---|---|---|---|---|---|---|
| 0 | 25% | 1+4 / 2+13 / 1+39 / 1+39 | 5 / 10 / 10 / 10 / 15 / 50 | 1% / 3% | 25,20 | 80% |
| 1 | 25% | 1+4 / 2+13 / 1+39 / 1+39 | 5 / 10 / 10 / 10 / 15 / 50 | 1% / 3% | 20,15 | 80% |
| 2 | 30% | 2+3 / 4+11 / 2+38 / 2+38 | 5 / 15 / 10 / 15 / 15 / 40 | 3% / 5% | 15,15 | 80% |
| 3 | 30% | 3+2 / 4+11 / 2+38 / 2+38 | 5 / 15 / 15 / 15 / 10 / 40 | 3% / 5% | 15,15 | 80% |
| 4 | 35% | 4+1 / 6+9 / 3+37 / 3+37 | 5 / 20 / 15 / 20 / 10 / 30 | 5% / 7% | 10,15 | 80% |
| 5 | 35% | 4+1 / 6+9 / 3+37 / 3+37 | 5 / 20 / 15 / 20 / 10 / 30 | 5% / 7% | 5,10 | 70% |

In simple terms:

- **Variants 0/1** are the least bonus-heavy: 25% single-coin flag chance,
  Red7-heavy combination weights (50%), low bonus win/miss flags, and the
  strongest chance reduction. Variant 1 is slightly more generous than 0 only
  through the reduction weights.
- **Variants 2/3** are the middle pair: 30% single-coin flag chance, Red7 at
  40%, medium bonus win/miss flags, and equal 15/15 reduction. Variant 3 moves
  weight from Pikachu to Rupee and shifts cherry's high/low split.
- **Variants 4/5** are the most bonus-heavy: 35% single-coin flag chance, Red7
  at 30%, higher bonus win/miss flags, and weaker chance reduction. Variant 5 is
  the outlier: the weakest reduction (5/10) and a 70% matching-ball display gate
  instead of 80%.

The matching-ball display gate is not the same as the flag chance. A Premier
Ball does not mean the spin has no selected symbol; see section 3.

## 2. Are there different reel layouts? Static or random?

### Static strips

`sSlotsMinigame_ReelStrips[3][21]` is a `const` table with three different
21-symbol strips (`src/overlay101/ov101_021D94D8.c:26-96`). The strips are:

```text
Reel 0: 5 3 1 0 2 4 5 3 1 2 4 5 3 1 2 4 5 2 0 2 4
Reel 1: 3 0 1 5 4 2 3 0 5 4 2 3 0 5 4 2 3 1 5 4 2
Reel 2: 4 2 1 0 2 5 4 2 1 3 5 4 2 1 3 5 4 2 0 3 5
```

Symbol IDs: `0 = Red7`, `1 = Galactic`, `2 = Replay`, `3 = Cherry`,
`4 = Pikachu`, `5 = Rupee`.

The three strips are not identical. Counts per strip:

| Reel | Red7 | Galactic | Replay | Cherry | Pikachu | Rupee |
|---|---:|---:|---:|---:|---:|---:|
| 0 | 2 | 3 | 5 | 3 | 4 | 4 |
| 1 | 3 | 2 | 4 | 4 | 4 | 4 |
| 2 | 2 | 3 | 5 | 3 | 4 | 4 |

Reels 0 and 2 have the same symbol counts but a different order; reel 1 has a
different count distribution.

### Randomization is only the starting offset

`SlotsMinigame_Play_Start` calls `SlotsMinigame_RandomizeReelPositions`
(`src/overlay101/ov101_021D1A28.c:206-214`). That function does:

```c
v1 = (int)LCRNG_Next() % 21;
overlayState->reelOffsets[v0] = v1;
```

for each of the three reels (`src/overlay101/ov101_021D1A28.c:225-237`). This
happens once when the minigame starts, not once per spin. After that the reels
advance continuously and are stopped at target offsets.

The visible window is three symbols. `SlotsMinigame_GetReelSymbolAtOffset`
wraps with `% 21` (`src/overlay101/ov101_021D1A28.c:4523-4532`), and
`SlotsMinigame_GetVisibleReelSymbol` adjusts for a fractional reel position
(`src/overlay101/ov101_021D1A28.c:4534-4543`).

There is no variant-specific reel layout. The same `sSlotsMinigame_ReelStrips`
is used for all six variants.

## 3. Does the ball colour affect the matching symbol? What about Premier?

### The causal order is symbol flag first, ball second

`SlotsMinigame_PlayState_StartSpin` does this
(`src/overlay101/ov101_021D1A28.c:324-348`):

1. `SlotsMinigame_SelectSymbolFlagsFromLCRNG` selects `symbolSelectionFlags`.
2. `hasWon` is set for replay/pikachu flags.
3. If a flag was selected, the game rolls
   `SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold`.
4. If that roll fails, the ball is `SLOTSMINIGAME_BALL_PREMIER`; otherwise the
   ball is `SlotsMinigame_GetBallFromFlags(symbolSelectionFlags)`.
5. `luckyStopActive` is set to 1 for any non-zero flag.

So the flag is chosen before the ball exists. The ball cannot influence the
flag chance, because the flag chance was already resolved.

### The flag-to-ball mapping

`SlotsMinigame_GetBallFromFlags`
(`src/overlay101/ov101_021D1A28.c:4714-4734`) maps:

| Flag bits | Symbol flag | Ball |
|---|---|---|
| bits 0/1 | Replay | Great Ball (blue) |
| bits 2/3 | Cherry | Poke Ball (red) |
| bits 4/5 | Pikachu | Ultra Ball (yellow) |
| bits 6/7 | Rupee | Safari Ball (green) |
| no matching pair | — | Premier Ball (white fallback) |

`SlotsMinigame_GetSymbolFromFlags`
(`src/overlay101/ov101_021D1A28.c:4560-4587`) uses the same bit pairs to return
the target symbol. That is why the colours line up: Poke/red goes with
Cherry/red, Great/blue with Replay/blue, Ultra/yellow with Pikachu/yellow, and
Safari/green with Rupee/green.

This exactly explains the observation, but the direction is the opposite of the
hypothesis: the ball is a **reveal** of the already-selected flag, not a
modifier. Conditional on seeing a Poke Ball, the selected flag is cherry; but
the unconditional chance of cherry is set by
`sSlotsMinigame_BallBonusChanceThresholds` and
`sSlotsMinigame_SymbolFlagPairs`, not by the ball.

### Premier Ball

Premier is the fallback in `StartSpin` when
`SlotsMinigame_LCRNGLessThanSlotMachineVariantThreshold` returns 0
(`src/overlay101/ov101_021D1A28.c:338-344`). It is also the fallback at the end
of `GetBallFromFlags` (`src/overlay101/ov101_021D1A28.c:4732-4733`).

The important part is that the Premier branch does **not** clear
`symbolSelectionFlags`, does **not** clear `hasWon`, and does **not** skip the
`luckyStopActive = 1` assignment. The code sets Premier, then falls through to
the same `luckyStopActive = 1` and animation-state setup. So Premier means:

- a flag was selected;
- the game did not display the matching coloured ball;
- the lucky-stop opportunity remains.

The ball value is used for graphics: `Animation_StartSpin_InitBallBonusChance`
passes `animationManager->ball` to
`SlotsMinigame_Play_InitBallBonusChanceManager`
(`src/overlay101/ov101_021D1A28.c:3408-3416`), and
`SlotsMinigame_Play_BallBonusChance_LoadGraphics` loads the corresponding
tile/palette/cell/animation resources
(`src/overlay101/ov101_021D59AC.c:810-823`). There is no outcome branch on the
ball value.

The only side effect of the non-Premier branch is
`ballBonusChanceRollCount++` (`src/overlay101/ov101_021D1A28.c:343`), which is a
statistic. Premier does not remove the symbol or the chance to win.

There is no white symbol because Premier is not mapped to a symbol at all. It is
a neutral "no matching ball" graphic. The selected symbol is still whatever the
flag says; Premier can appear with any of the four symbol flags.

## 4. What mechanically differs between the Clefairy variants?

### Selection

`SlotsMinigame_SelectClefairyVariant` selects from
`sSlotsMinigame_ClefairyVariantWeights[slotMachineVariant][reelStopPattern]`
(`src/overlay101/ov101_021D1A28.c:3021-3050`). The six machine-variant blocks
are identical (`src/overlay101/ov101_021D94D8.c:233-336`), so the machine
variant does not change Clefairy odds.

The weights depend only on `reelStopPattern`:

| Stop pattern | Shiny | Regular | Ditto |
|---|---:|---:|---:|
| 0 | 5% | 20% | 75% |
| 1 | 20% | 60% | 20% |
| 2 | 75% | 20% | 5% |

`reelStopPattern` is chosen together with `winningSymbolIndex` in
`SlotsMinigame_SelectReelStopPattern`
(`src/overlay101/ov101_021D1A28.c:2984-3019`). That symbol selection is
independent of `symbolSelectionFlags`; it is its own weighted roll. The
symbol-combination table maps:

- Cherry and Red7 to pattern 0;
- Galactic and Pikachu to pattern 1;
- Rupee and Replay to pattern 2.

So the Clefairy variant is correlated with the separately selected
`winningSymbolIndex`/stop pattern, not with the ball and not necessarily with the
flagged symbol. For example, when the selected symbol is Rupee or Replay, pattern
2 is used, which is mostly Shiny; when it is Red7 or Cherry, pattern 0 is used,
which is mostly Ditto.

### Actual effect

There is no mechanical effect. `clefairyVariant` is used only to index
`sSlotsMinigame_Play_ClefairyVariantResourceIndices`
(`src/overlay101/ov101_021D59AC.c:1051-1061`, table at
`src/overlay101/ov101_021D59AC.c:2658-2662`):

| Variant | Tile | Palette | Cell | Animation |
|---|---:|---:|---:|---:|
| Regular | 0x30 | 0x33 | 0x31 | 0x32 |
| Ditto | 0x34 | 0x33 | 0x35 | 0x36 |
| Shiny | 0x30 | 0x37 | 0x31 | 0x32 |

The Clefairy manager receives the variant as a user integer
(`src/overlay101/ov101_021D59AC.c:1071-1081`), and the only non-log use is the
resource lookup above. The same Clefairy animation-state logic/enum is used for
all variants; only the loaded resource indices differ. The cry is always
`SPECIES_CLEFAIRY` (`src/overlay101/ov101_021D59AC.c:1227`). No bonus, payout, or
RNG path branches on `clefairyVariant`.

The observation "Premier + Rupee = Shiny Clefairy, Replay = Ditto" is therefore
not a Premier effect. The code does not consult the ball when choosing the
Clefairy variant; it uses the independently selected winning symbol/stop pattern.
When the selected symbol is Rupee or Replay, pattern 2 is used, which is mostly
Shiny. A Replay + Ditto sighting would be the 5% Ditto case (or a different
selected symbol), not a deterministic Premier rule.

## 5. Does pressing Y/B/A in sync with Clefairy's claps improve the outcome?

No, as stated. The clapping animation is not an input-timing gate.

### Three-coin clapping round

`SlotsMinigame_PlayState_StartThreeCoinSpin`
(`src/overlay101/ov101_021D1A28.c:789-828`) sets animation state 9. That state
runs `SlotsMinigame_Animation_ThreeCoinSpinStart_SetClefairyState4`, which sets
`SLOTSMINIGAME_CLEFAIRY_ANIMATION_CLAPPING`
(`src/overlay101/ov101_021D1A28.c:3746-3757`).

The input handler is `SlotsMinigame_PlayState_ThreeCoinLuckyStopInput`
(`src/overlay101/ov101_021D1A28.c:844-889`). It:

- appends `PAD_BUTTON_Y`, `PAD_BUTTON_B`, or `PAD_BUTTON_A` to
  `inputSequence`;
- calls `SlotsMinigame_IsInputSequenceCorrect`;
- stops the corresponding reel.

`SlotsMinigame_IsInputSequenceCorrect` compares against the fixed array
`{ PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A }`
(`src/overlay101/ov101_021D1A28.c:4762-4776`). There is no frame counter, no
timestamp, and no comparison to the Clefairy animation frame. There is a fixed
8-frame delay before the input state
(`src/overlay101/ov101_021D1A28.c:830-841`), but it is a startup delay, not a
clap-sync check. The clapping animation is cosmetic. Pressing in sync with a clap
does nothing extra; only the button order is checked.

### Bonus pointing round

The later bonus spin is different. `SlotsMinigame_PlayState_StartBonusSpin`
sets `symbolSelectionFlags = REPLAY`, `luckyStopActive = 1`, `hasWon = 1`, and
calls `Overlay101State_SetNextRandOf6` to choose `desiredSequence`
(`src/overlay101/ov101_021D1A28.c:1179-1196`). The six sequences are in
`sSlotsMinigame_InputSequenceVariants`
(`src/overlay101/ov101_021D1A28.c:4827-4852`). Clefairy points left/up/right in
that order, and `SlotsMinigame_IsInputSequenceCorrectForRandom` checks the
player's order against it (`src/overlay101/ov101_021D1A28.c:4778-4792`).

Even here, the check is order-only. Clefairy is pointing, not clapping, and
there is no rhythm/timing check. The random sequence is a memory/sequence task,
not a clap-sync task.

### Conclusion

The Bulbapedia-style claim is bunk as written. In the clapping round the order is
always `Y, B, A`; in the pointing round the order is random but cued by pointing
animations. Neither checks whether the button press is synchronised to a clap.

## 6. Is there always a desired stop order? Does it guarantee a win?

### What "desired sequence" means in each mode

- **Single-coin normal spin:** `SlotsMinigame_IsInputSequenceCorrect` always
  expects `Y, B, A` (`src/overlay101/ov101_021D1A28.c:4762-4776`).
  `desiredSequence` is not randomized here.
- **Three-coin clapping spin:** same fixed `Y, B, A` check
  (`src/overlay101/ov101_021D1A28.c:844-889`).
- **Bonus pointing spin:** `desiredSequence` is randomized among six variants
  by `Overlay101State_SetNextRandOf6`
  (`src/overlay101/ov101_021D1A28.c:3202-3205`, called at
  `src/overlay101/ov101_021D1A28.c:1196`), and checked by
  `IsInputSequenceCorrectForRandom`.

So "there is always a specific desired sequence" is not quite right. In normal
and three-coin play it is a fixed `Y, B, A`; only the bonus pointing round has a
random sequence. And the sequence only matters if the spin has a selected
symbol flag.

### The flag gate

`StartSpin` sets `luckyStopActive` only when `symbolSelectionFlags != 0`
(`src/overlay101/ov101_021D1A28.c:336-348`). If no flag was selected, the reels
use the non-winning selector regardless of what the player presses. In that
case there is no desired winning order.

### Correct order is not a universal guarantee

When `luckyStopActive` is 1, `SlotsMinigame_ReelTask_Stop` tries
`SelectLuckyStopTarget`; if that fails, it calls `SelectNonWinningStop` and
clears `luckyStopActive`
(`src/overlay101/ov101_021D1A28.c:1689-1716`). The fallback actively searches
for a stop that does not create a win
(`src/overlay101/ov101_021D1A28.c:2316-2373`). Therefore the assisted stop is
best-effort, not a hard "you pressed the right order, so you win" flag.

There is an additional asymmetry. `StartSpin` sets `hasWon = 1` only for replay
and pikachu flags:

```c
if (flags & (REPLAY | REPLAY_BONUS | PIKACHU | PIKACHU_BONUS))
    hasWon = 1;
```

(`src/overlay101/ov101_021D1A28.c:330-334`). The target search uses `hasWon` to
choose its search depth:

- `hasWon == 0` -> 4-step search;
- `hasWon == 1` -> 21-step search.

See `src/overlay101/ov101_021D1A28.c:1884-1888`,
`src/overlay101/ov101_021D1A28.c:1954-1958`,
`src/overlay101/ov101_021D1A28.c:2100-2104`,
`src/overlay101/ov101_021D1A28.c:2157-2161`, and
`src/overlay101/ov101_021D1A28.c:2299-2303`.

Consequences:

- **Replay/pikachu flags:** `hasWon` starts at 1, and a correct `Y, B, A` order
  keeps it at 1. The target search gets the full strip (21 steps). In normal
  play this is the strongest assist and will normally produce the intended
  payline, but the code still has the failure fallback.
- **Cherry/rupee flags:** `hasWon` starts at 0. The correct order does not set it
  to 1; `LuckyStopInput` only clears it on a wrong order. So even with `Y, B, A`
  these flags only get the 4-step search and can fail, falling back to a
  non-winning stop.
- **No flag:** no lucky stop at all; the non-winning selector is used.

This is why "the correct order always produces a winning payline" is too strong.
It is a strong assist for the common replay/pikachu flags, not a universal
guarantee.

### Does a wrong order guarantee a loss?

Not as a hard rule in normal/three-coin play. A wrong order sets `hasWon = 0`
(`src/overlay101/ov101_021D1A28.c:392-394`, `404-406`, `415-417`), but it does
not clear `luckyStopActive` in those paths. The game still calls
`SelectLuckyStopTarget`; it just uses the shorter 4-step search. A win can still
happen if the target is close enough, and if the search fails the fallback is a
non-winning stop. So it is a degraded chance, not an explicit loss flag.

The bonus pointing round is stricter. `BonusLuckyStopInput` clears both
`hasWon` and `luckyStopActive` on a wrong input
(`src/overlay101/ov101_021D1A28.c:1252-1326`). The remaining reels then go
through `SelectNonWinningBonusStop`, which searches for a stop that does not win
the middle line (`src/overlay101/ov101_021D1A28.c:2375-2429`). That is
effectively a forced loss for the spin, implemented as "avoid a win" rather than
a single loss flag.

### Is timing irrelevant?

For input validation, yes: the code compares button identities only, with no
frame or clap timing. For the outcome, timing is not completely irrelevant,
because the reel positions at the moment of each press are the starting point
for the target search. The game searches a window (4 steps normally, 21 when
`hasWon == 1`), so waiting changes which stop positions are available. There is
no designated "correct frame", but the exact moment can affect whether the
assist finds a target. In the bonus pointing round, `hasWon == 1` gives the full
21-step search, so timing is largely irrelevant there; in normal play with
`hasWon == 0`, the 4-step window makes timing more noticeable.

## Bottom line

- The ball is a **consequence** of the selected symbol flag, not a cause.
- Premier is a neutral visual fallback; it does not remove the symbol or the
  lucky-stop chance.
- Clefairy variants are cosmetic.
- Clap-sync is not implemented; only button order is checked.
- Normal/three-coin play uses a fixed `Y, B, A` order, and only the bonus
  pointing round uses a random order.
- The assisted stop is real, but it is not an unconditional win guarantee, and a
  wrong order is not always an unconditional loss.

## Evidence index

- Reel strips and payouts: `src/overlay101/ov101_021D94D8.c:26-114`.
- Variant tables: `src/overlay101/ov101_021D94D8.c:116-231`,
  `src/overlay101/ov101_021D94D8.c:338-381`.
- Clefairy weights: `src/overlay101/ov101_021D94D8.c:233-336`.
- Bonus probability table: `src/overlay101/ov101_021D94D8.c:383-450`.
- Reel start randomization: `src/overlay101/ov101_021D1A28.c:206-237`.
- StartSpin / flag / ball / lucky stop:
  `src/overlay101/ov101_021D1A28.c:324-368`.
- LuckyStopInput: `src/overlay101/ov101_021D1A28.c:384-429`.
- Three-coin start and input: `src/overlay101/ov101_021D1A28.c:789-889`.
- Bonus start and input: `src/overlay101/ov101_021D1A28.c:1179-1326`.
- Reel stop / target selection / fallback:
  `src/overlay101/ov101_021D1A28.c:1689-1716`,
  `src/overlay101/ov101_021D1A28.c:1791-1865`,
  `src/overlay101/ov101_021D1A28.c:1867-2292`,
  `src/overlay101/ov101_021D1A28.c:2316-2470`,
  `src/overlay101/ov101_021D1A28.c:2472-2607`.
- Symbol flag selection: `src/overlay101/ov101_021D1A28.c:2895-2970`.
- Reel stop pattern and Clefairy selection:
  `src/overlay101/ov101_021D1A28.c:2984-3050`.
- Three-coin flag selection: `src/overlay101/ov101_021D1A28.c:3052-3116`.
- Bonus chance / desired sequence:
  `src/overlay101/ov101_021D1A28.c:3118-3205`.
- Visible symbol and payline checks:
  `src/overlay101/ov101_021D1A28.c:4523-4543`,
  `src/overlay101/ov101_021D1A28.c:4589-4697`.
- Flag-to-symbol / flag-to-ball / input checks:
  `src/overlay101/ov101_021D1A28.c:4560-4587`,
  `src/overlay101/ov101_021D1A28.c:4714-4734`,
  `src/overlay101/ov101_021D1A28.c:4762-4792`,
  `src/overlay101/ov101_021D1A28.c:4827-4852`.
- Ball animation and Clefairy graphics:
  `src/overlay101/ov101_021D59AC.c:810-823`,
  `src/overlay101/ov101_021D59AC.c:1051-1081`,
  `src/overlay101/ov101_021D59AC.c:2650-2662`.
- Machine-ID mapping and shuffle: `src/unk_0203D1B8.c:1552-1606`.
