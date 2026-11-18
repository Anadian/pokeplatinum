#!/usr/bin/env python3
"""Update ai-tmp/logging.json for transform 24."""

import argparse
import importlib.util
import json
import os
from datetime import datetime, timezone

REPO = "/home/cameron/dev/pokeplatinum"
LOG_PATH = os.path.join(REPO, "ai-tmp/logging.json")
SYMBOL_SCRIPT = os.path.join(REPO, "ai-tmp/apply_symbols_24.py")

FILES = [
    "src/overlay101/ov101_021D1A28.c",
    "src/overlay101/ov101_021D59AC.c",
]


def load_symbol_module():
    spec = importlib.util.spec_from_file_location("symbols24", SYMBOL_SCRIPT)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def function_ranges(mod, rel):
    path = os.path.join(REPO, rel)
    with open(path, "r", encoding="utf-8", newline="") as f:
        lines = f.read().splitlines()
    ranges = []
    for start, end in mod.find_functions([line + "\n" for line in lines]):
        func, _ = mod.parse_signature([line + "\n" for line in lines], start, end)
        if func:
            ranges.append((func, start + 1, end + 1))
    return lines, ranges


def enclosing_function(ranges, line_no):
    for func, start, end in ranges:
        if start <= line_no <= end:
            return func
    return None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    mod = load_symbol_module()
    with open(LOG_PATH, "r", encoding="utf-8") as f:
        entries = json.load(f)

    file_data = {}
    for rel in FILES:
        file_data[rel] = function_ranges(mod, rel)

    # Re-anchor every existing entry to the current function body.
    by_key = {}
    for entry in entries:
        key = (entry["file"], entry["function"], entry["macro"])
        by_key.setdefault(key, []).append(entry)

    updated = 0
    for (rel, func_name, macro), group in by_key.items():
        lines, ranges = file_data[rel]
        match = [r for r in ranges if r[0] == func_name]
        if not match:
            print(f"WARNING: function not found: {rel} {func_name}")
            continue
        _, start, end = match[0]
        occurrences = [
            idx + 1
            for idx in range(start - 1, min(end, len(lines)))
            if macro + "(" in lines[idx]
        ]
        for entry, line_no in zip(group, occurrences):
            if entry["line"] != line_no:
                entry["line"] = line_no
                updated += 1
        if len(group) > len(occurrences):
            print(
                f"WARNING: only {len(occurrences)} {macro} occurrences for "
                f"{len(group)} entries in {rel} {func_name}"
            )

    # Rebuild the direct LOG entries from the current source.
    entries = [e for e in entries if e.get("macro") != "LOG"]
    timestamp = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ")
    existing = {(e["file"], e["line"], e["macro"]) for e in entries}
    added = 0
    for rel in FILES:
        lines, ranges = file_data[rel]
        for idx, line in enumerate(lines, 1):
            if not any(
                marker in line
                for marker in ('LOG("SYMBOLDBG', 'LOG("BONUSDBG', 'LOG("CLEFAIRYDBG')
            ):
                continue
            func = enclosing_function(ranges, idx)
            if func is None:
                print(f"WARNING: no function for {rel}:{idx}")
                continue
            key = (rel, idx, "LOG")
            if key in existing:
                continue
            entries.append(
                {
                    "file": rel,
                    "line": idx,
                    "function": func,
                    "macro": "LOG",
                    "added": timestamp,
                }
            )
            existing.add(key)
            added += 1

    entries.sort(key=lambda e: (e["file"], e["line"], e["macro"]))
    print(f"re-anchored entries: {updated}")
    print(f"new LOG entries: {added}")
    print(f"total entries: {len(entries)}")

    if args.apply:
        with open(LOG_PATH, "w", encoding="utf-8", newline="") as f:
            json.dump(entries, f, indent=2)
            f.write("\n")
    else:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
