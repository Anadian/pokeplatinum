# Analysis Plan: Skill Stops, Target Symbols, and Reel-Symbol Logging

## 1. Objective

Build on `ai-tmp/20-analysis-assessment.md` and answer four questions about the
slots-minigame play logic:

1. What does "SkillStop" mean in this code?
2. What does "selecting a target symbol" mean?
3. How much of the outcome is skill-based versus LCRNG-driven?
4. How can logging be used to isolate each reel symbol so a human can give it a
   descriptive name based on its in-game function and appearance?

This is a non-destructive analysis. It does not change source, headers, build
files, or Git state.

## 2. Scope

### Primary files

- `src/overlay101/ov101_021D1A28.c`
- `src/overlay101/ov101_021D59AC.c`
- `src/overlay101/ov101_021D94D8.c`
- `include/overlay101/struct_ov101_021D13C8.h`
- `include/overlay101/struct_ov101_021D2D88.h`
- `include/enums.h`
- `include/cno_debug.h`

### Context

- `ai-tmp/20-analysis-assessment.md`
- `ai-tmp/11-naming-assessment.md`
- `rules.md`
- `AGENTS.md`

### Out of scope

- Implementing the logging patch.
- Renaming any symbol.
- Changing gameplay behaviour.
- Extracting or modifying binary/media assets.
- Publishing anything to GitHub.

## 3. Method

1. Trace the normal-spin state machine from `StartSpin` through
   `SkillStopInput`, reel-task `Stop`, `Bounce`, and `Done`.
2. Trace the three-coin and bonus variants of the same flow.
3. Follow `symbolSelectionFlags` from LCRNG selection to
   `GetSymbolFromFlags`, target search, reel placement, and payline evaluation.
4. Compare `skillStopActive`, `hasWin`, `buttonStates`, and the input-sequence
   checks to separate RNG decisions from player decisions.
5. Read the reel strips, payout tables, and sprite animation-index mapping.
6. Design a low-volume diagnostic logging scheme that identifies each symbol
   ID, its reel/row position, and its sprite animation.
7. Record confidence levels and any corrections to the previous assessment.

## 4. Expected Output

`ai-tmp/22-skillstop-assessment.md` will contain:

- A definition of the skill-stop mechanic.
- A precise explanation of target-symbol selection.
- A mode-by-mode comparison of RNG and skill influence.
- A concrete logging plan with insertion points, log formats, and a procedure
  for naming each reel symbol.
- Verification that no existing file was modified.

## 5. Non-Destructive Guarantees

- Only new files under `ai-tmp/` will be created.
- No existing `ai-tmp` report will be overwritten.
- No `git` state-changing command will be run.
- No source or header file will be edited.
- No `make check` will be run because no source is being changed.
