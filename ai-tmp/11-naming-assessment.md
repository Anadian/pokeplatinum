# Naming assessment — `src/overlay101/ov101_021D59AC.c`

This document is analysis only. It proposes names for the functions, parameters,
local structs, members, and static tables in the Slots Minigame play-mode
animation layer. No source file, header, build file, or `symbols.json` entry was
modified.

Confidence tags:

- **high** — proven by the callback slot, data flow, struct layout, or a call
  site.
- **medium** — strongly implied by animation IDs, field use, or one call site;
  the exact in-game wording is uncertain.
- **low** — best effort; do not apply without human confirmation.

---

## 1. Scope and baseline

### Primary scope

- `src/overlay101/ov101_021D59AC.c`
- `include/overlay101/ov101_021D59AC.h`

### Related headers reviewed

- `include/overlay101/struct_ov101_021D93D4.h`
- `include/overlay101/struct_ov101_021D13C8.h`
- `include/overlay101/struct_ov101_021D4764.h`
- `include/overlay101/struct_ov101_021D8544.h`
- `include/overlay101/ov101_021D1A28.h`
- `include/overlay101/ov101_021D7E48.h`

### Evidence-only context

- `src/overlay101/ov101_021D1A28.c` — call sites, state transitions, and event
  ordering.
- `include/overworld_anim_manager.h` and `src/overworld_anim_manager.c` —
  callback order and semantics.
- `include/enums.h` — the Slots Minigame enums used by the state tables.
- `symbols.json` and `ai-tmp/01-assessment.md` through
  `ai-tmp/09-transform-assessment.md` — already-applied renames and existing
  conventions.

The renames already present in the source tree (see
`ai-tmp/09-transform-assessment.md`) are treated as baseline. This is a second
pass over the remaining address-based names and over a small number of
already-renamed symbols whose names contradict their callback role.

---

## 2. Executive summary

The file is a collection of small `OverworldAnimManager` state machines. Almost
every unnamed function is one of:

- an `init`, `exit`, `tick`, or `render` callback;
- a step function inside a state table;
- a one-shot VBlank task callback;
- a resource-load/free helper;
- an exported `Init*`, `Set*`, or `Is*Done` API function.

The highest-value naming work is:

1. Name the sixteen animation-manager tables and their callbacks by subsystem.
2. Rename the local context structs and members so the callback bodies become
   self-documenting.
3. Rename the win-symbol-popup and Clefairy state step functions from their
   animation action.
4. Correct the provable misnomers:
   `UpdateSprite0C`, `DeleteSprite0C`, `WinLineAnimation*`, `Free`, and
   `RenderFunctions`.
5. Name the NARC member-index set in `struct_ov101_021D93D4.h`.
6. Rename `Overlay101State.randOf6` to an input-sequence variant name.
7. Add logging only to event-triggered functions, not to tick/render callbacks
   or per-frame state dispatchers.

---

## 3. Animation-manager tables and callbacks

`OverworldAnimManagerFuncs` has the order
`ctxSize, initFunc, exitFunc, tickFunc, renderFunc`
(`include/overworld_anim_manager.h:20-26`). The table initializers in this file
make the role of each callback unambiguous.

### 3.1 Table mapping

| Current table | Proposed table | Context struct | Current callbacks | Proposed callbacks | Confidence |
|---|---|---|---|---|---|
| `Unk_ov101_021D91DC` | `sSlotsMinigame_Play_ReelSymbolFuncs` | `UnkStruct_ov101_021D5A64` | `ov101_021D5A0C`, `ov101_021D5A64`, `ov101_021D5A70`, `SlotsMinigame_Play_Nooop` | `..._ReelSymbol_Init`, `..._Exit`, `..._Tick`, `..._DummyRender` | high |
| `Unk_ov101_021D91F0` | `sSlotsMinigame_Play_CoinCounterDigitFuncs` | `UnkStruct_ov101_021D5B9C` | `SlotsMinigame_Play_UpdateSprite0C`, `SlotsMinigame_Play_DeleteSprite0C`, `SlotsMinigame_Play_UpdateSprites`, `ov101_021D5C24` | `..._CoinCounterDigit_Init`, `..._Exit`, `..._Tick`, `..._DummyRender` | high |
| `Unk_ov101_021D9204` | `sSlotsMinigame_Play_PayoutCounterDigitFuncs` | `UnkStruct_ov101_021D5CD4` | `ov101_021D5C7C`, `ov101_021D5CD4`, `ov101_021D5CE0`, `ov101_021D5D54` | `..._PayoutCounterDigit_Init`, `..._Exit`, `..._Tick`, `..._DummyRender` | high |
| `Unk_ov101_021D9218` | `sSlotsMinigame_Play_WinSymbolPopupFuncs` | `SlotsMinigame_WinSymbolPopupContext` | `ov101_021D5DD0`, `ov101_021D5DE8`, `ov101_021D5E04`, `ov101_021D5E24` | `..._WinSymbolPopup_Init`, `..._Exit`, `..._Tick`, `..._DummyRender` | high |
| `Unk_ov101_021D9150` | `sSlotsMinigame_Play_LeverFuncs` | `UnkStruct_ov101_021D65F4` | `ov101_021D64BC`, `ov101_021D64D0`, `ov101_021D64FC`, `ov101_021D659C` | `..._Lever_Init`, `..._Exit`, `..._Tick`, `..._DummyRender` | high |
| `Unk_ov101_021D9164` | `sSlotsMinigame_Play_ClefairyFuncs` | `UnkStruct_ov101_021D66D0` | `ov101_021D67BC`, `ov101_021D67DC`, `ov101_021D6808`, `ov101_021D6828` | `..._Clefairy_Init`, `..._Exit`, `..._Tick`, `..._DummyRender` | high |
| `Unk_ov101_021D9178` | `sSlotsMinigame_Play_CurtainFuncs` | `UnkStruct_ov101_021D6D10` | `ov101_021D6E28`, `ov101_021D6E3C`, `ov101_021D6EC8`, `ov101_021D7224` | `..._Curtain_Init`, `..._Exit`, `..._Tick`, `..._DummyRender` | high |
| `Unk_ov101_021D918C` | `sSlotsMinigame_Play_LeftIndicatorFuncs` | `SlotsMinigame_Play_LeftIndicatorSprite` | `ov101_021D7260`, `ov101_021D72AC`, `ov101_021D72B8`, `OverworldAnimManager_DummyRenderFunc` | `..._LeftIndicator_Init`, `..._Exit`, `..._Tick`, keep dummy | high |
| `Unk_ov101_021D91C8` | `sSlotsMinigame_Play_WinTextEffectFuncs` | `SlotsMinigame_Play_WinTextEffectSprite` | `ov101_021D7304`, `ov101_021D7394`, `ov101_021D73A0`, `OverworldAnimManager_DummyRenderFunc` | `..._WinTextEffect_Init`, `..._Exit`, `..._Tick`, keep dummy | high |
| `Unk_ov101_021D922C` | `sSlotsMinigame_Play_RightIndicatorFuncs` | `SlotsMinigame_Play_RightIndicatorSprite` | `SlotsMinigame_Play_RightIndicatorAnimation_Init`, `ov101_021D7438`, `ov101_021D7444`, `OverworldAnimManager_DummyRenderFunc` | `..._RightIndicator_Init`, `..._Exit`, `..._Tick`, keep dummy | high |
| `Unk_ov101_021D9254` | `sSlotsMinigame_Play_BonusTextEffectFuncs` | `SlotsMinigame_Play_BonusTextEffectSprite` | `ov101_021D74A0`, `ov101_021D7530`, `ov101_021D753C`, `OverworldAnimManager_DummyRenderFunc` | `..._BonusTextEffect_Init`, `..._Exit`, `..._Tick`, keep dummy | high |
| `Unk_ov101_021D913C` | `sSlotsMinigame_Play_RemainingSpinsCounterFuncs` | `SlotsMinigame_Play_RemainingSpinsCounter` | `ov101_021D7588`, `ov101_021D75F0`, `ov101_021D7604`, `OverworldAnimManager_DummyRenderFunc` | `..._RemainingSpinsCounter_Init`, `..._Exit`, `..._Tick`, keep dummy | high |
| `Unk_ov101_021D91A0` | `sSlotsMinigame_Play_BonusPayoutCounterFuncs` | `SlotsMinigame_Play_BonusPayoutCounter` | `ov101_021D76EC`, `ov101_021D7754`, `ov101_021D776C`, `OverworldAnimManager_DummyRenderFunc` | `..._BonusPayoutCounter_Init`, `..._Exit`, `..._Tick`, keep dummy | high |
| `Unk_ov101_021D9240` | `sSlotsMinigame_Play_NumberDisplayFuncs` | `UnkStruct_ov101_021D7984` | `ov101_021D7810`, `ov101_021D7984`, `ov101_021D79A8`, `OverworldAnimManager_DummyRenderFunc` | `..._NumberDisplay_Init`, `..._Exit`, `..._Tick`, keep dummy | high |
| `SlotsMinigame_Play_WinLineAnimationFunctions` | `sSlotsMinigame_Play_BonusPayoutNumberFuncs` | `UnkStruct_ov101_021D7A00` | `SlotsMinigame_Play_WinLineAnimation_Init`, `..._DeleteSprites`, `..._Free`, dummy | `..._BonusPayoutNumber_Init`, `..._Exit`, `..._Tick`, keep dummy | high |
| `SlotsMinigame_Play_RenderFunctions` | `sSlotsMinigame_Play_WinLineAnimationFuncs` | `SlotsMinigame_Play_State` | `ov101_021D7B34`, `SlotsMinigame_Play_RenderFunction_FreeSprite`, `ov101_021D7BB4`, dummy | `..._WinLineAnimation_Init`, `..._Exit`, `..._Tick`, keep dummy | high |

