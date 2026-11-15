#!/usr/bin/env python3
"""Rename member accesses for typedef'd structs defined in .c files."""

import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import rename_map as m

REPO = "/home/cameron/dev/pokeplatinum"

LOCAL_TYPES = {
    group["new_parent"]: dict(group["fields"]) for group in m.FIELD_GROUPS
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


def main():
    files = [
        "src/overlay101/ov101_021D0D80.c",
        "src/overlay101/ov101_021D1A28.c",
        "src/overlay101/ov101_021D59AC.c",
        "src/overlay101/ov101_021D7E48.c",
        "src/overlay101/ov101_021D94D8.c",
    ]
    total = 0
    for rel in files:
        path = os.path.join(REPO, rel)
        with open(path, "r", encoding="utf-8", newline="") as f:
            lines = f.read().splitlines(keepends=True)
        changed = 0
        for start, end in find_functions(lines):
            body = "".join(lines[start : end + 1])
            new_body = body
            for type_name, fields in LOCAL_TYPES.items():
                # Pointer and value declarations, including parameters.
                var_names = set()
                for pat in (
                    r"\b" + re.escape(type_name) + r"\s*\*\s*(\w+)",
                    r"\b" + re.escape(type_name) + r"\s+(\w+)",
                ):
                    var_names.update(re.findall(pat, body))
                for var in var_names:
                    for old, new in fields.items():
                        new_body = re.sub(
                            r"\b" + re.escape(var) + r"\s*->\s*" + re.escape(old) + r"\b",
                            f"{var}->{new}",
                            new_body,
                        )
                        new_body = re.sub(
                            r"\b" + re.escape(var) + r"\s*\.\s*" + re.escape(old) + r"\b",
                            f"{var}.{new}",
                            new_body,
                        )
            if new_body != body:
                # Replace the function's lines.
                new_lines = new_body.splitlines(keepends=True)
                lines[start : end + 1] = new_lines
                changed += sum(
                    1
                    for a, b in zip(body.splitlines(), new_body.splitlines())
                    if a != b
                )
        if changed:
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write("".join(lines))
        print(f"{rel}: {changed} changed lines")
        total += changed
    print(f"total: {total}")


if __name__ == "__main__":
    main()
