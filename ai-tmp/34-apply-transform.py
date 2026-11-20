#!/usr/bin/env python3
"""Apply the overlay101 semantic renames for the 2026-11-20 transform."""

from __future__ import annotations

import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYMBOLS = ROOT / "symbols.json"
SRC = ROOT / "src"
INCLUDE = ROOT / "include"

# Explicit parent/leaf mappings.  Leaves are also used for source replacement.
BASE_MAP: dict[str, str] = {
    # Clapping round
    "SlotsMinigame_PlayState_EnterThreeCoinMode": "SlotsMinigame_PlayState_EnterClappingRound",
    "SlotsMinigame_PlayState_StartFreeThreeCoinSpin": "SlotsMinigame_PlayState_StartFreeClappingRound",
    "SlotsMinigame_PlayState_InitThreeCoinRound": "SlotsMinigame_PlayState_InitClappingRound",
    "SlotsMinigame_PlayState_WaitForThreeCoinWager": "SlotsMinigame_PlayState_WaitForClappingRoundWager",
    "SlotsMinigame_PlayState_ConfirmThreeCoinWager": "SlotsMinigame_PlayState_ConfirmClappingRoundWager",
    "SlotsMinigame_PlayState_StartThreeCoinSpin": "SlotsMinigame_PlayState_StartClappingRoundSpin",
    "SlotsMinigame_PlayState_WaitForThreeCoinLuckyStop": "SlotsMinigame_PlayState_WaitForClappingRoundLuckyStop",
    "SlotsMinigame_PlayState_ThreeCoinLuckyStopInput": "SlotsMinigame_PlayState_ClappingRoundLuckyStopInput",
    "SlotsMinigame_PlayState_WaitForThreeCoinReels": "SlotsMinigame_PlayState_WaitForClappingRoundReels",
    "SlotsMinigame_PlayState_ThreeCoinNoWin": "SlotsMinigame_PlayState_ClappingRoundNoWin",
    "SlotsMinigame_PlayState_WaitForThreeCoinNoWin": "SlotsMinigame_PlayState_WaitForClappingRoundNoWin",
    "SlotsMinigame_PlayState_ThreeCoinWin": "SlotsMinigame_PlayState_ClappingRoundWin",
    "SlotsMinigame_PlayState_WaitForThreeCoinWinPayout": "SlotsMinigame_PlayState_WaitForClappingRoundWinPayout",
    "SlotsMinigame_PlayState_ThreeCoinClefairyWin": "SlotsMinigame_PlayState_ClappingRoundClefairyWin",
    "SlotsMinigame_PlayState_WaitForThreeCoinClefairyBonusSpin": "SlotsMinigame_PlayState_WaitForClappingRoundReplaySpin",
    "SlotsMinigame_PlayState_ThreeCoinBigWin": "SlotsMinigame_PlayState_ClappingRoundBigWin",
    "SlotsMinigame_PlayState_WaitForThreeCoinBigWinPayout": "SlotsMinigame_PlayState_WaitForClappingRoundBigWinPayout",
    "Overlay101State.threeCoinSpinCount": "Overlay101State.clappingRoundSpinCount",
    "sSlotsMinigame_Animation_ThreeCoinSpinStartSteps": "sSlotsMinigame_Animation_ClappingRoundSpinStartSteps",
    "sSlotsMinigame_Animation_ThreeCoinWinSteps": "sSlotsMinigame_Animation_ClappingRoundWinSteps",
    "SlotsMinigame_Animation_ThreeCoinSpinStart_SetClefairyState4": "SlotsMinigame_Animation_ClappingRoundSpinStart_SetClefairyState4",
    "SlotsMinigame_Animation_ThreeCoinWin_SetClefairyState8": "SlotsMinigame_Animation_ClappingRoundWin_SetClefairyState8",
    "SlotsMinigame_PlayState_WaitForClefairyBonusSpin": "SlotsMinigame_PlayState_WaitForClappingRoundEntry",
    # Pointing round symbol tier
    "SlotsMinigame_ReelStopPattern": "SlotsMinigame_PointingRoundSymbolTier",
    "SlotsMinigame_ReelStopPattern.SLOTSMINIGAME_REEL_STOP_PATTERN_00": "SlotsMinigame_PointingRoundSymbolTier.SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_00",
    "SlotsMinigame_ReelStopPattern.SLOTSMINIGAME_REEL_STOP_PATTERN_01": "SlotsMinigame_PointingRoundSymbolTier.SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_01",
    "SlotsMinigame_ReelStopPattern.SLOTSMINIGAME_REEL_STOP_PATTERN_02": "SlotsMinigame_PointingRoundSymbolTier.SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_02",
    "SlotsMinigame_ReelStopPattern.SLOTSMINIGAME_REEL_STOP_PATTERN_03": "SlotsMinigame_PointingRoundSymbolTier.SLOTSMINIGAME_POINTING_ROUND_SYMBOL_TIER_03",
    "Overlay101State.reelStopPattern": "Overlay101State.pointingRoundSymbolTier",
    "Overlay101State.reelStopPatternCount0": "Overlay101State.pointingRoundSymbolTierCount0",
    "Overlay101State.reelStopPatternCount1": "Overlay101State.pointingRoundSymbolTierCount1",
    "Overlay101State.reelStopPatternCount2": "Overlay101State.pointingRoundSymbolTierCount2",
    "SlotsMinigame_SelectReelStopPattern": "SlotsMinigame_SelectPointingRoundSymbolTier",
    "SlotsMinigame_SymbolStopReelComboChance.stopPattern": "SlotsMinigame_SymbolStopReelComboChance.pointingRoundSymbolTier",
    # Target search
    "Overlay101State.hasWon": "Overlay101State.fullReelTargetSearch",
    # Probability names
    "Overlay101State.winChanceThreshold": "Overlay101State.continueChance",
    "Overlay101State.bonusChanceFailed": "Overlay101State.continueCheckFailed",
    "Overlay101State.bonusMissFlag": "Overlay101State.backupContinueCheck",
    "Overlay101State.bonusMissFlagCount": "Overlay101State.backupContinueCheckCount",
    "sSlotsMinigame_BallBonusChanceThresholds": "sSlotsMinigame_BallBonusChance",
    "sSlotsMinigame_VariantThresholds": "sSlotsMinigame_VariantChance",
    "sSlotsMinigame_CombinationChances": "sSlotsMinigame_CombinationChance",
    # Pointing round data/functions
    "Overlay101State.isBonusSpin": "Overlay101State.isPointingRoundSpin",
    "Overlay101State.bonusSpinCount": "Overlay101State.pointingRoundSpinCount",
    "Overlay101State.remainingBonusSpins": "Overlay101State.remainingPointingRoundSpins",
    "Overlay101State.bonusPayout": "Overlay101State.pointingRoundPayout",
    "Overlay101State.bonusStreak": "Overlay101State.pointingRoundStreak",
    "Overlay101State.bestBonusStreak": "Overlay101State.bestPointingRoundStreak",
    "Overlay101State.bonusSpinStatCount": "Overlay101State.pointingRoundSpinStatCount",
    "Overlay101State.bonusWinFlag": "Overlay101State.pointingRoundWinCheck",
    "Overlay101State.bonusWinFlagCount": "Overlay101State.pointingRoundWinCheckCount",
    "Overlay101_AnimationManager.bonusPayoutCounter": "Overlay101_AnimationManager.pointingRoundPayoutCounter",
    "SlotsMinigame_RawPalletData.bonusMissPalette": "SlotsMinigame_RawPaletteData.pointingRoundMissPalette",
    "SlotsMinigame_RawPalletData.bonusWinPalette": "SlotsMinigame_RawPaletteData.pointingRoundWinPalette",
    "sSlotsMinigame_BonusLinePayouts": "sSlotsMinigame_PointingRoundLinePayouts",
    "SlotsMinigame_Play_InitBonusTextEffect": "SlotsMinigame_Play_InitPointingRoundTextEffect",
    "SlotsMinigame_Play_InitBonusPayoutCounter": "SlotsMinigame_Play_InitPointingRoundPayoutCounter",
    "SlotsMinigame_Play_InitBonusPayoutNumber": "SlotsMinigame_Play_InitPointingRoundPayoutNumber",
    "SlotsMinigame_InitBonusDisplays": "SlotsMinigame_InitPointingRoundDisplays",
    "SlotsMinigame_FinishBonusDisplays": "SlotsMinigame_FinishPointingRoundDisplays",
    "SlotsMinigame_LoadPaylinePaletteBonus": "SlotsMinigame_LoadPaylinePalettePointingRound",
    "SlotsMinigame_ReelTask_SelectBonusLuckyStopTarget": "SlotsMinigame_ReelTask_SelectPointingRoundLuckyStopTarget",
    "SlotsMinigame_ReelTask_FindBonusTargetSymbol": "SlotsMinigame_ReelTask_FindPointingRoundTargetSymbol",
    "SlotsMinigame_ReelTask_SelectNonWinningBonusStop": "SlotsMinigame_ReelTask_SelectNonWinningPointingRoundStop",
    "SlotsMinigame_PlayState_StartBonus": "SlotsMinigame_PlayState_StartPointingRound",
    "SlotsMinigame_PlayState_InitBonusRound": "SlotsMinigame_PlayState_InitPointingRound",
    "SlotsMinigame_PlayState_InitBonusSpin": "SlotsMinigame_PlayState_InitPointingRoundSpin",
    "SlotsMinigame_PlayState_WaitForBonusWager": "SlotsMinigame_PlayState_WaitForPointingRoundWager",
    "SlotsMinigame_PlayState_ConfirmBonusWager": "SlotsMinigame_PlayState_ConfirmPointingRoundWager",
    "SlotsMinigame_PlayState_StartBonusSpin": "SlotsMinigame_PlayState_StartPointingRoundSpin",
    "SlotsMinigame_PlayState_WaitForBonusLuckyStop": "SlotsMinigame_PlayState_WaitForPointingRoundLuckyStop",
    "SlotsMinigame_PlayState_BonusLuckyStopInput": "SlotsMinigame_PlayState_PointingRoundLuckyStopInput",
    "SlotsMinigame_PlayState_WaitForBonusReels": "SlotsMinigame_PlayState_WaitForPointingRoundReels",
    "SlotsMinigame_PlayState_BonusNoWin": "SlotsMinigame_PlayState_PointingRoundNoWin",
    "SlotsMinigame_PlayState_BonusWin": "SlotsMinigame_PlayState_PointingRoundWin",
    "SlotsMinigame_PlayState_WaitForBonusPayout": "SlotsMinigame_PlayState_WaitForPointingRoundPayout",
    "SlotsMinigame_PlayState_EndBonusSpins": "SlotsMinigame_PlayState_EndPointingRoundSpins",
    "SlotsMinigame_PlayState_ResolveBonusChance": "SlotsMinigame_PlayState_ResolvePointingRoundContinueChance",
    "SlotsMinigame_PlayState_WaitForBonusChanceFailure": "SlotsMinigame_PlayState_WaitForPointingRoundContinueCheckFailure",
    "SlotsMinigame_PlayState_WaitForBonusChanceSuccess": "SlotsMinigame_PlayState_WaitForPointingRoundContinueCheckSuccess",
    "SlotsMinigame_PlayState_FinishBonus": "SlotsMinigame_PlayState_FinishPointingRound",
    "sSlotsMinigame_Animation_BonusChanceFailedSteps": "sSlotsMinigame_Animation_PointingRoundContinueCheckFailedSteps",
    "sSlotsMinigame_Animation_BonusInputSequenceSteps": "sSlotsMinigame_Animation_PointingRoundInputSequenceSteps",
    "sSlotsMinigame_Animation_FinishBonusSteps": "sSlotsMinigame_Animation_FinishPointingRoundSteps",
    "sSlotsMinigame_Animation_BonusChanceSuccessSteps": "sSlotsMinigame_Animation_PointingRoundContinueCheckSuccessSteps",
    "SlotsMinigame_Play_BonusTextEffectSprite": "SlotsMinigame_Play_PointingRoundTextEffectSprite",
    "SlotsMinigame_Play_BonusPayoutCounter": "SlotsMinigame_Play_PointingRoundPayoutCounter",
    "SlotsMinigame_Play_BonusPayoutNumberContext": "SlotsMinigame_Play_PointingRoundPayoutNumberContext",
    "sSlotsMinigame_Play_BonusTextEffectFuncs": "sSlotsMinigame_Play_PointingRoundTextEffectFuncs",
    "sSlotsMinigame_Play_BonusPayoutCounterFuncs": "sSlotsMinigame_Play_PointingRoundPayoutCounterFuncs",
    "sSlotsMinigame_Play_BonusPayoutNumberFuncs": "sSlotsMinigame_Play_PointingRoundPayoutNumberFuncs",
}

