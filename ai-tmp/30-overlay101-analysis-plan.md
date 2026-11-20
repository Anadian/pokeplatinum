# Overlay101 analysis plan

- Timestamp: 2026-11-20T07:36:58Z
- Operation: Analyse (non-destructive)
- Domain: overlay101 source and headers under `src/overlay101` and
  `include/overlay101`, plus related shared enums/structs and `ai-tmp` notes.
- Goal: Answer six questions about the slots minigame:
  1. What is unique about each machine variant?
  2. Are reel layouts static or randomly generated?
  3. Does the Poke Ball colour affect the chance of the matching symbol or
     payline? What does the Premier Ball do?
  4. What mechanically differs between the Clefairy variants?
  5. Does pressing Y/B/A in sync with Clefairy's claps improve the outcome?
  6. Is there always a desired stop order, does a correct order guarantee a
     win, does a wrong order guarantee a loss, and is timing irrelevant?

## Method

- Read the overlay101 state machine and animation/effect code.
- Trace the machine-variant, reel-position, symbol-selection, ball, Clefairy,
  and input-sequence paths.
- Cross-check constants and tables against the observations in
  `ai-tmp/27-overlay101-naming-assessment.md`.
- Record findings in a new assessment file without modifying source.
