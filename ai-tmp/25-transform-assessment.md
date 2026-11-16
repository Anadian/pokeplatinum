# Assessment 25 — pre-implementation review for transform/logging plan 24

## 1. Current state

- Branch `slots-minigame`, HEAD `e545677d9`.
- No tracked source/header changes.
- `ai-tmp/23-rename-map.json` is the only untracked file before this plan.
- `ai-tmp/24-transform-plan.md` and this assessment are also untracked.
- `symbols.json` has 1076 entries. `Overlay101State.skillStopActive` is already
  enabled, so the LuckyStop change must be a chained entry rather than an
  overwrite.
- `ai-tmp/logging.json` has 118 entries, all `REC_LOG`/`RET_LOG`. Direct `LOG`
  calls will be a new bookkeeping shape.

## 2. Rename inventory findings

- The medium+ map has 216 entries: 178 top-level and 38 parent-scoped fields.
- All 178 top-level current names were found in `src` or `include` by
  word-boundary search.
- The rename touches 12 files for top-level names, plus
  `include/overlay101/struct_ov101_021D4F58.h` for the already-named
  `SlotsMinigame_RawPalletData` fields.
- `UnkStruct_ov101_021D2D88` is already the parent of nine enabled member
  renames (`state`, `done`, `bounceOffset`, `bounceFrame`, `reelIndex`,
  `targetOffset`, `remainingSteps`, `task`, `overlayState`). Renaming the
  parent type requires either chained member entries or an explicit note that
  the old member entries remain historical.
- `Struct_u16x2` and `Struct_u16x2x4` are already enabled names. Their new
  `SlotsMinigame_*` names must also be chained entries.
- `SlotsMinigame_RawPalletData` is already enabled, but its remaining fields
  are still `unk_04`, `unk_24`, `unk_44`, `unk_64`, `unk_84`, `unk_A4`,
  `unk_144`, and `unk_1E4`.

## 3. Parent-scoping risks

The field map contains generic names that must not be replaced globally:

- `state`, `step`, `unused`, `red`, `green`, `blue`, `weight`
- `unk_00`, `unk_04`, `unk_08`, `unk_0C`, `unk_10`, `unk_14`, `unk_28`,
  `unk_2C`

The implementation must use parent-type/variable scoping for every field. A
plain global text replacement would corrupt unrelated structs. The existing
`ai-tmp/apply_field_renames.py` and `apply_local_member_renames.py` scripts
demonstrate the required parent-scoped approach.

Nested fields need special care:

- `Struct_u16x2x4.unk_00.unk_00` → `symbol2Weights.highBitWeight`
- `Struct_u16x2x4.unk_00.unk_02` → `symbol2Weights.lowBitWeight`
- and the same pattern for `unk_04`, `unk_08`, and `unk_0C`.

Array fields need the field name changed without dropping dimensions:

- `unk_00[3]` → `buttons[3]`
- `unk_0C[3]` → `clefairyStates[3]`
- `unk_14[5]` → `blendAmounts[5]`

## 4. LuckyStop risks

- `SkillStop` only appears as an identifier in the current source/header set;
  there are no string literals or file paths containing it.
- `skillStopActive` is the only existing enabled symbol with that spelling.
- The proposed names in `23-rename-map.json` already use `LuckyStop`.
- Comments in `ai-tmp/20` and `ai-tmp/22` still use “skill stop”; those are
  historical reports and will not be rewritten.

## 5. Logging risks

- `LOG` is a variadic macro that expands to `EmulatorLog` only when
  `DEBUG_SLOTS_MINIGAME` is enabled.
- `SlotsMinigame_Play_SetClefairyState` already has `REC_LOG2`. The new
  transition log should be added after the context pointer is obtained and
  before `v0->state` is overwritten.
- `v0->overlayState` is set in `SlotsMinigame_Play_Clefairy_Init`. A null-safe
  ternary should be used in the transition log to avoid a debug-build crash if
  the state setter is ever called before initialization.
- The visible-grid dump must call `SlotsMinigame_GetVisibleReelSymbol` only at
  the three evaluation functions. It must not be added to the per-frame
  getter or the per-frame renderer.
- Direct `LOG` calls are preferable to new helper functions here because the
  logging assessment explicitly recommends `LOG` for multi-field diagnostic
  lines and the rules say not to contort surrounding code.

## 6. Git-state risk

The Transform rules require a clean tree before destructive edits. The current
untracked planning files violate that literal requirement. Because I must not
modify Git state, the human must either commit the planning files or explicitly
accept them as untracked before I proceed.

## 7. Open decisions

1. Include or exclude section 9 parameter renames.
2. Accept the proposed writable domain.
3. Use direct `LOG` calls or new helper functions.
4. Commit or accept the untracked planning files.
