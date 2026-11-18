#!/usr/bin/env python3
"""Function-scoped parameter renames for transform 24."""

import argparse
import os
import re

REPO = "/home/cameron/dev/pokeplatinum"
TARGET_FILES = [
    "src/overlay101/ov101_021D1A28.c",
]

# Functions whose parameter names are not covered by the generic rules.
SPECIAL = {
    "SlotsMinigame_ReelTaskCallback": {"param0": "task", "param1": "reelTask"},
    "SlotsMinigame_StartReelStop": {"param0": "overlayState", "param1": "reelIndex"},
    "SlotsMinigame_SetReelTaskState": {"param0": "overlayState", "param1": "reelIndex"},
    "SlotsMinigame_IsReelTaskDone": {"param0": "overlayState", "param1": "reelIndex"},
    "SlotsMinigame_ReelTask_IsSpecialSymbolInReel0Window": {
        "param0": "overlayState",
        "param1": "offset",
    },
    "SlotsMinigame_ReelTask_IsTargetSymbolPlacementValid": {
        "param0": "overlayState",
        "param1": "offset",
        "param2": "symbol",
    },
    "SlotsMinigame_AdvanceReelPosition": {
        "param0": "overlayState",
        "param1": "reelIndex",
        "param2": "delta",
    },
    "SlotsMinigame_AdvanceReelToSymbolBoundary": {
        "param0": "overlayState",
        "param1": "reelIndex",
        "param2": "maxDelta",
    },
    "SlotsMinigame_SetAnimationState": {
        "param0": "overlayState",
        "param1": "animationState",
    },
    "SlotsMinigame_PlayTask_InitOverworldAnimationManager": {
        "param2": "payout",
    },
    "SlotsMinigame_GetButtonPressState": {"param0": "buttonMask"},
    "SlotsMinigame_GetSymbolFromFlags": {"param0": "symbolFlags"},
    "SlotsMinigame_GetSymbolVariantFromFlags": {"param0": "symbolFlags"},
    "SlotsMinigame_AppendInputSequence": {"param0": "overlayState", "param1": "button"},
    "SlotsMinigame_SetReelWindowHighlighted": {
        "param0": "overlayState",
        "param1": "reelIndex",
    },
    "SlotsMinigame_SetReelWindowNormal": {
        "param0": "overlayState",
        "param1": "reelIndex",
    },
    "SlotsMinigame_GetWinningLines": {
        "param0": "overlayState",
        "param1": "symbolFlags",
        "param2": "winningLines",
    },
    "SlotsMinigame_GetMiddleLineWin": {
        "param0": "overlayState",
        "param1": "symbolFlags",
        "param2": "winningLines",
    },
    "SlotsMinigame_CopyPaletteBank": {
        "param0": "paletteData",
        "param1": "bank",
        "param2": "outPalette",
    },
    "SlotsMinigame_BlendColor555": {
        "param0": "colorA",
        "param1": "colorB",
        "param2": "blend",
        "param3": "outColor",
    },
    "SlotsMinigame_BlendPalette": {
        "param0": "paletteA",
        "param1": "paletteB",
        "param2": "blend",
        "param3": "outPalette",
    },
    "SlotsMinigame_LoadPalette": {
        "param0": "overlayState",
        "param1": "paletteSlot",
        "param2": "vramOffset",
        "param3": "palette",
    },
    "SlotsMinigame_LoadPaylinePaletteNormal": {
        "param0": "overlayState",
        "param1": "payline",
    },
    "SlotsMinigame_LoadPaylinePaletteHighlighted": {
        "param0": "overlayState",
        "param1": "payline",
    },
    "SlotsMinigame_LoadPaylinePaletteBonus": {
        "param0": "overlayState",
        "param1": "payline",
    },
    "SlotsMinigame_StartReelWindowPaletteFlash": {
        "param0": "overlayState",
        "param1": "flashPaletteIndex",
    },
    "SlotsMinigame_ReelWindowPaletteFadeInTask": {
        "param0": "task",
        "param1": "context",
    },
    "SlotsMinigame_ReelWindowPaletteFadeOutTask": {
        "param0": "task",
        "param1": "context",
    },
    "SlotsMinigame_ReelWindowPaletteFlashTask": {
        "param0": "task",
        "param1": "context",
    },
    "SlotsMinigame_PaylinePaletteAnimation_IsDone": {
        "param0": "animationManager",
    },
    "SlotsMinigame_PaylinePaletteAnimation_Init": {
        "param0": "animationManager",
        "param1": "context",
    },
    "SlotsMinigame_PaylinePaletteAnimation_Exit": {
        "param0": "animationManager",
        "param1": "context",
    },
    "SlotsMinigame_PaylinePaletteAnimation_Tick": {
        "param0": "animationManager",
        "param1": "context",
    },
    "SlotsMinigame_PaylinePaletteKeyframeAnimation_Init": {
        "param0": "animationManager",
        "param1": "context",
    },
    "SlotsMinigame_PaylinePaletteKeyframeAnimation_Exit": {
        "param0": "animationManager",
        "param1": "context",
    },
    "SlotsMinigame_PaylinePaletteKeyframeAnimation_Tick": {
        "param0": "animationManager",
        "param1": "context",
    },
    "SlotsMinigame_PaylinePaletteKeyframeAnimation_Update": {
        "param0": "context",
    },
}