The `..._` shorthand above expands to `SlotsMinigame_Play_` in every case.

### 3.2 Important table corrections

- `SlotsMinigame_Play_WinLineAnimationFunctions` is **not** the win-line
  animation. Its only call site is
  `SlotsMinigame_Play_InitBonusPayoutNumber` (`ov101_021D1A28.c:1040`), which
  displays `bonusPayoutCounter` in one to three digits. Rename it to
  `sSlotsMinigame_Play_BonusPayoutNumberFuncs`.
- `SlotsMinigame_Play_RenderFunctions` is the actual win-line animation manager.
  It is created by `SlotsMinigame_Play_InitWinLineAnimationManager`
  (`ov101_021D59AC.c:2277`) and its tick creates three sprites on the winning
  payline. Rename it to `sSlotsMinigame_Play_WinLineAnimationFuncs`.
- `SlotsMinigame_Play_WinLineAnimation_Free` is in the **tick** slot, not the
  exit slot. It counts 60 frames and calls `OverworldAnimManager_Finish`.
  Rename it to `..._Tick`.
- `SlotsMinigame_Play_RenderFunction_FreeSprite` is in the **exit** slot. Rename
  it to `..._WinLineAnimation_Exit`.
- `SlotsMinigame_Play_UpdateSprite0C` and
  `SlotsMinigame_Play_DeleteSprite0C` are the **init** and **exit** callbacks
  for the coin-counter digit, not update/delete helpers.
- `SlotsMinigame_Play_UpdateSprites` is the **tick** callback for the
  coin-counter digit.
- `SlotsMinigame_Play_Nooop` is a no-op **render** callback. Prefer
  `SlotsMinigame_Play_ReelSymbol_DummyRender`; if the typo is intentionally
  preserved for symbol stability, at least document it as a dummy render.

---

## 4. Function proposals by subsystem

### 4.1 Reel symbol

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D5A0C` | `SlotsMinigame_Play_ReelSymbol_Init` | Init slot of `Unk_ov101_021D91DC`; copies `SlotsMinigame_ReelSymbolContext`, creates a sprite. | high |
| `ov101_021D5A64` | `SlotsMinigame_Play_ReelSymbol_Exit` | Exit slot; deletes the sprite. | high |
| `ov101_021D5A70` | `SlotsMinigame_Play_ReelSymbol_Tick` | Tick slot; updates reel position and active animation from `reelPositions`, `reelYOffsets`, and `SlotsMinigame_GetReelSymbolAtOffset`. | high |
| `SlotsMinigame_Play_Nooop` | `SlotsMinigame_Play_ReelSymbol_DummyRender` | Render slot; body is empty. | high role, medium spelling |

Parameters:

- `ov101_021D5A0C`: `param0` → `animationManager`, `param1` → `context`.
- `ov101_021D5A64`: `param0` → `animationManager`, `param1` → `context`.
- `ov101_021D5A70`: `param0` → `animationManager`, `param1` → `context`.
- `SlotsMinigame_Play_Nooop`: already `unusedState` / `unusedPointer`; either
  keep or rename to `animationManager` / `context`.

### 4.2 Coin counter

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `SlotsMinigame_Play_UpdateSprite0C` | `SlotsMinigame_Play_CoinCounterDigit_Init` | Init slot of `Unk_ov101_021D91F0`; reads `userInt` as the digit divisor and creates the digit sprite. | high |
| `SlotsMinigame_Play_DeleteSprite0C` | `SlotsMinigame_Play_CoinCounterDigit_Exit` | Exit slot; deletes the sprite. | high |
| `SlotsMinigame_Play_UpdateSprites` | `SlotsMinigame_Play_CoinCounterDigit_Tick` | Tick slot; hides digits above `coins`, computes `(coins % modulus) / divisor`, sets the animation. | high |
| `ov101_021D5C24` | `SlotsMinigame_Play_CoinCounterDigit_DummyRender` | Render slot; empty body. | high role |

Parameters:

- `SlotsMinigame_Play_UpdateSprite0C`: `param0` → `animationManager`,
  `param1` → `context`.
- `SlotsMinigame_Play_DeleteSprite0C`: `unusedAnimationManager` →
  `animationManager` (or keep `unusedAnimationManager`), and
  `pointerToObjectWithSprite0C` → `context`.
- `SlotsMinigame_Play_UpdateSprites`: `unknownSpriteDataObject` → `context`.
- `ov101_021D5C24`: `param0` → `animationManager`, `param1` → `context`.

### 4.3 Payout counter

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D5C7C` | `SlotsMinigame_Play_PayoutCounterDigit_Init` | Init slot of `Unk_ov101_021D9204`; same divisor/modulus pattern as the coin counter. | high |
| `ov101_021D5CD4` | `SlotsMinigame_Play_PayoutCounterDigit_Exit` | Exit slot; deletes the sprite. | high |
| `ov101_021D5CE0` | `SlotsMinigame_Play_PayoutCounterDigit_Tick` | Tick slot; displays `currentPayout` one digit at a time. | high |
| `ov101_021D5D54` | `SlotsMinigame_Play_PayoutCounterDigit_DummyRender` | Render slot; empty body. The local pointer type is `UnkStruct_ov101_021D5B9C`, but the table context is `UnkStruct_ov101_021D5CD4`; see observations. | high role |

Parameters:

- `ov101_021D5C7C`: `param0` → `animationManager`, `param1` → `context`.
- `ov101_021D5CD4`: `param0` → `animationManager`, `param1` → `context`.
- `ov101_021D5CE0`: `param0` → `animationManager`, `param1` → `context`.
- `ov101_021D5D54`: `param0` → `animationManager`, `param1` → `context`.

### 4.4 Win-symbol popup

