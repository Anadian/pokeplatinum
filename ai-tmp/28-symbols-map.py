#!/usr/bin/env python3
"""Compute symbols.json bookkeeping for the overlay101 transform."""

from __future__ import annotations

import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SYMBOLS = ROOT / "symbols.json"

TOP_REPLACEMENTS = [
    ("SlotsMinigame_PlayState_EvaluatePaylines", "SlotsMinigame_PlayState_NormalRound"),
    ("SlotsMinigame_PlayState_EvaluateThreeCoinPaylines", "SlotsMinigame_PlayState_BonusClappingRound"),
    ("SlotsMinigame_PlayState_EvaluateBonusPayline", "SlotsMinigame_PlayState_BonusPointingRound"),
    ("SlotsMinigame_Play_SetClefairyState", "SlotsMinigame_Play_SetClefairyAnimation"),
    ("sSlotsMinigame_Play_ClefairyStateTable", "sSlotsMinigame_Play_ClefairyAnimationTable"),
    *[(f"sSlotsMinigame_Play_ClefairyState{i}", f"sSlotsMinigame_Play_ClefairyAnimation{i}") for i in range(9)],
    ("sSlotsMinigame_Play_SymbolVariantResourceIndices", "sSlotsMinigame_Play_BallResourceIndices"),
    ("sSlotsMinigame_AnimationVariants", "sSlotsMinigame_ClefairyVariantWeights"),
    ("sSlotsMinigame_VariantChanceThresholds", "sSlotsMinigame_BallBonusChanceThresholds"),
    ("sSlotsMinigame_VariantChances", "sSlotsMinigame_BallBonusChances"),
    ("SlotsMinigame_IsVariantChanceHit", "SlotsMinigame_IsBallBonusChanceHit"),
    ("SlotsMinigame_IsLowThresholdHit", "SlotsMinigame_IsLowBallBonusChanceHit"),
    ("SlotsMinigame_GetSymbolVariantFromFlags", "SlotsMinigame_GetBallFromFlags"),
    ("symbol2Weights", "cherryWeights"),
    ("symbol3Weights", "rupeeWeights"),
    ("symbol4Weights", "pikachuWeights"),
    ("symbol5Weights", "replayWeights"),
    ("SlotsMinigame_WinSymbolPopupState", "SlotsMinigame_BallBonusChanceState"),
    ("SlotsMinigame_SymbolVariant", "SlotsMinigame_Ball"),
    ("SlotsMinigame_ClefairyState", "SlotsMinigame_ClefairyAnimation"),
    ("SlotsMinigame_WinSymbolPopupContext", "SlotsMinigame_BallBonusChanceContext"),
    ("SlotsMinigame_Play_LeverContext", "SlotsMinigame_Play_PokeBallEffectContext"),
    ("SlotsMinigame_Play_CurtainContext", "SlotsMinigame_Play_PikachuRallyContext"),
    ("WinSymbolPopup", "BallBonusChance"),
    ("Lever", "PokeBallEffect"),
    ("Curtain", "PikachuRally"),
    ("VariantChance", "BallBonusChance"),
    ("bonusRounds", "bestBonusStreak"),
]

TYPE_REPLACEMENTS = {
    "SlotsMinigame_WinSymbolPopupState": "SlotsMinigame_BallBonusChanceState",
    "SlotsMinigame_SymbolVariant": "SlotsMinigame_Ball",
    "SlotsMinigame_ClefairyState": "SlotsMinigame_ClefairyAnimation",
    "SlotsMinigame_WinSymbolPopupContext": "SlotsMinigame_BallBonusChanceContext",
    "SlotsMinigame_Play_LeverContext": "SlotsMinigame_Play_PokeBallEffectContext",
    "SlotsMinigame_Play_CurtainContext": "SlotsMinigame_Play_PikachuRallyContext",
}

