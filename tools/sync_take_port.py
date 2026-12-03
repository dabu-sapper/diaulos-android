#!/usr/bin/env python3 -I
"""Resolves every remaining diff3 conflict hunk (tools/sync_decomp.py) to the port's side.

    tools/sync_take_port.py [--whole-functions <git rev of the port before the merge>] <file>...

For a sync step whose decomp change is a cleanup (renames, typing raw offsets), the port's side of a hunk both sides
changed is the version that works on the host; the decomp's annotation of those lines is left for port work.
With --whole-functions, a function that had a conflict is taken whole from the port at <rev>, so the decomp's
clean edits elsewhere in it (a local's new type, say) cannot mix with the port's lines. Prints the hunks per file.
"""
import pathlib, subprocess, sys
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from sync_decomp import functions  # noqa: E402

args = sys.argv[1:]
rev = None
if args and args[0] == "--whole-functions":
    rev, args = args[1], args[2:]
root = pathlib.Path(__file__).resolve().parent.parent
total = 0
for f in args:
    lines = open(f, encoding="utf-8", errors="surrogateescape").read().split("\n")
    out, sect, n, kept = [], None, 0, []
    for l in lines:
        if l.startswith("<<<<<<< port"):
            sect = "o"; n += 1; kept.append(len(out)); continue
        if sect in ("o", "b") and l.startswith("||||||| "):
            sect = "b"; continue
        if sect in ("o", "b") and l.startswith("======="):
            sect = "t"; continue
        if sect == "t" and l.startswith(">>>>>>> "):
            sect = None; continue
        if sect in (None, "o"):
            out.append(l)
    text = "\n".join(out)
    whole = []
    if rev and f.endswith(".c"):
        rel = str(pathlib.Path(f).resolve().relative_to(root))
        old = subprocess.run(["git", "-C", str(root), "show", f"{rev}:{rel}"], capture_output=True,
                             text=True, errors="surrogateescape").stdout
        of, nf = functions(old), functions(text)
        offs = [len("\n".join(out[:k])) for k in kept]
        for name, (s, e) in sorted(nf.items(), key=lambda kv: -kv[1][0]):
            if name in of and any(s <= o <= e for o in offs):
                text = text[:s] + old[of[name][0]:of[name][1]] + text[e:]
                whole.append(name)
    open(f, "w", encoding="utf-8", errors="surrogateescape").write(text)
    total += n
    print(f"{f}: {n}" + (f" (whole from the port: {', '.join(whole)})" if whole else ""))
print(f"{total} hunks kept on the port's side")
