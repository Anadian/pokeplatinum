#!/usr/bin/env python3
"""Apply invocation 12's high / medium-high Slots Minigame renames."""

import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(__file__))
import rename_map_12 as m

REPO = "/home/cameron/dev/pokeplatinum"
APPLY = "--apply" in sys.argv

TARGETS = [
    m.SOURCE,
    m.HEADER,
    m.STRUCT_93D4_HEADER,
    m.OVERLAY_STATE_HEADER,
    m.OV101_1A28_HEADER,
    m.OV101_1A28_SOURCE,
]


def read(rel):
    with open(os.path.join(REPO, rel), "r", encoding="utf-8", newline="") as f:
        return f.read()


def write(rel, text):
    with open(os.path.join(REPO, rel), "w", encoding="utf-8", newline="") as f:
        f.write(text)


def word_re(old):
    return re.compile(r"\b" + re.escape(old) + r"\b")


def replace_word(text, old, new):
    return word_re(old).sub(new, text)


def replace_global(text, old, new):
    """Replace a word outside preprocessor include lines."""
    lines = text.splitlines(keepends=True)
    rx = word_re(old)
    for i, line in enumerate(lines):
        if line.lstrip().startswith("#include"):
            continue
        lines[i] = rx.sub(new, line)
    return "".join(lines)


def replace_struct_block(text, group):
    """Rename the fields declared in one typedef struct block."""
    new_type = group["new_type"]
    pattern = re.compile(
        r"(typedef struct(?: [A-Za-z_][A-Za-z0-9_]*)? \{)([^}]*)(\} "
        + re.escape(new_type)
        + r";)",
        re.DOTALL,
    )

    def repl(match):
        body = match.group(2)
        for old, new in group["fields"]:
            body = word_re(old).sub(new, body)
        return match.group(1) + body + match.group(3)

    text, count = pattern.subn(repl, text)
    if count != 1:
        raise SystemExit(
            f"expected exactly one struct block for {new_type}, found {count}"
        )
    return text


def find_functions(lines):
    """Find top-level function definitions with their body ranges."""
    funcs = []
    i = 0
    while i < len(lines):
        line = lines[i]
        stripped = line.strip()
        if (
            line
            and not line[0].isspace()
            and line.rstrip().endswith(")")
            and "(" in line
            and not stripped.startswith("typedef")
        ):
            j = i + 1
            while j < len(lines) and not lines[j].strip():
                j += 1
            if j < len(lines) and lines[j].strip() == "{":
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