def load_symbols() -> dict:
    with SYMBOLS.open(encoding="utf-8") as f:
        return json.load(f)


def build_full_map(data: dict) -> dict[str, str]:
    full = dict(BASE_MAP)

    for old_prefix, new_prefix in [
        ("SlotsMinigame_Animation_BonusChanceFailed_", "SlotsMinigame_Animation_PointingRoundContinueCheckFailed_"),
        ("SlotsMinigame_Animation_BonusInputSequence_", "SlotsMinigame_Animation_PointingRoundInputSequence_"),
        ("SlotsMinigame_Animation_FinishBonus_", "SlotsMinigame_Animation_FinishPointingRound_"),
        ("SlotsMinigame_Animation_BonusChanceSuccess_", "SlotsMinigame_Animation_PointingRoundContinueCheckSuccess_"),
        ("SlotsMinigame_Play_BonusTextEffect_", "SlotsMinigame_Play_PointingRoundTextEffect_"),
        ("SlotsMinigame_Play_BonusPayoutCounter_", "SlotsMinigame_Play_PointingRoundPayoutCounter_"),
        ("SlotsMinigame_Play_BonusPayoutNumber_", "SlotsMinigame_Play_PointingRoundPayoutNumber_"),
    ]:
        for key in list(data):
            if key.startswith(old_prefix):
                full[key] = new_prefix + key[len(old_prefix) :]

    # Derive child symbols (parameters, enum fields, struct members) from
    # renamed parents.
    for old, new in list(full.items()):
        for key in list(data):
            if key.startswith(old + "."):
                full.setdefault(key, new + key[len(old) :])

    return full


