1. We've been asked to execute one more mass rename:
    - We need to remove underscores from all types (struct, typedef, enum) in `slots_minigame`.
    - `SlotsMinigame_ReelSymbolContext` would become `SlotsMinigameReelSymbolContext` to match repo convention.
    - This underscore culling also applies to static/constants which must be preceded by a lowercase 's', such that `sSlotsMinigame_Play_ClefairyAnimationTable` would become `sSlotsMinigamePlayClefairyAnimationTable`.
    - This doesn't apply to function names, #defines, or enum fields just the "data types" and global constants.
    - Functions should still be of the form `SlotsMinigame_<Submodule|Object>_<Verb><Noun?>`. Do not change any function names this invocation,
    - defines and enum values should still be `SLOTSMINIGAME_<subtype>_<value>`
    - Changes should only need to be made to symbols already tracked in `$AWD/changes.json`.
2. Afterwards, analyse `slots_minigame`, and look for functions that could be renamed to make terminology more consistent with the rest of the codebase.
