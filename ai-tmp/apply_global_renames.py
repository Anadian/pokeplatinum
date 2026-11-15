#!/usr/bin/env python3
"""Apply global identifier renames across src/ and include/."""

import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import rename_map as m

REPO = "/home/cameron/dev/pokeplatinum"

pairs = []
for e in m.ENUMS:
    pairs.append((e["old_type"], e["new_type"]))
    for i in range(e["count"]):
        pairs.append(
            (f"{e['old_member_root']}{i:02d}", f"{e['new_member_root']}{i:02d}")
        )
for old, new in m.TYPE_RENAMES:
    pairs.append((old, new))
for old, new, _, _, _ in m.FUNCTIONS:
    pairs.append((old, new))
for old, new, _, _ in m.TABLES:
    pairs.append((old, new))

# Longer names first so e.g. Literal0To3Enum6764 is handled before
# Literal0To3Enum, and UnkEnum_..._1_ before UnkEnum_...
pairs.sort(key=lambda p: len(p[0]), reverse=True)

WORD = re.compile(r"[A-Za-z0-9_]")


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
        # Identifier boundary check.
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
    changed_files = 0
    changed_occurrences = 0
    for root in ("src", "include"):
        for dirpath, _, filenames in os.walk(os.path.join(REPO, root)):
            for filename in filenames:
                if not filename.endswith((".c", ".h")):
                    continue
                path = os.path.join(dirpath, filename)
                with open(path, "r", encoding="utf-8", newline="") as f:
                    lines = f.read().splitlines(keepends=True)
                file_changed = 0
                for idx, line in enumerate(lines):
                    if line.lstrip().startswith("#include"):
                        continue
                    new_line = line
                    for old, new in pairs:
                        if old in new_line:
                            updated = replace_outside_strings(new_line, old, new)
                            if updated != new_line:
                                file_changed += new_line.count(old) - updated.count(old) if False else 1
                                new_line = updated
                    if new_line != line:
                        lines[idx] = new_line
                        changed_occurrences += 1
                if any(lines[i] != open(path, encoding="utf-8", newline="").read().splitlines(keepends=True)[i] for i in range(len(lines))):
                    with open(path, "w", encoding="utf-8", newline="") as f:
                        f.write("".join(lines))
                    changed_files += 1
                    print(f"{os.path.relpath(path, REPO)}: {file_changed} changed lines")
    print(f"files changed: {changed_files}, lines changed: {changed_occurrences}")


if __name__ == "__main__":
    main()
