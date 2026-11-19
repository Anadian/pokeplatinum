#!/usr/bin/env python3
"""Add transform-28 rename records to symbols.json."""

from __future__ import annotations

import argparse
import importlib.util
import json
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SYMBOLS = ROOT / "symbols.json"

TARGET_FILES = [
    "include/enums.h",
    *[str(p.relative_to(ROOT)) for p in sorted((ROOT / "include/overlay101").glob("*.h"))],
    *[str(p.relative_to(ROOT)) for p in sorted((ROOT / "src/overlay101").glob("*.c"))],
    "include/struct_defs/struct_0203E348.h",
    "src/unk_0203D1B8.c",
]

spec = importlib.util.spec_from_file_location("symbol_map", ROOT / "ai-tmp/28-symbols-map.py")
symbol_map = importlib.util.module_from_spec(spec)
assert spec.loader is not None
spec.loader.exec_module(symbol_map)


def head_text() -> str:
    return "\n".join(
        subprocess.check_output(["git", "-C", str(ROOT), "show", f"HEAD:{path}"], text=True)
        for path in TARGET_FILES
    )


def all_current_text() -> str:
    return "\n".join((ROOT / path).read_text() for path in TARGET_FILES)


def find_declaration(name: str, text_by_path: dict[str, str]) -> str | None:
    patterns = [
        re.compile(r"}\s*" + re.escape(name) + r"\s*;"),
        re.compile(r"typedef\s+struct\s+" + re.escape(name) + r"\b"),
        re.compile(r"typedef\s+enum\s+" + re.escape(name) + r"\b"),
        re.compile(r"\bextern\b[^;\n]*\b" + re.escape(name) + r"\b"),
        re.compile(r"^[^\n;]*\b" + re.escape(name) + r"\s*\[", re.MULTILINE),
    ]
    hits = [path for path, text in text_by_path.items() if any(p.search(text) for p in patterns)]
    hits.sort(key=lambda path: (not path.startswith("include/"), path))
    return hits[0] if hits else None


def find_definition(name: str, text_by_path: dict[str, str]) -> str | None:
    patterns = [
        re.compile(r"^[A-Za-z_][^\n;]*\b" + re.escape(name) + r"\s*\(", re.MULTILINE),
        re.compile(r"^[^\n;]*\b" + re.escape(name) + r"\s*\[", re.MULTILINE),
    ]
    hits = [path for path, text in text_by_path.items() if any(p.search(text) for p in patterns)]
    hits.sort(key=lambda path: (not path.startswith("src/"), path))
    return hits[0] if hits else None


def find_prototype(name: str, text_by_path: dict[str, str]) -> str | None:
    pattern = re.compile(r"\b" + re.escape(name) + r"\s*\(")
    hits = [
        path
        for path, text in text_by_path.items()
        if path.startswith("include/") and pattern.search(text)
    ]
    hits.sort()
    return hits[0] if hits else None


def infer_metadata(
    new: str,
    symbol_type: str,
    old_entry: dict,
    text_by_path: dict[str, str],
) -> tuple[str | None, str | None]:
    declared = old_entry.get("declaredIn")
    defined = old_entry.get("definedIn")

    if symbol_type in {"member", "field"}:
        parent = new.split(".", 1)[0]
        if not declared:
            declared = find_declaration(parent, text_by_path)
        return declared, None

    if symbol_type == "subroutine":
        if not declared:
            declared = find_prototype(new, text_by_path) or find_definition(new, text_by_path)
        if not defined:
            defined = find_definition(new, text_by_path)
        return declared, defined

    if not declared:
        declared = find_declaration(new, text_by_path)
    if not defined and symbol_type == "constant":
        defined = find_definition(new, text_by_path)
    return declared, defined


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    symbols = json.loads(SYMBOLS.read_text())
    old_text = head_text()
    current_text = all_current_text()
    text_by_path = {path: (ROOT / path).read_text() for path in TARGET_FILES}

    changed = []
    skipped_historical = []
    for key, entry in symbols.items():
        old = entry.get("current", key)
        new = symbol_map.rename_name(old)
        if new == old:
            continue

        if "." in old:
            parent, member = old.split(".", 1)
            exists = bool(
                re.search(r"\b" + re.escape(parent) + r"\b", old_text)
                and re.search(r"\b" + re.escape(member) + r"\b", old_text)
            )
        else:
            exists = bool(re.search(r"\b" + re.escape(old) + r"\b", old_text))

        if not exists:
            skipped_historical.append((old, new))
            continue
        if new in symbols:
            continue
        changed.append((old, new, entry))

    added = 0
    missing_declared = []
    missing_defined = []
    for old, new, old_entry in changed:
        symbol_type = old_entry.get("symbolType", "member")
        declared, defined = infer_metadata(new, symbol_type, old_entry, text_by_path)
        if not declared:
            missing_declared.append((old, new, symbol_type))
        if symbol_type in {"subroutine", "constant"} and not defined:
            missing_defined.append((old, new, symbol_type))

        entry = {
            "changeType": "rename",
            "original": old,
            "current": new,
            "symbolType": symbol_type,
        }
        if declared:
            entry["declaredIn"] = declared
        if defined:
            entry["definedIn"] = defined
        entry["enabled"] = True
        symbols[new] = entry
        added += 1

    print(f"new entries: {added}")
    print(f"historical entries skipped: {len(skipped_historical)}")
    for old, new in skipped_historical:
        print(f"  historical: {old} -> {new}")
    print(f"missing declaredIn: {len(missing_declared)}")
    for row in missing_declared[:40]:
        print("  ", row)
    print(f"missing definedIn: {len(missing_defined)}")
    for row in missing_defined[:40]:
        print("  ", row)
    print(f"total symbols: {len(symbols)}")

    if args.apply:
        with SYMBOLS.open("w", encoding="utf-8", newline="") as f:
            json.dump(symbols, f, indent=2)
            f.write("\n")
        print("wrote symbols.json")
    else:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
