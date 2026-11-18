#!/usr/bin/env python3
"""Parent-scoped field renames for transform 24 using textual struct scoping.

Two passes:
1. Rename field declarations inside the known struct/typedef blocks.
2. Rename member accesses inside functions, scoped by the declared variable type.

This avoids touching unrelated structs that also use names such as unk_00.
"""

import argparse
import os
import re

REPO = "/home/cameron/dev/pokeplatinum"

STRUCT_FILES = [
    "src/overlay101/ov101_021D1A28.c",
    "include/overlay101/struct_ov101_021D13C8.h",
    "include/overlay101/struct_ov101_021D4F58.h",
    "include/overlay101/struct_ov101_021D95C8.h",
    "include/overlay101/struct_ov101_021D95C8_sub1.h",
    "include/overlay101/struct_ov101_021D9784.h",
]

FUNCTION_FILES = [
    "src/overlay101/ov101_021D0D80.c",
    "src/overlay101/ov101_021D1A28.c",
    "src/overlay101/ov101_021D59AC.c",
    "src/overlay101/ov101_021D94D8.c",
]

FIELD_MAP = {
    "Overlay101State": {
        "skillStopActive": "luckyStopActive",
    },
    "SlotsMinigame_Color555": {
        "unk_00_0": "red",
        "unk_00_5": "green",
        "unk_00_10": "blue",
        "unk_00_15": "unused",
    },
    "SlotsMinigame_PaylinePaletteAnimationContext": {
        "unk_00": "unused_00",
        "unk_04": "keyframeIndex",
        "unk_08": "initialized",
        "unk_0C": "waitTimer",
        "unk_10": "unusedPayline",
        "unk_14": "blendAmounts",
        "unk_28": "overlayState",
        "unk_2C": "rawPaletteData",
    },
    "SlotsMinigame_PaylinePaletteKeyframe": {
        "unk_00": "paylineMask",
        "unk_04": "startValue",
        "unk_08": "endValue",
        "unk_0C": "step",
    },
    "SlotsMinigame_PaletteFadeTask": {
        "unk_00": "state",
        "unk_04": "blendAmount",
        "unk_08": "flashPaletteIndex",
        "unk_0C": "overlayState",
    },
    "SlotsMinigame_RawPalletData": {
        "unk_04": "reelWindowNormalPalette",
        "unk_24": "reelWindowHighlightedPalette",
        "unk_44": "bonusMissPalette",
        "unk_64": "bonusWinPalette",
        "unk_84": "reelWindowBlendedPalette",
        "unk_A4": "paylineNormalPalettes",
        "unk_144": "paylineHighlightedPalettes",
        "unk_1E4": "paylineBlendedPalettes",
    },
    "SlotsMinigame_InputSequenceVariant": {
        "unk_00": "buttons",
        "unk_0C": "clefairyStates",
    },
    "SlotsMinigame_SymbolFlagWeights": {
        "unk_00": "symbol2Weights",
        "unk_04": "symbol3Weights",
        "unk_08": "symbol4Weights",
        "unk_0C": "symbol5Weights",
    },
    "SlotsMinigame_WeightPair": {
        "unk_00": "highBitWeight",
        "unk_02": "lowBitWeight",
    },
    "SlotsMinigame_ClefairyVariantWeight": {
        "unk_00": "weight",
        "unk_04": "clefairyVariant",
    },
}


def find_struct_blocks(lines):
    """Yield (start, end, type_name) for typedef struct blocks."""
    i = 0
    while i < len(lines):
        if "typedef struct" in lines[i]:
            j = i
            depth = 0
            while j < len(lines):
                depth += lines[j].count("{") - lines[j].count("}")
                if depth == 0 and "}" in lines[j]:
                    close = lines[j]
                    m = re.search(r"}\s*([A-Za-z_]\w*)\s*;", close)
                    if m:
                        yield i, j, m.group(1)
                    i = j + 1
                    break
                j += 1
            else:
                i += 1
        else:
            i += 1


def rename_struct_decls(lines, type_name, fields):
    changed = 0
    for start, end, found_type in find_struct_blocks(lines):
        if found_type != type_name:
            continue
        for idx in range(start, end + 1):
            line = lines[idx]
            new_line = line
            for old, new in fields.items():
                # Field declaration: last identifier before ':', '[', or ';'.
                pattern = re.compile(
                    r"(\b)" + re.escape(old) + r"(\s*(?:\[[^\]]*\])*\s*(?::|;))"
                )
                new_line = pattern.sub(r"\g<1>" + new + r"\g<2>", new_line)
            if new_line != line:
                lines[idx] = new_line
                changed += 1
    return changed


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


def rename_member_accesses(lines):
    changed = 0
    for start, end in find_functions(lines):
        body = "".join(lines[start : end + 1])
        new_body = body
        for type_name, fields in FIELD_MAP.items():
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

        # Nested WeightPair fields reached through SymbolFlagWeights.
        for weight_field in ("symbol2Weights", "symbol3Weights", "symbol4Weights", "symbol5Weights"):
            new_body = re.sub(
                r"->" + weight_field + r"\.unk_00\b",
                f"->{weight_field}.highBitWeight",
                new_body,
            )
            new_body = re.sub(
                r"->" + weight_field + r"\.unk_02\b",
                f"->{weight_field}.lowBitWeight",
                new_body,
            )

        # ClefairyVariantWeight is indexed as an array in one function.
        new_body = re.sub(
            r"\bv2\[v0\]\.unk_00\b", "v2[v0].weight", new_body
        )
        new_body = re.sub(
            r"\bv2\[v0\]\.unk_04\b", "v2[v0].clefairyVariant", new_body
        )

        # Raw palette data reached through a pointer field.
        for old, new in FIELD_MAP["SlotsMinigame_RawPalletData"].items():
            new_body = re.sub(
                r"rawPaletteData\s*->\s*" + re.escape(old) + r"\b",
                f"rawPaletteData->{new}",
                new_body,
            )

        if new_body != body:
            new_lines = new_body.splitlines(keepends=True)
            lines[start : end + 1] = new_lines
            changed += sum(
                1
                for a, b in zip(body.splitlines(), new_body.splitlines())
                if a != b
            )
    return changed


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    total_decls = 0
    total_accesses = 0

    for rel in STRUCT_FILES:
        path = os.path.join(REPO, rel)
        with open(path, "r", encoding="utf-8", newline="") as f:
            lines = f.read().splitlines(keepends=True)
        before = "".join(lines)
        changed = 0
        for type_name, fields in FIELD_MAP.items():
            changed += rename_struct_decls(lines, type_name, fields)
        after = "".join(lines)
        print(f"{rel}: {changed} struct declaration edits")
        total_decls += changed
        if args.apply and after != before:
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write(after)

    for rel in FUNCTION_FILES:
        path = os.path.join(REPO, rel)
        with open(path, "r", encoding="utf-8", newline="") as f:
            lines = f.read().splitlines(keepends=True)
        before = "".join(lines)
        changed = rename_member_accesses(lines)
        after = "".join(lines)
        print(f"{rel}: {changed} member access edits")
        total_accesses += changed
        if args.apply and after != before:
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write(after)

    print(f"total: {total_decls} struct declaration edits, {total_accesses} member access edits")
    if not args.apply:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
