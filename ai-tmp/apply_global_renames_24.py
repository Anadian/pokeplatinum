#!/usr/bin/env python3
"""Apply the top-level medium+ renames from ai-tmp/23-rename-map.json.

Only src/ and include/ files are touched.  Include directives and string
literals are left alone.  Pass --apply to write; the default is a dry run.
"""

import argparse
import json
import os
import re

REPO = "/home/cameron/dev/pokeplatinum"
MAP_PATH = os.path.join(REPO, "ai-tmp/23-rename-map.json")

# Files found by word-boundary search for the top-level old names in the map.
TARGET_FILES = [
    "include/overlay101/const_ov101_021D95C8.h",
    "include/overlay101/const_ov101_021D9784.h",
    "include/overlay101/ov101_021D1A28.h",
    "include/overlay101/struct_ov101_021D13C8.h",
    "include/overlay101/struct_ov101_021D2D88.h",
    "include/overlay101/struct_ov101_021D95C8.h",
    "include/overlay101/struct_ov101_021D95C8_sub1.h",
    "include/overlay101/struct_ov101_021D9784.h",
    "src/overlay101/ov101_021D0D80.c",
    "src/overlay101/ov101_021D1A28.c",
    "src/overlay101/ov101_021D59AC.c",
    "src/overlay101/ov101_021D94D8.c",
]

WORD = re.compile(r"[A-Za-z0-9_]")


def load_pairs():
    data = json.load(open(MAP_PATH, encoding="utf-8"))["entries"]
    pairs = []
    for entry in data:
        old = entry["current"]
        new = entry["proposed"]
        if "." in old:
            continue
        if not re.fullmatch(r"[A-Za-z_]\w*", old):
            raise SystemExit(f"unexpected top-level old name: {old!r}")
        if not re.fullmatch(r"[A-Za-z_]\w*", new):
            raise SystemExit(f"unexpected top-level new name: {new!r}")
        pairs.append((old, new))
    # Longest first, then deterministic order.
    pairs.sort(key=lambda p: (-len(p[0]), p[0]))
    return pairs


def replace_outside_strings(line, old, new):
    out = []
    i = 0
    n = len(line)
    quote = None
    while i < n:
        ch = line[i]
        if quote is not None:
            out.append(ch)
            if ch == "\\" and i + 1 < n:
                out.append(line[i + 1])
                i += 2
                continue
            if ch == quote:
                quote = None
            i += 1
            continue
        if ch in ('"', "'"):
            quote = ch
            out.append(ch)
            i += 1
            continue
        if line.startswith(old, i):
            before = line[i - 1] if i > 0 else ""
            after = line[i + len(old)] if i + len(old) < n else ""
            if not (before and WORD.match(before)) and not (after and WORD.match(after)):
                out.append(new)
                i += len(old)
                continue
        out.append(ch)
        i += 1
    return "".join(out)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    pairs = load_pairs()
    total_lines = 0
    total_replacements = 0
    for rel in TARGET_FILES:
        path = os.path.join(REPO, rel)
        with open(path, "r", encoding="utf-8", newline="") as f:
            original_text = f.read()
        lines = original_text.splitlines(keepends=True)
        changed_lines = 0
        replacements = 0
        for idx, line in enumerate(lines):
            if line.lstrip().startswith("#include"):
                continue
            new_line = line
            for old, new in pairs:
                if old not in new_line:
                    continue
                before = new_line
                new_line = replace_outside_strings(new_line, old, new)
                if new_line != before:
                    replacements += 1
            if new_line != line:
                lines[idx] = new_line
                changed_lines += 1
        new_text = "".join(lines)
        if new_text != original_text:
            total_lines += changed_lines
            total_replacements += replacements
            print(f"{rel}: {changed_lines} lines, {replacements} replacement passes")
            if args.apply:
                with open(path, "w", encoding="utf-8", newline="") as f:
                    f.write(new_text)
        else:
            print(f"{rel}: unchanged")

    print(f"total: {total_lines} changed lines, {total_replacements} replacement passes")
    if not args.apply:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
