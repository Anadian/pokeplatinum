# Slots Minigame (overlay 101) — non-destructive naming assessment

This document is analysis only. No source file was modified. It reviews the 18
files referenced by `symbols.json` and recommends names for the functions,
fields, enums and tables that are still placeholder-like or inaccurate.

Confidence tags:

- **high** — directly proven by call sites / data flow.
- **medium** — strongly implied, but one branch or use is ambiguous.
- **low** — best-effort; needs a human with game knowledge to confirm.

---

## 1. Scope and method

`symbols.json` references 18 unique `declaredIn`/`definedIn` files. I read each
one and traced every recommended symbol to its definition and call sites. The
main evidence sources are:

- the per-frame state machine (`ov101_021D1A28.c:1448-1560`),
- the per-reel task state machine (`ov101_021D1A28.c:1556-1900`),
- the probability / bit-flag helpers (`ov101_021D1A28.c:2756-3105`),
- the animation-manager state machines (`ov101_021D59AC.c`),
- the sprite-resource manager (`ov101_021D7E48.c`),
- the lookup tables (`ov101_021D94D8.c`).

The earlier 21-entry rename batch is treated as done and not re-reviewed.

---

## 2. Executive summary

The code is already in good shape. The remaining work is concentrated in four
places:

1. **Enum names** in `include/enums.h` are all address-based
   (`UnkEnum_ov101_021Dxxxx`). Their numeric meaning is now known and they can
   be renamed to role enums.
2. **Struct fields** in `Overlay101State`, `UnkStruct_ov101_021D2D88`,
   `Overlay101_AnimationManager` and `SlotsMinigame_Play_TaskArgs` are mostly
   `unk_*`. The state machine makes almost all of them unambiguous.
3. **`ov101_021D59AC.c` exported functions** still carry raw addresses
   (`ov101_021D5D58`, `ov101_021D7550`, …). Their roles are identifiable from
   the sprites they create and the fields they display.
4. **Lookup tables** in `ov101_021D94D8.c` have long numeric names
   (`Const_SlotsMinigame_9628_6x5_15_30_50`, …). Their use in the probability
   functions identifies them.

There are also **three real correctness issues** worth fixing independently of
naming:

- `LoadPalettes` iterates the char capacity instead of the palette capacity
  (`ov101_021D7E48.c:195`).
- `LoadCells` iterates the char capacity instead of the cell capacity
  (`ov101_021D7E48.c:239`); harmless today only because both capacities are 64.
- `LoadAnimations` iterates the char capacity instead of the animation capacity
  (`ov101_021D7E48.c:255`); at the current call site this reads past the
  animation buffer (64 vs 32).

---

## 3. High-confidence renames

### 3.1 `include/enums.h`

The slots enums occupy `include/enums.h:47-145`. Proposed renames:

| Current | Proposed | Evidence |
|---|---|---|
| `UnkEnum_ov101_021D9688` | `SlotsMinigame_ReelSymbol` | Values 0–5 are reel symbols; 6 is a blank. Used by `Unk_ov101_021D9688[3][21]` (`ov101_021D94D8.c:26`) and `Overlay101State.unk_44`. `ov101_021D1A28.c:1268`, `:899`. |
| `UnkEnum_ov101_021D2BDC` | `SlotsMinigame_ReelIndex` | Indexes `unk_90[3]`, `unk_9C[3]`, `unk_A8[3]`, `unk_B4[3]`. `ov101_021D1A28.c:1573`, `:4415`. Values 0–2 used; 3 is the count. |
| `UnkEnum_ov101_021D4F58` | `SlotsMinigame_Payline` | 5 paylines plus a count. `ov101_021D5778` sets bits 0–4; `UnkEnum_ov101_021D4F58_05` is used as the loop bound at `ov101_021D1A28.c:3207`. |
| `UnkEnum_ov101_021D394C` | `SlotsMinigame_ButtonState` | 0 idle, 1 pressed, 2 done. `ov101_021D1A28.c:1244` waits for all three to reach 2. |
| `UnkEnum_ov101_021D5814` | `SlotsMinigame_SymbolVariant` | Selected from `unk_74` by `ov101_021D5814` (`ov101_021D1A28.c:4604`); 0–3 are symbol variants, 4 = none, 5 = count. |
| `UnkEnum_ov101_021D5D90` | `SlotsMinigame_WinSymbolPopupState` | State enum of the popup manager `ov101_021D5D58` (`ov101_021D59AC.c:442-450`). 0–6 are states, 7 is the count. |
| `UnkEnum_ov101_021D6764` | `SlotsMinigame_ClefairyVariant` | 0–2 variants, 3 = count. Used by `SlotsMinigame_InitAnimationListManager` (`ov101_021D59AC.c:1058`). |
| `UnkEnum_ov101_021D679C` | `SlotsMinigame_ClefairyState` | State enum of the Clefairy manager (`ov101_021D59AC.c:1058-1240`). |
| `UnkEnum_ov101_021D77E4` | `SlotsMinigame_NumberDisplayType` | 0 = bonus payout, 1 = bet/payout display. `ov101_021D59AC.c:2101`. |
| `UnkEnum_ov101_021D9934` | `SlotsMinigame_SymbolCombination` | Indexes `SlotsMinigame_5To50x7x4x6x6`; 6 is the count. `ov101_021D94D8.c:173`, `:224`. |
| `UnkEnum_ov101_021D9934_1` | `SlotsMinigame_ReelStopPattern` | 0–2 are the three stop patterns; 3 is the count. Indexes `Const_SlotsMinigame_6x3x3`. `ov101_021D94D8.c:233`. |
| `SlotsMinigame_Literal0To3Enum6764` | `SlotsMinigame_ClefairyVariant` (reuse above) | Used for `Overlay101_AnimationManager.enum0To3v6764` and `SlotsMinigame_InitAnimationListManager.userInt`. |
| `SlotsMinigame_Literal0To6Enum` | `SlotsMinigame_Symbol` | `Overlay101State.unk_50`, 0–5 symbols, 6 = count. |
| `SlotsMinigame_Literal0To3Enum` | `SlotsMinigame_ReelVariant` | `Overlay101State.unk_4C` and the animation variant. 0–2 + count. |

