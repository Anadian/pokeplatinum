# Symbol rename assessment 17 — pending `symbols.json` entries

## Summary

Applied the six pending symbol entries in `symbols.json`. All are in
`src/overlay101/ov101_021D1A28.c`.

| Key | Original | Current | Type |
| --- | --- | --- | --- |
| `SlotsMinigame_ReturnZero` | `ov101_021D48A8` | `SlotsMinigame_ReturnZero` | subroutine |
| `SlotsMinigame_FinishAnimationManagerOnPopupDone` | `ov101_021D48C4` | `SlotsMinigame_FinishAnimationManagerOnPopupDone` | subroutine |
| `Overlay101_AnimationManager_SetPopupState4` | `ov101_021D48AC` | `Overlay101_AnimationManager_SetPopupState4` | subroutine |
| `SlotsMinigame_SystemTask_IterateAnimationFunctions` | `ov101_021D4824` | `SlotsMinigame_SystemTask_IterateAnimationFunctions` | subroutine |
| `SlotsMinigame_SystemTask_IterateAnimationFunctions.sysTask` | `ov101_021D4824.param0` | `...sysTask` | param |
| `SlotsMinigame_SystemTask_IterateAnimationFunctions.aniManPtr` | `ov101_021D4824.param1` | `...aniManPtr` | param |

## Source changes

`src/overlay101/ov101_021D1A28.c`:

- Replaced all identifier occurrences of the four old subroutine names:
  - `ov101_021D4824` — 3 occurrences (forward declaration, task start,
    definition).
  - `ov101_021D48A8` — 14 occurrences (definition and animation-function
    tables).
  - `ov101_021D48AC` — 2 occurrences (definition and table).
  - `ov101_021D48C4` — 2 occurrences (definition and table).
- Renamed `param0` → `sysTask` and `param1` → `aniManPtr` only inside
  `SlotsMinigame_SystemTask_IterateAnimationFunctions`, including its forward
  declaration, definition signature, and body.
- No include directives, logging macros, file names, or unrelated functions
  were changed.

## `symbols.json` changes

For each of the six entries:

- Added `"declaredIn": "src/overlay101/ov101_021D1A28.c"`.
- Added `"enabled": true`.
- Omitted `definedIn` because the declaration and definition are in the same
  file.

All 1,076 entries in `symbols.json` are now enabled.

## Validation

- `grep` found no remaining occurrences of the four old identifiers in `src`
  or `include`.
- The new subroutine and parameter names are present at the expected
  declaration, definition, call, and table sites.
- Only the target function’s `param0` / `param1` names changed; other
  functions were untouched.
- `clang-format` 19.1.7 with `/tmp/opencode/clang19style` produced no changes.
- `make check` compiled `src/overlay101/ov101_021D1A28.c` and linked the ROM
  successfully. Test results: 2 passed, 3 failed. The 118 checksum failures
  are the expected logging-build mismatches from the committed logging change;
  no compiler errors were reported.

## Files written

- `src/overlay101/ov101_021D1A28.c`
- `symbols.json`
- `ai-tmp/16-symbol-rename-plan.md`
- `ai-tmp/apply_symbol_rename_16.py`
- `ai-tmp/preview_16/`
- `ai-tmp/17-symbol-rename-assessment.md`

No git state was modified.
