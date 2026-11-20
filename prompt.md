1. Implement semantic symbol renames per `Symbol Rename` section of `rules.md`
	1.1 Rename any existing uses of `bonus` that refers to specifically the Clefairy pointing round to `PointingRound` and deriavatives.
	1.2 Rename any mention of "three-coin mode" or specifics of the Clefairy clapping round to `ClappingRound`.
	1.3 Use `Bonus` as a moniker for conditions, data, and states which apply to both Clapping and Pointing rounds but not normal rounds.
	1.4 Rename `ReelStopPattern` and derivatives to `PointingRoundSymbolTier`
	1.5 Rename `hasWon` to `fullReelTargetSearch`
	1.6 Generally standardise names for probablistic conditions (static arrays that contain the probability thresholds themselves) to `<CONDITION>Chance` and any names that refer to the real-time state of whether the threshold was hit or not to `<CONDITION>Check`, both with '<CONDITION>' being replaced by the actual condition name
	1.7
		1.7.1 `winChanceThreshold` -> `continueChance`
		1.7.2 `bonusChanceFailed` -> `continueCheckFailed`
		1.7.3 `bonusMissFlag` -> `backupContinueCheck`
	1.8 Require confirmation for `bonusWinFlag`
		1.8.1 In your description you state `bonusWinFlag` is: "A 4-state value, not a boolean: 0 = none, 1 = win roll hit, 2 = win roll hit + middle line won, 3 = win roll hit + middle line lost."
		1.8.2 But in the above 4-state system, how would `1` occur since both `2` and `3` require "win roll hit" and if "win roll hit" surely the middle line has to have either won (`2` PAYLINE_HIT) or lost (`3` PAYLINE_MISS)?
		1.8.3 Don't make any changes to `bonusWinFlag` and its values until we have more clarity.
2. Make an FAQ.
	2.1 Review the last three "questions" prompts, ignoring partial or aborted prompts, and the respective assessment files they produced.
	2.2 Match questions from the prompts to answer in the assessment files
	2.3 Write these paired Q&As to `ai-tmp/FAQ.md` as a readable GitHub-flavoured markdown file.
3. Documentation
	3.1 Write the correct "vertical" reel symbol table to a new file `ai-tmp/docs.md` under a `Reels Table` section.
	3.2 Write the "control flow" and structure of the SlotsMinigame as an indexed list of instruction, with indentation for sub scopes, capturing the critical "decision" points and branches needed to follow the state of the game.
	3.3 Append this "state flow diagram" (as a recursive, indexed list of steps) to `ai-tmp/docs.md` under a section `SlotsMingame Control Flow` section.
