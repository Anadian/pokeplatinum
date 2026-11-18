#!/usr/bin/env python3
"""Parent-scoped struct-field renames for transform 24, using libclang."""

import argparse
import ctypes
import difflib
import json
import os
import shlex
import subprocess

import clang.cindex as ci
from clang.cindex import conf

REPO = "/home/cameron/dev/pokeplatinum"
BUILD = os.path.join(REPO, "build")
TMP = "/tmp/opencode"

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

SOURCES = [
    "src/overlay101/ov101_021D0D80.c",
    "src/overlay101/ov101_021D1A28.c",
    "src/overlay101/ov101_021D59AC.c",
    "src/overlay101/ov101_021D94D8.c",
]


def presumed_location(loc):
    fname = ctypes.c_char_p()
    line = ctypes.c_uint()
    col = ctypes.c_uint()
    conf.lib.clang_getPresumedLocation(
        loc, ctypes.byref(fname), ctypes.byref(line), ctypes.byref(col)
    )
    if not fname.value:
        return None
    path = fname.value.decode("utf-8", "replace").replace("\\", "/")
    path = os.path.normpath(path)
    try:
        rel = os.path.relpath(path, REPO)
    except ValueError:
        return None
    if not (rel.startswith("src/") or rel.startswith("include/")):
        return None
    return rel, line.value, col.value


SOURCE_LINES = {}


def get_source_lines(rel):
    if rel not in SOURCE_LINES:
        with open(os.path.join(REPO, rel), "r", encoding="utf-8", newline="") as f:
            SOURCE_LINES[rel] = f.read().splitlines()
    return SOURCE_LINES[rel]


def map_token_location(tok, pre_lines):
    spell = tok.location
    ploc = presumed_location(spell)
    if ploc is None:
        return None
    file_rel, orig_line, _ = ploc
    if spell.line - 1 < 0 or spell.line - 1 >= len(pre_lines):
        return None
    pre_line = pre_lines[spell.line - 1]
    orig_lines = get_source_lines(file_rel)
    if orig_line - 1 < 0 or orig_line - 1 >= len(orig_lines):
        return None
    orig_line_text = orig_lines[orig_line - 1]

    pcol = spell.column - 1
    sm = difflib.SequenceMatcher(None, orig_line_text, pre_line, autojunk=False)
    mapped = None
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if j1 <= pcol < j2:
            if tag == "equal":
                mapped = i1 + (pcol - j1) + 1
            break
    if mapped is None:
        needle = tok.spelling
        first = orig_line_text.find(needle)
        if first >= 0 and orig_line_text.find(needle, first + 1) < 0:
            mapped = first + 1
        else:
            return None
    return file_rel, orig_line, mapped


def preprocess(entry, out_path):
    args = shlex.split(entry["command"])
    new_args = []
    i = 0
    while i < len(args):
        a = args[i]
        if a == "-o":
            i += 2
            continue
        if a == "-c":
            i += 1
            continue
        if a == "-MD" or a.startswith("-MD"):
            i += 1
            continue
        new_args.append(a)
        i += 1
    new_args += ["-E", "-o", out_path]
    proc = subprocess.run(new_args, cwd=BUILD, capture_output=True, text=True)
    if proc.returncode != 0:
        raise RuntimeError(
            f"preprocess failed for {entry['file']}\n{proc.stdout}\n{proc.stderr}"
        )


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--apply", action="store_true")
    args = parser.parse_args()

    compile_commands = json.load(open(os.path.join(BUILD, "compile_commands.json")))
    edits = {}

    for rel in SOURCES:
        entry = None
        for e in compile_commands:
            if os.path.normpath(os.path.join(BUILD, e["file"])) == os.path.join(REPO, rel):
                entry = e
                break
        if entry is None:
            raise RuntimeError(f"no compile command for {rel}")

        out_path = os.path.join(TMP, "pre24_" + os.path.basename(rel) + ".i")
        preprocess(entry, out_path)
        with open(out_path, "r", encoding="utf-8", errors="replace") as f:
            pre_lines = f.read().splitlines()
        index = ci.Index.create()
        tu = index.parse(
            out_path,
            args=["-x", "c", "-Wno-everything"],
            options=ci.TranslationUnit.PARSE_DETAILED_PROCESSING_RECORD,
        )

        for cursor in tu.cursor.walk_preorder():
            field = None
            loc = None
            if cursor.kind == ci.CursorKind.FIELD_DECL:
                field = cursor
                loc = cursor.location
            elif cursor.kind == ci.CursorKind.MEMBER_REF_EXPR:
                field = cursor.referenced
                if field is not None:
                    for tok in cursor.get_tokens():
                        if tok.spelling == field.spelling:
                            loc = tok.location
                if loc is None:
                    continue
            else:
                continue

            if field is None or field.kind != ci.CursorKind.FIELD_DECL:
                continue
            parent = field.semantic_parent
            if parent is None:
                continue
            parent_name = parent.spelling
            old = field.spelling
            if parent_name not in FIELD_MAP:
                continue
            new = FIELD_MAP[parent_name].get(old)
            if new is None:
                continue

            if cursor.kind == ci.CursorKind.MEMBER_REF_EXPR:
                tok = None
                for t in cursor.get_tokens():
                    if t.spelling == field.spelling:
                        tok = t
                if tok is None:
                    continue
                mapped = map_token_location(tok, pre_lines)
                if mapped is None:
                    continue
                file_rel, line, col = mapped
            else:
                ploc = presumed_location(loc)
                if ploc is None:
                    continue
                file_rel, line, col = ploc

            key = (file_rel, line, col)
            val = (old, new)
            if key in edits and edits[key] != val:
                raise RuntimeError(f"conflicting edit at {key}: {edits[key]} vs {val}")
            edits[key] = val

    by_file_edits = {}
    for (file_rel, line, col), (old, new) in edits.items():
        by_file_edits.setdefault(file_rel, []).append((line, col, old, new))

    total = 0
    for file_rel, file_edits in sorted(by_file_edits.items()):
        path = os.path.join(REPO, file_rel)
        with open(path, "r", encoding="utf-8", newline="") as f:
            text = f.read()
        lines = text.splitlines(keepends=True)
        file_edits.sort(key=lambda x: (x[0], x[1]), reverse=True)
        changed = 0
        for line, col, old, new in file_edits:
            idx = line - 1
            if idx < 0 or idx >= len(lines):
                raise RuntimeError(f"{file_rel}:{line}: line out of range")
            s = lines[idx]
            start = col - 1
            if s[start : start + len(old)] != old:
                raise RuntimeError(
                    f"{file_rel}:{line}:{col}: expected {old!r}, got {s[start:start+len(old)]!r} in {s!r}"
                )
            before = s[start - 1] if start > 0 else ""
            after = s[start + len(old)] if start + len(old) < len(s) else ""
            if before and (before.isalnum() or before == "_"):
                raise RuntimeError(f"{file_rel}:{line}:{col}: no left boundary for {old}")
            if after and (after.isalnum() or after == "_"):
                raise RuntimeError(f"{file_rel}:{line}:{col}: no right boundary for {old}")
            lines[idx] = s[:start] + new + s[start + len(old) :]
            changed += 1
        print(f"{file_rel}: {changed} field edits")
        total += changed
        if args.apply:
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write("".join(lines))

    print(f"total field edits: {total}")
    if not args.apply:
        print("dry run; pass --apply to write")


if __name__ == "__main__":
    main()
