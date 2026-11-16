# Analysis Plan: `src/overlay101/ov101_021D1A28.c`

## 1. Objective

Produce a non-destructive naming assessment for the remaining unnamed symbols in
`src/overlay101/ov101_021D1A28.c`, including:

- Functions still named `ov101_*`.
- Structs still named `UnkStruct_*`.
- File-scope tables still named `Unk_*`.
- Struct members and parameters still named `unk_*` or `param*`.

The report is intended to make the slots minigame code easier to read and to
prepare a future, human-reviewed rename change. It does **not** modify source or
headers.

## 2. Scope

### Primary file

- `src/overlay101/ov101_021D1A28.c` (4,741 lines, 211 functions).

### Context files read

- `include/overlay101/ov101_021D1A28.h`
- `include/overlay101/struct_ov101_021D13C8.h`
- `include/overlay101/struct_ov101_021D2D88.h`
- `include/overlay101/struct_ov101_021D4714.h`
- `include/overlay101/struct_ov101_021D4764.h`
- `include/overlay101/struct_ov101_021D4F58.h`
- `include/overlay101/struct_ov101_021D95C8.h`
- `include/overlay101/struct_ov101_021D95C8_sub1.h`
- `include/overlay101/struct_ov101_021D9784.h`
- `include/overlay101/struct_ov101_021D9934.h`
- `include/overlay101/struct_ov101_021D9AE4.h`
- `include/overlay101/const_ov101_021D94D8.h` through
  `const_ov101_021D9AE4.h`
- `include/enums.h`
- `include/overworld_anim_manager.h`
- `src/overlay101/ov101_021D0D80.c`
- `src/overlay101/ov101_021D94D8.c`
- `ai-tmp/11-naming-assessment.md`
- `ai-tmp/18-1A28-functions.txt`
- `symbols.json`
- `rules.md`
- `AGENTS.md`

### Out of scope

- Renaming symbols already named by prior work.
- Changing source, headers, build files, or generated data.
- Changing Git state.
- Opening pull requests, issues, discussions, or posting comments.
- Re-litigating prior naming choices such as
  `SlotsMinigame_AnimationManager_Context`,
  `SlotsMinigame_PlayTask_AnimationManager_UserData`,
  `SlotsMinigame_PointerToPointerToAnimationFunction`, or
  `SlotsMinigame_ReturnZero`. They are noted only where they affect new names.

## 3. Method

1. Build a complete function inventory with signatures and line numbers
   (`ai-tmp/18-1A28-functions.txt`).
2. Cross-check `symbols.json` so already-renamed symbols are excluded.
3. Read the play-state table and follow each state transition.
4. Read the reel-task table and the skill-stop target-selection helpers.
5. Read the animation-manager state tables and step callbacks.
6. Read palette loading, blending, payline animation, and fade-task code.
7. Read the input-sequence and reel-window coordinate tables.
8. Check call sites in `ov101_021D0D80.c` and constants in
   `ov101_021D94D8.c` to confirm meaning.
9. Assign confidence levels and record evidence.
10. Verify that no source file was modified and that only new `ai-tmp` files
    were created.

## 4. Confidence Criteria

| Confidence | Meaning |
|---|---|
| High | Name follows directly from the function body, the state table, the struct layout, or a call-site contract. Little or no gameplay interpretation is required. |
| Medium-high | Name follows from consistent behavior and naming conventions, but one detail (for example, which palette is "normal" versus "highlighted") is inferred. |
| Medium | Name describes the observed behavior accurately, but the original gameplay term may differ. |
| Low | Name is a reasonable placeholder for dead, unused, or highly ambiguous code; it should be discussed before being applied. |

## 5. Report Structure

`ai-tmp/20-analysis-assessment.md` will contain:

1. Executive summary and counts.
2. Exported entry points and file-scope data.
3. Play-state machine: state index, current function, proposed name, confidence,
   and transition evidence.
4. Reel-task state machine and skill-stop target search.
5. Animation-manager state tables and step callbacks.
6. Palette, payline, and fade-task helpers.
7. Input-sequence and reel-window data.
8. Struct and member proposals.
9. Parameter naming conventions.
10. Optional related-header proposals.
11. Ambiguous or low-confidence items.
12. Non-destructive verification and suggested application order.

## 6. Non-Destructive Guarantees

- Only new files under `ai-tmp/` will be created.
- Existing `ai-tmp` reports will not be overwritten.
- No `git` command that changes state will be run.
- No source or header file will be edited.
- `make check` will not be run as part of this analysis because no source is
  being changed. Any future rename patch must pass `make check` before review.

## 7. Human Review Note

Per `AGENTS.md`, any actual rename implementation is a code change intended for
review. A human contributor must understand and be able to explain every
proposed name before submitting it. This report is evidence for that discussion,
not an automatically publishable change.
