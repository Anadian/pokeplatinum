# Assessment: Skill Stops, Target Symbols, RNG, and Reel-Symbol Logging

## 1. Summary

The slots minigame is **RNG-gated, skill-shaped**:

- The LCRNG decides whether a spin has a target symbol, and which symbol it is.
- The player's button input decides whether the target remains "armed", and the
  order in which reels stop.
- The reel-task target search converts the target symbol into a concrete stop
  position (`targetOffset`, `remainingSteps`).
- The final result is still evaluated from the visible 3x3 reel grid.

The term "skill stop" in this code is therefore closer to **assisted stop** or
**target stop** than to a timing-based skill check. The player is not manually
aligning symbols by reflex; the game's target search computes the stop position.
The player's meaningful input is the button **sequence** and the **order** in
which the three reels are stopped.

## 2. Question 1: What Does "SkillStop" Mean?

`skillStopActive` is a per-spin flag in `Overlay101State`
(`include/overlay101/struct_ov101_021D13C8.h:32`). It means:

> "This spin has a preselected target symbol, so the reel-stop code may steer a
> reel to that symbol instead of choosing a non-winning stop."

The flow is:

1. `SlotsMinigame_PlayState_StartSpin` (`ov101_021D1A28.c:329`) calls
   `SlotsMinigame_SelectSymbolFlagsFromLCRNG`.
2. If the LCRNG produces a non-zero `symbolSelectionFlags`, the state function
   sets `skillStopActive = 1` and starts animation state `1`
   (`ov101_021D1A28.c:343-352`).
3. The player presses `Y`, `B`, or `A` to stop reels `0`, `1`, or `2`
   (`ov101_021D1A28.c:389-435`).
4. `SlotsMinigame_ReelTask_Stop` (`ov101_021D1A28.c:1568`) checks
   `skillStopActive`:
   - If it is `1`, it calls the normal or bonus target-selection routine.
   - If target selection succeeds, the reel gets a `targetOffset` and
     `remainingSteps`.
   - If target selection fails, it falls back to
     `SlotsMinigame_ReelTask_SelectNonWinningStop` and clears
     `skillStopActive`.
   - If `skillStopActive` is `0`, it always uses the non-winning stop.
5. `SlotsMinigame_ReelTask_Bounce` (`ov101_021D1A28.c:1602`) advances the reel
   until it reaches the target row, then runs the small bounce animation.

So "skill stop" is not the button press itself. The button press is just the
trigger. The "skill" part is the **sequence check** plus the **stop order**; the
actual symbol alignment is handled by the target search.

### 2.1 Why the name is slightly misleading

The code does not measure timing. Once state `5` begins, the player can press
the buttons at any time; there is no shrinking timing window. The check is:

- Normal spin: `SlotsMinigame_IsInputSequenceCorrect` compares the recorded
  inputs against `Y, B, A` (`ov101_021D1A28.c:4645`).
- Bonus spin: `SlotsMinigame_IsInputSequenceCorrectForRandom` compares against
  one of six random permutations (`ov101_021D1A28.c:4661`).

A more literal name for `skillStopActive` would be `targetStopActive` or
`assistedStopActive`, but the existing name is already established and should
not be changed casually.

## 3. Question 2: What Does "Selecting a Target Symbol" Mean?

"Selecting a target symbol" is a two-stage process. The name
`SelectSkillStopTarget` is slightly misleading because the target **symbol** is
already chosen by the RNG; the function chooses the **stop position** that will
place that symbol on a visible row.

### 3.1 Stage 1: The RNG chooses the symbol

`symbolSelectionFlags` is a bitmask, not a list. It encodes one target symbol
and a high/low variant bit. `SlotsMinigame_GetSymbolFromFlags`
(`ov101_021D1A28.c:4443`) collapses the pair:

| Flag bits | Target symbol | Notes |
|---|---|---|
| `1 << 0` or `1 << 1` | `SLOTSMINIGAME_REEL_SYMBOL_02` | Clefairy |
| `1 << 2` or `1 << 3` | `SLOTSMINIGAME_REEL_SYMBOL_03` | Special symbol; a single one on a payline wins |
| `1 << 4` or `1 << 5` | `SLOTSMINIGAME_REEL_SYMBOL_04` | Normal symbol |
| `1 << 6` or `1 << 7` | `SLOTSMINIGAME_REEL_SYMBOL_05` | Normal symbol |
| `1 << 8` | `SLOTSMINIGAME_REEL_SYMBOL_01` | High-payout symbol |
| `1 << 9` | `SLOTSMINIGAME_REEL_SYMBOL_00` | High-payout symbol |
| none | `SLOTSMINIGAME_REEL_SYMBOL_06` | Sentinel: no target |