Notes:

- `UnkEnum_ov101_021D9688_06` means **blank**, while
  `UnkEnum_ov101_021D9934_06` is a **count**. Keep them as separate enums.
- `SlotsMinigame_Literal0To3Enum6764` and `UnkEnum_ov101_021D6764` appear to be
  the same 0–2 + count concept; verify before merging.
- The `SlotsMinigame_ProbabilitiesEnum` values are already renamed; the
  `SLOTSMINIGAME_PROBABILITY_*` suffixes match the table at
  `ov101_021D94D8.c:383-437`.

### 3.2 `include/overlay101/struct_ov101_021D13C8.h` — `Overlay101State`

Definition: `struct_ov101_021D13C8.h:19-97`.

| Current | Proposed | Evidence |
|---|---|---|
| `unk_00` | `state` | Indexes `Unk_ov101_021D8838[64]` (`ov101_021D1A28.c:1448`, `:1561`). |
| `unk_04` | `nextState` | Set from `unk_00` in `ov101_021D2B64` (`ov101_021D1A28.c:1436`), consumed by states 59–62. |
| `unk_08` | `isBonusSpin` | Set in states 41/42 (`:1033`, `:1051`); selects the bonus reel path at `:1584`. |
| `unk_0C` | `bonusSpinCount` | Incremented once per bonus spin (`:1041`) and added to `RECORD_UNK_014` (`ov101_021D0D80.c:209`). |
| `unk_10` | `remainingBonusSpins` | Set to 16 (`:1050`), decremented (`:1066`), displayed by the 2-digit counter (`ov101_021D59AC.c:1930-1937`). |
| `unk_14` | `bonusPayout` | Reset at bonus start (`:1032`); accumulated from `unk_64` (`:3153`) and per collected coin (`:3193`); displayed by the 5-digit counter (`ov101_021D59AC.c:2017`). |
| `chance_50_70_90` | `winChanceThreshold` | Already renamed; used by `SlotsMinigame_IsChance50_70_90Hit` (`:2890`). |
| `unk_1C` | `bonusPayoutCounter` | Incremented per bonus spin, capped at 999 (`:1041-1048`); displayed by `ov101_021D79BC`. |
| `unk_20` | `bonusRounds` | Max of `unk_1C`, saved to `slotMachineDTO->bonusRounds` (`ov101_021D0D80.c:206`). |
| `unk_24` | `bonusMissFlag` | Set by the 1/3/5 check (`:1180`); forces `NO_UNDERFLOW` in state 55. |
| `unk_28` | `bonusWinFlag` | Set by the 3/5/7 check (`:1165`); 2 = active, 3 = ended; subtracts 10 from the chance (`:2950-2965`). |
| `unk_2C` | `bonusChanceFailed` | Set when the 50/70/90 check fails (`:1056-1058`); used to end the bonus at state 54. |
| `unk_30` | `skillStopActive` | Set when `unk_74 != 0` and the threshold passes (`:360`); cleared on input mismatch (`:1660`). |
| `randOf6` | `randOf6` | Already named; selects the input sequence. |
| `unk_38` | `reserved_38` | Never read or written. |
| `unk_3C` | `reserved_3C` | Never read or written. |
| `unk_40` | `reserved_40` | Never read or written. |
| `unk_44` | `winningSymbol` | Result of `ov101_021D5778`/`ov101_021D57EC` (`:895`, `:1264`). |
| `unk_48` | `winningLines` | 5-bit payline mask from `ov101_021D5778`; consumed at `:3203-3217`. |
| `unk_4C` | `reelStopPattern` | Selected by `SlotsMinigame_SelectReelStopPattern` (`:3090-3105`). |
| `unk_50` | `winningSymbolIndex` | 0–5 symbol combination index; indexes `Const_SlotsMinigame_6x3x3`. |
| `unk_54[3]` | `inputSequence[3]` | Y/B/A sequence compared by `ov101_021D5880`/`ov101_021D58C0`. |
| `coins` | `coins` | Already named. |
| `unk_64` | `currentPayout` | Result of `ov101_021D597C` (`:1000`); paid out by the task callback. |
| `unk_68` | `unused_68` | Only ever set to 0 (`:273`, `:716`); no reads. |
| `unk_6C` | `stateTimer` | Frame timer used by the state machine (`:923`, `:1002`, `:1158`). |
| `unk_70` | `hasWin` | Set when `unk_74` contains symbol 2/4 bits (`:344-348`); gates win animations. |
| `unk_74` | `symbolSelectionFlags` | 10-bit symbol-selection mask built by `SlotsMinigame_SetBitFlagFromLCRNG` and `SlotsMinigame_SelectSymbolFlags` (`:338-364`, `:2800-2830`). |
| `unk_78` | `reserved_78` | Never read or written. |
| `unk_7C[3]` | `buttonStates[3]` | 0/1/2 per button; see `ov101_021D1A28.c:1155-1157`, `:1244`. |
| `slotMachineVariant` | `slotMachineVariant` | Already named. |
| `unk_8C` | `reelSpeed` | Initialised to `FX32_ONE * 16` (`:274`); passed to the reel task (`:1573`). |
| `unk_90[3]` | `reelPositions` | Per-reel scroll positions. |
| `unk_9C[3]` | `reelYOffsets` | Per-reel Y offsets used by the bounce. |
| `unk_A8[3]` | `reelOffsets` | Per-reel symbol offsets used by `ov101_021D55A4` (`:4415`). |
| `unk_B4[3]` | `reelTasks` | `SysTask *` array. |
| `unk_120` | `playTaskArgs` | `SlotsMinigame_Play_TaskArgs` instance. |
| `overlay101AnimationManager` | `animationManager` | Already named. |
| `unk_184` | `rawPaletteData` | `SlotsMinigame_RawPalletData`. |
| `unk_408` | `messageBox` | `UnkStruct_ov101_021D148C`. |
| `soundSequenceController` | `soundSequenceController` | Already named. |
| `unk_438` | `narc` | `slot.narc` handle. |
| `unk_43C` | `bgConfig` | Background configuration. |
| `unk_440` | `screenData` | Screen data. |
| `unk_444` | `characterData` | Character data. |
| `unk_448` | `paletteData` | Palette data. |
| `overworldAnimationManagerList` | `overworldAnimationManagerList` | Already named. |
| `unk_450` | `spriteResourceManager` | Passed to every `CreateSprite` call. |
| `overworldAnimationManager` | `overworldAnimationManager` | Already named. |
| `unk_458` | `totalPayout` | Accumulates `unk_64` (`:1001`). |
| `unk_45C` | `coinsSpent` | Incremented on every bet (`:751`, `:1102`, `:1112`). |
| `unk_460` | `spinCount` | Incremented on every spin (`:342`, `:784`, `:1138`). |
| `unk_464` | `singleCoinSpinCount` | Incremented only on the 1-coin path (`:343`). |
| `unk_468` | `threeCoinSpinCount` | Incremented only on the 3-coin path (`:785`). |
| `unk_46C` | `bonusSpinCount` | Incremented on the bonus spin path (`:1139`). |
| `unk_470` | `symbolFlagRollCount` | Incremented when the variant threshold passes (`:2807`). |
| `unk_474` | `lowThresholdMissCount` | Incremented when the low threshold fails. |
| `unk_478`/`unk_47C`/`unk_480` | `reelStopPatternCount0/1/2` | Debug counters for `unk_4C`. |
| `unk_484`/`unk_488`/`unk_48C` | `animationVariantCount1/0/2` | Debug counters; note the field↔variant mapping is not in order (488 = variant 0, 484 = variant 1, 48C = variant 2). |
| `unk_490` | `symbolVariantRollCount` | Incremented when `ov101_021D5814` selects a variant (`:357`). |
| `unk_494`..`unk_4B0` | `symbolFlagBit0Count`..`symbolFlagBit7Count` | One counter per bit of `unk_74`. |
| `unk_4B4`/`unk_4B8` | `symbolFlagBit8Count`/`symbolFlagBit9Count` | Variant-dependent counters. |
| `unk_4BC` | `bonusMissFlagCount` | Incremented on the 1/3/5 hit (`:1177`). |
| `unk_4C0` | `bonusWinFlagCount` | Incremented on the 3/5/7 hit (`:1166`). |
| `msgBoxFrame` | `msgBoxFrame` | Already named. |

