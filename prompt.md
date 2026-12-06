Another code cleaning pass. For all of these, ensure you're updating `~/ai/pokeplatinum/changes.json` to mark removals and reflect the current state of the code base.
1. Remove all logging function calls added by Anadian.
    1.1 Remove any include directives for "cno_debug.h".
    1.2 Leave `include/cno_debug.h` itself for now.
2. Remove all comments added by Anadian, outside of "cno_debug.h", save for the following:
    
		"content": "// 6x6",
		"file": "include/overlay101/const_ov101_021D9934.h",
		"line": "8",
		"function": "file scope",

		"content": "// 50, 70, or 90 continuation chance",
		"file": "include/overlay101/struct_ov101_021D13C8.h",
		"line": "26",
		"function": "Overlay101State",
        
		"content": "// 0 = none, 1 = win roll hit / pending, 2 = payline hit, 3 = payline miss; if (2) continueChance -= 10",
		"file": "include/overlay101/struct_ov101_021D13C8.h",
		"line": "30",
		"function": "Overlay101State",

		"content": "// desiredSequence",
		"file": "include/overlay101/struct_ov101_021D13C8.h",
		"line": "33",
		"function": "Overlay101State",

		"content": "// [0,3]",
		"file": "include/overlay101/struct_ov101_021D13C8.h",
		"line": "39",
		"function": "Overlay101State",

		"content": "// [0,6]",
		"file": "include/overlayn101/struct_ov101_021D13C8.h",
		"line": "40",
		"function": "Overlay101State",

		"content": "// 0 No Change, 1, Stop/Pause, 2 Play",
		"file": "include/overlay101/struct_ov101_021D1894.h",
		"line": "8",
		"function": "SlotsMinigame_SoundSequenceController",

		"content": "// If LCRNG [0,100) less than [25,35]",
		"file": "src/overlay101/ov101_021D1A28.c",
		"line": "3057",
		"function": "SlotsMinigame_IsLowBallBonusChanceHit",

3. Recommend renames for each genericaly-named file mentioned in `~/ai/pokeplatinum/changes.json`.
    3.1 If you've already been asked to do this: re-present the results, plus any new files of interest.
    3.2 Base the new files names on what purpose the files serve, what sort of functions they collect, or if their named after a struct or constant, the name of the struct or constant itself.
    3.3 Save these recommended file renames in  a markdown-formatted table at `~/ai/pokeplatinum/proposed-file-renames.md`.
    3.4 **This** step (3.) is non-destructive: do not actualy rename any files.

