#!/usr/bin/env python3
"""Apply the pending symbol renames from symbols.json (invocation 16)."""

import json
import os
import re
import sys

REPO = "/home/cameron/dev/pokeplatinum"
SOURCE = "src/overlay101/ov101_021D1A28.c"
SYMBOLS = "symbols.json"
APPLY = "--apply" in sys.argv

FUNCTION_RENAMES = {
    "ov101_021D4824": "SlotsMinigame_SystemTask_IterateAnimationFunctions",
    "ov101_021D48A8": "SlotsMinigame_ReturnZero",
    "ov101_021D48AC": "Overlay101_AnimationManager_SetPopupState4",
    "ov101_021D48C4": "SlotsMinigame_FinishAnimationManagerOnPopupDone",
}

SYMBOL_KEYS = [
    "SlotsMinigame_ReturnZero",
    "SlotsMinigame_FinishAnimationManagerOnPopupDone",
    "Overlay101_AnimationManager_SetPopupState4",
    "SlotsMinigame_SystemTask_IterateAnimationFunctions",
    "SlotsMinigame_SystemTask_IterateAnimationFunctions.sysTask",
    "SlotsMinigame_SystemTask_IterateAnimationFunctions.aniManPtr",
]


def read(rel):
    with open(os.path.join(REPO, rel), "r", encoding="utf-8", newline="") as f:
        return f.read()


def write(rel, text):
    with open(os.path.join(REPO, rel), "w", encoding="utf-8", newline="") as f:
        f.write(text)


def rename_source(text):
    counts = {}
    for old, new in FUNCTION_RENAMES.items():
        counts[old] = len(re.findall(r"\b" + re.escape(old) + r"\b", text))
        text = re.sub(r"\b" + re.escape(old) + r"\b", new, text)

    old_decl = (
        "static void SlotsMinigame_SystemTask_IterateAnimationFunctions(SysTask *param0, void *param1);"
    )
    new_decl = (
        "static void SlotsMinigame_SystemTask_IterateAnimationFunctions(SysTask *sysTask, void *aniManPtr);"
    )
    if text.count(old_decl) != 1:
        raise SystemExit("forward declaration not found exactly once")
    text = text.replace(old_decl, new_decl)

    old_def = (
        "static void SlotsMinigame_SystemTask_IterateAnimationFunctions(SysTask *param0, void *param1)\n"
        "{\n"
        "    int v0;\n"
        "    Overlay101_AnimationManager *v1 = param1;\n"
    )
    new_def = (
        "static void SlotsMinigame_SystemTask_IterateAnimationFunctions(SysTask *sysTask, void *aniManPtr)\n"
        "{\n"
        "    int v0;\n"
        "    Overlay101_AnimationManager *v1 = aniManPtr;\n"
    )
    if text.count(old_def) != 1:
        raise SystemExit("function definition not found exactly once")
    text = text.replace(old_def, new_def)

    for old in FUNCTION_RENAMES:
        if re.search(r"\b" + re.escape(old) + r"\b", text):
            raise SystemExit(f"old identifier remains: {old}")

    # The renamed function must no longer contain the old parameter names.
    m = re.search(
        r"static void SlotsMinigame_SystemTask_IterateAnimationFunctions\([^)]*\)\n\{.*?\n\}",
        text,
        re.S,
    )
    if not m:
        raise SystemExit("renamed function body not found")
    body = m.group(0)
    if re.search(r"\bparam[01]\b", body):
        raise SystemExit("old parameter name remains in target function")

    return text, counts


def update_symbols(data):
    missing = [key for key in SYMBOL_KEYS if key not in data]
    if missing:
        raise SystemExit("missing symbol keys: " + ", ".join(missing))

    for key in SYMBOL_KEYS:
        entry = data[key]
        if entry.get("enabled"):
            raise SystemExit(f"{key} is already enabled")
        entry["declaredIn"] = SOURCE
        entry["enabled"] = True

    return data


def main():
    source = read(SOURCE)
    changed_source, counts = rename_source(source)

    symbols_text = read(SYMBOLS)
    symbols = json.loads(symbols_text)
    update_symbols(symbols)
    changed_symbols = json.dumps(symbols, indent=2, ensure_ascii=False) + "\n"

    preview_dir = os.path.join(REPO, "ai-tmp", "preview_16")
    os.makedirs(preview_dir, exist_ok=True)
    with open(os.path.join(preview_dir, SOURCE.replace("/", "__")), "w", encoding="utf-8", newline="") as f:
        f.write(changed_source)
    with open(os.path.join(preview_dir, SYMBOLS), "w", encoding="utf-8", newline="") as f:
        f.write(changed_symbols)

    print("function occurrence counts:", counts)
    print("source line delta:", len(changed_source.splitlines()) - len(source.splitlines()))
    print("symbols entries updated:", len(SYMBOL_KEYS))
    print("wrote preview")

    if not APPLY:
        print("dry run; pass --apply to write")
        return

    write(SOURCE, changed_source)
    write(SYMBOLS, changed_symbols)
    print("wrote", SOURCE)
    print("wrote", SYMBOLS)


if __name__ == "__main__":
    main()