The debug counters (`unk_470`..`unk_4C0`) are statistics only; naming them is
safe and does not change behaviour.

### 3.3 `include/overlay101/struct_ov101_021D2D88.h` — per-reel task

Definition: `struct_ov101_021D2D88.h:9-19`. State machine:
`ov101_021D1A28.c:1556-1900`.

| Current | Proposed | Evidence |
|---|---|---|
| `unk_00` | `state` | Indexes `Unk_ov101_021D86C4[5]` (`:1671`). |
| `unk_04` | `done` | Set by `ov101_021D2BDC` (`:1512`), cleared by `ov101_021D2D50` (`:1660`). |
| `unk_08` | `bounceOffset` | `fx32` bounce value from `{4,8,8,8,16}` (`:1616`). |
| `unk_0C` | `bounceFrame` | Bounce frame counter. |
| `unk_10` | `reelIndex` | `SlotsMinigame_ReelIndex`; used as `unk_90[param0->unk_10]`. |
| `unk_14` | `targetOffset` | Target symbol offset computed at `:1764-1880`. |
| `unk_18` | `remainingSteps` | Extra spin countdown at `:1788-1802`. |
| `unk_1C` | `task` | `SysTask *`. |
| `unk_20` | `overlayState` | Back-pointer. |

### 3.4 `include/overlay101/struct_ov101_021D4714.h` — `SlotsMinigame_Play_TaskArgs`

Definition: `struct_ov101_021D4714.h:9-17`.

| Current | Proposed | Evidence |
|---|---|---|
| `state` | `state` | Task state (`ov101_021D1A28.c:3130`). |
| `unk_04` | `payoutCollected` | Set to 1 when the payout animation finishes; polled by `ov101_021D460C` (`:3119-3122`). |
| `unk_08` | `payoutFrameCounter` | Incremented each frame (`:3180`) and used to slow the coin payout (`:3182`). |
| `overlayState` | `overlayState` | Back-pointer. |
| `task` | `task` | `SysTask *`. |
| `overworldAnimationManager1`/`2` | keep | Already named. |

### 3.5 `include/overlay101/struct_ov101_021D4764.h` — `Overlay101_AnimationManager`

Definition: `struct_ov101_021D4764.h:10-29`. The manager is a 13-state
animation sequencer (`SlotsMinigame_PointerToPointerToAnimationFunction`).

