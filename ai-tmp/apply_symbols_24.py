#!/usr/bin/env python3
"""Append transform-24 rename bookkeeping to symbols.json."""

import argparse
import json
import os
import re
import subprocess

REPO = "/home/cameron/dev/pokeplatinum"
MAP_PATH = os.path.join(REPO, "ai-tmp/23-rename-map.json")
SYMBOLS_PATH = os.path.join(REPO, "symbols.json")
SOURCE = "src/overlay101/ov101_021D1A28.c"
HEADER_101 = "include/overlay101/ov101_021D1A28.h"


def read_text(path):
    with open(path, "r", encoding="utf-8", newline="") as f:
        return f.read()


def git_head_text(rel):
    return subprocess.check_output(
        ["git", "-C", REPO, "show", f"HEAD:{rel}"], text=True
    )


def strip_array(name):
    return re.sub(r"\[[^\]]*\]\s*$", "", name).strip()


def find_declared_in(name):
    """Find the header or source that defines a struct/enum/constant."""
    patterns = [
        re.compile(r"}\s*" + re.escape(name) + r"\s*;"),
        re.compile(r"typedef\s+struct\s+" + re.escape(name) + r"\b"),
        re.compile(r"typedef\s+enum\s+" + re.escape(name) + r"\b"),
    ]
    search_dirs = [os.path.join(REPO, "include"), os.path.join(REPO, "src")]
    hits = []
    for root in search_dirs:
        for dirpath, _, filenames in os.walk(root):
            for filename in filenames:
                if not filename.endswith((".h", ".c")):
                    continue
                path = os.path.join(dirpath, filename)
                try:
                    text = read_text(path)
                except UnicodeDecodeError:
                    continue
                if any(p.search(text) for p in patterns):
                    hits.append(os.path.relpath(path, REPO))
    # Prefer headers, then the main source file.
    hits.sort(key=lambda p: (not p.startswith("include/"), p != SOURCE, p))
    return hits[0] if hits else None


def top_symbol_type(current):
    if current.startswith(("ov101_", "sub_")):
        return "subroutine"
    if current.startswith(("UnkStruct_", "Struct_")):
        return "struct"
    if current.startswith(("Unk_", "Const_")):
        return "constant"
    raise SystemExit(f"cannot infer symbol type for {current}")


def add_entry(symbols, key, original, symbol_type, declared_in=None, defined_in=None):
    if key in symbols:
        return False
    entry = {
        "changeType": "rename",
        "original": original,
        "current": key,
        "symbolType": symbol_type,
    }
    if declared_in:
        entry["declaredIn"] = declared_in
    if defined_in:
        entry["definedIn"] = defined_in
    entry["enabled"] = True
    symbols[key] = entry
    return True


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
            and not stripped.startswith("#")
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


def split_params(raw):
    parts = []
    depth = 0
    start = 0
    for idx, ch in enumerate(raw):
        if ch in "([":
            depth += 1
        elif ch in ")]":
            depth -= 1
        elif ch == "," and depth == 0:
            parts.append(raw[start:idx])
            start = idx + 1
    parts.append(raw[start:])
    return [p.strip() for p in parts if p.strip()]


def param_name(part):
    part = strip_array(part)
    m = re.search(r"([A-Za-z_]\w*)\s*$", part)
    return m.group(1) if m else None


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
    raw = m.group(2).strip()
    if not raw or raw == "void":
        return func, []
    params = []
    for part in split_params(raw):
        params.append((part, param_name(part)))
    return func, params


def parse_functions(text):
    lines = text.splitlines(keepends=True)
    result = []
    for start, end in find_functions(lines):
        func, params = parse_signature(lines, start, end)
        if func:
            result.append((func, params))
    return result


def parse_prototypes(text):
    result = []
    for line in text.splitlines():
        stripped = line.strip()
        if not stripped.endswith(");") or "(" not in stripped:
            continue
        func, params = parse_signature([stripped[:-1]], 0, 0)
        if func:
            result.append((func, params))
    return result