#### Manager callbacks and helpers

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D5DD0` | `SlotsMinigame_Play_WinSymbolPopup_Init` | Init slot; stores `overlayState` and `symbolVariant`. | high |
| `ov101_021D5DE8` | `SlotsMinigame_Play_WinSymbolPopup_Exit` | Exit slot; frees resources and deletes the sprite if present. | high |
| `ov101_021D5E04` | `SlotsMinigame_Play_WinSymbolPopup_Tick` | Tick slot; dispatches through `Unk_ov101_021D9294` until a step returns 0. | high |
| `ov101_021D5E24` | `SlotsMinigame_Play_WinSymbolPopup_DummyRender` | Render slot; empty body. | high role |
| `ov101_021D630C` | `SlotsMinigame_Play_WinSymbolPopup_LoadGraphics` | Loads tile/palette/cell/animation resources from `Unk_ov101_021D93D4` and schedules the VBlank tasks. | high |
| `ov101_021D63A4` | `SlotsMinigame_Play_WinSymbolPopup_FreeGraphics` | Frees resource IDs 2/2/2/2. | high |
| `ov101_021D63BC` | `SlotsMinigame_Play_WinSymbolPopup_OnVBlank` | One-shot VBlank callback; requests char and palette, sets `vblankFlag = 1`. | high |
| `ov101_021D63E8` | `SlotsMinigame_Play_WinSymbolPopup_AfterVBlank` | One-shot after-VBlank callback; frees palette and sets `vblankFlag = 2`. | high |
| `ov101_021D6410` | `SlotsMinigame_Play_WinSymbolPopup_CreateSprite` | Creates the affine popup sprite from resource IDs 2/2/2/2. | high |

#### State step functions

| State | Current | Proposed | Action / evidence | Confidence |
|---|---|---|---|---|
| 0 | `ov101_021D5E28` | `SlotsMinigame_Play_WinSymbolPopup_LoadResources` | Calls `LoadGraphics`, increments step. | high |
| 0 | `ov101_021D5E3C` | `SlotsMinigame_Play_WinSymbolPopup_WaitForVBlank` | Advances when `vblankFlag == 2`. | high |
| 0 | `ov101_021D5E4C` | `SlotsMinigame_Play_WinSymbolPopup_CreateSpriteAndFinish` | Calls the sprite helper offscreen, sets `done`, increments step. | high |
| 0–6 | `ov101_021D5E80` | `SlotsMinigame_Play_WinSymbolPopup_NoOp` | Shared terminal/no-op step. | high |
| 1 | `ov101_021D5E84` | `SlotsMinigame_Play_WinSymbolPopup_BeginRise` | Sets initial scale/position/anim 0 and plays `SEQ_SE_DP_UG_020_sseq`. | high |
| 1 | `ov101_021D5EEC` | `SlotsMinigame_Play_WinSymbolPopup_Rise` | Moves up and scales down for 9 frames, then snaps to the resting position. | high |
| 1 | `ov101_021D5F54` | `SlotsMinigame_Play_WinSymbolPopup_WaitAfterRise` | Waits 3 frames, sets `done`, advances. | high |
| 2 | `ov101_021D5F70` | `SlotsMinigame_Play_WinSymbolPopup_BeginIdleAnimation` | Sets anim 1, restarts it, and plays `SEQ_SE_DP_SLOT01_sseq`. | medium-high |
| 2 | `ov101_021D5F9C` | `SlotsMinigame_Play_WinSymbolPopup_WaitAfterIdleAnimation` | Waits 4 frames, sets `done`, advances. | medium-high |
| 3 | `ov101_021D5FB8` | `SlotsMinigame_Play_WinSymbolPopup_BeginBounce` | Sets anim 3, resets position/scale/rotation, advances and re-runs. | high |
| 3 | `ov101_021D6020` | `SlotsMinigame_Play_WinSymbolPopup_Bounce` | Uses an 8-entry vertical bounce table over 16 frames. | high |
| 4 | `ov101_021D6084` | `SlotsMinigame_Play_WinSymbolPopup_BeginDescend` | Sets anim 4, resets position/scale/rotation, advances and re-runs. | high |
| 4 | `ov101_021D60EC` | `SlotsMinigame_Play_WinSymbolPopup_Descend` | Moves down and scales up for 10 frames. | high |
| 5 | `ov101_021D6158` | `SlotsMinigame_Play_WinSymbolPopup_BeginShake` | Sets anim 2 and initializes the shake counters. | high |
| 5 | `ov101_021D61E0` | `SlotsMinigame_Play_WinSymbolPopup_Shake` | Cycles an 8-entry horizontal/rotation shake table. | high |
| 6 | `ov101_021D6288` | `SlotsMinigame_Play_WinSymbolPopup_BeginSettle` | Sets anim 2 and resets the sprite for the final pose. | medium-high |

State-table arrays:

| Current | Proposed |
|---|---|
| `Unk_ov101_021D911C` | `sSlotsMinigame_Play_WinSymbolPopupState0` |
| `Unk_ov101_021D912C` | `sSlotsMinigame_Play_WinSymbolPopupState1` |
| `Unk_ov101_021D9028` | `sSlotsMinigame_Play_WinSymbolPopupState2` |
| `Unk_ov101_021D8F38` | `sSlotsMinigame_Play_WinSymbolPopupState3` |
| `Unk_ov101_021D8FA4` | `sSlotsMinigame_Play_WinSymbolPopupState4` |
| `Unk_ov101_021D8E90` | `sSlotsMinigame_Play_WinSymbolPopupState5` |
| `Unk_ov101_021D8E68` | `sSlotsMinigame_Play_WinSymbolPopupState6` |
| `Unk_ov101_021D9294` | `sSlotsMinigame_Play_WinSymbolPopupStateTable` |

### 4.5 Lever

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D64BC` | `SlotsMinigame_Play_Lever_Init` | Init slot; stores `overlayState` and loads graphics. | high |
| `ov101_021D64D0` | `SlotsMinigame_Play_Lever_Exit` | Exit slot; frees resources and deletes the sprite. | high |
| `ov101_021D64FC` | `SlotsMinigame_Play_Lever_Tick` | Tick slot; waits for VBlank, creates the sprite, waits 15 frames, then frees. | high |
| `ov101_021D659C` | `SlotsMinigame_Play_Lever_DummyRender` | Render slot; empty body. | high role |
| `ov101_021D65A0` | `SlotsMinigame_Play_Lever_OnVBlank` | One-shot VBlank callback; requests char/palette, sets `vblankStage = 1`. | high |
| `ov101_021D65CC` | `SlotsMinigame_Play_Lever_AfterVBlank` | One-shot after-VBlank callback; frees palette, sets `vblankStage = 2`. | high |
| `ov101_021D65F4` | `SlotsMinigame_Play_Lever_LoadGraphics` | Loads NARC members 44–47 and schedules the VBlank tasks. | high |

Parameters:

- `ov101_021D65F4`: `param0` → `context`.
- `ov101_021D64BC` / `ov101_021D64D0` / `ov101_021D64FC` / `ov101_021D659C`:
  `param0` → `animationManager`, `param1` → `context`.
- `ov101_021D65A0` / `ov101_021D65CC`: `param0` → `task`, `param1` →
  `context`.

### 4.6 Clefairy

