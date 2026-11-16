#!/usr/bin/env python3
"""Add Slots Minigame play-mode logging (invocation 14)."""

import json
import os
import re
import sys
from datetime import datetime, timezone

sys.path.insert(0, os.path.dirname(__file__))
import apply_transform_12 as a

REPO = "/home/cameron/dev/pokeplatinum"
SOURCE = "src/overlay101/ov101_021D59AC.c"
APPLY = "--apply" in sys.argv

# function -> (REC_LOG line, RET_LOG line)
TARGETS = {
    # 9.1 High-value event-triggered functions
    "SlotsMinigame_Play_InitPayoutCounter": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitWinSymbolPopupManager": ("REC_LOG2(overlayState, symbolVariant);", "RET_LOG0();"),
    "SlotsMinigame_Play_SetWinSymbolPopupState": ("REC_LOG2(winSymbolPopupManager, state);", "RET_LOG0();"),
    "SlotsMinigame_Play_SetWinSymbolPopupVisible": ("REC_LOG2(winSymbolPopupManager, hidden);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitLeverManager": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitClefairyManager": ("REC_LOG2(overlayState, clefairyVariant);", "RET_LOG0();"),
    "SlotsMinigame_Play_SetClefairyState": ("REC_LOG2(clefairyManager, state);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitCurtainManager": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitLeftIndicatorManager": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitRightIndicatorManager": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitRemainingSpinsCounter": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitBonusPayoutCounter": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitWinTextEffect": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitBonusTextEffect": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitNumberDisplay": ("REC_LOG2(overlayState, displayType);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitBonusPayoutNumber": ("REC_LOG2(overlayState, value);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitWinLineAnimationManager": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_InitVBlankCallbacks": ("REC_LOG1(playState);", "RET_LOG0();"),
    # 9.2 One-shot VBlank and resource helpers
    "SlotsMinigame_Play_WinSymbolPopup_OnVBlank": ("REC_LOG2(task, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_WinSymbolPopup_AfterVBlank": ("REC_LOG2(task, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Lever_OnVBlank": ("REC_LOG2(task, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Lever_AfterVBlank": ("REC_LOG2(task, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Clefairy_OnVBlank": ("REC_LOG2(task, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Clefairy_AfterVBlank": ("REC_LOG2(task, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Curtain_OnVBlank": ("REC_LOG2(task, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Curtain_AfterVBlank": ("REC_LOG2(task, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_OnVBlankTaskCallback": ("REC_LOG2(task, playState);", "RET_LOG0();"),
    "SlotsMinigame_Play_AfterVBlankTaskCallback": ("REC_LOG2(task, playState);", "RET_LOG0();"),
    "SlotsMinigame_Play_WinSymbolPopup_LoadGraphics": ("REC_LOG2(context, symbolVariant);", "RET_LOG0();"),
    "SlotsMinigame_Play_WinSymbolPopup_FreeGraphics": ("REC_LOG1(overlayState);", "RET_LOG0();"),
    "SlotsMinigame_Play_Lever_LoadGraphics": ("REC_LOG1(context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Clefairy_LoadGraphics": ("REC_LOG1(context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Curtain_LoadGraphics": ("REC_LOG1(context);", "RET_LOG0();"),
    # 9.3 Manager lifecycle callbacks
    "SlotsMinigame_Play_WinSymbolPopup_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_WinSymbolPopup_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Lever_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_Lever_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Clefairy_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_Clefairy_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_Curtain_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_Curtain_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_LeftIndicator_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_LeftIndicator_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_WinTextEffect_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_WinTextEffect_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_RightIndicator_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_RightIndicator_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_BonusTextEffect_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_BonusTextEffect_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_RemainingSpinsCounter_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_RemainingSpinsCounter_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_BonusPayoutCounter_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_BonusPayoutCounter_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_NumberDisplay_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_NumberDisplay_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_BonusPayoutNumber_Init": ("REC_LOG2(animationManager, context);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_BonusPayoutNumber_Exit": ("REC_LOG2(animationManager, context);", "RET_LOG0();"),
    "SlotsMinigame_Play_WinLineAnimation_Init": ("REC_LOG2(animationManager, playState);", "RET_LOG1(1);"),
    "SlotsMinigame_Play_WinLineAnimation_Exit": ("REC_LOG2(animationManager, playState);", "RET_LOG0();"),
}


def read(rel):
    with open(os.path.join(REPO, rel), "r", encoding="utf-8", newline="") as f:
        return f.read()


def write(rel, text):
    with open(os.path.join(REPO, rel), "w", encoding="utf-8", newline="") as f:
        f.write(text)


def add_logging(lines):
    functions = {}
    for start, end in a.find_functions(lines):
        name = a.function_name(lines[start])
        if name in TARGETS:
            functions[name] = (start, end)

    missing = sorted(set(TARGETS) - set(functions))
    if missing:
        raise SystemExit("missing target functions: " + ", ".join(missing))

    insertions = []
    for name, (start, end) in functions.items():
        rec_line, ret_line = TARGETS[name]
        body = "".join(lines[start : end + 1])
        if "REC_LOG" in body or "RET_LOG" in body:
            raise SystemExit(f"{name} already contains logging")

        # Insert REC_LOG after the opening brace.
        open_brace = None
        for i in range(start + 1, end + 1):
            if lines[i].strip() == "{":
                open_brace = i
                break
        if open_brace is None:
            raise SystemExit(f"could not find opening brace for {name}")
        insertions.append((open_brace + 1, "    " + rec_line + "\n"))

        # Insert RET_LOG before every return, or before the closing brace.
        returns = []
        for i in range(open_brace + 1, end + 1):
            if re.match(r"^[ \t]*return\b", lines[i]):
                returns.append(i)
        if returns:
            for i in returns:
                indent = lines[i][: len(lines[i]) - len(lines[i].lstrip())]
                insertions.append((i, indent + ret_line + "\n"))
        else:
            insertions.append((end, "    " + ret_line + "\n"))

    # Apply from the bottom up so indices stay valid.
    for index, text in sorted(insertions, key=lambda item: item[0], reverse=True):
        lines.insert(index, text)

    return lines


def build_log_entries(lines, timestamp):
    entries = []
    for start, end in a.find_functions(lines):
        name = a.function_name(lines[start])
        if name not in TARGETS:
            continue
        for i in range(start, end + 1):
            stripped = lines[i].strip()
            if stripped.startswith("REC_LOG") or stripped.startswith("RET_LOG"):
                macro = stripped.split("(", 1)[0]
                entries.append(
                    {
                        "file": SOURCE,
                        "line": i + 1,
                        "function": name,
                        "macro": macro,
                        "added": timestamp,
                    }
                )
    return entries


def main():
    original = read(SOURCE)
    lines = original.splitlines(keepends=True)
    lines = add_logging(lines)
    changed = "".join(lines)

    timestamp = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    entries = build_log_entries(lines, timestamp)

    print("target functions:", len(TARGETS))
    print("log entries:", len(entries))
    print("changed lines:", sum(1 for a, b in zip(original.splitlines(), changed.splitlines()) if a != b))
    print("line-count delta:", len(changed.splitlines()) - len(original.splitlines()))

    preview_dir = os.path.join(REPO, "ai-tmp", "preview_14")
    os.makedirs(preview_dir, exist_ok=True)
    with open(os.path.join(preview_dir, SOURCE.replace("/", "__")), "w", encoding="utf-8", newline="") as f:
        f.write(changed)
    print("wrote preview")

    if not APPLY:
        print("dry run; pass --apply to write")
        return

    write(SOURCE, changed)

    log_path = os.path.join(REPO, "ai-tmp", "logging.json")
    existing = []
    if os.path.exists(log_path):
        with open(log_path, "r", encoding="utf-8") as f:
            existing = json.load(f)
    existing.extend(entries)
    with open(log_path, "w", encoding="utf-8") as f:
        json.dump(existing, f, indent=2, ensure_ascii=False)
        f.write("\n")
    print("wrote", SOURCE)
    print("wrote ai-tmp/logging.json")


if __name__ == "__main__":
    main()