def add_param_entries(symbols, old_funcs, new_funcs):
    added = 0
    if len(old_funcs) != len(new_funcs):
        print(
            f"WARNING: function count differs: old={len(old_funcs)} new={len(new_funcs)}"
        )
    for (old_func, old_params), (new_func, new_params) in zip(old_funcs, new_funcs):
        if len(old_params) != len(new_params):
            print(
                f"WARNING: param count differs for {old_func}/{new_func}: "
                f"{len(old_params)} vs {len(new_params)}"
            )
            continue
        for (_, old_name), (_, new_name) in zip(old_params, new_params):
            if old_name is None or new_name is None:
                continue
            if not re.fullmatch(r"param\d+", old_name):
                continue
            if old_name == new_name:
                continue
            key = f"{new_func}.{new_name}"
            original = f"{old_func}.{old_name}"
            if add_entry(
                symbols,
                key,
                original,
                "param",
                declared_in=SOURCE,
            ):
                added += 1
    return added


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    with open(MAP_PATH, "r", encoding="utf-8") as f:
        entries = json.load(f)["entries"]
    with open(SYMBOLS_PATH, "r", encoding="utf-8", newline="") as f:
        symbols = json.load(f)

    top_entries = [e for e in entries if "." not in e["current"]]
    field_entries = [e for e in entries if "." in e["current"]]
    parent_rename = {e["current"]: e["proposed"] for e in top_entries}

    top_added = 0
    for e in top_entries:
        current = e["current"]
        proposed = e["proposed"]
        old = symbols.get(current, {})
        symbol_type = old.get("symbolType", top_symbol_type(current))
        declared_in = old.get("declaredIn")
        defined_in = old.get("definedIn")
        if not declared_in:
            if symbol_type == "subroutine":
                declared_in = SOURCE
            else:
                declared_in = find_declared_in(proposed)
        if add_entry(
            symbols,
            proposed,
            current,
            symbol_type,
            declared_in=declared_in,
            defined_in=defined_in,
        ):
            top_added += 1

    field_added = 0
    for e in field_entries:
        current = e["current"]
        old_parent, old_field = current.split(".", 1)
        new_parent = parent_rename.get(old_parent, old_parent)
        new_field = strip_array(e["proposed"])
        key = f"{new_parent}.{new_field}"
        parent_entry = symbols.get(new_parent, {})
        declared_in = parent_entry.get("declaredIn")
        if not declared_in:
            declared_in = find_declared_in(new_parent)
        if add_entry(
            symbols,
            key,
            current,
            "member",
            declared_in=declared_in,
        ):
            field_added += 1

    # Chained history for the LuckyStop field.
    chained_added = 0
    if add_entry(
        symbols,
        "Overlay101State.luckyStopActive",
        "Overlay101State.skillStopActive",
        "member",
        declared_in="include/overlay101/struct_ov101_021D13C8.h",
    ):
        chained_added += 1

    # Chained history for the nine reel-task members. The struct itself is
    # covered by the top-level map entry above.
    reel_task_members = [
        "state",
        "done",
        "bounceOffset",
        "bounceFrame",
        "reelIndex",
        "targetOffset",
        "remainingSteps",
        "task",
        "overlayState",
    ]
    for member in reel_task_members:
        if add_entry(
            symbols,
            f"SlotsMinigame_ReelTask.{member}",
            f"UnkStruct_ov101_021D2D88.{member}",
            "member",
            declared_in="include/overlay101/struct_ov101_021D2D88.h",
        ):
            chained_added += 1

    old_text = git_head_text(SOURCE)
    new_text = read_text(os.path.join(REPO, SOURCE))
    old_funcs = parse_functions(old_text)
    new_funcs = parse_functions(new_text)
    param_added = add_param_entries(symbols, old_funcs, new_funcs)

    print(f"top-level entries added: {top_added}")
    print(f"field entries added: {field_added}")
    print(f"chained entries added: {chained_added}")
    print(f"definition parameter entries added: {param_added}")
    print(f"total symbols: {len(symbols)}")

    if args.apply:
        with open(SYMBOLS_PATH, "w", encoding="utf-8", newline="") as f:
            json.dump(symbols, f, indent=2)
            f.write("\n")
    else:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