#### Manager callbacks and helpers

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D67BC` | `SlotsMinigame_Play_Clefairy_Init` | Init slot; stores `overlayState` and `clefairyVariant`, then loads graphics. | high |
| `ov101_021D67DC` | `SlotsMinigame_Play_Clefairy_Exit` | Exit slot; frees resources and deletes the sprite. | high |
| `ov101_021D6808` | `SlotsMinigame_Play_Clefairy_Tick` | Tick slot; dispatches through `Unk_ov101_021D9330`. | high |
| `ov101_021D6828` | `SlotsMinigame_Play_Clefairy_DummyRender` | Render slot; empty body. | high role |
| `ov101_021D667C` | `SlotsMinigame_Play_Clefairy_OnVBlank` | One-shot VBlank callback; requests char/palette, sets `vblankStage = 1`. | high |
| `ov101_021D66A8` | `SlotsMinigame_Play_Clefairy_AfterVBlank` | One-shot after-VBlank callback; frees palette, sets `vblankStage = 2`. | high |
| `ov101_021D66D0` | `SlotsMinigame_Play_Clefairy_LoadGraphics` | Loads resources from `Unk_ov101_021D93A4[variant]` and schedules VBlank tasks. | high |

#### State step functions

The state enum is `SlotsMinigame_ClefairyState` with values 0–8
(`include/enums.h`). The table `Unk_ov101_021D9330` maps each state to its step
array.

| State | Current | Proposed | Action / evidence | Confidence |
|---|---|---|---|---|
| 0 | `ov101_021D682C` | `SlotsMinigame_Play_Clefairy_CreateSprite` | Waits for `vblankStage == 2`, creates the affine sprite, sets `done`, advances. | high |
| 1 | `ov101_021D68AC` | `SlotsMinigame_Play_Clefairy_BeginGrow` | Sets scale `0x400`, anim 1, speed 0, animate flag 0. | medium-high |
| 1 | `ov101_021D6908` | `SlotsMinigame_Play_Clefairy_Grow` | Increases scale for 16 frames, then plays the Clefairy cry. | medium-high |
| 1 | `ov101_021D6968` | `SlotsMinigame_Play_Clefairy_WaitAfterGrow` | Updates the animation for 9 frames, then sets `done`. | medium-high |
| 2 | `ov101_021D6994` | `SlotsMinigame_Play_Clefairy_BeginShrink` | Sets full scale, anim 1, speed 0, and plays `SEQ_SE_DP_SLOT02_sseq`. | medium-high |
| 2 | `ov101_021D69FC` | `SlotsMinigame_Play_Clefairy_Shrink` | Decreases scale for 8 frames, sets `done`. | medium-high |
| 3 | `ov101_021D6A60` | `SlotsMinigame_Play_Clefairy_BeginIdle` | Resets scale/position, sets anim 0, stops animation, sets `done`. | medium-high |
| 4 | `ov101_021D6AC8` | `SlotsMinigame_Play_Clefairy_BeginWalk` | Sets anim 2, animate flag 1, speed `FX32_ONE / 2`. | medium |
| 5 | `ov101_021D6B3C` | `SlotsMinigame_Play_Clefairy_PlayAnimation5` | Sets anim 5, animate flag 1, speed `FX32_ONE`. | medium |
| 6 | `ov101_021D6BA4` | `SlotsMinigame_Play_Clefairy_PlayAnimation4` | Sets anim 4, animate flag 1, speed `FX32_ONE`. | medium |
| 7 | `ov101_021D6C0C` | `SlotsMinigame_Play_Clefairy_PlayAnimation3` | Sets anim 3, animate flag 1, speed `FX32_ONE`. | medium |
| 8 | `ov101_021D6C74` | `SlotsMinigame_Play_Clefairy_BeginLoopAnimation5` | Sets anim 5, animate flag 0, resets the frame counter, sets `done`. | medium |
| 8 | `ov101_021D6CE0` | `SlotsMinigame_Play_Clefairy_LoopAnimation5` | Updates the animation and restarts it every 8 frames. | medium |
| — | `SlotsMinigame_Play_AnimationStep_NoOp` | `SlotsMinigame_Play_Clefairy_NoOp` | Shared no-op step used by every Clefairy state table. | high |

State-table arrays:

| Current | Proposed |
|---|---|
| `Unk_ov101_021D8E80` | `sSlotsMinigame_Play_ClefairyState0` |
| `Unk_ov101_021D910C` | `sSlotsMinigame_Play_ClefairyState1` |
| `Unk_ov101_021D9064` | `sSlotsMinigame_Play_ClefairyState2` |
| `Unk_ov101_021D8E58` | `sSlotsMinigame_Play_ClefairyState3` |
| `Unk_ov101_021D8E88` | `sSlotsMinigame_Play_ClefairyState4` |
| `Unk_ov101_021D8E78` | `sSlotsMinigame_Play_ClefairyState5` |
| `Unk_ov101_021D8E70` | `sSlotsMinigame_Play_ClefairyState6` |
| `Unk_ov101_021D8E60` | `sSlotsMinigame_Play_ClefairyState7` |
| `Unk_ov101_021D8ED8` | `sSlotsMinigame_Play_ClefairyState8` |
| `Unk_ov101_021D9330` | `sSlotsMinigame_Play_ClefairyStateTable` |

The names for states 4–8 are intentionally descriptive of the animation ID
rather than a guessed story action. A human with access to the animation
resources should confirm whether state 4 is a walk, a bounce, or another idle
variant.

### 4.7 Curtain

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D6E28` | `SlotsMinigame_Play_Curtain_Init` | Init slot; stores `overlayState` and loads graphics. | high |
| `ov101_021D6E3C` | `SlotsMinigame_Play_Curtain_Exit` | Exit slot; frees resources and deletes both curtain sprites. | high |
| `ov101_021D6EC8` | `SlotsMinigame_Play_Curtain_Tick` | Tick slot; runs the 11-state curtain open/close sequence. | high |
| `ov101_021D7224` | `SlotsMinigame_Play_Curtain_DummyRender` | Render slot; empty body. | high role |
| `ov101_021D6E78` | `SlotsMinigame_Play_Curtain_MoveSprite` | Moves the manager and mirrors the sprite position for left/right curtains. | high |
| `ov101_021D6D10` | `SlotsMinigame_Play_Curtain_OnVBlank` | One-shot VBlank callback; requests char/palette, sets `vblankStage = 1`. | high |
| `ov101_021D6D3C` | `SlotsMinigame_Play_Curtain_AfterVBlank` | One-shot after-VBlank callback; frees palette, sets `vblankStage = 2`. | high |
| `ov101_021D6D68` | `SlotsMinigame_Play_Curtain_LoadGraphics` | Loads NARC members 56–59 and schedules VBlank tasks. | high |

Parameters for `ov101_021D6E78`:

- `param0` → `animationManager`
- `param1` → `anchorX`
- `param2` → `anchorY`
- `param3` → `deltaX`
- `param4` → `deltaY`
- `param5` → `sprite`
- `param6` → `mirror` (0 = left curtain, 1 = right curtain)

### 4.8 Left indicator

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D7260` | `SlotsMinigame_Play_LeftIndicator_Init` | Init slot; creates the left indicator sprite. | high |
| `ov101_021D72AC` | `SlotsMinigame_Play_LeftIndicator_Exit` | Exit slot; deletes the sprite. | high |
| `ov101_021D72B8` | `SlotsMinigame_Play_LeftIndicator_Tick` | Tick slot; hides the sprite when `animationManager.hideDisplays == 1`. | high |

Parameters: `param0` → `animationManager`, `param1` → `context`.

### 4.9 Win text effect

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D7304` | `SlotsMinigame_Play_WinTextEffect_Init` | Init slot; creates the affine win-text sprite. | high |
| `ov101_021D7394` | `SlotsMinigame_Play_WinTextEffect_Exit` | Exit slot; deletes the sprite. | high |
| `ov101_021D73A0` | `SlotsMinigame_Play_WinTextEffect_Tick` | Tick slot; counts 45 frames and finishes the manager. | high |

Parameters: `param0` → `animationManager`, `param1` → `context`.

### 4.10 Right indicator

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `SlotsMinigame_Play_RightIndicatorAnimation_Init` | `SlotsMinigame_Play_RightIndicator_Init` | Init slot; creates the right indicator sprite. | high |
| `ov101_021D7438` | `SlotsMinigame_Play_RightIndicator_Exit` | Exit slot; deletes the sprite. | high |
| `ov101_021D7444` | `SlotsMinigame_Play_RightIndicator_Tick` | Tick slot; hides the sprite when `hideDisplays == 1`. | high |