| Current | Proposed | Evidence |
|---|---|---|
| `unk_00` | `animationState` | Indexes the function-table pointer array (`:3292`). |
| `unk_04` | `step` | Step index inside the selected sequence (`:3293`). |
| `unk_08` | `done` | Sequence-done flag. |
| `unk_0C` | `hideDisplays` | 1 = hide the counters (`:3681`, `:3720`; checked in the render functions). |
| `unk_10` | `frameCounter` | Per-sequence frame counter. |
| `unk_14` | `inputIndex` | Index into the input sequence (`:3525-3546`). |
| `unk_18` | `symbolVariant` | `SlotsMinigame_SymbolVariant` selected from `unk_74` (`:354-356`). |
| `enum0To3v6764` | `clefairyVariant` | `SlotsMinigame_ClefairyVariant`. |
| `overlayState` | `overlayState` | Back-pointer. |
| `task` | `task` | `SysTask *`. |
| `unk_28` | `winSymbolPopupManager` | `ov101_021D5D58` manager (`:3301`). |
| `unk_2C` | `leverManager` | `ov101_021D6484` manager (`:3679`). |
| `unk_30` | `clefairyManager` | `SlotsMinigame_InitAnimationListManager` (`:3390`). |
| `unk_34` | `curtainManager` | `ov101_021D6DF0` manager (`:3480`). |
| `unk_38` | `leftIndicatorManager` | `ov101_021D7228` manager (`:3264`). |
| `unk_3C` | `rightIndicatorManager` | `ov101_021D73B4` manager (`:3265`). |
| `unk_40` | `remainingSpinsCounter` | `ov101_021D7550` manager (`:3266`). |
| `unk_44` | `bonusPayoutCounter` | `ov101_021D76B4` manager (`:3267`). |

### 3.6 `include/overlay101/struct_ov101_021D4F58.h` — `SlotsMinigame_RawPalletData`

The struct is the raw palette/character data for the reels. The 16-entry
arrays are the 16 palette rows; the `[5][16]` arrays are the five payline
palette variants. Recommended field names:

| Current | Proposed |
|---|---|
| `unk_04` | `paletteRows0` |
| `unk_24` | `paletteRows1` |
| `unk_44` | `paletteRows2` |
| `unk_64` | `paletteRows3` |
| `unk_84` | `paletteRows4` |
| `unk_A4[5][16]` | `paylinePalettes0` |
| `unk_144[5][16]` | `paylinePalettes1` |
| `unk_1E4[5][16]` | `paylinePalettes2` |

Confidence **low/medium** — the exact palette split needs a render trace. The
array shapes are certain; the semantic labels are not.

### 3.7 `include/overlay101/struct_ov101_021D8544.h` — `SlotsMinigame_Sprite`

Already fully named (`hasImageProxy`, `sprite`, `imageProxy`). No change.

### 3.8 `include/overlay101/struct_ov101_021D9AE4.h` — `SlotsMinigame_ProbEnum_ProbVec3D`

`cutoffThreshold`, `weight1`, `weight2` are used by
`SlotsMinigame_SelectProbabilityOutcome` (`ov101_021D1A28.c:3030-3105`).
`probZ` (`struct_ov101_021D9AE4.h:10`) is **never read**. Recommend renaming it
`unused`/`reserved`, or confirming it is a fourth weight used by an untraced
path. The table at `ov101_021D94D8.c:383` fills it with 0x50/0x3C/… so it is
likely a real weight, just not consumed by the current function.

---

## 4. `src/overlay101/ov101_021D7E48.c` — sprite-resource manager

### 4.1 Struct fields

Definition at `ov101_021D7E48.c:17-50`. Already named: `heapID`,
`spriteList`, `charResource`, `paletteResource`, `cellResource`,
`animationResource`, `charBuffer`, `paletteBuffer`, `cellBuffer`,
`animationBuffer`. Remaining fields:

| Current | Proposed | Evidence |
|---|---|---|
| `unk_04` | `charCapacity` | `SpriteResourceCollection_New(charCapacity, …)` (`:66`). |
| `unk_05` | `paletteCapacity` | `:67`. |
| `unk_06` | `cellCapacity` | `:68`. |
| `unk_07` | `animationCapacity` | `:69`. |
| `unk_08` | `charFreeID` | Sentinel ID scanned by `LoadTiles`/`RequestChar`/`FreeChar` (`:151-188`). |
| `unk_09` | `paletteFreeID` | Same for palettes (`:207-232`). |
| `unk_0A` | `cellFreeID` | Same for cells (`:235-250`). |
| `unk_0B` | `animationFreeID` | Same for animations (`:251-265`). |
| `unk_10` | `renderer` | `G2dRenderer` passed to `SpriteList_InitRendering` (`:61`). |
| `unk_19C` | `cellTransferState` | `CellTransfer_New` (`:62`). |

`Create` parameters `param7..param10` (`:46`) are the initial free IDs for
char/palette/cell/animation. Recommend `charFreeID`, `paletteFreeID`,
`cellFreeID`, `animationFreeID`. The call site is
`ov101_021D0D80.c:524` (capacities `64,16,64,32`).

### 4.2 `CreateSprite` parameters

Definition: `ov101_021D7E48.c:316`. `priority` (`param9`) is the
`SpriteResourcesHeader` priority; `param10` is the `SpriteListTemplate`
priority (`:326-345`). Recommend:

| Current | Proposed |
|---|---|
| `priority` | `resourcePriority` |
| `param10` | `spritePriority` |

### 4.3 Correctness bugs (independent of naming)

- `SlotsMinigame_SpriteResourceManager_LoadPalettes` (`:191`) loops
  `unk_04` (char capacity) at `:195`; it must loop `unk_05` (palette
  capacity). With char=64 and palette=16 this can scan 48 entries past
  `paletteBuffer`.
