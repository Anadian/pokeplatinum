# Symbol rename plan 16 — pending `symbols.json` entries

## Scope

Apply the six entries in `symbols.json` that are not yet enabled. All are in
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

- Replace all identifier occurrences of the four old subroutine names in
  `src/overlay101/ov101_021D1A28.c`, including the forward declaration, call
  site, definitions, and animation-function tables.
- Rename `param0` and `param1` only inside
  `SlotsMinigame_SystemTask_IterateAnimationFunctions` (forward declaration,
  definition, and body).
- Do not touch logging macros, include directives, file names, or unrelated
  functions.

## `symbols.json` changes

For each of the six entries:

- Add `"declaredIn": "src/overlay101/ov101_021D1A28.c"`.
- Add `"enabled": true`.
- Omit `definedIn` because declaration and definition are in the same file.

## Validation

- Confirm no old identifiers remain.
- Confirm no unintended `param0` / `param1` changes outside the target
  function.
- Run clang-format 19.1.7 and check for unrelated churn.
- Run `make check`; compilation/linking must succeed, while the existing
  logging-build checksum failures are expected.
