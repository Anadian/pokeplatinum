Alright, it's time for a big push to clean this repo up for a long overdue pull request.
1. Move all of the `ai-tmp` files to `~/ai/pokeplatinum`.
2. While doing so, combine both `ai-tmp/logging.json` and `symbols.json` into a single JSON array with each object matching the schema at `~/ai/change-object.schema.json`; write this new synthesised JSON array to `~/ai/pokeplatinum/changes.json`.
3. Ensure all file changes, within `src`, `include` and build config files, since commit `6dc1499e3127176d4cb34f41c01ee62e1d98808a`, excluding changes brought about by merging upstream work (any commits not made by `Anadian`), are chronicled in `~/ai/pokeplatinum/changes.json`; see the existing `~/ai/changes.json` (**note**: not the one in `~/ai/pokeplatinum`) on top of `~/ai/change-object.schema.json` for futher inspiration on how to format entries in this new `changes.json` array.
4. Do not modify any files aside from the ones you've been instructed to move (like `ai-tmp`).
5. Render an assessment making note of what's changed, and advising further steps to be taken to clean up this branch to be cleanly mergeable into the current `main` branch.
6. Again, this is **non-destructive**: do not actually merge any thing or run any destructive scripts. This is simply some tidying up of loose/temporary files and an analysis for a future invocation.
