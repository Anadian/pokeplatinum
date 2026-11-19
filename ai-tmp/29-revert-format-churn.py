#!/usr/bin/env python3
"""Revert formatting-only churn introduced by clang-format 23.

The project's CI uses clang-format 19.  An initial formatting pass with
clang-format 23 removed redundant parentheses and changed brace spacing on
lines that are unrelated to the overlay101 renames.  This script restores those
lines from HEAD while leaving renamed lines untouched.
"""

from __future__ import annotations

import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def normalize(line: str) -> str:
    """Compare lines while ignoring whitespace and parentheses."""
    if '"' in line or "'" in line:
        return line
    return re.sub(r"[\s()]", "", line)


def hunk_range(value: str) -> tuple[int, int]:
    start, _, count = value.partition(",")
    return int(start), int(count) if count else 1


def revert_file(path: str) -> int:
    diff = subprocess.check_output(
        ["git", "-C", str(ROOT), "diff", "-U0", "--", path], text=True
    )
    file_path = ROOT / path
    lines = file_path.read_text().splitlines(keepends=True)
    replacements = []
    old_lines: list[str] = []
    new_lines: list[str] = []
    new_start = 0

    def flush() -> None:
        if not old_lines or len(old_lines) != len(new_lines):
            return
        for index, (old, new) in enumerate(zip(old_lines, new_lines)):
            if old == new or normalize(old) != normalize(new):
                continue
            line_index = new_start - 1 + index
            current = lines[line_index]
            ending = "\n" if current.endswith("\n") else ""
            replacements.append((line_index, old + ending))

    for raw in diff.splitlines():
        if raw.startswith("@@"):
            flush()
            match = re.match(r"@@ -(\S+) \+(\S+) @@", raw)
            assert match is not None
            new_start, _ = hunk_range(match.group(2))
            old_lines = []
            new_lines = []
        elif raw.startswith("---") or raw.startswith("+++"):
            continue
        elif raw.startswith("-"):
            old_lines.append(raw[1:])
        elif raw.startswith("+"):
            new_lines.append(raw[1:])
    flush()

    for line_index, replacement in replacements:
        lines[line_index] = replacement
    if replacements:
        file_path.write_text("".join(lines))
    return len(replacements)


def main() -> None:
    files = subprocess.check_output(
        ["git", "-C", str(ROOT), "diff", "--name-only", "--", "*.c", "*.h"],
        text=True,
    ).split()
    total = 0
    for path in files:
        count = revert_file(path)
        if count:
            print(f"{path}: reverted {count} formatting-only lines")
            total += count
    print(f"total: {total}")


if __name__ == "__main__":
    main()
