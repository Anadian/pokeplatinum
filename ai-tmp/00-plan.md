# Assessment plan — symbols.json files

## Scope (18 unique files)
- `include/enums.h` — 17 entries
- `include/overlay101/const_ov101_021D9508.h` — 1
- `include/overlay101/const_ov101_021D9580.h` — 1
- `include/overlay101/const_ov101_021D9598.h` — 1
- `include/overlay101/const_ov101_021D9628.h` — 1
- `include/overlay101/const_ov101_021D9AE4.h` — 1
- `include/overlay101/ov101_021D59AC.h` — 5
- `include/overlay101/ov101_021D7E48.h` — 78
- `include/overlay101/struct_ov101_021D13C8.h` — 2
- `include/overlay101/struct_ov101_021D4714.h` — 6
- `include/overlay101/struct_ov101_021D4F58.h` — 2
- `include/overlay101/struct_ov101_021D7E48_decl.h` — 1
- `include/overlay101/struct_ov101_021D8544.h` — 4
- `include/overlay101/struct_ov101_021D9AE4.h` — 5
- `src/overlay101/ov101_021D1A28.c` — 33
- `src/overlay101/ov101_021D59AC.c` — 40
- `src/overlay101/ov101_021D7E48.c` — 12
- `src/overlay101/ov101_021D94D8.c` — 5 (as `definedIn` of const headers)

## Rules
- Non-destructive: only write under `ai-tmp/`.
- Do not change repository state; no `git reset`.
- Findings are recommendations for human review.

## Approach
1. Read each file; map each symbol to its call sites and data flow.
2. Identify names that remain placeholder-like or inaccurate.
3. Propose names that describe role, not implementation detail.
4. Cite `file:line` for every recommendation.
5. Note possible bugs/inconsistencies separately from naming.