The high/low bit distinction does not change the reel symbol; both bits map to
the same symbol. It does affect `SlotsMinigame_GetSymbolVariantFromFlags`
(`ov101_021D1A28.c:4428`), which selects the win-symbol popup variant.

### 3.2 Stage 2: The stop search chooses the placement

Once the target symbol is known, the reel-task code searches the reel strip for
a stop that puts that symbol on a useful row:

- `targetOffset` is the visible row: `1` = top, `2` = middle, `3` = bottom.
- `remainingSteps` is how many symbol steps the reel should travel before it
  stops.
- `SlotsMinigame_ReelTask_AreOtherReelsSpinning`
  (`ov101_021D1A28.c:2329`) decides whether to use the visible-window search or
  the stop-order-aware search.
- `SlotsMinigame_ReelTask_GetCandidateTargetOffsets`
  (`ov101_021D1A28.c:2351`) uses the other reels' `targetOffset` values and
  `buttonStates` to choose candidate rows.
- `SlotsMinigame_ReelTask_SelectNonWinningStop`
  (`ov101_021D1A28.c:2195`) is the fallback: it searches for a stop where the
  payline-win checks return false.

A simplified flow:

```text
LCRNG
  -> symbolSelectionFlags
  -> GetSymbolFromFlags
  -> target symbol
  -> target search (visible window / stop order / candidates)
  -> targetOffset + remainingSteps
  -> ReelTask_Bounce
  -> final reelPositions
  -> GetWinningLines
  -> winningSymbol + winningLines
```

### 3.3 Normal, three-coin, and bonus differences

- **Normal spin:** target symbol comes from
  `SlotsMinigame_SelectSymbolFlagsFromLCRNG`
  (`ov101_021D1A28.c:2789`). The target can be symbol `2`, `3`, `4`, or `5`
  (bits `0`-`7`). If the first reel's target search succeeds,
  `skillStopActive` stays `1`, so the next reels target the same symbol.
- **Three-coin spin:** target symbol comes from
  `SlotsMinigame_SelectSymbolFlags` (`ov101_021D1A28.c:2943`). It can produce
  bits `2`, `6`, `4`, or `0` when the low-threshold check hits, and bits `8`/`9`
  (symbols `1`/`0`) when it misses. Bits `8`/`9` are also the "big win" flags
  handled by play state `39`.
- **Bonus spin:** the code forces `symbolSelectionFlags = (1 << 0)` and
  `hasWin = 1` in `ov101_021D1A28.c:1131-1133`. `GetSymbolFromFlags(1)` returns
  symbol `2`, Clefairy. So every bonus spin targets Clefairy on the middle
  line. `GetMiddleLineWin` asserts that a bonus win is symbol `2`.

## 4. Question 3: How Much Is Skill vs LCRNG?

### 4.1 The short answer

The outcome is **mostly RNG-gated, with a smaller skill component**:

- RNG decides whether a target exists and which symbol it is.
- RNG also decides the bonus input permutation and the bonus win/miss flags.
- The player's input can only **realize or waste** the RNG's target. It cannot
  create a target when `symbolSelectionFlags == 0`.
- The player's stop order can change which row the target lands on and therefore
  which payline is completed.
- The final payline is evaluated from the reel grid, so a target can still fail
  to win if the rows do not align.

A useful phrase is: **the RNG decides the opportunity; the player decides
whether to cash it in.**

### 4.2 Normal spin

`SlotsMinigame_PlayState_StartSpin` calls
`SlotsMinigame_SelectSymbolFlagsFromLCRNG`:

1. `SlotsMinigame_IsVariantChanceHit` (`ov101_021D1A28.c:2774`) rolls
   `LCRNG_Next() % 100` against `sSlotsMinigame_VariantChanceThresholds`:
   - variants `0`/`1`: `25`
   - variants `2`/`3`: `30`
   - variants `4`/`5`: `35`
2. If the roll fails, `symbolSelectionFlags` stays `0`, `skillStopActive` stays
   `0`, and every reel uses `SelectNonWinningStop`. That spin is a forced loss;
   no amount of player input can produce a target.