ENUM_MEMBERS = {
    "SLOTSMINIGAME_REEL_SYMBOL_00": "SLOTSMINIGAME_REEL_SYMBOL_RED7",
    "SLOTSMINIGAME_REEL_SYMBOL_01": "SLOTSMINIGAME_REEL_SYMBOL_GALACTIC",
    "SLOTSMINIGAME_REEL_SYMBOL_02": "SLOTSMINIGAME_REEL_SYMBOL_REPLAY",
    "SLOTSMINIGAME_REEL_SYMBOL_03": "SLOTSMINIGAME_REEL_SYMBOL_CHERRY",
    "SLOTSMINIGAME_REEL_SYMBOL_04": "SLOTSMINIGAME_REEL_SYMBOL_PIKACHU",
    "SLOTSMINIGAME_REEL_SYMBOL_05": "SLOTSMINIGAME_REEL_SYMBOL_RUPEE",
    "SLOTSMINIGAME_REEL_SYMBOL_06": "SLOTSMINIGAME_REEL_SYMBOL_NONE",
    "SLOTSMINIGAME_SYMBOL_00": "SLOTSMINIGAME_SYMBOL_RED7",
    "SLOTSMINIGAME_SYMBOL_01": "SLOTSMINIGAME_SYMBOL_GALACTIC",
    "SLOTSMINIGAME_SYMBOL_02": "SLOTSMINIGAME_SYMBOL_REPLAY",
    "SLOTSMINIGAME_SYMBOL_03": "SLOTSMINIGAME_SYMBOL_CHERRY",
    "SLOTSMINIGAME_SYMBOL_04": "SLOTSMINIGAME_SYMBOL_PIKACHU",
    "SLOTSMINIGAME_SYMBOL_05": "SLOTSMINIGAME_SYMBOL_RUPEE",
    "SLOTSMINIGAME_SYMBOL_06": "SLOTSMINIGAME_SYMBOL_COUNT",
    "SLOTSMINIGAME_PAYLINE_00": "SLOTSMINIGAME_PAYLINE_INDEX_MIDDLE",
    "SLOTSMINIGAME_PAYLINE_01": "SLOTSMINIGAME_PAYLINE_INDEX_TOP",
    "SLOTSMINIGAME_PAYLINE_02": "SLOTSMINIGAME_PAYLINE_INDEX_BOTTOM",
    "SLOTSMINIGAME_PAYLINE_03": "SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_DOWN",
    "SLOTSMINIGAME_PAYLINE_04": "SLOTSMINIGAME_PAYLINE_INDEX_DIAGONAL_UP",
    "SLOTSMINIGAME_PAYLINE_05": "SLOTSMINIGAME_PAYLINE_INDEX_COUNT",
    "SLOTSMINIGAME_SYMBOL_VARIANT_00": "SLOTSMINIGAME_BALL_POKE",
    "SLOTSMINIGAME_SYMBOL_VARIANT_01": "SLOTSMINIGAME_BALL_GREAT",
    "SLOTSMINIGAME_SYMBOL_VARIANT_02": "SLOTSMINIGAME_BALL_ULTRA",
    "SLOTSMINIGAME_SYMBOL_VARIANT_03": "SLOTSMINIGAME_BALL_SAFARI",
    "SLOTSMINIGAME_SYMBOL_VARIANT_04": "SLOTSMINIGAME_BALL_PREMIER",
    "SLOTSMINIGAME_SYMBOL_VARIANT_05": "SLOTSMINIGAME_BALL_COUNT",
    "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_00": "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_INIT",
    "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_01": "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_RISE",
    "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_02": "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_IDLE",
    "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_03": "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_BOUNCE",
    "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_04": "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_DESCEND",
    "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_05": "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_SHAKE",
    "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_06": "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_SETTLE",
    "SLOTSMINIGAME_WIN_SYMBOL_POPUP_STATE_07": "SLOTSMINIGAME_BALL_BONUS_CHANCE_STATE_COUNT",
    "SLOTSMINIGAME_CLEFAIRY_VARIANT_00": "SLOTSMINIGAME_CLEFAIRY_VARIANT_REGULAR",
    "SLOTSMINIGAME_CLEFAIRY_VARIANT_01": "SLOTSMINIGAME_CLEFAIRY_VARIANT_DITTO",
    "SLOTSMINIGAME_CLEFAIRY_VARIANT_02": "SLOTSMINIGAME_CLEFAIRY_VARIANT_SHINY",
    "SLOTSMINIGAME_CLEFAIRY_VARIANT_03": "SLOTSMINIGAME_CLEFAIRY_VARIANT_COUNT",
    "SLOTSMINIGAME_CLEFAIRY_STATE_00": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_UNSET",
    "SLOTSMINIGAME_CLEFAIRY_STATE_01": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_INIT",
    "SLOTSMINIGAME_CLEFAIRY_STATE_02": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_EXIT",
    "SLOTSMINIGAME_CLEFAIRY_STATE_03": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_WAITING",
    "SLOTSMINIGAME_CLEFAIRY_STATE_04": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_CLAPPING",
    "SLOTSMINIGAME_CLEFAIRY_STATE_05": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_UP",
    "SLOTSMINIGAME_CLEFAIRY_STATE_06": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_LEFT",
    "SLOTSMINIGAME_CLEFAIRY_STATE_07": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_POINTING_RIGHT",
    "SLOTSMINIGAME_CLEFAIRY_STATE_08": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_CELEBRATING",
    "SLOTSMINIGAME_CLEFAIRY_STATE_09": "SLOTSMINIGAME_CLEFAIRY_ANIMATION_COUNT",
}