def infer_declared_in(old_key: str, data: dict) -> str | None:
    entry = data[old_key]
    if entry.get("declaredIn"):
        return entry["declaredIn"]

    for path in list(SRC.rglob("*.c")) + list(INCLUDE.rglob("*.h")):
        try:
            text = path.read_text(encoding="utf-8", errors="ignore")
        except OSError:
            continue
        if re.search(r"(?<![A-Za-z0-9_])" + re.escape(old_key) + r"(?![A-Za-z0-9_])", text):
            return str(path.relative_to(ROOT))
    return None


def make_entry(old_key: str, new_key: str, data: dict) -> dict:
    old = data[old_key]
    entry = {
        "changeType": "rename",
        "original": old["current"],
        "current": new_key,
        "symbolType": old["symbolType"],
    }
    declared = old.get("declaredIn") or infer_declared_in(old_key, data)
    if declared:
        entry["declaredIn"] = declared
    if old.get("definedIn"):
        entry["definedIn"] = old["definedIn"]
    entry["enabled"] = True
    return entry


def append_symbols(entries: list[tuple[str, dict]]) -> None:
    text = SYMBOLS.read_text(encoding="utf-8")
    end = text.rfind("}")
    if end == -1:
        raise SystemExit("symbols.json: no closing brace")
    prefix = text[:end].rstrip()
    if not prefix.endswith(","):
        prefix += ","

    rendered = []
    for key, entry in entries:
        lines = [f'  {json.dumps(key)}: {{']
        fields = ["changeType", "original", "current", "symbolType", "declaredIn", "definedIn", "enabled"]
        present = [f for f in fields if f in entry]
        for i, field in enumerate(present):
            value = entry[field]
            if isinstance(value, bool):
                value_text = "true" if value else "false"
            else:
                value_text = json.dumps(value)
            comma = "," if i + 1 < len(present) else ""
            lines.append(f'    {json.dumps(field)}: {value_text}{comma}')
        lines.append("  }")
        rendered.append("\n".join(lines))

    new_text = prefix + "\n" + ",\n".join(rendered) + "\n}\n"
    json.loads(new_text)
    SYMBOLS.write_text(new_text, encoding="utf-8")


