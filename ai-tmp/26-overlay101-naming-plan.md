# Plan 26 — overlay101 naming analysis from `observation.md`

## 1. Operation

- Operation: **Analyse** (strictly non-destructive).
- Goal: compare `observation.md` against the current overlay101 source and
  produce an assessment of improved symbol and enum names.
- Domain: `src/overlay101`, `include/overlay101`, `include/enums.h`, and the
  supporting observation/rule/contributor files listed below.
- Writes: new files under `ai-tmp` only. No source, header, `symbols.json`,
  `logging.json`, build, or Git-state changes.

## 2. Inputs

### Primary evidence

- `observation.md` — observed misnames and TSV-style enum tables.
- `src/overlay101/ov101_021D1A28.c` — play-state machine, symbol selection,
  payout flags, input sequences, animation-manager dispatch.
- `src/overlay101/ov101_021D59AC.c` — ball popup, lever effect, Clefairy
  animation, curtain/rally animation, resource tables.
- `src/overlay101/ov101_021D94D8.c` — static slots data tables.
- `include/enums.h` — current `SlotsMinigame_*` enums.

### Context evidence

- `include/overlay101/struct_ov101_021D13C8.h`
- `include/overlay101/struct_ov101_021D4764.h`
- `include/overlay101/struct_ov101_021D95C8.h`
- `include/overlay101/struct_ov101_021D9784.h`
- `include/overlay101/struct_ov101_021D9934.h`
- `include/overlay101/ov101_021D59AC.h`
- `include/overlay101/const_ov101_021D9784.h`
- `include/overlay101/const_ov101_021D9934.h`
- `src/overlay101/ov101_021D0D80.c`
- `CONTRIBUTING.md`
- `symbols.json`
- Prior `ai-tmp` reports, especially `20-analysis-assessment.md` and
  `25-transform-assessment.md`.

## 3. Questions to answer

1. Which names in `observation.md` correspond to existing symbols?
2. Which observations are exact renames, and which are behavioural labels or
   partial mappings?
3. Which existing enums need member renames, and which observations imply new
   enums that do not exist yet?
4. What can safely be applied in a future rename-only Transform, and what
   should be deferred because it would require structural or semantic changes?
5. Where do the observations conflict with the code or with prior naming work?

## 4. Method

1. Inventory the overlay101 source and header files.
2. Read every enum declaration in `include/enums.h` used by overlay101.
3. Map each `observation.md` table row to:
   - the current enum type and member,
   - the data table that stores it,
   - the code that consumes it.
4. Follow the 64-entry `sSlotsMinigame_PlayStateFuncs` table to identify the
   play-state indices named in `SymbolDebugState` and `ClefairyPlayState`.
5. Read the symbol-flag selection code and the flag-to-symbol/ball helpers.
6. Read the popup, lever, Clefairy, and curtain animation managers.
7. Check the input-sequence table against the `BonusDebugInputVariant` table.
8. Classify every proposal as high, medium, or low confidence.
9. Record conflicts, risks, and a suggested subset for a future Transform.
10. Verify that only new `ai-tmp` files were created and that tracked files are
    untouched.

## 5. Confidence criteria

| Confidence | Meaning |
|---|---|
| High | Directly supported by enum values, table order, call sites, or function bodies. The rename is mechanical and unlikely to change meaning. |
| Medium | Supported by code plus the observation, but one interpretation step remains (for example a behavioural label rather than an explicit enum). |
| Low | Plausible but partial, inferred, or structurally invasive. Should be reviewed by a human before implementation. |

## 6. Deliverables

- `ai-tmp/26-overlay101-naming-plan.md` — this plan.
- `ai-tmp/27-overlay101-naming-assessment.md` — mapping tables, proposed names,
  confidence levels, risks, and a prioritised subset for a future Transform.

## 7. Out of scope

- Editing source, headers, `symbols.json`, or `logging.json`.
- Adding or changing logging.
- Merging duplicate enums or structs.
- Fixing gameplay bugs or reinterpreting probabilities.
- Renaming file names or include paths.
- Any Git operation that changes state.
- Any GitHub posting, issue, PR, discussion, or comment.

## 8. Verification

- `git status --short` is clean on branch `slots-minigame` before this
  invocation.
- No tracked file is modified.
- Only the two new files above are created under `ai-tmp`.
- `make check` is not run because no source or build input is changed.
