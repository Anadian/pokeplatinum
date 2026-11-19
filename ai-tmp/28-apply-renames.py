#!/usr/bin/env python3
"""Apply the approved overlay101 symbol renames."""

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


# 1. Enum constants whose names contain another renamed prefix.
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_VARIANT_00", "SLOTSMINIGAME_BALL_POKE")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_VARIANT_01", "SLOTSMINIGAME_BALL_GREAT")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_VARIANT_02", "SLOTSMINIGAME_BALL_ULTRA")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_VARIANT_03", "SLOTSMINIGAME_BALL_SAFARI")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_VARIANT_04", "SLOTSMINIGAME_BALL_PREMIER")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_VARIANT_05", "SLOTSMINIGAME_BALL_COUNT")

replace(TARGETS, "SLOTSMINIGAME_REEL_SYMBOL_00", "SLOTSMINIGAME_REEL_SYMBOL_RED7")
replace(TARGETS, "SLOTSMINIGAME_REEL_SYMBOL_01", "SLOTSMINIGAME_REEL_SYMBOL_GALACTIC")
replace(TARGETS, "SLOTSMINIGAME_REEL_SYMBOL_02", "SLOTSMINIGAME_REEL_SYMBOL_REPLAY")
replace(TARGETS, "SLOTSMINIGAME_REEL_SYMBOL_03", "SLOTSMINIGAME_REEL_SYMBOL_CHERRY")
replace(TARGETS, "SLOTSMINIGAME_REEL_SYMBOL_04", "SLOTSMINIGAME_REEL_SYMBOL_PIKACHU")
replace(TARGETS, "SLOTSMINIGAME_REEL_SYMBOL_05", "SLOTSMINIGAME_REEL_SYMBOL_RUPEE")
replace(TARGETS, "SLOTSMINIGAME_REEL_SYMBOL_06", "SLOTSMINIGAME_REEL_SYMBOL_NONE")

replace(TARGETS, "SLOTSMINIGAME_SYMBOL_00", "SLOTSMINIGAME_SYMBOL_RED7")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_01", "SLOTSMINIGAME_SYMBOL_GALACTIC")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_02", "SLOTSMINIGAME_SYMBOL_REPLAY")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_03", "SLOTSMINIGAME_SYMBOL_CHERRY")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_04", "SLOTSMINIGAME_SYMBOL_PIKACHU")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_05", "SLOTSMINIGAME_SYMBOL_RUPEE")
replace(TARGETS, "SLOTSMINIGAME_SYMBOL_06", "SLOTSMINIGAME_SYMBOL_COUNT")

replace(TARGETS, "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_00", "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_INIT")
replace(TARGETS, "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_01", "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_RISE")
replace(TARGETS, "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_02", "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_IDLE")
replace(TARGETS, "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_03", "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_BOUNCE")
replace(TARGETS, "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_04", "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_DESCEND")
replace(TARGETS, "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_05", "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_SHAKE")
replace(TARGETS, "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_06", "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_SETTLE")
replace(TARGETS, "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_07", "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_COUNT")

replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_VARIANT_00", "SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_VARIANT_01", "SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_VARIANT_02", "SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_VARIANT_03", "SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT")

replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_00", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_UNSET")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_01", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_INIT")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_02", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_EXIT")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_03", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_WAITING")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_04", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_CLAPPING")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_05", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_06", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_07", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_08", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_CELEBRATING")
replace(TARGETS, "SLOTSMINIGAME_CLEFAIRY_STATE_09", "SLOTSMINIGAME_CLEFAIRY_ANIMATION_COUNT")

replace(TARGETS, "SLOTSMINIGAME_PAYLINE_00", "SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE")
replace(TARGETS, "SLOTSMINIGAME_PAYLINE_01", "SLOTSMINIGAME_PAYLINE_INDEX_TOP")
replace(TARGETS, "SLOTSMINIGAME_PAYLINE_02", "SLOTSMINIGAME_PAYLINE_INDEX_BOTTOM")
replace(TARGETS, "SLOTSMINIGAME_PAYLINE_03", "SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_DOWN")
replace(TARGETS, "SLOTSMINIGAME_PAYLINE_04", "SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_UP")
replace(TARGETS, "SLOTSMINIGAME_PAYLINE_05", "SLOTSMINIGAME_PAYLINE_INDEX_COUNT")

# 2. Type names.
replace(TARGETS, "SlotsMinigame_SymbolVariant", "SlotsMinigame_Ball")
replace(TARGETS, "SlotsMinigame_WinSymbolPopupState", "SlotsMinigame_BallBonusChanceState")
replace(TARGETS, "SlotsMinigame_ClefairyState", "SlotsMinigame_ClefairyAnimation")
replace(TARGETS, r"\bSlotsMinigame_Payline\b", "SlotsMinigame_PaylineIndex", regex=True)

# 3. CamelCase manager/context names.
replace(TARGETS, "WinSymbolPopup", "BallBonusChance")
replace(TARGETS, "Lever", "PokeBallEffect")

