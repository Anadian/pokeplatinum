# Logging plan 14 — Slots Minigame play-mode animation layer

## Operation and domain

- Operation: `Logging`.
- Goal: add `REC_LOG`/`RET_LOG` calls to functions that are not called every
  frame, expanding the recommendations in
  `ai-tmp/11-naming-assessment.md` section 9.
- Writable source file: `src/overlay101/ov101_021D59AC.c`, which is mentioned in
  `symbols.json`.
- Bookkeeping: `ai-tmp/logging.json`, plus this plan and the assessment file.
- No headers, build files, or unrelated source files will be written.

## Included functions

The following functions are event-triggered, one-shot, or manager-lifecycle
callbacks. They do not run unconditionally every frame.

### 9.1 High-value event-triggered functions

- `SlotsMinigame_Play_InitPayoutCounter`
- `SlotsMinigame_Play_InitWinSymbolPopupManager`
- `SlotsMinigame_Play_SetWinSymbolPopupState`
- `SlotsMinigame_Play_SetWinSymbolPopupVisible`
- `SlotsMinigame_Play_InitLeverManager`
- `SlotsMinigame_Play_InitClefairyManager`
- `SlotsMinigame_Play_SetClefairyState`
- `SlotsMinigame_Play_InitCurtainManager`
- `SlotsMinigame_Play_InitLeftIndicatorManager`
- `SlotsMinigame_Play_InitRightIndicatorManager`
- `SlotsMinigame_Play_InitRemainingSpinsCounter`
- `SlotsMinigame_Play_InitBonusPayoutCounter`
- `SlotsMinigame_Play_InitWinTextEffect`
- `SlotsMinigame_Play_InitBonusTextEffect`
- `SlotsMinigame_Play_InitNumberDisplay`
- `SlotsMinigame_Play_InitBonusPayoutNumber`
- `SlotsMinigame_Play_InitWinLineAnimationManager`
- `SlotsMinigame_Play_InitVBlankCallbacks`

`SlotsMinigame_Play_InitReelSymbolAnimationManagers` and
`SlotsMinigame_Play_InitCoinCounter` already log and are left unchanged.

### 9.2 One-shot VBlank and resource helpers

- `SlotsMinigame_Play_WinSymbolPopup_OnVBlank`
- `SlotsMinigame_Play_WinSymbolPopup_AfterVBlank`
- `SlotsMinigame_Play_Lever_OnVBlank`
- `SlotsMinigame_Play_Lever_AfterVBlank`
- `SlotsMinigame_Play_Clefairy_OnVBlank`
- `SlotsMinigame_Play_Clefairy_AfterVBlank`
- `SlotsMinigame_Play_Curtain_OnVBlank`
- `SlotsMinigame_Play_Curtain_AfterVBlank`
- `SlotsMinigame_Play_OnVBlankTaskCallback`
- `SlotsMinigame_Play_AfterVBlankTaskCallback`
- `SlotsMinigame_Play_WinSymbolPopup_LoadGraphics`
- `SlotsMinigame_Play_WinSymbolPopup_FreeGraphics`
- `SlotsMinigame_Play_Lever_LoadGraphics`
- `SlotsMinigame_Play_Clefairy_LoadGraphics`
- `SlotsMinigame_Play_Curtain_LoadGraphics`

### 9.3 Manager lifecycle callbacks

- `SlotsMinigame_Play_WinSymbolPopup_Init` / `_Exit`
- `SlotsMinigame_Play_Lever_Init` / `_Exit`
- `SlotsMinigame_Play_Clefairy_Init` / `_Exit`
- `SlotsMinigame_Play_Curtain_Init` / `_Exit`
- `SlotsMinigame_Play_LeftIndicator_Init` / `_Exit`
- `SlotsMinigame_Play_WinTextEffect_Init` / `_Exit`
- `SlotsMinigame_Play_RightIndicator_Init` / `_Exit`
- `SlotsMinigame_Play_BonusTextEffect_Init` / `_Exit`
- `SlotsMinigame_Play_RemainingSpinsCounter_Init` / `_Exit`
- `SlotsMinigame_Play_BonusPayoutCounter_Init` / `_Exit`
- `SlotsMinigame_Play_NumberDisplay_Init` / `_Exit`
- `SlotsMinigame_Play_BonusPayoutNumber_Init` / `_Exit`
- `SlotsMinigame_Play_WinLineAnimation_Init` / `_Exit`

## Excluded functions

Per `ai-tmp/11-naming-assessment.md` section 9.4:

- Per-frame tick callbacks, including reel, digit, lever, curtain, indicator,
  counter, and win-line tick functions.
- Per-frame state dispatchers and win-symbol/Clefairy step functions.
- No-op render/step functions.
- `IsWinSymbolPopupDone`, `IsClefairyDone`, and `IsCurtainDone`.
- `Curtain_MoveSprite`, which is called from the per-frame curtain tick.

Also excluded to avoid noisy per-digit lifecycle logs:

- `CoinCounterDigit_Init` / `_Exit` and `PayoutCounterDigit_Init` / `_Exit`.
  Their parent manager creation is logged by `InitCoinCounter` /
  `InitPayoutCounter`.

## Macro policy

- `REC_LOG0()` for zero-argument functions.
- `REC_LOG1(arg)` for one-argument functions.
- `REC_LOG2(arg0, arg1)` for functions with two or more arguments; the first
  two meaningful arguments are logged.
- `RET_LOG1(value)` for simple integer return values.
- `RET_LOG0()` for void functions and pointer-returning functions.
- Insert one `RET_LOG` before every return statement. For functions with no
  return statement, insert `RET_LOG0()` before the closing brace.
- Do not restructure control flow, cache return values, or remove existing
  logging.

## Bookkeeping

`ai-tmp/logging.json` will be a cumulative JSON array. Each added macro gets one
entry with `file`, `line`, `function`, `macro`, and an `added` UTC timestamp.
Line numbers are recorded from the final file after all insertions.