- `SlotsMinigame_SpriteResourceManager_LoadCells` (`:235`) loops `unk_04` at
  `:239`; it must loop `unk_06`. Currently harmless (both are 64), but fragile.
- `SlotsMinigame_SpriteResourceManager_LoadAnimations` (`:251`) loops
  `unk_04` at `:255`; it must loop `unk_07`. With char=64 and animation=32 this
  reads 32 entries past `animationBuffer`.

`SlotsMinigame_SpriteResourceReference.unk_02` is written in `LoadTiles`
(`:154`) but never read. It is likely padding or a reserved flag; recommend
`reserved` with a comment, or confirm it is meant to be a reference count.

### 4.4 Header (`include/overlay101/ov101_021D7E48.h`)

The 78 declarations are already consistently named
(`Create`, `Destroy`, `Update`, `LoadTiles`, `RequestChar`, `FreeChar`,
`LoadPalettes`, `RequestPalette`, `FreePalette`, `LoadCells`, `LoadAnimations`,
`CreateSprite`, …). Two JSON entries are aliases that should be cleaned up
rather than renamed:

- `SlotsMinigame_SpriteResourceManager_LoadSpriteResource0` is the old name of
  `LoadCells`; `LoadSpriteResource1` is the old name of `LoadAnimations`.
- `RequestPalette`/`FreePalette` are the current names for the functions that
  JSON also records as `FreePaletteData`/`FreeSpriteResourceData`. Keep
  `RequestPalette`/`FreePalette`; the `Free*Data` aliases are misleading.

---

## 5. `src/overlay101/ov101_021D59AC.c` — animation managers

### 5.1 Exported functions

| Current | Proposed | Evidence |
|---|---|---|
| `ov101_021D59AC` | `SlotsMinigame_Play_InitReelSymbolAnimationManagers` | Creates the 3×5 reel-symbol managers (`:100-180`). |
| `ov101_021D5AF0` | `SlotsMinigame_Play_InitCoinCounter` | 5-digit display of `coins` at (108,180) (`:181-260`). |
| `ov101_021D5C28` | `SlotsMinigame_Play_InitPayoutCounter` | 5-digit display of `unk_64` at (180,180) (`:261-340`). |
| `ov101_021D5D58` | `SlotsMinigame_Play_InitWinSymbolPopupManager` | Pops a symbol/character from the bottom; resource variant selected from `unk_74` (`:433-440`, `:3301`). |
| `ov101_021D5D90` | `SlotsMinigame_Play_SetWinSymbolPopupState` | Sets the popup state (`:442-450`). |
| `ov101_021D5DA4` | `SlotsMinigame_Play_SetWinSymbolPopupVisible` | Sprite draw flag (`:452-461`). |
| `ov101_021D5DC4` | `SlotsMinigame_Play_IsWinSymbolPopupDone` | Polls the popup state (`:463-470`). |
| `ov101_021D6484` | `SlotsMinigame_Play_InitLeverManager` | Lever sprite at (128,352). |
| `SlotsMinigame_InitAnimationListManager` | `SlotsMinigame_Play_InitClefairyManager` | Plays `SPECIES_CLEFAIRY` cry (`:1192`, `:1369`); 3 variants. |
| `ov101_021D679C` | `SlotsMinigame_Play_SetClefairyState` | Clefairy state setter. |
| `ov101_021D67B0` | `SlotsMinigame_Play_IsClefairyDone` | Clefairy state poll. |
| `ov101_021D6DF0` | `SlotsMinigame_Play_InitCurtainManager` | Curtain animation (`:3480`). |
| `ov101_021D6E1C` | `SlotsMinigame_Play_IsCurtainDone` | Curtain poll. |
| `ov101_021D7228` | `SlotsMinigame_Play_InitLeftIndicatorManager` | Left indicator at (24,200) (`:1704-1711`). |
| `ov101_021D73B4` | `SlotsMinigame_Play_InitRightIndicatorManager` | Right indicator. |
| `ov101_021D72D4` | `SlotsMinigame_Play_InitWinTextEffect` | 45-frame popup at (84,304). |
| `ov101_021D7460` | `SlotsMinigame_Play_InitBonusTextEffect` | 45-frame popup at (68,272). |
| `ov101_021D7550` | `SlotsMinigame_Play_InitRemainingSpinsCounter` | 2-digit display of `unk_10` at (14,200) (`:1930-1937`). |
| `ov101_021D76B4` | `SlotsMinigame_Play_InitBonusPayoutCounter` | 5-digit display of `unk_14` at (14,200) (`:2017`). |
| `ov101_021D77E4` | `SlotsMinigame_Play_InitNumberDisplay` | 1–5 digit display; enum selects bonus payout vs bet (`:2101`). |
| `ov101_021D79BC` | `SlotsMinigame_Play_InitBonusPayoutNumber` | 1–3 digit display of `unk_1C` at (128,224) (`:2214`). |
| `SlotsMinigame_Play_Init_91B4_AnimationManager` | `SlotsMinigame_Play_InitWinLineAnimationManager` | Win-line animation (`:2227-2557`). |
| `SlotsMinigame_Play__91B4_AnimationFunctions` | `SlotsMinigame_Play_WinLineAnimationFunctions` | The function table. |
| `SlotsMinigame_Play__91B4_AnimationFunction_Init` | `SlotsMinigame_Play_WinLineAnimation_Init` | Creates 3 sprites on the winning line. |
| `SlotsMinigame_Play__91B4_AnimationFunction_DeleteSprite` | `SlotsMinigame_Play_WinLineAnimation_DeleteSprites` | Frees the 3 sprites. |
| `SlotsMinigame_Play__91B4_AnimationFunction_Free` | `SlotsMinigame_Play_WinLineAnimation_Free` | Frees the manager. |
| `SlotsMinigame_Play_SpriteAnimation_Init` | `SlotsMinigame_Play_RightIndicatorAnimation_Init` | Right indicator init (`:1727`). |
| `SlotsMinigame_PlayTask_Return0` | `SlotsMinigame_Play_AnimationStep_NoOp` | Terminal step returning 0. |
| `SlotsMinigame_Play_InitVBlackCallbacks` | `SlotsMinigame_Play_InitVBlankCallbacks` | Typo fix (`VBlack` → `VBlank`). |