# Curtain -> PikachuRally, but keep the two sprite field names.
for path in TARGETS:
    text = path.read_text()
    text = text.replace("leftCurtainSprite", "__LEFT_CURTAIN_SPRITE__")
    text = text.replace("rightCurtainSprite", "__RIGHT_CURTAIN_SPRITE__")
    n = text.count("Curtain")
    if n:
        text = text.replace("Curtain", "PikachuRally")
        count("'Curtain' -> 'PikachuRally'", n)
    text = text.replace("__LEFT_CURTAIN_SPRITE__", "leftCurtainSprite")
    text = text.replace("__RIGHT_CURTAIN_SPRITE__", "rightCurtainSprite")
    path.write_text(text)

# 4. Lowercase members and parameters.
replace(TARGETS, r"\bsymbolVariantRollCount\b", "ballBonusChanceRollCount", regex=True)
replace(TARGETS, r"\bsymbolVariant\b", "ball", regex=True)
replace(TARGETS, "SlotsMinigame_GetSymbolVariantFromFlags", "SlotsMinigame_GetBallFromFlags")
replace(TARGETS, r"\bhasWin\b", "hasWon", regex=True)
replace(TARGETS, r"\bwinningLines\b", "winningPaylineMask", regex=True)
replace(TARGETS, r"\binputSequenceVariant\b", "desiredSequence", regex=True)
replace(TARGETS, r"\bclefairyStates\b", "clefairyAnimations", regex=True)
replace(TARGETS, r"\bleverManager\b", "pokeBallEffectManager", regex=True)
replace(TARGETS, r"\bcurtainManager\b", "pikachuRallyManager", regex=True)
replace(TARGETS, r"\bwinSymbolPopupManager\b", "ballBonusChanceManager", regex=True)

# 5. Bonus counters and records.
for path in TARGETS:
    text = path.read_text()
    n = text.count("overlayState->bonusPayoutCounter")
    if n:
        text = text.replace("overlayState->bonusPayoutCounter", "overlayState->bonusStreak")
        count("'overlayState->bonusPayoutCounter' -> 'overlayState->bonusStreak'", n)
    path.write_text(text)

replace_one(ROOT / "include/overlay101/struct_ov101_021D13C8.h", "u32 bonusPayoutCounter;", "u32 bonusStreak;")
replace_one(ROOT / "src/overlay101/ov101_021D59AC.c", "v7->bonusPayoutCounter", "v7->bonusStreak")

replace(TARGETS, r"\bbonusRoundsWins\b", "bestBonusStreak", regex=True)
replace(TARGETS, r"\bbonusRounds\b", "bestBonusStreak", regex=True)

# 6. Clefairy animation context field and parameter.
replace_one(
    ROOT / "src/overlay101/ov101_021D59AC.c",
    "SlotsMinigame_ClefairyAnimation state;",
    "SlotsMinigame_ClefairyAnimation animation;",
)
replace_one(
    ROOT / "src/overlay101/ov101_021D59AC.c",
    "SlotsMinigame_ClefairyAnimation state)",
    "SlotsMinigame_ClefairyAnimation animation)",
)
replace_one(
    ROOT / "include/overlay101/ov101_021D59AC.h",
    "SlotsMinigame_ClefairyAnimation state);",
    "SlotsMinigame_ClefairyAnimation animation);",
)
replace_one(
    ROOT / "src/overlay101/ov101_021D59AC.c",
    "REC_LOG2(clefairyManager, state);",
    "REC_LOG2(clefairyManager, animation);",
)
replace_one(
    ROOT / "src/overlay101/ov101_021D59AC.c",
    "v0->state,\n        state,",
    "v0->animation,\n        animation,",
)
replace_one(
    ROOT / "src/overlay101/ov101_021D59AC.c",
    "v0->state = state;",
    "v0->animation = animation;",
)
replace_one(
    ROOT / "src/overlay101/ov101_021D59AC.c",
    "sSlotsMinigame_Play_ClefairyAnimationTable[v1->state]",
    "sSlotsMinigame_Play_ClefairyAnimationTable[v1->animation]",
)

# 7. Round-state function names and state constants.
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

# 8. Ball-bonus chance names.
replace(TARGETS, "VariantChance", "BallBonusChance")
replace(TARGETS, "SlotsMinigame_IsLowThresholdHit", "SlotsMinigame_IsLowBallBonusChanceHit")

# 9. Weight table and animation variant names.
replace(TARGETS, "symbol2Weights", "cherryWeights")
replace(TARGETS, "symbol3Weights", "rupeeWeights")
replace(TARGETS, "symbol4Weights", "pikachuWeights")
replace(TARGETS, "symbol5Weights", "replayWeights")
replace(TARGETS, "sSlotsMinigame_AnimationVariants", "sSlotsMinigame_ClefairyVariantWeights")

# 10. Desired-sequence array sizing.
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

# 11. Replace symbolSelectionFlags bit literals with named Payline masks.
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