Parameters: `animationManager` is already named; `param1` → `context`.

### 4.11 Bonus text effect

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D74A0` | `SlotsMinigame_Play_BonusTextEffect_Init` | Init slot; creates the affine bonus-text sprite. | high |
| `ov101_021D7530` | `SlotsMinigame_Play_BonusTextEffect_Exit` | Exit slot; deletes the sprite. | high |
| `ov101_021D753C` | `SlotsMinigame_Play_BonusTextEffect_Tick` | Tick slot; counts 45 frames and finishes the manager. | high |

Parameters: `param0` → `animationManager`, `param1` → `context`.

### 4.12 Remaining-spins counter

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D7588` | `SlotsMinigame_Play_RemainingSpinsCounter_Init` | Init slot; creates two digit sprites. | high |
| `ov101_021D75F0` | `SlotsMinigame_Play_RemainingSpinsCounter_Exit` | Exit slot; deletes both sprites. | high |
| `ov101_021D7604` | `SlotsMinigame_Play_RemainingSpinsCounter_Tick` | Tick slot; displays `remainingBonusSpins` as a two-digit number. | high |

Parameters: `param0` → `animationManager`, `param1` → `context`.

### 4.13 Bonus-payout counter

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D76EC` | `SlotsMinigame_Play_BonusPayoutCounter_Init` | Init slot; creates five digit sprites. | high |
| `ov101_021D7754` | `SlotsMinigame_Play_BonusPayoutCounter_Exit` | Exit slot; deletes all five sprites. | high |
| `ov101_021D776C` | `SlotsMinigame_Play_BonusPayoutCounter_Tick` | Tick slot; displays `bonusPayout` as a five-digit number. | high |

Parameters: `param0` → `animationManager`, `param1` → `context`.

### 4.14 Number display

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D7810` | `SlotsMinigame_Play_NumberDisplay_Init` | Init slot; selects `bonusPayoutCounter` (type 0) or `bonusPayout` (type 1), creates 1–5 digit sprites. | high |
| `ov101_021D7984` | `SlotsMinigame_Play_NumberDisplay_Exit` | Exit slot; deletes the created sprites. | high |
| `ov101_021D79A8` | `SlotsMinigame_Play_NumberDisplay_Tick` | Tick slot; counts 45 frames and finishes the manager. | high |

Parameters: `param0` → `animationManager`, `param1` → `context`.

### 4.15 Bonus-payout number (currently `WinLineAnimation*`)

This manager displays `bonusPayoutCounter` in one to three digits. It is not the
win-line animation; its only call site is
`SlotsMinigame_Play_InitBonusPayoutNumber` (`ov101_021D1A28.c:1040`).

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `SlotsMinigame_Play_WinLineAnimation_Init` | `SlotsMinigame_Play_BonusPayoutNumber_Init` | Init slot; reads `userInt` as the number, creates 1–3 digit sprites. | high |
| `SlotsMinigame_Play_WinLineAnimation_DeleteSprites` | `SlotsMinigame_Play_BonusPayoutNumber_Exit` | Exit slot; deletes the created digit sprites. | high |
| `SlotsMinigame_Play_WinLineAnimation_Free` | `SlotsMinigame_Play_BonusPayoutNumber_Tick` | Tick slot; counts 60 frames and finishes the manager. | high |

Parameters:

- `SlotsMinigame_Play_WinLineAnimation_Init`: `animationManager` already named;
  `param1` → `context`.
- `..._DeleteSprites`: `animationManager` already named; `param1` → `context`.
- `..._Free`: `animationManager` already named; `param1` → `context`.

### 4.16 Win-line animation (currently `RenderFunctions`)

This is the real win-line animation. It creates three sprites on the winning
payline, lowers them, blinks them three times, then frees the resources.

| Current | Proposed | Role / evidence | Confidence |
|---|---|---|---|
| `ov101_021D7B34` | `SlotsMinigame_Play_WinLineAnimation_Init` | Init slot; reads `winningSymbol` and the first set bit of `winningLines`, then starts the VBlank resource load. | high |
| `SlotsMinigame_Play_RenderFunction_FreeSprite` | `SlotsMinigame_Play_WinLineAnimation_Exit` | Exit slot; deletes up to three sprites and frees resource IDs 10/8/10/10 if the animation did not finish. | high |
| `ov101_021D7BB4` | `SlotsMinigame_Play_WinLineAnimation_Tick` | Tick slot; runs the six-state create/lower/wait/blink/finish sequence. | high |
| `SlotsMinigame_Play_State` | `SlotsMinigame_Play_WinLineAnimationState` | Context struct for the win-line animation; avoids confusion with `Overlay101State` and `SlotsMinigame_Play_TaskArgs`. | medium-high |

Parameters:

- `ov101_021D7B34`: `param0` → `animationManager`, `param1` → `playState`.
- `SlotsMinigame_Play_RenderFunction_FreeSprite`: `animationManager` already
  named; `playStatePointer` → `playState`.
- `ov101_021D7BB4`: `param0` → `animationManager`, `param1` → `playState`.
- `SlotsMinigame_Play_OnVBlankTaskCallback`: `task` already named; `param1` →
  `playState`.
- `SlotsMinigame_Play_AfterVBlankTaskCallback`: `task` already named; `param1` →
  `playState`.
- `SlotsMinigame_Play_InitVBlankCallbacks`: `param0` → `playState`.

---

## 5. Local structs and members

### 5.1 `UnkStruct_ov101_021D5A64` → `SlotsMinigame_Play_ReelSymbol`

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `unk_00` | `reelSymbol` | `SlotsMinigame_ReelSymbolContext` copied from the manager user data. | high |
| `unk_0C` | `sprite` | Passed to `SlotsMinigame_DeleteSprite` and sprite setters. | high |

### 5.2 `UnkStruct_ov101_021D5B9C` → `SlotsMinigame_Play_CoinCounterDigit`

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `unk_00` | `overlayState` | Back-pointer used for `coins` and the sprite resource manager. | high |
| `unk_04` | `digitDivisor` | `userInt` = 1, 10, 100, …; used as `(coins % digitModulus) / digitDivisor`. | high |
| `unk_08` | `digitModulus` | Set to `digitDivisor * 10`; used in the same expression. | high |
| `unk_0C` | `sprite` | Digit sprite. | high |

### 5.3 `UnkStruct_ov101_021D5CD4` → `SlotsMinigame_Play_PayoutCounterDigit`

Same layout and meaning as the coin-counter digit.

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `unk_00` | `overlayState` | Back-pointer used for `currentPayout`. | high |
| `unk_04` | `digitDivisor` | `userInt` place value. | high |
| `unk_08` | `digitModulus` | `digitDivisor * 10`. | high |
| `unk_0C` | `sprite` | Digit sprite. | high |

### 5.4 `UnkStruct_ov101_021D65F4` → `SlotsMinigame_Play_LeverContext`

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `unk_00` | `state` | Switch selector in `ov101_021D64FC` (0–3). | high |
| `unk_04` | `done` | Set to 1 when the 15-frame wait completes. | high |
| `unk_08` | `frameCounter` | Counts the 15-frame wait. | high |
| `unk_0C` | `vblankStage` | 1 after the on-VBlank request, 2 after the palette free. | high |
| `unk_10` | `overlayState` | Back-pointer for the sprite resource manager. | high |
| `unk_14` | `sprite` | Lever sprite. | high |