3. If the roll succeeds, `sSlotsMinigame_SymbolFlagPairs` selects a flag with
   weighted probabilities. The weights differ by variant, but for all six
   variants the `hasWin` symbols (symbol `2` and symbol `4`) make up **80%** of
   the conditional outcomes. The remaining **20%** are symbol `3` and symbol
   `5` targets, which have `hasWin = 0`.

`hasWin` is not the final win result. It is a target-search hint:

- `hasWin == 1`: the search can look up to **21** symbol steps ahead, which is
  enough to reach any position on the 21-symbol strip.
- `hasWin == 0`: the search is limited to **4** steps, so the target may not be
  reachable; if target selection fails, the code falls back to a non-winning
  stop.

Combining the gate and the conditional split gives an upper-bound estimate of
normal-spin target availability:

| Slot-machine variant | Target chance | Full-search (`hasWin`) target | Limited-search target |
|---|---:|---:|---:|
| `0`, `1` | 25% | ~20% | ~5% |
| `2`, `3` | 30% | ~24% | ~6% |
| `4`, `5` | 35% | ~28% | ~7% |

These are derived from the constants, not measured win rates. Actual wins are
lower because target search and payline alignment can still fail.

The player's skill contribution in normal mode:

- The expected sequence is fixed `Y, B, A`.
- A wrong sequence sets `hasWin = 0` but **does not** clear `skillStopActive`
  (`ov101_021D1A28.c:397-399`). The target search still runs, but with the
  shorter 4-step range.
- The order in which the player stops reels changes
  `GetCandidateTargetOffsets`, which changes the candidate row for the target.
  This is the main "skill" decision.
- Once the player knows the fixed sequence, the skill requirement is low. The
  game does most of the alignment.

### 4.3 Three-coin spin

`SlotsMinigame_PlayState_StartThreeCoinSpin` calls
`SlotsMinigame_SelectSymbolFlags` (`ov101_021D1A28.c:2943`):

- `SlotsMinigame_IsLowThresholdHit` uses the same 25/30/35% thresholds.
- On a miss, it sets bit `9` or bit `8` (symbol `1` or `0`) depending on
  `winningSymbolIndex`. These are high-payout symbols and are also the "big
  win" flags used by play state `39`.
- On a hit, it chooses bits `2` (symbol `3`), `6` (symbol `5`), `4` (symbol
  `4`), or `0` (symbol `2`) with weights `5, 15, 15, remainder`.
- `hasWin` is true for bits `0` and `4`, i.e. symbols `2` and `4`.

The player sequence is still fixed `Y, B, A`; the same `hasWin` shortening
applies. The big-win path (`state 39`) only pays if the reel grid actually
produces a win, so the high-payout flags are an opportunity, not a guarantee.

### 4.4 Bonus spin

The bonus flow is the most skill-sensitive:

1. `SlotsMinigame_PlayState_StartBonusSpin` (`ov101_021D1A28.c:1129`) forces:
   - `symbolSelectionFlags = (1 << 0)` -> symbol `2`, Clefairy
   - `skillStopActive = 1`
   - `hasWin = 1`
2. It also calls `Overlay101State_SetNextRandOf6`
   (`ov101_021D1A28.c:3081`), which picks one of six input permutations for
   `inputSequenceVariant`.
3. It rolls `IsChance3_5_7Hit` and `IsChance1_3_5Hit` to set `bonusWinFlag` and
   `bonusMissFlag`, and flashes the corresponding palette.
4. In `SlotsMinigame_PlayState_BonusSkillStopInput`
   (`ov101_021D1A28.c:1193`), a wrong sequence sets **both** `hasWin = 0` and
   `skillStopActive = 0`. The reels then use
   `SelectNonWinningBonusStop`, which avoids a middle-line Clefairy win.
5. If the sequence is correct, all reels target Clefairy. The middle-line check
   `GetMiddleLineWin` then asserts a win is symbol `2`.

So bonus mode is a **randomized sequence test**:
- The target is always available (Clefairy).
- The player must follow the shown permutation.
- A wrong input is unforgiving: it clears the target and forces a non-winning
  stop.
- The bonus win/miss flags and palette are still RNG-driven, and the final
  middle-line alignment is handled by the target search.

### 4.5 What skill cannot do

The player cannot:

- Create a target on a spin where `symbolSelectionFlags == 0`.
- Change the target symbol chosen by the RNG.
- Guarantee a payline if the target rows do not align.
- Override a wrong bonus sequence, because that clears `skillStopActive`.