### 5.2 Struct names

| Current | Proposed | Role |
|---|---|---|
| `SlotsMinigame_Play_SpriteReference0` | `SlotsMinigame_Play_LeftIndicatorSprite` | Left indicator (`:1704-1725`). |
| `SlotsMinigame_Play_SpriteReference1` | `SlotsMinigame_Play_RightIndicatorSprite` | Right indicator (`:1727`). |
| `SlotsMinigame_Play_SuperSpriteReference0` | `SlotsMinigame_Play_WinTextEffectSprite` | Win text effect. |
| `SlotsMinigame_Play_SuperSpriteReference1` | `SlotsMinigame_Play_BonusTextEffectSprite` | Bonus text effect. |
| `SlotsMinigame_Play_DoubleSpriteReference` | `SlotsMinigame_Play_RemainingSpinsCounter` | 2 sprites, `unk_10`. |
| `SlotsMinigame_Play_PentupleSpriteReference` | `SlotsMinigame_Play_BonusPayoutCounter` | 5 sprites, `unk_14`. |
| `SlotsMinigame_Play_State` | keep | The win-line animation state. |
| `UnkStruct_ov101_021D630C` | `SlotsMinigame_WinSymbolPopupContext` | Popup manager context (`:42-55`). |
| `UnkStruct_ov101_021D5A0C` | `SlotsMinigame_ReelSymbolContext` | Reel-symbol context (`:57-61`). |

`SlotsMinigame_Play_State` fields (`ov101_021D59AC.c:80-95`):

| Current | Proposed | Evidence |
|---|---|---|
| `unk_00` | `state` | Function-table index. |
| `unk_04` | `done` | Step-done flag. |
| `unk_08` | `vblankStage` | 1 = char requested, 2 = char freed. |
| `unk_0C` | `frameCounter` | Animation frame counter. |
| `unk_10` | `blinkCount` | Blink counter. |
| `unk_14` | `finished` | Animation finished flag. |
| `unk_18` | `winningSymbol` | Sprite resource id. |
| `unk_1C` | `winningLine` | `SlotsMinigame_Payline` index. |
| `overlayState` | `overlayState` | Back-pointer. |
| `spriteArray[3]` | `spriteArray[3]` | Three line sprites. |

`UnkStruct_ov101_021D630C` fields (`:42-55`):

| Current | Proposed |
|---|---|
| `unk_00` | `state` |
| `unk_04` | `step` |
| `unk_08` | `done` |
| `unk_0C` | `vblankFlag` |
| `unk_10` | `symbolVariant` |
| `unk_14`/`unk_20` | `startPosition`/`endPosition` |
| `unk_2C` | `moveFrame` |
| `unk_30` | `frameCounter` |
| `unk_34` | `unused` |
| `unk_38` | `overlayState` |
| `unk_3C` | `sprite` |

`UnkStruct_ov101_021D5A0C` fields (`:57-61`):

| Current | Proposed |
|---|---|
| `unk_00` | `overlayState` |
| `unk_04` | `yOffset` |
| `unk_08` | `reelIndex` |

### 5.3 `SlotsMinigame_PlayTask_AnimationManager_UserData`

Definition at `ov101_021D1A28.c:77-81`.

| Current | Proposed | Evidence |
|---|---|---|
| `play1State` | `payline` | `SlotsMinigame_Payline`; indexes `unk_A4[play1State]` etc. (`:3977-3980`). |
| `value_u32` | `payout` | Becomes `Context.unk_14`, which gates the payout animation (`:4012`). |
| `overlayState` | `overlayState` | Back-pointer. |

`SlotsMinigame_AnimationManager_Context` (`:83-93`) mirrors it:

| Current | Proposed |
|---|---|
| `unk_00`..`unk_0C` | `state`, `step`, `done`, `vblankStage` |
| `play1State` | `payline` |
| `unk_14` | `payout` |
| `unk_18` | `yOffset` |
| `overlayState` | `overlayState` |
| `unk_20` | `rawPaletteData` |

---

## 6. `src/overlay101/ov101_021D94D8.c` — lookup tables

The five `definedIn` entries and their uses:

| Current | Proposed | Evidence |
|---|---|---|
| `Const_SlotsMinigame_9628_6x5_15_30_50` (`:347`) | `sSlotsMinigame_SymbolFlagWeights` | Four weights `{5,15,30,50}` used by `SlotsMinigame_SelectSymbolFlagsFromLCRNG` to pick a bit in each pair (`ov101_021D1A28.c:2800-2830`). |
| `Const_SlotsMinigame_1_1_3_3_5_5` (`:356`) | `sSlotsMinigame_MissChanceThresholds` | 1/3/5 thresholds used by `SlotsMinigame_IsChance1_3_5Hit` (`:2850`). |
| `Const_SlotsMinigame_3_3_5_5_7_7` (`:365`) | `sSlotsMinigame_WinChanceThresholds` | 3/5/7 thresholds used by `SlotsMinigame_IsChance3_5_7Hit` (`:2870`). |
| `Const_SlotsMinigame_6x2xu32_5To25` (`:374`) | `sSlotsMinigame_ChanceReductionWeights` | Two weights per variant used by `SlotsMinigame_ReduceChanceThreshold` (`:2990-3010`). |
| `Const_SlotsMinigame_ProbTable_Variant_xProbabilityEnumx4` (`:383`) | `sSlotsMinigame_ProbabilityOutcomeTable` | `{threshold, weight1, weight2, weight3}` per variant/probability; consumed by `SlotsMinigame_SelectProbabilityOutcome` (`:3030-3105`). |