### 5.5 `UnkStruct_ov101_021D66D0` → `SlotsMinigame_Play_ClefairyContext`

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `unk_00` | `unused` | Never read or written. | high |
| `unk_04` | `state` | `SlotsMinigame_ClefairyState`; indexes `Unk_ov101_021D9330`. | high |
| `unk_08` | `step` | Step index inside the selected state table. | high |
| `unk_0C` | `done` | Set when the current state finishes; returned by `IsClefairyDone`. | high |
| `unk_10` | `vblankStage` | 1 after the on-VBlank request, 2 after the palette free. | high |
| `unk_14` | `frameCounter` | Per-state animation frame counter. | high |
| `unk_18` | `variant` | `SlotsMinigame_ClefairyVariant`; indexes `Unk_ov101_021D93A4`. | high |
| `unk_1C` | `unusedPointer` | Never read or written. | high |
| `unk_20` | `overlayState` | Back-pointer for the sprite resource manager. | high |
| `unk_24` | `sprite` | Clefairy sprite. | high |

### 5.6 `UnkStruct_ov101_021D6D10` → `SlotsMinigame_Play_CurtainContext`

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `unk_00` | `state` | Curtain state 0–10. | high |
| `unk_04` | `done` | Set when the final state completes; returned by `IsCurtainDone`. | high |
| `unk_08` | `frameCounter` | Per-phase frame counter. | high |
| `unk_0C` | `loopCount` | Counts the repeated left/right curtain swings. | high |
| `unk_10` | `vblankStage` | 1 after the on-VBlank request, 2 after the palette free. | high |
| `unk_14` | `unusedPosition` | Never read or written. | high |
| `unk_20` | `unusedPosition2` | Never read or written. | high |
| `unk_2C` | `overlayState` | Back-pointer for the sprite resource manager. | high |
| `unk_30` | `leftCurtainSprite` | First curtain sprite. | high |
| `unk_3C` | `rightCurtainSprite` | Second curtain sprite, flipped with `Sprite_SetFlipMode(..., 1)`. | high |

### 5.7 Indicator and text-effect structs

| Current struct | Proposed struct | Current member | Proposed member | Evidence |
|---|---|---|---|---|
| `SlotsMinigame_Play_LeftIndicatorSprite` | keep | `overlayState`, `minigameSprite` | `overlayState`, `sprite` | The sprite is the only sprite in the context; `minigameSprite` is redundant. |
| `SlotsMinigame_Play_RightIndicatorSprite` | keep | `overlayState`, `minigameSprite` | `overlayState`, `sprite` | Same. |
| `SlotsMinigame_Play_WinTextEffectSprite` | keep | `unk_00` | `frameCounter` | Counts to 45 in `ov101_021D73A0`. |
| `SlotsMinigame_Play_WinTextEffectSprite` | keep | `minigameSprite` | `sprite` | Only sprite in the context. |
| `SlotsMinigame_Play_BonusTextEffectSprite` | keep | `unk_00` | `frameCounter` | Counts to 45 in `ov101_021D753C`. |
| `SlotsMinigame_Play_BonusTextEffectSprite` | keep | `minigameSprite` | `sprite` | Only sprite in the context. |
| `SlotsMinigame_Play_RemainingSpinsCounter` | keep | `spriteArray` | `digitSprites` | Two digit sprites. |
| `SlotsMinigame_Play_BonusPayoutCounter` | keep | `spriteArray` | `digitSprites` | Five digit sprites. |

### 5.8 `UnkStruct_ov101_021D7984` → `SlotsMinigame_Play_NumberDisplayContext`

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `unk_00` | `displayType` | `SlotsMinigame_NumberDisplayType`; selects `bonusPayoutCounter` or `bonusPayout`. | high |
| `unk_04` | `value` | Clamped copy of the selected payout field. | high |
| `unk_08` | `digitCount` | Number of digits to create (1–5). | high |
| `unk_0C` | `frameCounter` | Counts to 45 before finishing. | high |
| `unk_10` | `spriteCount` | Number of sprites actually created. | high |
| `unk_14` | `overlayState` | Back-pointer for the sprite resource manager. | high |
| `unk_18` | `digitSprites` | Up to five digit sprites. | high |

### 5.9 `UnkStruct_ov101_021D7A00` → `SlotsMinigame_Play_BonusPayoutNumberContext`

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `unk_00` | `frameCounter` | Counts to 60 in the tick callback. | high |
| `unk_04` | `digitCount` | Number of digit sprites created (1–3). | high |
| `unk_08` | `overlayState` | Back-pointer for the sprite resource manager. | high |
| `unk_0C` | `digitSprites` | Up to three digit sprites. | high |

### 5.10 `SlotsMinigame_WinSymbolPopupContext`

The struct is already named, but several members are misleading.

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `vblankFlag` | `vblankStage` | Values 1 and 2 mirror the `vblankStage` convention in the other contexts. | high |
| `moveFrame` | `rotationAngle` | Passed to `Sprite_SetAffineZRotation` and updated by the shake table. | high |
| `unused` | `shakeStep` | Used as an index into the 8-entry shake tables in `ov101_021D61E0`; it is not unused. | high |
| `endPosition` | `unusedEndPosition` | Written in `ov101_021D6158` and `ov101_021D6288` but never read. Leave it alone or remove it in a separate cleanup. | medium |
| `frameCounter` | keep | Per-state frame counter. | high |
| `state`, `step`, `done`, `symbolVariant`, `startPosition`, `overlayState`, `sprite` | keep | Already descriptive. | high |

### 5.11 `SlotsMinigame_Play_State`

The struct is already named, but `SlotsMinigame_Play_State` is ambiguous with
the overall play state. Since it is the context for the win-line animation
manager, prefer `SlotsMinigame_Play_WinLineAnimationState`.

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `state` | `state` or `animationState` | State 0–5 in `ov101_021D7BB4`. | medium-high |
| `done`, `vblankStage`, `frameCounter`, `blinkCount`, `finished`, `winningSymbol`, `winningLine`, `overlayState` | keep | Already descriptive. | high |
| `spriteArray[3]` | `lineSprites` | Three sprites on the winning payline. | medium-high |

---

## 6. Related headers

### 6.1 `include/overlay101/struct_ov101_021D93D4.h`

Current:

```c
typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
} UnkStruct_ov101_021D93D4;
```

Proposed:

```c
typedef struct {
    u32 tileIndex;
    u32 paletteIndex;
    u32 cellIndex;
    u32 animationIndex;
} SlotsMinigame_SpriteResourceIndices;
```

Evidence: the four values are passed as the `memberIndex` argument to
`SlotsMinigame_SpriteResourceManager_LoadTiles`, `LoadPalettes`, `LoadCells`,
and `LoadAnimations` (`ov101_021D59AC.c:801-808` and `:1018-1025`). They are
NARC member indices, not runtime resource IDs. Confidence: **high**.

### 6.2 `include/overlay101/struct_ov101_021D13C8.h`

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `randOf6` | `inputSequenceVariant` | Set by `Overlay101State_SetNextRandOf6` to `LCRNG_Next() % 6`; indexes the six-entry `Unk_ov101_021D87A8` table containing a three-button sequence and three Clefairy states (`ov101_021D1A28.c:3082`, `:3514`, `:4713`). | medium-high |
| `unused_68` | leave | Only ever set to 0; no reads. | high |
| `reserved_38`, `reserved_3C`, `reserved_40`, `reserved_78` | leave | No reads or writes. | high |

A more specific alternative for `randOf6` is `clefairyInputSequenceVariant`,
because the table is used for the bonus Clefairy input check and reaction
animation. `inputSequenceVariant` is shorter and matches the existing
`inputSequence[3]` field.

### 6.3 `include/overlay101/ov101_021D1A28.h`

