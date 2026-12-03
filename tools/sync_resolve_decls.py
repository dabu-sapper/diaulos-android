#!/usr/bin/env python3 -I
"""Resolves the declaration-only conflicts that tools/sync_decomp.py leaves (needs its --diff3 markers).

    tools/sync_resolve_decls.py <file>...

A hunk where the decomp only deleted lines (its new side is a subsequence of its old side) becomes the port's side
minus those of the deleted lines that are declarations. Otherwise a conflict hunk is resolved only when every line on
all three sides is a declaration, a prototype, an #include, a comment or blank. The result is the decomp's new side plus every line the port added (lines in "port" that are not in
the decomp's old side), so port-typed declarations are never dropped silently: where the decomp now declares the same
name differently in a header, the compiler reports the clash and the port's typing moves to that header by hand.
Other hunks are left as they are. Prints the number of hunks resolved and left per file.
"""
import re, sys

DECL = re.compile(r"""^\s*(
      $                                              # blank
    | //.*$ | /\*.*\*/\s*$                           # one-line comment
    | \#\s*include\b.*$
    | extern\b[^{}=]*;\s*(//.*)?$                     # extern declaration
    | (static\s+|const\s+|unsigned\s+|signed\s+|struct\s+)*[A-Za-z_]\w*[\s\*]+\**\s*[A-Za-z_]\w*\s*\([^{}=]*\)\s*;\s*(//.*)?$
)""", re.X)


PROTO = re.compile(r"^\s*(extern\b[^{}=]*;|(?!return\b|else\b|goto\b)[A-Za-z_]\w*([\s\*]+[A-Za-z_]\w*)*[\s\*]+[A-Za-z_]\w*\s*\([^{}=]*\)\s*;)\s*(//.*|/\*.*\*/)?\s*$")


def is_subsequence(small, big):
    it = iter(big)
    return all(any(b == s for b in it) for s in small)


def resolve(lines):
    out, i, done, left = [], 0, 0, 0
    while i < len(lines):
        if not lines[i].startswith("<<<<<<< "):
            out.append(lines[i]); i += 1; continue
        j = i + 1
        ours, base, theirs, sect = [], [], [], "o"
        while not lines[j].startswith(">>>>>>> "):
            l = lines[j]
            if l.startswith("||||||| "):
                sect = "b"
            elif l.startswith("=======") and sect in "ob":
                sect = "t"
            else:
                {"o": ours, "b": base, "t": theirs}[sect].append(l)
            j += 1
        if is_subsequence(theirs, base):
            # the decomp only deleted lines here (inline externs moved to headers): keep the port's side, minus any of
            # the deleted lines it still has verbatim
            gone = {l.strip() for l in base} - {l.strip() for l in theirs}
            out.extend(l for l in ours if not (l.strip() in gone and PROTO.match(l)))
            done += 1
        elif all(DECL.match(l) for l in ours + base + theirs):
            bset = {l.strip() for l in base}
            tset = {l.strip() for l in theirs}
            added = [l for l in ours if l.strip() and l.strip() not in bset and l.strip() not in tset]
            out.extend(added + theirs)
            done += 1
        else:
            out.extend(lines[i:j + 1])
            left += 1
        i = j + 1
    return out, done, left


tot_d = tot_l = 0
for path in sys.argv[1:]:
    with open(path, encoding="utf-8", errors="surrogateescape") as f:
        lines = f.read().split("\n")
    out, d, l = resolve(lines)
    tot_d += d; tot_l += l
    if d:
        with open(path, "w", encoding="utf-8", errors="surrogateescape") as f:
            f.write("\n".join(out))
    if l:
        print(f"{path}: {l} left")
print(f"resolved {tot_d}, left {tot_l}")