MEMBER_REPLACEMENTS = {
    "hasWin": "hasWon",
    "bonusRounds": "bestBonusStreak",
    "winningLines": "winningPaylineMask",
    "inputSequenceVariant": "desiredSequence",
    "symbolVariant": "ball",
    "clefairyStates": "clefairyAnimations",
    "winSymbolPopupManager": "ballBonusChanceManager",
    "leverManager": "pokeBallEffectManager",
    "curtainManager": "pikachuRallyManager",
    "symbol2Weights": "cherryWeights",
    "symbol3Weights": "rupeeWeights",
    "symbol4Weights": "pikachuWeights",
    "symbol5Weights": "replayWeights",
}

PARENT_SENSITIVE = {
    ("Overlay101State", "bonusPayoutCounter"): "bonusStreak",
    ("Overlay101State", "bonusRounds"): "bestBonusStreak",
    ("SlotsMinigameDTO", "bonusRounds"): "bestBonusStreak",
    ("SlotsMinigame_Play_ClefairyContext", "state"): "animation",
    ("SlotsMinigame_Play_SetClefairyAnimation", "state"): "animation",
}


def rename_top(name: str) -> str:
    if name == "SlotsMinigame_Payline":
        return "SlotsMinigame_PaylineIndex"
    for old, new in TOP_REPLACEMENTS:
        name = name.replace(old, new)
    return name


def rename_member(parent: str, member: str) -> str:
    if (parent, member) in PARENT_SENSITIVE:
        return PARENT_SENSITIVE[(parent, member)]
    if member in ENUM_MEMBERS:
        return ENUM_MEMBERS[member]
    return MEMBER_REPLACEMENTS.get(member, member)


def rename_name(name: str) -> str:
    if "." in name:
        parent, member = name.split(".", 1)
        parent = rename_top(parent)
        parent = TYPE_REPLACEMENTS.get(parent, parent)
        return f"{parent}.{rename_member(parent, member)}"
    return rename_top(name)


def main() -> None:
    with SYMBOLS.open(encoding="utf-8") as f:
        symbols = json.load(f)

    changed = []
    for key, entry in symbols.items():
        old = entry.get("current", key)
        new = rename_name(old)
        if new != old:
            changed.append((old, new, entry.get("symbolType"), entry.get("declaredIn"), entry.get("definedIn")))

    print(f"entries: {len(symbols)}")
    print(f"would rename: {len(changed)}")
    for old, new, kind, declared, defined in changed[:80]:
        print(f"{kind:12} {old} -> {new}  [{declared} / {defined}]")
    print("...")
    for old, new, kind, declared, defined in changed[-20:]:
        print(f"{kind:12} {old} -> {new}  [{declared} / {defined}]")


if __name__ == "__main__":
    main()