| Function | Current parameter | Proposed parameter | Evidence |
|---|---|---|---|
| `ov101_021D1A28` | `param0` | `overlayState` | The body operates on the overlay state. |
| `ov101_021D1A4C` | `param0` | `overlayState` | Same. |
| `ov101_021D1AAC` | `param0` | `overlayState` | Same. |
| `SlotsMinigame_GetReelSymbolAtOffset` | `param0`, `param1`, `param2` | `overlayState`, `reelIndex`, `offset` | The body uses `reelOffsets[reelIndex] + offset`. |
| `SlotsMinigame_GetVisibleReelSymbol` | `param0`, `param1`, `param2` | `overlayState`, `reelIndex`, `offset` | Forwards to `GetReelSymbolAtOffset` with an offset adjustment. |

### 6.4 Headers with no naming work needed

- `include/overlay101/struct_ov101_021D4764.h` — `Overlay101_AnimationManager`
  is already fully named.
- `include/overlay101/struct_ov101_021D8544.h` — `SlotsMinigame_Sprite` is
  already fully named.
- `include/overlay101/ov101_021D7E48.h` — the sprite-resource-manager API is
  already fully named and supplies the `memberIndex`, `id`, `vramType`, and
  `priority` vocabulary used above.

---

## 7. Static data tables

| Current | Proposed | Evidence | Confidence |
|---|---|---|---|
| `Unk_ov101_021D927C` | `sSlotsMinigame_Play_ReelSymbolAnimIndices` | Maps `SlotsMinigame_GetReelSymbolAtOffset` values 0–5 to sprite animation indices 0–5. | high |
| `Unk_ov101_021D937C` | `sSlotsMinigame_Play_CoinCounterDigitXOffsets` | Indexed by the coin digit value in `SlotsMinigame_Play_UpdateSprites`; currently all zero. | high |
| `Unk_ov101_021D9354` | `sSlotsMinigame_Play_PayoutCounterDigitXOffsets` | Indexed by the payout digit value in `ov101_021D5CE0`; currently all zero. | high |
| `Unk_ov101_021D93D4` | `sSlotsMinigame_Play_SymbolVariantResourceIndices` | Indexed by `SlotsMinigame_SymbolVariant`; five entries of `SlotsMinigame_SpriteResourceIndices`. | high |
| `Unk_ov101_021D93A4` | `sSlotsMinigame_Play_ClefairyVariantResourceIndices` | Indexed by `SlotsMinigame_ClefairyVariant`; three entries. | high |
| `Unk_ov101_021D9424` | `sSlotsMinigame_Play_WinLinePositions` | Indexed by `winningLine`; three positions per payline. | high |

State-table arrays and manager tables are listed in sections 3 and 4.

---

## 8. Parameter naming conventions

Apply these names to every matching signature in the target `.c` and header.
Exceptions are listed in the subsystem tables.

| Signature shape | Current | Proposed |
|---|---|---|
| Exported `Init*Manager` / `Init*Counter` / `Init*Display` | `param0` | `overlayState` |
| `OverworldAnimManager` init/exit/tick/render callback | `param0` | `animationManager` |
| `OverworldAnimManager` callback context | `param1` | `context` (or the specific context type) |
| `SysTask` callback | `param0` | `task` |
| `SysTask` callback context | `param1` | `context` (or the specific context type) |
| State step function | `param0` | `context` |
| `SlotsMinigame_Play_InitVBlankCallbacks` | `param0` | `playState` |
| `SlotsMinigame_Play_SetWinSymbolPopupState` | `param1` | `state` |
| `SlotsMinigame_Play_SetWinSymbolPopupVisible` | `param1` | `hidden` (1 = hide, 0 = show) |
| `SlotsMinigame_Play_SetClefairyState` | `param1` | `state` |
| `SlotsMinigame_Play_InitWinSymbolPopupManager` | `param1` | `symbolVariant` |
| `SlotsMinigame_Play_InitClefairyManager` | `userInt` | `clefairyVariant` |
| `SlotsMinigame_Play_InitNumberDisplay` | `param1` | `displayType` |
| `SlotsMinigame_Play_InitBonusPayoutNumber` | `param1` | `value` |
| `SlotsMinigame_Play_WinSymbolPopup_CreateSprite` (`ov101_021D6410`) | `param1`, `param2` | `sprite`, `position` |
| `SlotsMinigame_Play_Curtain_MoveSprite` (`ov101_021D6E78`) | `param1`–`param6` | `anchorX`, `anchorY`, `deltaX`, `deltaY`, `sprite`, `mirror` |
| `SlotsMinigame_Play_WinLineAnimation_Init` (`ov101_021D7B34`) | `param1` | `playState` |
| `SlotsMinigame_Play_WinLineAnimation_Tick` (`ov101_021D7BB4`) | `param1` | `playState` |
| `SlotsMinigame_Play_RenderFunction_FreeSprite` | `playStatePointer` | `playState` |

`SlotsMinigame_Play_InitBonusPayoutNumber`'s `param1` is the value passed from
`bonusPayoutCounter`; `value` avoids implying that it is the `bonusPayout`
amount.

---

## 9. Logging recommendations

The existing `cno_debug.h` macros are compiled out unless
`DEBUG_SLOTS_MINIGAME` is defined. Any future logging should use the existing
`REC_LOG`/`RET_LOG` pattern rather than a new framework.

### 9.1 High-value event-triggered functions

These run once per round, bonus, win, resource load, or animation-manager
lifecycle. They are good places for `REC_LOG`/`RET_LOG`.

| Function / group | Trigger | Suggested data | Priority |
|---|---|---|---|
| `SlotsMinigame_Play_InitPayoutCounter` | Round start | `overlayState` | high |
| `SlotsMinigame_Play_InitWinSymbolPopupManager` | Win-symbol popup creation | `overlayState`, `symbolVariant` | high |
| `SlotsMinigame_Play_SetWinSymbolPopupState` | Popup state transition | `winSymbolPopupManager`, `state` | high |
| `SlotsMinigame_Play_SetWinSymbolPopupVisible` | Show/hide event | `winSymbolPopupManager`, `hidden` | high |
| `SlotsMinigame_Play_InitLeverManager` | Lever creation | `overlayState` | high |
| `SlotsMinigame_Play_InitClefairyManager` | Clefairy creation | `overlayState`, `clefairyVariant` | high |
| `SlotsMinigame_Play_SetClefairyState` | Clefairy animation transition | `clefairyManager`, `state` | high |
| `SlotsMinigame_Play_InitCurtainManager` | Curtain creation | `overlayState` | high |
| `SlotsMinigame_Play_InitLeftIndicatorManager` | Bonus display creation | `overlayState` | high |
| `SlotsMinigame_Play_InitRightIndicatorManager` | Bonus display creation | `overlayState` | high |
| `SlotsMinigame_Play_InitRemainingSpinsCounter` | Bonus display creation | `overlayState` | high |
| `SlotsMinigame_Play_InitBonusPayoutCounter` | Bonus display creation | `overlayState` | high |
| `SlotsMinigame_Play_InitWinTextEffect` | Win text creation | `overlayState` | high |
| `SlotsMinigame_Play_InitBonusTextEffect` | Bonus text creation | `overlayState` | high |
| `SlotsMinigame_Play_InitNumberDisplay` | Bonus number display creation | `overlayState`, `displayType` | high |
| `SlotsMinigame_Play_InitBonusPayoutNumber` | Per-bonus-spin number display | `overlayState`, `value` | high |
| `SlotsMinigame_Play_InitWinLineAnimationManager` | Win-line animation start | `overlayState` | high |
| `SlotsMinigame_Play_InitVBlankCallbacks` | Win-line resource load start | `playState`, `winningSymbol`, `winningLine` | high |

### 9.2 One-shot VBlank and resource helpers

These are event-driven even though they are scheduled on VBlank. They run once
per resource load, not every frame.

