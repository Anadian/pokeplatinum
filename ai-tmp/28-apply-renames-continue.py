#!/usr/bin/env python3
"""Continue the overlay101 rename transform after the Clefairy guard failed."""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

TARGETS = [
    ROOT / "include/enums.h",
    *sorted((ROOT / "include/overlay101").glob("*.h")),
    *sorted((ROOT / "src/overlay101").glob("*.c")),
    ROOT / "include/struct_defs/struct_0203E348.h",
    ROOT / "src/unk_0203D1B8.c",
]

COUNTS: dict[str, int] = {}


def count(name: str, amount: int = 1) -> None:
    COUNTS[name] = COUNTS.get(name, 0) + amount


def replace(files: list[Path], old: str, new: str, *, regex: bool = False) -> None:
    pattern = re.compile(old) if regex else None
    for path in files:
        text = path.read_text()
        if regex:
            text, n = pattern.subn(new, text)
        else:
            n = text.count(old)
            text = text.replace(old, new)
        if n:
            path.write_text(text)
            count(f"{old!r} -> {new!r}", n)


def replace_one(path: Path, old: str, new: str) -> None:
    text = path.read_text()
    n = text.count(old)
    if n != 1:
        raise SystemExit(f"expected exactly one {old!r} in {path}, found {n}")
    path.write_text(text.replace(old, new))
    count(f"{old!r} -> {new!r}", n)


# Finish the Clefairy setter/table rename without touching unrelated animation
# function names such as SlotsMinigame_Animation_Win_SetClefairyState1.
replace(TARGETS, "SlotsMinigame_Play_SetClefairyState", "SlotsMinigame_Play_SetClefairyAnimation")
replace(TARGETS, "sSlotsMinigame_Play_ClefairyStateTable", "sSlotsMinigame_Play_ClefairyAnimationTable")
for i in range(9):
    replace(TARGETS, f"sSlotsMinigame_Play_ClefairyState{i}", f"sSlotsMinigame_Play_ClefairyAnimation{i}")

replace_one(
    ROOT / "src/overlay101/ov101_021D59AC.c",
    "sSlotsMinigame_Play_ClefairyAnimationTable[v1->state]",
    "sSlotsMinigame_Play_ClefairyAnimationTable[v1->animation]",
)
replace_one(
    ROOT / "src/overlay101/ov101_021D59AC.c",
    "    v0->state = state;\n    v0->step = 0;\n    v0->done = 0;\n    v0->frameCounter = 0;\n    RET_LOG0();\n}\n\nint SlotsMinigame_Play_IsClefairyDone",
    "    v0->animation = animation;\n    v0->step = 0;\n    v0->done = 0;\n    v0->frameCounter = 0;\n    RET_LOG0();\n}\n\nint SlotsMinigame_Play_IsClefairyDone",
)

# Round-state function names and state constants.
replace(TARGETS, "SlotsMinigame_PlayState_EvaluatePaylines", "SlotsMinigame_PlayState_NormalRound")
replace(TARGETS, "SlotsMinigame_PlayState_EvaluateThreeCoinPaylines", "SlotsMinigame_PlayState_BonusClappingRound")
replace(TARGETS, "SlotsMinigame_PlayState_EvaluateBonusPayline", "SlotsMinigame_PlayState_BonusPointingRound")

for value, name in [
    (7, "SLOTSMINIGAME_PLAY_ROUND_NORMAL"),
    (32, "SLOTSMINIGAME_PLAY_ROUND_BONUS_CLAPPING"),
    (50, "SLOTSMINIGAME_PLAY_ROUND_BONUS_POINTING"),
    (20, "SLOTSMINIGAME_PLAY_CLEFAIRY_INIT"),
    (22, "SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING_WAIT_SKIP"),
    (26, "SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING_WAIT"),
    (29, "SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING"),
    (34, "SLOTSMINIGAME_PLAY_CLEFAIRY_CLAPPING_FAILURE"),
    (40, "SLOTSMINIGAME_PLAY_CLEFAIRY_TRIPLE_SEVEN"),
    (42, "SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_STREAK_CONTINUE"),
    (43, "SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_IGNORED"),
    (44, "SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_WAIT"),
    (48, "SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING"),
    (53, "SLOTSMINIGAME_PLAY_CLEFAIRY_PAYOUT"),
    (56, "SLOTSMINIGAME_PLAY_CLEFAIRY_PIKACHU_RALLY"),
    (58, "SLOTSMINIGAME_PLAY_CLEFAIRY_POINTING_STREAK_END"),
]:
    replace(TARGETS, f"overlayState->state = {value};", f"overlayState->state = {name};")

# Ball-bonus chance names.
replace(TARGETS, "VariantChance", "BallBonusChance")
replace(TARGETS, "SlotsMinigame_IsLowThresholdHit", "SlotsMinigame_IsLowBallBonusChanceHit")

# Weight table and animation variant names.
replace(TARGETS, "symbol2Weights", "cherryWeights")
replace(TARGETS, "symbol3Weights", "rupeeWeights")
replace(TARGETS, "symbol4Weights", "pikachuWeights")
replace(TARGETS, "symbol5Weights", "replayWeights")
replace(TARGETS, "sSlotsMinigame_AnimationVariants", "sSlotsMinigame_ClefairyVariantWeights")

# Desired-sequence array sizing.
replace(
    TARGETS,
    "sSlotsMinigame_InputSequenceVariants[6]",
    "sSlotsMinigame_InputSequenceVariants[SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT]",
)
replace(
    TARGETS,
    "LCRNG_Next() % 6",
    "LCRNG_Next() % SLOTSMINIGAME_DESIRED_SEQUENCE_COUNT",
)

# Replace symbolSelectionFlags bit literals with named Payline masks.
payline_bits = {
    0: "SLOTSMINIGAME_PAYLINE_REPLAY",
    1: "SLOTSMINIGAME_PAYLINE_REPLAY_BONUS",
    2: "SLOTSMINIGAME_PAYLINE_CHERRY",
    3: "SLOTSMINIGAME_PAYLINE_CHERRY_BONUS",
    4: "SLOTSMINIGAME_PAYLINE_PIKACHU",
    5: "SLOTSMINIGAME_PAYLINE_PIKACHU_BONUS",
    6: "SLOTSMINIGAME_PAYLINE_RUPEE",
    7: "SLOTSMINIGAME_PAYLINE_RUPEE_BONUS",
    8: "SLOTSMINIGAME_PAYLINE_GALACTIC_BONUS",
    9: "SLOTSMINIGAME_PAYLINE_RED7_BONUS",
}
for path in TARGETS:
    text = path.read_text()
    lines = text.splitlines(keepends=True)
    changed = 0
    for i, line in enumerate(lines):
        if "symbolSelectionFlags" not in line:
            continue
        original = line
        for bit, name in payline_bits.items():
            line = line.replace(f"(1 << {bit})", name)
        line = line.replace("symbolSelectionFlags = 0;", "symbolSelectionFlags = SLOTSMINIGAME_PAYLINE_FAILURE;")
        if line != original:
            lines[i] = line
            changed += 1
    if changed:
        path.write_text("".join(lines))
        count("symbolSelectionFlags bit names", changed)

print("Renames applied:")
for name, amount in sorted(COUNTS.items()):
    print(f"  {amount:4d}  {name}")
