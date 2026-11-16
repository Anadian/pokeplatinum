# Logging assessment 15 — Slots Minigame play-mode animation layer

## Summary

Added `REC_LOG`/`RET_LOG` calls to 59 functions in
`src/overlay101/ov101_021D59AC.c`, producing 118 log entries. The file is
listed in `symbols.json`; no header, build file, `symbols.json`, or unrelated
source file was modified.

The additions expand `ai-tmp/11-naming-assessment.md` section 9 by including
the 9.3 manager-lifecycle callbacks in addition to the recommended 9.1
event-triggered functions and 9.2 one-shot VBlank/resource helpers. All
selected functions are event-triggered, one-shot, or manager-lifecycle
callbacks rather than per-frame callbacks.

## Added coverage

| Group | Functions | Entries |
| --- | ---: | ---: |
| 9.1 Event-triggered functions | 18 | 36 |
| 9.2 One-shot VBlank/resource helpers | 15 | 30 |
| 9.3 Manager lifecycle callbacks | 26 | 52 |
| **Total** | **59** | **118** |

Every selected function received one `REC_LOG` at entry and one `RET_LOG`
before its return or before its closing brace when it has no explicit return.

### 9.1 Event-triggered functions

`InitPayoutCounter`, `InitWinSymbolPopupManager`,
`SetWinSymbolPopupState`, `SetWinSymbolPopupVisible`, `InitLeverManager`,
`InitClefairyManager`, `SetClefairyState`, `InitCurtainManager`,
`InitLeftIndicatorManager`, `InitRightIndicatorManager`,
`InitRemainingSpinsCounter`, `InitBonusPayoutCounter`, `InitWinTextEffect`,
`InitBonusTextEffect`, `InitNumberDisplay`, `InitBonusPayoutNumber`,
`InitWinLineAnimationManager`, and `InitVBlankCallbacks`.

### 9.2 One-shot VBlank/resource helpers

Win-symbol popup, lever, Clefairy, and curtain `OnVBlank` / `AfterVBlank`
callbacks; the shared `OnVBlankTaskCallback` / `AfterVBlankTaskCallback`;
`WinSymbolPopup_LoadGraphics` / `FreeGraphics`; and the lever, Clefairy, and
curtain `LoadGraphics` helpers.

### 9.3 Manager lifecycle callbacks

`WinSymbolPopup`, `Lever`, `Clefairy`, `Curtain`, `LeftIndicator`,
`WinTextEffect`, `RightIndicator`, `BonusTextEffect`,
`RemainingSpinsCounter`, `BonusPayoutCounter`, `NumberDisplay`,
`BonusPayoutNumber`, and `WinLineAnimation` `Init` / `Exit` pairs.

The 9.3 table does not list `BonusPayoutNumber_Init` / `_Exit` separately.
They were included because they are non-per-frame manager-lifecycle callbacks;
`BonusPayoutNumber_Tick` was excluded as a per-frame callback.

Note: the 9.3 Right-indicator row lists `ov101_021D7438` /
`ov101_021D7444`, but the detailed function table in section 4.10 identifies
those as `RightIndicator_Exit` and `RightIndicator_Tick`; the actual init
function is `SlotsMinigame_Play_RightIndicatorAnimation_Init` (renamed to
`RightIndicator_Init`). The source names were used: `RightIndicator_Init` and
`RightIndicator_Exit` were logged, and `RightIndicator_Tick` was excluded as a
per-frame callback.

## Macro policy

- `REC_LOG1` for one-argument functions and `REC_LOG2` for functions with two
  or more arguments; the first two meaningful arguments are logged.
- `RET_LOG1(1)` for simple `int` initialisation callbacks that return `1`.
- `RET_LOG0()` for `void` functions and pointer-returning functions. Pointer
  values are not formatted through the `%u` macro arguments.
- Existing logging was left untouched and was not duplicated.

## Exclusions

Following section 9.4 and the plan:

- Per-frame tick callbacks, including reel, digit, lever, curtain, indicator,
  counter, and win-line tick functions.
- Per-frame state dispatchers and win-symbol/Clefairy step functions.
- No-op render/step functions.
- `IsWinSymbolPopupDone`, `IsClefairyDone`, and `IsCurtainDone`.
- `Curtain_MoveSprite`, which is called from the per-frame curtain tick.
- `CoinCounterDigit_Init` / `_Exit` and `PayoutCounterDigit_Init` / `_Exit`,
  to avoid noisy per-digit lifecycle logs. Their parent manager creation is
  logged by `InitCoinCounter` / `InitPayoutCounter`.
- `WinSymbolPopup_CreateSprite`, a helper called only from the excluded
  `WinSymbolPopup_CreateSpriteAndFinish` step. The surrounding manager
  lifecycle and resource-load events are logged.

Existing logging in the early reel-symbol and coin-counter functions was
preserved unchanged.

## Bookkeeping

`ai-tmp/logging.json` is a cumulative JSON array. It contains 118 entries, one
per added macro, with `file`, final `line`, `function`, `macro`, and the UTC
`added` timestamp `2026-11-16T00:54:49Z`.

Validation confirmed that every recorded line contains the named macro inside
the named function, every selected function has exactly one `REC_LOG` and one
`RET_LOG`, and no non-target function changed its log counts.

## Validation

- Dry-run preview and the applied source contain exactly 118 added lines and
  no deleted lines.
- Function-level comparison: 125 functions before and after; no functions
  added or removed; only the 59 selected functions gained logging.
- `clang-format` 19.1.7 with `/tmp/opencode/clang19style` produced no changes.
- `make check` compiled `src_overlay101_ov101_021D59AC.c` and linked the ROM
  successfully. Test results: 2 passed, 3 failed.
- The three failures are the expected logging-build checksum mismatches:
  116 shared sbins, `gts_application.sbin`, and `pokeplatinum.us.nds` (118
  `FAILED` lines total). No compiler errors were reported.

## Files written

- `src/overlay101/ov101_021D59AC.c` — 118 logging insertions.
- `ai-tmp/14-logging-plan.md` — scope and exclusions.
- `ai-tmp/apply_logging_14.py` — insertion and bookkeeping script.
- `ai-tmp/logging.json` — cumulative logging change log.
- `ai-tmp/preview_14/` — dry-run and formatting previews.
- `ai-tmp/15-logging-assessment.md` — this assessment.

No git state was modified.