| Function | Trigger | Suggested data | Priority |
|---|---|---|---|
| `ov101_021D63BC` / `ov101_021D63E8` | Win-symbol resource load | `context`, `vblankStage` | high |
| `ov101_021D65A0` / `ov101_021D65CC` | Lever resource load | `context`, `vblankStage` | high |
| `ov101_021D667C` / `ov101_021D66A8` | Clefairy resource load | `context`, `vblankStage` | high |
| `ov101_021D6D10` / `ov101_021D6D3C` | Curtain resource load | `context`, `vblankStage` | high |
| `SlotsMinigame_Play_OnVBlankTaskCallback` / `AfterVBlankTaskCallback` | Win-line resource load | `playState`, `vblankStage` | high |
| `ov101_021D630C` / `ov101_021D63A4` | Win-symbol resource load/free | `context`, `symbolVariant` | high |
| `ov101_021D65F4` | Lever resource load | `context` | high |
| `ov101_021D66D0` | Clefairy resource load | `context`, `variant` | high |
| `ov101_021D6D68` | Curtain resource load | `context` | high |

### 9.3 Manager lifecycle callbacks

These run once per animation-manager lifetime and are useful for tracing
creation/destruction ordering.

| Function group | Suggested data | Priority |
|---|---|---|
| `ov101_021D5DD0` / `ov101_021D5DE8` | Win-symbol context | medium |
| `ov101_021D64BC` / `ov101_021D64D0` | Lever context | medium |
| `ov101_021D67BC` / `ov101_021D67DC` | Clefairy context | medium |
| `ov101_021D6E28` / `ov101_021D6E3C` | Curtain context | medium |
| `ov101_021D7260` / `ov101_021D72AC` | Left-indicator context | medium |
| `ov101_021D7304` / `ov101_021D7394` | Win-text context | medium |
| `ov101_021D7438` / `ov101_021D7444` | Right-indicator context | medium |
| `ov101_021D74A0` / `ov101_021D7530` | Bonus-text context | medium |
| `ov101_021D7588` / `ov101_021D75F0` | Remaining-spins context | medium |
| `ov101_021D76EC` / `ov101_021D7754` | Bonus-payout context | medium |
| `ov101_021D7810` / `ov101_021D7984` | Number-display context | medium |
| `SlotsMinigame_Play_WinLineAnimation_Init` / `..._Exit` | Win-line state | medium |

### 9.4 Do not log unconditionally

These run every frame or are polled every frame. Unconditional entry logging
would produce unusable output.

| Function / group | Why |
|---|---|
| `ov101_021D5A70`, `SlotsMinigame_Play_UpdateSprites`, `ov101_021D5CE0` | Per-frame digit/reel tick callbacks. |
| `ov101_021D5E04`, `ov101_021D6808`, `ov101_021D7BB4` | Per-frame state dispatchers/tick callbacks. |
| `ov101_021D64FC`, `ov101_021D6EC8` | Per-frame lever/curtain tick callbacks. |
| `ov101_021D72B8`, `ov101_021D7444` | Per-frame indicator draw-flag updates. |
| `ov101_021D7604`, `ov101_021D776C` | Per-frame counter display updates. |
| `SlotsMinigame_Play_IsWinSymbolPopupDone`, `IsClefairyDone`, `IsCurtainDone` | Polled every frame by `ov101_021D1A28.c`. Log the transition at the caller instead. |
| Win-symbol popup and Clefairy step functions (`..._Rise`, `..._Bounce`, etc.) | They run every frame until the state changes. If logging is needed, log only when `state`, `step`, or `done` changes. |
| No-op step/render functions | No useful event. |

---

## 10. Exclusions and uncertain names

These are deliberately not given gameplay names without more evidence:

- `SlotsMinigame_WinSymbolPopupContext.endPosition` — written but never read.
- `UnkStruct_ov101_021D66D0.unk_00` and `.unk_1C` — never accessed.
- `UnkStruct_ov101_021D6D10.unk_14` and `.unk_20` — never accessed.
- `Overlay101State.unused_68`, `reserved_38`, `reserved_3C`, `reserved_40`,
  and `reserved_78` — no reads or writes.
- Clefairy states 4–8 — named by animation ID (`BeginWalk`,
  `PlayAnimation5`, etc.) rather than story context. A human should confirm the
  animation resources before applying those names.
- `SlotsMinigame_Play_InitBonusPayoutCounter` vs
  `SlotsMinigame_Play_InitBonusPayoutNumber` — the first displays the payout
  amount, the second displays `bonusPayoutCounter`. The current names are
  confusing but were already applied. A later cleanup could rename them to
  `...BonusPayoutAmountDisplay` and `...BonusRoundCounterDisplay`, but that is a
  broader churn and is not proposed as a high-confidence change here.
- `SlotsMinigame_Play_State` — `SlotsMinigame_Play_WinLineAnimationState` is a
  clearer name, but it is a broader structural rename and should be reviewed
  separately.

---

## 11. Out-of-scope observations

These are behavioural or structural observations. They are **not** naming
changes and should not be fixed in a rename-only transform.

1. `Unk_ov101_021D913C` (remaining-spins counter table) uses
   `sizeof(UnkStruct_ov101_021D5B9C)` as its context size, while its callbacks
   use `SlotsMinigame_Play_RemainingSpinsCounter`. The two structs may not have
   the same size; this is a potential buffer-size bug. Do not fix it as part of
   naming.
2. `ov101_021D6D3C` contains `if (v0->unk_10 = 1)`, an assignment in a
   condition. It always evaluates true and overwrites `vblankStage`. This is a
   likely bug and should be handled separately.
3. `ov101_021D5D54` declares `UnkStruct_ov101_021D5B9C *v0` even though the
   table's context is `UnkStruct_ov101_021D5CD4`. The body is empty, so it is
   harmless today, but it is a copy-paste inconsistency.
4. `SlotsMinigame_Play_SetWinSymbolPopupVisible` uses `1` to hide and `0` to
   show. The proposed parameter name `hidden` makes the inversion explicit; do
   not change the call sites as part of naming.
5. `SlotsMinigame_Play_WinLineAnimationFunctions` and
   `SlotsMinigame_Play_RenderFunctions` are swapped relative to their actual
   roles. The proposed table names correct this, but the function bodies and
   call sites must not change.
6. `SlotsMinigame_Play_Nooop` contains a typo. A rename to `_DummyRender` fixes
   the role and the spelling; if the typo must be preserved for symbol
   stability, document it.
7. `SlotsMinigame_Play_RightIndicatorAnimation_Init` is the only callback in the
   right-indicator table with the `Animation` infix. The proposed
   `SlotsMinigame_Play_RightIndicator_Init` makes the table consistent.
8. `Unk_ov101_021D927C` has six entries while `SlotsMinigame_ReelSymbol` has
   seven values. The reel strips only use 0–5, so the six-entry table is not
   currently out of bounds. The proposed name `...ReelSymbolAnimIndices` should
   not imply that entry 6 exists.
9. `symbols.json` currently contains an entry named
   `SlotsMinigame_Play_InitVBlackCallbacks` (with an extra `l`), while the source
   uses `SlotsMinigame_Play_InitVBlankCallbacks`. This is a metadata typo and is
   outside this analysis.

---

## 12. Recommended next steps

1. Review the high-confidence table and callback names first; they are the
   lowest-risk, highest-value batch.
2. Review the local struct/member names next; they make the callback bodies
   readable without changing control flow.
3. Apply the related-header names (`struct_ov101_021D93D4.h`,
   `Overlay101State.randOf6`, and `ov101_021D1A28.h` parameters) as a separate
   small batch.
4. Handle the Clefairy states 4–8 and the
   `BonusPayoutCounter`/`BonusPayoutNumber` naming only after a human confirms
   the animation resources.
5. Add logging in a separate change, restricted to the high-value event
   functions in section 9.1 and the one-shot VBlank/resource helpers in
   section 9.2. Do not add entry logging to tick/render callbacks or to the
   `Is*Done` queries.