def find_functions(lines):
    funcs = []
    i = 0
    while i < len(lines):
        line = lines[i]
        stripped = line.strip()
        if (
            line
            and not line[0].isspace()
            and "(" in line
            and ")" in line
            and not stripped.endswith(";")
            and not stripped.startswith("typedef")
        ):
            j = i
            while j < len(lines) and "{" not in lines[j]:
                j += 1
            if j < len(lines) and lines[j].strip().startswith("{"):
                depth = 0
                k = j
                while k < len(lines):
                    depth += lines[k].count("{") - lines[k].count("}")
                    if depth == 0:
                        break
                    k += 1
                if k < len(lines):
                    funcs.append((i, k))
                    i = k + 1
                    continue
        i += 1
    return funcs


def parse_signature(lines, start, end):
    sig_lines = []
    for idx in range(start, end + 1):
        if "{" in lines[idx]:
            sig_lines.append(lines[idx].split("{", 1)[0])
            break
        sig_lines.append(lines[idx])
    sig = " ".join(x.strip() for x in sig_lines)
    m = re.search(r"([A-Za-z_]\w*)\s*\(([^()]*)\)\s*$", sig)
    if not m:
        return None, []
    func = m.group(1)
    raw_params = m.group(2).strip()
    if not raw_params or raw_params == "void":
        return func, []
    params = []
    for part in raw_params.split(","):
        part = part.strip()
        pm = re.match(r"^(.*?)(\bparam\d+)$", part)
        if pm:
            params.append((pm.group(1).strip(), pm.group(2)))
        else:
            params.append((part, None))
    return func, params


def generic_mapping(func, params):
    mapping = {}
    if func.startswith("SlotsMinigame_PlayState_"):
        return {"param0": "overlayState"}
    if func.startswith("SlotsMinigame_Animation_"):
        return {"param0": "animationManager"}
    if params and params[0][1] is not None and "Overlay101_AnimationManager" in params[0][0]:
        return {params[0][1]: "animationManager"}
    if func in ("SlotsMinigame_ReturnZero", "Overlay101_AnimationManager_SetPopupState4"):
        return {"param0": "animationManager"}
    if func in (
        "SlotsMinigame_Play_Exit",
        "SlotsMinigame_InitReelTasks",
        "SlotsMinigame_DoneReelTasks",
        "SlotsMinigame_PlayTask_DoneTask",
        "SlotsMinigame_PlayTask_StartPayoutCollection",
        "SlotsMinigame_PlayTask_IsPayoutCollected",
        "SlotsMinigame_InitAnimationManagerTask",
        "SlotsMinigame_DoneAnimationManagerTask",
        "SlotsMinigame_IsAnimationDone",
        "SlotsMinigame_InitBonusDisplays",
        "SlotsMinigame_FinishBonusDisplays",
    ):
        return {"param0": "overlayState"}

    if func.startswith("SlotsMinigame_ReelTask_"):
        for idx, (typ, name) in enumerate(params):
            if name is None:
                continue
            if idx == 0 and "SlotsMinigame_ReelTask" in typ:
                mapping[name] = "reelTask"
            elif idx == 1 and "Overlay101State" in typ:
                mapping[name] = "overlayState"
            elif idx == 2 and "SlotsMinigame_ReelSymbol" in typ:
                mapping[name] = "symbol"
            elif idx >= 2 and typ.strip().endswith("*") and "int" in typ:
                mapping[name] = f"offset{idx - 2}"
            elif idx == 2 and typ.strip() == "int":
                mapping[name] = "targetOffset"
        return mapping

    # Generic Overlay101State *param0 helpers, except the explicitly
    # low-confidence ov101_021D4EA4 rename.
    if (
        params
        and params[0][1] is not None
        and "Overlay101State" in params[0][0]
        and func != "ov101_021D4EA4"
    ):
        mapping[params[0][1]] = "overlayState"
    return mapping


def mapping_for(func, params):
    if func in SPECIAL:
        return SPECIAL[func]
    return generic_mapping(func, params)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    total_funcs = 0
    total_edits = 0
    for rel in TARGET_FILES:
        path = os.path.join(REPO, rel)
        with open(path, "r", encoding="utf-8", newline="") as f:
            lines = f.read().splitlines(keepends=True)
        changed = 0
        for start, end in find_functions(lines):
            func, params = parse_signature(lines, start, end)
            if func is None:
                continue
            mapping = mapping_for(func, params)
            if not mapping:
                continue
            func_changed = 0
            for idx in range(start, end + 1):
                line = lines[idx]
                new_line = line
                for old, new in mapping.items():
                    new_line = re.sub(
                        r"\b" + re.escape(old) + r"\b", new, new_line
                    )
                if new_line != line:
                    lines[idx] = new_line
                    func_changed += 1
            if func_changed:
                print(f"{func}: {func_changed} lines")
                total_funcs += 1
                changed += func_changed
        print(f"{rel}: {changed} parameter lines across {total_funcs} functions")
        total_edits += changed
        if args.apply:
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write("".join(lines))

    print(f"total: {total_edits} parameter lines across {total_funcs} functions")
    if not args.apply:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