Related tables in the same file (not `definedIn` in the JSON, but worth
renaming together):

| Current | Proposed | Evidence |
|---|---|---|
| `Unk_ov101_021D9688[3][21]` (`:26`) | `sSlotsMinigame_ReelStrips` | Three 21-stop reel strips. |
| `Unk_ov101_021D9550[6]` (`:98`) | `sSlotsMinigame_NormalLinePayouts` | `{100,100,0,2,10,15}`; normal line payouts. |
| `Unk_ov101_021D94F0[6]` (`:107`) | `sSlotsMinigame_BonusLinePayouts` | `{100,100,15,2,10,15}`; symbol 2 pays 15 in the bonus path. |
| `SlotMachineLookupTable[6]` (`:116`) | `sSlotsMinigame_VariantChanceThresholds` | Duplicates `Const_SlotsMinigame_25_25_30_30_35_35`; used by `SlotsMinigame_IsVariantChanceHit`. |
| `Const_u16x2x4x6[6]` (`:125`) | `sSlotsMinigame_SymbolFlagPairs` | `{u16,u16}` thresholds for each bit pair. |
| `Const_5_80_1_70[6]` (`:164`) | `sSlotsMinigame_VariantThresholds` | `{5,80,1,70}`-style variant thresholds. |
| `SlotsMinigame_5To50x7x4x6x6[6][6]` (`:173`) | `sSlotsMinigame_SymbolCombinationWeights` | Weighted symbol-combination selection. |
| `SlotsMinigame_50_70_90_Twice[6]` (`:224`) | `sSlotsMinigame_CombinationChances` | Chance by symbol combination. |
| `Const_SlotsMinigame_6x3x3[6][3][3]` (`:233`) | `sSlotsMinigame_AnimationVariants` | Weighted animation variant per symbol/stop pattern. |
| `Const_SlotsMinigame_25_25_30_30_35_35[6]` (`:338`) | `sSlotsMinigame_VariantChances` | 25/25/30/30/35/35. |

The `5To50x7x4x6x6` and `9628_6x5_15_30_50` names encode their dimensions and
values; the proposed names encode their role instead, which is what
`CONTRIBUTING.md` asks for.

---

## 7. `src/overlay101/ov101_021D1A28.c` — state machine and probability

### 7.1 Probability helpers

| Current | Proposed | Evidence |
|---|---|---|
| `LCRNG_RangeMod100` (`:2756`) | `SlotsMinigame_RandMod100` | Returns `LCRNG_Next() % 100`. |
| `SlotsMinigame_StopHereOrReduceRandByWeight` (`:2764`) | `SlotsMinigame_UnderflowRandByWeight` | Subtracts a weight from a random value and reports whether it underflowed. |
| `IsSlotMachineLookupValueGreaterThanLCRNG` (`:2783`) | `SlotsMinigame_IsVariantChanceHit` | Compares the variant threshold to a random value. |
| `SlotsMinigame_SetBitFlagFromLCRNG` (`:2800`) | `SlotsMinigame_SelectSymbolFlagsFromLCRNG` | Sets one bit in each of the four pairs of `unk_74`. |
| `SlotsMinigame_ResetBitFlag` (`:2820`) | `SlotsMinigame_SelectSymbolFlags` | Despite the name, it **sets** flags; it does not reset them. |
| `SlotsMinigame_LCRNGLessThan_1_3_5` (`:2850`) | `SlotsMinigame_IsChance1_3_5Hit` | 1/3/5 % check. |
| `SlotsMinigame_LCRNGLessThan_3_5_7` (`:2870`) | `SlotsMinigame_IsChance3_5_7Hit` | 3/5/7 % check. |
| `SlotsMinigame_Chance_50_70_90` (`:2890`) | `SlotsMinigame_IsChance50_70_90Hit` | 50/70/90 threshold check. |
| `SlotsMingame_ReduceProbability_44FC` (`:2970`) | `SlotsMinigame_ReduceChanceThreshold` | Typo `Mingame`; also drop the address suffix. |
| `SlotsMinigame_IterateOverThresholdsToFindUnderflow` (`:3030`) | `SlotsMinigame_SelectProbabilityOutcome` | Iterates the probability table to find the underflow bucket. |
| `SlotsMinigame_VariantDetermined_LowThreshold_LCRNGCheck` (`:2940`) | `SlotsMinigame_IsLowThresholdHit` | Verbose; this is just the low-threshold check. |
| `SlotsMinigame_Increment_478_47C_480_OrCrash` (`:3090`) | `SlotsMinigame_SelectReelStopPattern` | Selects `unk_4C` 0–2 by weight and updates the matching counter. |
| `SlotsMinigame_Increment_488_484_48C_OrCrash` (`:3105`) | `SlotsMinigame_SelectClefairyVariant` | Selects the Clefairy animation variant by weight. |

### 7.2 Reel / symbol helpers