The player can:

- Preserve `hasWin` by pressing the correct sequence.
- Choose the stop order, which influences candidate rows and therefore which
  payline the target may complete.
- In bonus mode, follow the randomized permutation to keep the Clefairy target
  active.

### 4.6 Practical conclusion

- **Normal mode:** strongly RNG-gated. Only 25/30/35% of spins even have a
  target, and the RNG picks the target symbol. Skill is mostly the fixed
  `Y, B, A` sequence and stop order. The game's target search does the aiming.
- **Three-coin mode:** similar, with additional high-payout flags for the
  big-win path.
- **Bonus mode:** the most skill/reaction-sensitive, because the target is
  always Clefairy and a wrong sequence forces a loss. But the sequence is
  randomized and the bonus flags are RNG-driven, so it is still not pure skill.

## 5. Question 4: Logging to Isolate Each Reel Symbol

### 5.1 What logging can and cannot tell you

Logging can tell you:

- Which symbol ID is at a given reel and strip position.
- Which symbol ID is in each visible row after a spin.
- Which symbol ID the target search selected and where it placed it.
- Which sprite animation index is used for that symbol.
- Which paylines won and with which symbol ID.

Logging cannot, by itself, tell you what the symbol **looks like**. Appearance
must be correlated with a screenshot, an emulator save state, or an extracted
sprite sheet. The recommended workflow is to log the symbol ID and screen
position, then pause/screenshot the game at that moment.

### 5.2 Recommended log points

Use a unique prefix such as `SYMBOLDBG` so the output is easy to filter. Use
`LOG` directly for multi-field diagnostic lines; `REC_LOG0/1/2` and
`RET_LOG0/1` only support zero to two arguments and are intended for function
entry/exit, not grid dumps.

Do **not** log unconditionally in `SlotsMinigame_GetReelSymbolAtOffset`
(`ov101_021D1A28.c:4406`). It is called every frame by the reel-symbol renderer
and by the payline checks, so it would flood the log.

#### A. One-shot reel-strip dump

Insert in `SlotsMinigame_Play_Start` after `RandomizeReelPositions`, or at the
top of `SlotsMinigame_RandomizeReelPositions`:

```c
for (reel = 0; reel < 3; reel++) {
    for (pos = 0; pos < 21; pos++) {
        LOG("SYMBOLDBG STRIP reel=%u pos=%u symbol=%u",
            reel, pos, sSlotsMinigame_ReelStrips[reel][pos]);
    }
}
```

This isolates every symbol ID by strip position. It runs once, so it is cheap.
It tells you which IDs exist and how often they occur, but not their appearance.

#### B. Visible-grid dump at payline evaluation

Insert at the start of `SlotsMinigame_PlayState_EvaluatePaylines`
(`ov101_021D1A28.c:447`), `SlotsMinigame_PlayState_EvaluateThreeCoinPaylines`
(`ov101_021D1A28.c:884`), and
`SlotsMinigame_PlayState_EvaluateBonusPayline`
(`ov101_021D1A28.c:1253`):

```c
LOG("SYMBOLDBG GRID spin=%u state=%u flags=0x%X skill=%u hasWin=%u bonus=%u",
    param0->spinCount, param0->state, param0->symbolSelectionFlags,
    param0->skillStopActive, param0->hasWin, param0->isBonusSpin);

for (reel = 0; reel < 3; reel++) {
    LOG("SYMBOLDBG GRID spin=%u reel=%u top=%u mid=%u bot=%u",
        param0->spinCount, reel,
        SlotsMinigame_GetVisibleReelSymbol(param0, reel, 1),
        SlotsMinigame_GetVisibleReelSymbol(param0, reel, 2),
        SlotsMinigame_GetVisibleReelSymbol(param0, reel, 3));
}
```

This is once per spin. It gives the exact 3x3 symbol grid at the moment the
paylines are evaluated. Pause the emulator here (or use a save state) and take a
screenshot; the log tells you which ID is in each screen cell.

#### C. Target-selection trace

Insert in `SlotsMinigame_ReelTask_Stop` (`ov101_021D1A28.c:1568`) before and
after target selection:

```c
LOG("SYMBOLDBG STOP spin=%u reel=%u flags=0x%X skill=%u hasWin=%u bonus=%u",
    param1->spinCount, param0->reelIndex, param1->symbolSelectionFlags,
    param1->skillStopActive, param1->hasWin, param1->isBonusSpin);
```

