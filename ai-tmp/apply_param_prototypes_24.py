#!/usr/bin/env python3
"""Rename parameter names in function prototypes for transform 24."""

import argparse
import importlib.util
import os
import re

REPO = "/home/cameron/dev/pokeplatinum"
TARGET = "src/overlay101/ov101_021D1A28.c"
SPEC = os.path.join(REPO, "ai-tmp/apply_param_renames_24.py")


def load_module():
    spec = importlib.util.spec_from_file_location("param_renames", SPEC)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    mod = load_module()
    path = os.path.join(REPO, TARGET)
    with open(path, "r", encoding="utf-8", newline="") as f:
        lines = f.read().splitlines(keepends=True)

    changed = 0
    for idx, line in enumerate(lines):
        stripped = line.strip()
        if not stripped.endswith(");") or "param" not in line or "(" not in line:
            continue
        sig_line = line.rstrip()
        if sig_line.endswith(';'):
            sig_line = sig_line[:-1]
        func, params = mod.parse_signature([sig_line], 0, 0)
        if func is None:
            continue
        mapping = mod.mapping_for(func, params)
        if not mapping:
            continue
        new_line = line
        for old, new in mapping.items():
            new_line = re.sub(r"\b" + re.escape(old) + r"\b", new, new_line)
        if new_line != line:
            lines[idx] = new_line
            changed += 1
            print(f"{idx + 1}: {func}")

    print(f"total prototype lines: {changed}")
    if args.apply:
        with open(path, "w", encoding="utf-8", newline="") as f:
            f.write("".join(lines))
    else:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
