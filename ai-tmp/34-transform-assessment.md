# Overlay 101 transform assessment

- Timestamp: 2026-11-20T17:40:00Z
- Operation: Transform (destructive)
- Domain: `src`, `include`, `symbols.json`, `ai-tmp/FAQ.md`, `ai-tmp/docs.md`.
- Git state: no commits, resets, or checkouts were performed. The pre-existing
  changes remain uncommitted.

## Applied changes

- Renamed pointing-round-specific `bonus` identifiers to `pointingRound`.
- Renamed clapping-round-specific `ThreeCoin` identifiers to `clappingRound`,
  using exact mappings to avoid duplicated `Round` suffixes.
- Renamed `ReelStopPattern` and its values to `PointingRoundSymbolTier`.
- Renamed `hasWon` to `fullReelTargetSearch`.
- Renamed `winChanceThreshold` to `continueChance`.
- Renamed `bonusChanceFailed` to `continueCheckFailed`.
- Renamed `bonusMissFlag` to `backupContinueCheck`.
- Renamed `bonusWinFlag` to `pointingRoundWinCheck`, retaining numeric values
  `0/1/2/3`; no new enum was added.
- Renamed `SlotsMinigameDTO.bestBonusStreak` to
  `bestPointingRoundStreak` because it stores the pointing-round streak.
- Standardized probability arrays to `<CONDITION>Chance` and real-time check
  state to `<CONDITION>Check` where the prompt required it.

## Correction during documentation

The earlier transform mapped `WaitForClefairyBonusSpin` to
`WaitForClappingRoundEntry`. Source tracing showed that state 15 returns to
state 3 (`StartSpin`), the normal-round free replay path; it does not enter the
clapping round. The final name is therefore
`WaitForNormalRoundReplaySpin`. Two corresponding `symbols.json` entries were
appended.

## Verification

- `symbols.json` parses as valid JSON.
- `symbols.json` now contains 2088 entries.
- `git diff --check` reports no whitespace errors.
- No old `WaitForClappingRoundEntry` identifier remains in `src` or `include`.
- `make check` passes all five checks with `Fail: 0`.

## Documentation

- `ai-tmp/FAQ.md` contains the paired Q&As from assessments 31, 32, and 33.
- `ai-tmp/docs.md` contains the vertical `Reels Table` and the recursive
  `SlotsMingame Control Flow` section.
