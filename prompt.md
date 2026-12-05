1. Process the "diff" changes in `~/ai/pokeplatinum/changes.json`.
    1.1 For `changeType: "diff"` objects which just reflect a simple symbol rename, make them into "rename" change objects instead. They only need what the symbol name was originally (for `originalName`) and what it ultimatly ended up being named (for `currentName`).
    1.2 Take particular note of any `diff` change which adds or modifies a source code comment and ensure the represented as `changeType: "comment"` object per `~/ai/change-object.schema.json`.
    1.3 Shed any changes in `subprojects/*` or `lib/*`, those files should always reflect their upstream counterparts, and any changes actually introduced by a direct Anadian edit should be culled. Note: they may've changed from running `make update` between commits.
2. Ensure EVERY use of a "cno_debug.h" logging macro or add `EmulatorLog` has a respective `changeType: "logging"` entry in `~/ai/pokeplatinum/changes.json`