def function_name(signature_line):
    matches = re.findall(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(", signature_line)
    return matches[-1] if matches else None


def replace_member_accesses(text):
    """Rename member accesses inside functions, scoped by declared variable type."""
    lines = text.splitlines(keepends=True)
    local_types = {
        group["new_type"]: dict(group["fields"]) for group in m.STRUCT_FIELD_GROUPS
    }
    for start, end in find_functions(lines):
        body = "".join(lines[start : end + 1])
        new_body = body
        for type_name, fields in local_types.items():
            var_names = set()
            for pat in (
                r"\b" + re.escape(type_name) + r"\s*\*\s*(\w+)",
                r"\b" + re.escape(type_name) + r"\s+(\w+)",
            ):
                var_names.update(re.findall(pat, body))
            for var in var_names:
                for old, new in fields.items():
                    new_body = re.sub(
                        r"\b"
                        + re.escape(var)
                        + r"\s*->\s*"
                        + re.escape(old)
                        + r"\b",
                        f"{var}->{new}",
                        new_body,
                    )
                    new_body = re.sub(
                        r"\b"
                        + re.escape(var)
                        + r"\s*\.\s*"
                        + re.escape(old)
                        + r"\b",
                        f"{var}.{new}",
                        new_body,
                    )
        if new_body != body:
            lines[start : end + 1] = new_body.splitlines(keepends=True)
    return "".join(lines)


def replace_params_in_text(text, function, params):
    """Replace parameter names in prototypes and definitions of one function."""
    lines = text.splitlines(keepends=True)
    func_rx = re.compile(r"\b" + re.escape(function) + r"\s*\(")

    # Prototypes and header declarations are single top-level lines ending in ';'.
    for i, line in enumerate(lines):
        if line and not line[0].isspace() and line.rstrip().endswith(";"):
            if func_rx.search(line):
                for old, new in params:
                    line = word_re(old).sub(new, line)
                lines[i] = line

    # Function definitions. The body range includes the signature line.
    for start, end in find_functions(lines):
        name = function_name(lines[start])
        if name != function:
            continue
        body = "".join(lines[start : end + 1])
        for old, new in params:
            body = word_re(old).sub(new, body)
        lines[start : end + 1] = body.splitlines(keepends=True)

    return "".join(lines)


def build_symbol_entries():
    entries = {}

    for old, new in m.TYPE_RENAMES:
        declared = m.STRUCT_93D4_HEADER if old == "UnkStruct_ov101_021D93D4" else m.SOURCE
        entries[new] = {
            "changeType": "rename",
            "original": old,
            "current": new,
            "symbolType": "struct",
            "declaredIn": declared,
            "enabled": True,
        }

    for old, new in m.FUNCTION_RENAMES:
        # The old bonus-payout-number function already occupies the
        # SlotsMinigame_Play_WinLineAnimation_Init key in symbols.json. Keep that
        # historical entry and key the new win-line init entry by its old name,
        # matching the existing TriggerSlotsMinigame precedent.
        key = old if (old, new) == ("ov101_021D7B34", "SlotsMinigame_Play_WinLineAnimation_Init") else new
        entries[key] = {
            "changeType": "rename",
            "original": old,
            "current": new,
            "symbolType": "subroutine",
            "declaredIn": m.SOURCE,
            "enabled": True,
        }

    for old, new in m.TABLE_RENAMES:
        entries[new] = {
            "changeType": "rename",
            "original": old,
            "current": new,
            "symbolType": "constant",
            "declaredIn": m.SOURCE,
            "enabled": True,
        }

    for group in m.STRUCT_FIELD_GROUPS:
        for old_field, new_field in group["fields"]:
            key = f"{group['new_type']}.{new_field}"
            entries[key] = {
                "changeType": "rename",
                "original": f"{group['old_type']}.{old_field}",
                "current": key,
                "symbolType": "member",
                "declaredIn": group["declaredIn"],
                "enabled": True,
            }

    for old_field, new_field in m.GLOBAL_FIELD_RENAMES:
        key = f"Overlay101State.{new_field}"
        entries[key] = {
            "changeType": "rename",
            "original": f"Overlay101State.{old_field}",
            "current": key,
            "symbolType": "member",
            "declaredIn": m.OVERLAY_STATE_HEADER,
            "enabled": True,
        }

    for group in m.PARAM_GROUPS:
        for old_param, new_param in group["params"]:
            key = f"{group['function']}.{new_param}"
            entry = {
                "changeType": "rename",
                "original": f"{group['function']}.{old_param}",
                "current": key,
                "symbolType": "param",
                "declaredIn": group["declaredIn"],
                "enabled": True,
            }
            defined_in = group.get("definedIn")
            if defined_in and defined_in != group["declaredIn"]:
                entry["definedIn"] = defined_in
            entries[key] = entry

    return entries


def main():
    original = {rel: read(rel) for rel in TARGETS}
    changed = {rel: original[rel] for rel in TARGETS}

    # Global identifier renames. Order is significant for the two collision
    # hazards described in rename_map_12.py.
    for old, new in m.TYPE_RENAMES:
        for rel in TARGETS:
            changed[rel] = replace_global(changed[rel], old, new)
    for old, new in m.FUNCTION_RENAMES:
        for rel in TARGETS:
            changed[rel] = replace_global(changed[rel], old, new)
    for old, new in m.TABLE_RENAMES:
        for rel in TARGETS:
            changed[rel] = replace_global(changed[rel], old, new)
    for old, new in m.GLOBAL_FIELD_RENAMES:
        for rel in TARGETS:
            changed[rel] = replace_global(changed[rel], old, new)

    # Struct field declarations, then scoped member accesses.
    for group in m.STRUCT_FIELD_GROUPS:
        changed[m.SOURCE if group["declaredIn"] == m.SOURCE else group["declaredIn"]] = (
            replace_struct_block(
                changed[m.SOURCE if group["declaredIn"] == m.SOURCE else group["declaredIn"]],
                group,
            )
        )
    changed[m.SOURCE] = replace_member_accesses(changed[m.SOURCE])

    # Parameter names.
    for group in m.PARAM_GROUPS:
        for rel in TARGETS:
            if rel in (m.HEADER, m.OV101_1A28_HEADER, m.SOURCE, m.OV101_1A28_SOURCE):
                changed[rel] = replace_params_in_text(
                    changed[rel], group["function"], group["params"]
                )

    # Build and validate symbols.json additions before writing anything.
    with open(os.path.join(REPO, "symbols.json"), "r", encoding="utf-8") as f:
        symbols = json.load(f)
    new_entries = build_symbol_entries()
    duplicates = sorted(set(new_entries) & set(symbols))
    if duplicates:
        raise SystemExit("duplicate symbols.json keys: " + ", ".join(duplicates))

    print("planned symbol entries:", len(new_entries))
    for rel in TARGETS:
        diff_lines = sum(
            1
            for a, b in zip(original[rel].splitlines(), changed[rel].splitlines())
            if a != b
        )
        extra = abs(len(changed[rel].splitlines()) - len(original[rel].splitlines()))
        print(f"{rel}: {diff_lines} changed lines ({extra} line-count delta)")

    if "--dump" in sys.argv:
        outdir = os.path.join(REPO, "ai-tmp", "preview_12")
        os.makedirs(outdir, exist_ok=True)
        for rel, text in changed.items():
            path = os.path.join(outdir, rel.replace("/", "__"))
            with open(path, "w", encoding="utf-8", newline="") as f:
                f.write(text)
        print("dumped previews to ai-tmp/preview_12")

    if not APPLY:
        print("dry run; pass --apply to write")
        return

    for rel in TARGETS:
        if changed[rel] != original[rel]:
            write(rel, changed[rel])

    symbols.update(new_entries)
    with open(os.path.join(REPO, "symbols.json"), "w", encoding="utf-8") as f:
        json.dump(symbols, f, indent=2, ensure_ascii=False)
        f.write("\n")

    print("wrote", len([rel for rel in TARGETS if changed[rel] != original[rel]]), "files")
    print("wrote symbols.json")


if __name__ == "__main__":
    main()