| Current | Proposed |
|---|---|
| `ov101_021D55A4` | `SlotsMinigame_GetReelSymbolAtOffset` |
| `ov101_021D55D4` | `SlotsMinigame_GetVisibleReelSymbol` |
| `ov101_021D55F8` | `SlotsMinigame_GetButtonPressState` |
| `ov101_021D5618` | `SlotsMinigame_GetSymbolFromFlags` |
| `ov101_021D5660` | `SlotsMinigame_CheckTopPayline` |
| `ov101_021D5698` | `SlotsMinigame_CheckMiddlePayline` |
| `ov101_021D56D0` | `SlotsMinigame_CheckBottomPayline` |
| `ov101_021D5708` | `SlotsMinigame_CheckDiagonalDownPayline` |
| `ov101_021D5740` | `SlotsMinigame_CheckDiagonalUpPayline` |
| `ov101_021D5778` | `SlotsMinigame_GetWinningLines` |
| `ov101_021D57EC` | `SlotsMinigame_GetMiddleLineWin` |
| `ov101_021D5814` | `SlotsMinigame_GetSymbolVariantFromFlags` |
| `ov101_021D5848` | `SlotsMinigame_ClearInputSequence` |
| `ov101_021D5858` | `SlotsMinigame_AppendInputSequence` |
| `ov101_021D5880` | `SlotsMinigame_IsInputSequenceCorrect` |
| `ov101_021D58C0` | `SlotsMinigame_IsInputSequenceCorrectForRandom` |
| `ov101_021D58F4` | `SlotsMinigame_SetReelWindowHighlighted` |
| `ov101_021D5938` | `SlotsMinigame_SetReelWindowNormal` |
| `ov101_021D597C` | `SlotsMinigame_GetPayout` |

### 7.3 Task / animation helpers

| Current | Proposed |
|---|---|
| `ov101_021D45E8` | `SlotsMinigame_PlayTask_DoneTask` |
| `ov101_021D45F8` | `SlotsMinigame_PlayTask_StartPayoutCollection` |
| `ov101_021D460C` | `SlotsMinigame_PlayTask_IsPayoutCollected` |
| `ov101_021D4764` | `SlotsMinigame_InitAnimationManagerTask` |
| `ov101_021D4788` | `SlotsMinigame_DoneAnimationManagerTask` |
| `ov101_021D4798` | `SlotsMinigame_SetAnimationState` |
| `ov101_021D47AC` | `SlotsMinigame_IsAnimationDone` |
| `ov101_021D47B4` | `SlotsMinigame_InitBonusDisplays` |
| `ov101_021D47F0` | `SlotsMinigame_FinishBonusDisplays` |
| `ov101_021D2B8C` | `SlotsMinigame_InitReelTasks` |
| `ov101_021D2BC0` | `SlotsMinigame_DoneReelTasks` |
| `ov101_021D2BDC` | `SlotsMinigame_StartReelStop` |
| `ov101_021D2BF4` | `SlotsMinigame_SetReelTaskState` |
| `ov101_021D2C04` | `SlotsMinigame_IsReelTaskDone` |
| `ov101_021D2C10` | `SlotsMinigame_ReelTaskCallback` |
| `ov101_021D2C30`..`ov101_021D2D50` | `SlotsMinigame_ReelTask_Idle`/`Spin`/`Stop`/`Bounce`/`Done` |
| `ov101_021D2B80` | `SlotsMinigame_Exit` |

The 64-entry state table (`:1448-1560`) and the 5-entry reel task table
(`:1671-1677`) can stay as `Unk_ov101_021D8838` / `Unk_ov101_021D86C4` for now;
they are internal dispatch tables, and naming every state function is a larger
separate task.

---

## 8. Correctness / cleanup findings (not naming)

1. **Out-of-bounds loops** in `ov101_021D7E48.c` — see §4.3.
2. **Unused fields**: `Overlay101State.unk_38`, `unk_3C`, `unk_40`, `unk_78`;
   `SlotsMinigame_Play_TaskArgs.unk_08` is used (payout frame counter), but
   `Overlay101State.unk_68` is write-only; `SlotsMinigame_ProbEnum_ProbVec3D.probZ`
   is never read; `SlotsMinigame_SpriteResourceReference.unk_02` is write-only.
3. **Unexplained decrement**: `Overlay101State.unk_14` (bonus payout) is
   decremented at `ov101_021D1A28.c:1101` when X is pressed in state 44. Given
   it is the accumulated bonus payout, this looks like a refund/cancel path;
   worth a comment or a human check.
4. **Typo**: `SlotsMingame_ReduceProbability_44FC` → `SlotsMinigame_…`.
5. **Typo**: `SlotsMinigame_Play_InitVBlackCallbacks` → `…VBlank…`.
6. **Misleading name**: `SlotsMinigame_ResetBitFlag` sets flags.
7. **Alias churn in `symbols.json`**: `LoadSpriteResource0/1` vs
   `LoadCells`/`LoadAnimations`, and `FreePaletteData`/`FreeSpriteResourceData`
   vs `RequestPalette`/`FreePalette`. Pick one name per function.

---

## 9. Suggested sequencing

1. **Enum renames** (`include/enums.h`) — mechanical, no layout change.
2. **Struct field renames** in the order `struct_ov101_021D2D88.h` →
   `struct_ov101_021D4714.h` → `struct_ov101_021D4764.h` →
   `struct_ov101_021D13C8.h`. Each is a pure rename.
3. **`ov101_021D7E48.c` struct + parameters**, then the three loop-bound fixes
   as a separate commit.
4. **`ov101_021D94D8.c` table names**, then the const-header declarations.
5. **`ov101_021D59AC.c` exported function names**, then the struct names.
6. **`ov101_021D1A28.c` helper names** last, since they touch the most call
   sites.

Every step is a pure identifier rename except the three loop-bound fixes; run
`make check` after each batch.