After selection:

```c
LOG("SYMBOLDBG TARGET spin=%u reel=%u symbol=%u offset=%d steps=%d reelOffset=%d",
    param1->spinCount, param0->reelIndex,
    SlotsMinigame_GetSymbolFromFlags(param1->symbolSelectionFlags),
    param0->targetOffset, param0->remainingSteps,
    param1->reelOffsets[param0->reelIndex]);
```

This tells you which symbol ID was targeted, which row it was aimed at, and how
many steps the reel would travel. If target selection falls back to a
non-winning stop, the `symbol` may still be the RNG target but `steps`/`offset`
will be the fallback placement; add a separate `LOG` in the fallback branch to
distinguish it.

#### D. Payline-result trace

Insert in `SlotsMinigame_GetWinningLines`
(`ov101_021D1A28.c:4537`) and `SlotsMinigame_GetMiddleLineWin`
(`ov101_021D1A28.c:4582`):

```c
LOG("SYMBOLDBG PAYLINE spin=%u top=%u,%u,%u mid=%u,%u,%u bot=%u,%u,%u",
    param0->spinCount,
    SlotsMinigame_GetVisibleReelSymbol(param0, 0, 1),
    SlotsMinigame_GetVisibleReelSymbol(param0, 1, 1),
    SlotsMinigame_GetVisibleReelSymbol(param0, 2, 1),
    SlotsMinigame_GetVisibleReelSymbol(param0, 0, 2),
    SlotsMinigame_GetVisibleReelSymbol(param0, 1, 2),
    SlotsMinigame_GetVisibleReelSymbol(param0, 2, 2),
    SlotsMinigame_GetVisibleReelSymbol(param0, 0, 3),
    SlotsMinigame_GetVisibleReelSymbol(param0, 1, 3),
    SlotsMinigame_GetVisibleReelSymbol(param0, 2, 3));
```

Then log the final `winningSymbol` and `winningLines` before returning. This
shows which symbol ID is functioning as a win symbol versus a filler.

#### E. Render trace (optional, for appearance)

The reel-symbol renderer is in
`SlotsMinigame_Play_ReelSymbol_Tick` (`ov101_021D59AC.c:226`). It computes:

```c
v2 = reelPositions[reel] + yOffset;
v2 %= FX32_ONE * 160;
v1 = sSlotsMinigame_Play_ReelSymbolAnimIndices[
    SlotsMinigame_GetReelSymbolAtOffset(overlayState, reel, (v2 / 32) / FX32_ONE)
];
if (v1 != Sprite_GetActiveAnim(sprite)) {
    Sprite_SetAnim(sprite, v1);
    Sprite_SetAnimFrame(sprite, 0);
}
```

`sSlotsMinigame_Play_ReelSymbolAnimIndices` is the identity mapping
`{0, 1, 2, 3, 4, 5}` (`ov101_021D59AC.c:2611`). So **symbol ID == sprite
animation index**. Add a log only when the animation changes and the sprite is
in a visible row:

```c
if (v1 != Sprite_GetActiveAnim(v4->sprite.sprite)) {
    LOG("SYMBOLDBG RENDER reel=%u symbol=%u anim=%u screenY=%d",
        v0, SlotsMinigame_GetReelSymbolAtOffset(...), v1,
        (int)(v2 / FX32_ONE));
}
```

This can be noisy while reels spin. To reduce volume, log only when the reel's
`buttonStates[reel] == SLOTSMINIGAME_BUTTON_STATE_02` (the reel has been
stopped) or when the reel task is in its `Done` state. That captures the final
visible symbol rather than every intermediate one.

### 5.3 Symbol ID reference

The six reel symbols are `0`-`5`; `6` is the "no win / no symbol" sentinel used
by the payline checks. The current known function from the payout tables
(`src/overlay101/ov101_021D94D8.c:98-114`) is:

| Symbol ID | Normal payout | Bonus payout | Known role |
|---:|---:|---:|---|
| `0` | 100 | 100 | High-payout symbol; appearance TBD |
| `1` | 100 | 100 | High-payout symbol; appearance TBD |
| `2` | 0 | 15 | Clefairy; triggers the Clefairy free-spin/bonus path |
| `3` | 2 | 2 | Special symbol; a single one on a payline wins |
| `4` | 10 | 10 | Medium-payout symbol; `hasWin` target |
| `5` | 15 | 15 | Medium/high-payout symbol; limited-search target |

