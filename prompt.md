Regarding `/home/cameron/ai/pokeplatinum/2026-12-28-slots-minigame-de-underscore-and-terminology-assessment.md`:
- Keep `PokeBall` in `slots_minigame`; the canonical name for the item is actually `Poké Ball` two seperate words, though `Pokeball` is a very common misnomer.
- Standardise on `Noop`; I had mistakenly gone about renaming symbols in `slots_minigame` to `NoOp` as I thought that was the preferred convention despite how unusual it was. Now that I know `Noop` is common outside of `slots_minigame`, make all instances of `NoOp` in `slots_minigame` `Noop`.
- Change 2.2.3 and 2.2.4 are both approved.
- The 2.3 changes are all good except turn `SlotsMinigame_ReturnZero` into `SlotsMinigame_Animation_Noop`.
