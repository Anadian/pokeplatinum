# Naming plan — `src/overlay101/ov101_021D59AC.c`

This invocation is analysis-only. It follows `analyse.md`: no existing source,
header, build, or `symbols.json` file is modified. The only writes are new files
under `ai-tmp/`.

## 1. Domain

### Primary files

- `src/overlay101/ov101_021D59AC.c` — Slots Minigame animation managers,
  state machines, sprite resources, and display helpers.
- `include/overlay101/ov101_021D59AC.h` — exported Slots Minigame animation
  manager API.

### Directly related headers

- `include/overlay101/struct_ov101_021D93D4.h` — NARC member-index set used by
  the win-symbol and Clefairy resource loaders.
- `include/overlay101/struct_ov101_021D13C8.h` — `Overlay101State`, which owns
  the animation managers and the random input-sequence variant.
- `include/overlay101/struct_ov101_021D4764.h` — `Overlay101_AnimationManager`;
  already named and used as the public manager list.
- `include/overlay101/struct_ov101_021D8544.h` — `SlotsMinigame_Sprite`;
  already named.
- `include/overlay101/ov101_021D1A28.h` — directly included API; only parameter
  names are in scope here.
- `include/overlay101/ov101_021D7E48.h` — sprite-resource-manager API used by
  the target file; already named and used as naming evidence.

### Evidence-only files

- `src/overlay101/ov101_021D1A28.c` — call sites for the exported functions,
  state transitions, and event ordering. No names in this file are changed by
  this analysis except the parameter names in its header.
- `include/overworld_anim_manager.h` and `src/overworld_anim_manager.c` — define
  the callback order and the meaning of `init`, `exit`, `tick`, and `render`.
- `include/enums.h` — supplies the Slots Minigame state/variant enums used by
  the state tables.
- `symbols.json` and `ai-tmp/01-assessment.md` through
  `ai-tmp/09-transform-assessment.md` — baseline for already-applied renames and
  existing naming conventions.

### Exclusions

- No broad enum renames, lookup-table renames outside this file, or changes to
  unrelated overlays.
- No behavioural fixes, dead-code removal, table-size changes, or control-flow
  changes.
- No source or `symbols.json` edits in this invocation.

## 2. Baseline

The renames already present in the source tree (see
`ai-tmp/09-transform-assessment.md`) are treated as fixed baseline. This
analysis does not undo or re-review them. It proposes names only
for symbols that are still address-based (`ov101_*`, `UnkStruct_ov101_*`,
`unk_*`), plus a small set of already-renamed symbols whose names are provably
misleading about their callback role.

## 3. Method

1. Enumerate every function, local `typedef`, struct member, and static table in
   the target `.c` file, plus every declaration and parameter in the target
   header.
2. Map every `OverworldAnimManagerFuncs` table to its callback slots using
   `include/overworld_anim_manager.h`:
   `ctxSize`, `initFunc`, `exitFunc`, `tickFunc`, `renderFunc`.
3. Follow each state-table pointer array and enum value to identify the
   per-state step functions.
4. Trace call sites in `ov101_021D1A28.c` to distinguish one-shot event code
   from per-frame code and to confirm what each exported setter/query controls.
5. Cross-check proposed names against `symbols.json` and the prior assessments
   so that no proposal duplicates or conflicts with an existing rename.
6. Assign confidence:
   - **high** — proven by the callback slot, data flow, or call site.
   - **medium** — strongly implied by animation IDs, field use, or one call
     site, but the exact in-game wording is uncertain.
   - **low** — best effort; do not apply without a human confirming the game
     behaviour.
7. Classify logging candidates by trigger frequency and lifecycle rather than
   by function size.

## 4. Naming conventions

- PascalCase for functions and struct names.
- camelCase for parameters and members.
- Module prefix `SlotsMinigame_Play_` for the play-mode animation layer.
- `s` prefix for file-local `static const` tables, e.g.
  `sSlotsMinigame_Play_ReelSymbolFuncs`.
- Animation-manager callbacks use `_Init`, `_Exit`, `_Tick`, and `_Render`.
  A deliberately empty render callback is `_DummyRender`.
- State-step functions use a descriptive action name rather than a numeric
  suffix, e.g. `SlotsMinigame_Play_WinSymbolPopup_Rise`. The state-table array
  names carry the numeric state.
- Avoid vague role names such as `UpdateSprite0C`, `DeleteSprite0C`,
  `Free`, or `Nooop` when the callback slot proves the real role.