The exact appearance of each symbol is not encoded in the source. Use the
logging procedure below to correlate IDs with what is on screen.

### 5.4 Procedure for naming each symbol

1. Build with `DEBUG_SLOTS_MINIGAME=1` so `LOG` emits to the emulator log.
2. Start the slots minigame and trigger a normal spin.
3. Let the reels stop and capture the `SYMBOLDBG GRID` line.
4. Pause the emulator or load a save state at that moment and take a screenshot.
5. Read the grid from the log: `reel0 top/mid/bot`, `reel1 top/mid/bot`,
   `reel2 top/mid/bot`. Compare those cells with the screenshot. Record the
   appearance for each symbol ID.
6. Repeat until all six IDs have been seen. The one-shot `STRIP` dump tells you
   which IDs exist; the `TARGET` trace tells you when a particular ID is being
   targeted.
7. If an ID is rare, force it in a debug build by setting
   `symbolSelectionFlags` to its bit before the spin:
   - symbol `2`: `1 << 0` or `1 << 1`
   - symbol `3`: `1 << 2` or `1 << 3`
   - symbol `4`: `1 << 4` or `1 << 5`
   - symbol `5`: `1 << 6` or `1 << 7`
   - symbol `1`: `1 << 8`
   - symbol `0`: `1 << 9`
   This is a debug-only behaviour change; keep it out of the final rename.
8. In bonus mode, the target is always symbol `2`; use the `GRID`/`RENDER`
   trace to confirm the Clefairy sprite and its animation index.

### 5.5 Optional: sprite-sheet contact sheet

Because `sSlotsMinigame_Play_ReelSymbolAnimIndices` is the identity mapping,
symbol ID `N` uses sprite animation `N`. The reel-symbol sprite resource is
loaded from `NARC_INDEX_DATA__SLOT` in
`SlotsMinigame_InitSpriteResources` (`ov101_021D0D80.c:518-542`):

- resource ID `0`
- tiles: NARC member `11`
- palette: NARC member `20`
- cells: NARC member `12`
- animations: NARC member `13`

Extracting animation frames `0`-`5` from that NARC and rendering a contact sheet
would give a direct appearance mapping without repeated gameplay. This is
optional and outside the logging patch; it is the most reliable way to name
appearance if the asset pipeline supports it.

### 5.6 Log-volume and safety notes

- The `STRIP` dump is one-shot and cheap.
- The `GRID`/`PAYLINE` dumps are once per spin.
- The `STOP`/`TARGET` dumps are once per reel per spin.
- The `RENDER` dump is the only potentially noisy one; throttle it to
  stopped/visible reels or animation changes.
- Do not add logging inside the tight `ReelTask_Spin` loop; it runs every frame.
- Keep the diagnostic logs temporary. If they are later converted into a
  permanent logging pass, follow the `REC_LOGX`/`RET_LOGX` rules in
  `rules.md` and record the changes in `ai-tmp/logging.json`.

## 6. Correction to the Previous Assessment

The previous assessment described the six input-sequence variants as if the
Clefairy states were `5, 6, 7` for the first entry. The actual table in
`ov101_021D1A28.c:4695` starts with:

```c
{ PAD_BUTTON_Y, PAD_BUTTON_B, PAD_BUTTON_A },
{ SLOTSMINIGAME_CLEFAIRY_STATE_06,
  SLOTSMINIGAME_CLEFAIRY_STATE_05,
  SLOTSMINIGAME_CLEFAIRY_STATE_07 },
```

So the first variant maps `Y, B, A` to Clefairy states `6, 5, 7`, not `5, 6,
7`. The six entries are still permutations of `Y/B/A` and of the three Clefairy
states, but the state order is not monotonically tied to the button order. This
does not change the conclusion that the table is a six-permutation input test,
but it matters if the states are named individually.

## 7. Verification

- No source or header file was modified.
- Only new files were created under `ai-tmp/`:
  - `ai-tmp/21-skillstop-plan.md`
  - `ai-tmp/22-skillstop-assessment.md`
- No Git state-changing command was run.
- `make check` was not run because no source changed.

## 8. Suggested Next Step

If the human wants to identify the reel symbols, the next operation should be a
temporary logging pass implementing the `STRIP`, `GRID`, `TARGET`, and optional
`RENDER` logs in section 5.2. That pass should be kept separate from any rename
patch so the rename can be reviewed without diagnostic noise.
