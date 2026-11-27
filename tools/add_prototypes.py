#!/usr/bin/env python3
"""Declares the functions each game source calls without a declaration in scope.

The decomp was written for IDO (gnu89), where an undeclared call is an implicit `int f()`. On a 64-bit host an
implicit int return truncates every returned pointer, and C99 compilers reject the call outright. For each
"call to undeclared function" diagnostic in build/syntax/*.log (tools/syntax_check.sh), this inserts a prototype copied
from the function's definition (tools/collect_func_defs.py, build/defs.json) below the file's top-level #includes.
Types the calling file may not know are spelled as their SDK/builtin equivalents (record pointers become void*); when a
parameter cannot be spelled that way the declaration is left unprototyped (`T f();`), which keeps the correct return
type. Functions with no C definition are listed for manual handling.

Usage: tools/add_prototypes.py [--dry-run]
"""
import json, re, sys, pathlib, collections
root = pathlib.Path(__file__).resolve().parent.parent
defs = json.load(open(root / "build/defs.json"))
need = collections.defaultdict(set)
for log in (root / "build/syntax").glob("*.log"):
    for line in log.read_text(errors="replace").splitlines():
        m = re.match(r"(game/[^:]+\.c):\d+:\d+: error: call to undeclared function '([^']+)'", line)
        if m:
            need[m.group(1)].add(m.group(2))
MARK = "// Prototypes of functions defined in other files (from their definitions; tools/add_prototypes.py)"
missing = collections.defaultdict(list)
dry = "--dry-run" in sys.argv
edited = 0
for src, fns in sorted(need.items()):
    lines = []
    for fn in sorted(fns):
        d = defs.get(fn)
        if d is None:
            missing[fn].append(src)
            continue
        ret = d["ret_basic"] or "void*"
        if d["noproto"]:
            lines.append(f"{ret} {fn}();")
        elif None in d["params_basic"]:
            lines.append(f"{ret} {fn}(); // parameters of a type this file does not declare")
        else:
            ps = list(d["params_basic"]) or ["void"]
            if d["variadic"]:
                ps.append("...")
            lines.append(f"{ret} {fn}({', '.join(ps)});")
    if not lines:
        continue
    path = root / src
    text = path.read_text()
    src_lines = text.split("\n")
    # after the last #include before any other code
    ins = 0
    for i, l in enumerate(src_lines):
        s = l.strip()
        if s.startswith("#include"):
            ins = i + 1
        elif s and not s.startswith("//") and not s.startswith("/*") and not s.startswith("*"):
            break
    if MARK in text:
        # extend the existing block
        j = src_lines.index(MARK)
        k = j + 1
        while k < len(src_lines) and src_lines[k].strip():
            k += 1
        have = set(src_lines[j + 1:k])
        add = [l for l in lines if l not in have]
        src_lines[k:k] = add
    else:
        src_lines[ins:ins] = ["", MARK] + lines + [""] if ins else [MARK] + lines + [""]
    if not dry:
        path.write_text("\n".join(src_lines))
    edited += 1
print(f"edited {edited} files")
for fn, srcs in sorted(missing.items()):
    print(f"no C definition: {fn} ({len(srcs)} files, e.g. {srcs[0]})")