def build_source_map(full_map: dict[str, str]) -> dict[str, str]:
    source_map: dict[str, str] = {}
    for old, new in full_map.items():
        old_leaf = old.rsplit(".", 1)[-1]
        new_leaf = new.rsplit(".", 1)[-1]
        if old_leaf != new_leaf:
            source_map[old_leaf] = new_leaf
    return source_map


def replace_identifier(text: str, old: str, new: str) -> tuple[str, int]:
    pattern = re.compile(r"(?<![A-Za-z0-9_])" + re.escape(old) + r"(?![A-Za-z0-9_])")
    return pattern.subn(new, text)


def apply_source(source_map: dict[str, str]) -> list[tuple[str, int]]:
    # Longest first avoids prefix collisions if any remain.
    ordered = sorted(source_map.items(), key=lambda item: len(item[0]), reverse=True)
    changed: list[tuple[str, int]] = []

    for path in sorted(list(SRC.rglob("*.c")) + list(INCLUDE.rglob("*.h"))):
        try:
            text = path.read_text(encoding="utf-8", newline="")
        except UnicodeDecodeError:
            continue

        new_text = text
        count = 0
        for old, new in ordered:
            new_text, n = replace_identifier(new_text, old, new)
            count += n

        # Cosmetic log-label updates for renamed fields.
        for old, new in [
            ("winFlag=%u", "pointingRoundWinCheck=%u"),
            ("missFlag=%u", "backupContinueCheck=%u"),
            ("chanceFailed=%u", "continueCheckFailed=%u"),
            ("threshold=%u", "continueChance=%u"),
            ("bonusSpin=%u", "pointingRoundSpin=%u"),
            ("bonusWin=%u", "pointingRoundWinCheck=%u"),
            ("bonusMiss=%u", "backupContinueCheck=%u"),
            ("bonus=%u", "pointingRoundSpin=%u"),
        ]:
            new_text, n = replace_identifier(new_text, old, new)
            count += n

        # Comment updates for the renamed continuation state.
        comment_replacements = [
            ("// 50, 70, or 90 RNG threshold", "// 50, 70, or 90 continuation chance"),
            (
                "// if( 2 ) chance_50_70_90 -= 10;",
                "// 0 = none, 1 = win roll hit / pending, 2 = payline hit, 3 = payline miss; if (2) continueChance -= 10",
            ),
        ]
        for old, new in comment_replacements:
            if old in new_text:
                new_text = new_text.replace(old, new)
                count += 1

        if new_text != text:
            path.write_text(new_text, encoding="utf-8", newline="")
            changed.append((str(path.relative_to(ROOT)), count))

    return changed


def main() -> None:
    data = load_symbols()
    full_map = build_full_map(data)

    missing = sorted(k for k in full_map if k not in data)
    if missing:
        raise SystemExit("Missing source symbol entries:\n" + "\n".join(missing))

    new_keys = sorted(full_map.values())
    existing_keys = set(data)
    collisions = sorted(k for k in new_keys if k in existing_keys)
    if collisions:
        raise SystemExit("New symbol keys already exist:\n" + "\n".join(collisions))

    if len(new_keys) != len(set(new_keys)):
        raise SystemExit("Duplicate new symbol keys generated")

    entries = [(new, make_entry(old, new, data)) for old, new in sorted(full_map.items())]
    append_symbols(entries)

    source_map = build_source_map(full_map)
    changed = apply_source(source_map)

    report = [
        f"symbols added: {len(entries)}",
        f"source files changed: {len(changed)}",
        f"source replacements: {sum(n for _, n in changed)}",
        "",
        "Changed files:",
    ]
    report.extend(f"{path}: {count}" for path, count in changed)
    (ROOT / "ai-tmp" / "34-transform-apply-report.txt").write_text("\n".join(report) + "\n", encoding="utf-8")
    print("\n".join(report))


if __name__ == "__main__":
    main()