## 5. Proposed batches

### Batch A — animation-manager tables and callbacks

Name the sixteen `OverworldAnimManagerFuncs` tables and their init/exit/tick/
render callbacks by subsystem:

- reel symbol
- coin-counter digit
- payout-counter digit
- win-symbol popup
- lever
- Clefairy
- curtain
- left indicator
- win text effect
- right indicator
- bonus text effect
- remaining-spins counter
- bonus-payout counter
- number display
- bonus-payout number (currently misnamed `WinLineAnimation*`)
- win-line animation (currently misnamed `RenderFunctions`)

This batch is high confidence because the callback slot and the context struct
size are both visible in the table initializer.

### Batch B — state-machine step functions

Name the win-symbol popup and Clefairy step functions from their action and
state-table position. The popup states are clear (load, rise, idle, bounce,
descend, shake, settle). The Clefairy states are clear for create/grow/shrink/
idle; the animation-ID states (3–8) are medium confidence and should be named
descriptively (`PlayAnimation3`, `BeginLoopAnimation5`, etc.) rather than
inventing story context.

### Batch C — local structs and members

Rename the local `UnkStruct_ov101_*` typedefs and their `unk_*` members:

- reel symbol
- coin-counter digit
- payout-counter digit
- lever
- Clefairy
- curtain
- number display
- bonus-payout number
- NARC resource-index set

Members that are written but never read, or never touched, are marked
separately and are not given speculative gameplay names.

### Batch D — related header fields and parameters

- `struct_ov101_021D93D4.h`: name the four NARC member indices.
- `struct_ov101_021D13C8.h`: rename `randOf6` to an input-sequence variant
  name; leave reserved/unused fields alone.
- `ov101_021D1A28.h`: name the remaining `param0`/`param1`/`param2`
  parameters.
- `struct_ov101_021D4764.h`, `struct_ov101_021D8544.h`, and
  `ov101_021D7E48.h`: no changes needed; they establish the conventions.

### Batch E — misnomer corrections

Correct already-renamed symbols whose names contradict their callback slot:

- `UpdateSprite0C` is an init callback.
- `DeleteSprite0C` is an exit callback.
- `UpdateSprites` is a tick callback.
- `Nooop` is a dummy render callback.
- `WinLineAnimationFunctions` is used for the bonus-payout number display.
- `WinLineAnimation_Free` is a tick callback.
- `RenderFunction_FreeSprite` is an exit callback.
- `RenderFunctions` is the actual win-line animation manager.

These corrections are high confidence but should be kept in a separate batch so
reviewers can see the callback-role evidence without mixing it with new names.

### Batch F — logging recommendations

No logging is added in this invocation. The assessment records which functions
are triggered by discrete events and which run every frame, so a later
transform can add `REC_LOG`/`RET_LOG` only where it will be useful.

## 6. Logging criteria

### Good candidates

- Exported `SlotsMinigame_Play_Init*` functions called when a round, bonus, win,
  or display is created.
- Exported `SlotsMinigame_Play_Set*` functions called on a state or visibility
  transition.
- One-shot `SysTask_ExecuteOnVBlank` / `SysTask_ExecuteAfterVBlank` callbacks.
- Resource load/free helpers.
- Animation-manager `init` and `exit` callbacks.
- `SlotsMinigame_Play_InitVBlankCallbacks`, which starts a win-line resource
  load once.

### Poor candidates

- `tick` callbacks and `render` callbacks.
- State-machine dispatchers and per-state step functions that run every frame.
- `SlotsMinigame_Play_Is*Done` functions, which are polled every frame by the
  caller.
- No-op functions.

If a state step needs logging, log only on the frame where it changes `state`,
`step`, or `done`; do not log unconditionally at function entry.

## 7. Validation and acceptance

A future transform based on the assessment must:

- change identifiers only;
- keep struct layout, table sizes, callback order, and control flow identical;
- update `symbols.json` consistently with every applied rename;
- pass `clang-format` and `make check`;
- be reviewed by a human who can explain each new name and the evidence for it.

This analysis itself does not run `make check` and does not touch build output.
It did not modify source or `symbols.json`; any pre-existing changes there are
outside this invocation.

## 8. Deliverables

- `ai-tmp/10-naming-plan.md` — this plan.
- `ai-tmp/11-naming-assessment.md` — concrete name proposals, evidence,
  confidence, exclusions, logging recommendations, and out-of-scope
  observations.
