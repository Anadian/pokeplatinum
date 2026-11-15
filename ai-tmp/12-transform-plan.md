# Transform plan 12 — Slots Minigame high / medium-high naming

Source decisions: `ai-tmp/10-naming-plan.md` and `ai-tmp/11-naming-assessment.md`.

## Authorised scope

Write files:

- `src/overlay101/ov101_021D59AC.c`
- `include/overlay101/ov101_021D59AC.h`
- `include/overlay101/struct_ov101_021D93D4.h`
- `include/overlay101/struct_ov101_021D13C8.h`
- `include/overlay101/ov101_021D1A28.h`
- `src/overlay101/ov101_021D1A28.c` (mechanical references and matching definitions only)
- `symbols.json`

No other source, header, build, or data files are to be modified.

## Applied changes

- Animation-manager tables renamed to `sSlotsMinigame_Play_*Funcs`.
- Static animation-manager callbacks renamed to
  `SlotsMinigame_Play_*_{Init,Exit,Tick,DummyRender}`.
- Win-symbol popup state steps renamed (all high / medium-high).
- Clefairy state steps 0–3 and shared no-op renamed; states 4–8 left as
  `ov101_*` (medium confidence only).
- Local context structs and high / medium-high members renamed.
- `UnkStruct_ov101_021D93D4` renamed to
  `SlotsMinigame_SpriteResourceIndices`.
- `Overlay101State.randOf6` renamed to `inputSequenceVariant`.
- `SlotsMinigame_Play_State` renamed to
  `SlotsMinigame_Play_WinLineAnimationState`; `spriteArray` renamed to
  `lineSprites`; `state` renamed to `animationState`.
- Parameter-name conventions applied to the target `.c` and headers, with
  matching definitions updated in `ov101_021D1A28.c`.
- `symbols.json` receives a new enabled entry for every applied rename.

## Deliberately excluded

- Clefairy states 4–8.
- `SlotsMinigame_WinSymbolPopupContext.endPosition`.
- Broader `BonusPayoutCounter` / `BonusPayoutNumber` churn.
- Bug fixes, including the wrong `UnkStruct_ov101_021D5B9C` use in
  `ov101_021D5D54` and the wrong `sizeof(UnkStruct_ov101_021D5B9C)` in
  `Unk_ov101_021D913C`.
- Enum renames and unrelated overlays.
