1. Restore comment:

		"content": "// static background prop, unidentified; present and untouched in both stages",
		"file": "include/cutscenes/spear_pillar/structs.h",
		"line": "192",
		"function": "CastModels",

2. Renames. These are all limited in scope to "overlay101" files. You must interrupt action to report to the user if any rename will introduce a new name collision. For all these renames, ensure the have a valid entry in `~/ai/pokeplatinum/changes.json`.
    2.1 Replace all references to `Overlay101` within symbol names to `SlotsMinigame`. Ergo `Overlay101_AnimationManager` to `SlotsMinigame_AnimationManager`
    2.2 Rename `Overlay101State` to `SlotsMinigame_OverlayState`.
    2.3 `UnkStruct_ov101_021D148C` to `SlotsMinigame_MessageBox`.
    2.4 Ensure submodule namespace consistency across all renamed symbols. Structs should all take the form of `SlotsMinigame_<submodule name>` and functions should be named like `SlotsMinigame_<submodule or state object>_<function>`

3. Update `~/ai/pokeplatinum/proposed-file-renames.md` to be consisten with renames performed in step 2.
