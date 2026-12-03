#!/usr/bin/env python3 -I
"""Three-way merges the decomp's changes between two pokestadiumgs commits into the vendored copy in game/.

    tools/sync_decomp.py <pokestadiumgs checkout> <from commit> <to commit>

For every file the decomp changed between <from> and <to> (renames detected), the port's copy in game/ is "ours",
the decomp at <from> is the base and the decomp at <to> is "theirs". Port edits (`// PORT:` lines, host-struct
typing, intptr_t widening) survive wherever the decomp did not touch the same lines; where both sides changed the same
lines the file is left with conflict markers for a person (or Claude) to resolve by hand. Nothing ever silently takes
the decomp side of a port-modified hunk.

Renamed files are moved in game/ (and in cmake/strict_sources.txt) before merging. A file the decomp deleted is
deleted only if the port never modified it; otherwise it is reported.

Afterwards: resolve conflicts (`git diff --name-only --diff-filter=U` does not apply, grep for '<<<<<<<'), update
game/UPSTREAM.md, rebuild the decomp at <to> (make extract && make rom) and run tools/regen_generated.sh.
"""
import pathlib, subprocess, sys

root = pathlib.Path(__file__).resolve().parent.parent
game = root / "game"
# decomp path prefix -> port path prefix
MAPPED = ("src/", "include/", "lib/ultralib/")


def git(repo, *args, binary=False):
    out = subprocess.run(["git", "-C", str(repo), *args], check=True, capture_output=True)
    return out.stdout if binary else out.stdout.decode()


def blob(repo, rev, path):
    return git(repo, "show", f"{rev}:{path}", binary=True)


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    decomp, frm, to = pathlib.Path(sys.argv[1]), sys.argv[2], sys.argv[3]
    tmp = root / "build" / "sync_tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    changes = git(decomp, "diff", "--name-status", "-M", frm, to, "--",
                  *[p.rstrip("/") for p in MAPPED]).splitlines()
    strict = root / "cmake/strict_sources.txt"
    strict_text = strict.read_text() if strict.exists() else ""
    clean, conflicted, added, deleted, kept, renamed = [], [], [], [], [], []
    for line in changes:
        parts = line.split("\t")
        st = parts[0][0]
        if st == "R":
            old, new = parts[1], parts[2]
        else:
            old = new = parts[1]
        ours_old, ours_new = game / old, game / new
        if st == "A":
            if ours_new.exists():
                conflicted.append(f"{new} (added by the decomp, already exists in the port)")
                continue
            ours_new.parent.mkdir(parents=True, exist_ok=True)
            ours_new.write_bytes(blob(decomp, to, new))
            added.append(new)
            continue
        if st == "D":
            if not ours_old.exists():
                continue
            if ours_old.read_bytes() == blob(decomp, frm, old):
                ours_old.unlink()
                deleted.append(old)
            else:
                kept.append(f"{old} (deleted by the decomp, modified by the port: kept, decide by hand)")
            continue
        if st == "R" and old != new:
            if not ours_old.exists():
                conflicted.append(f"{old} -> {new} (renamed by the decomp, missing in the port)")
                continue
            ours_new.parent.mkdir(parents=True, exist_ok=True)
            ours_old.rename(ours_new)
            renamed.append(f"{old} -> {new}")
            strict_text = strict_text.replace(f"game/{old}", f"game/{new}")
            try:  # remove directories the rename emptied
                ours_old.parent.rmdir()
            except OSError:
                pass
        if not ours_new.exists():
            conflicted.append(f"{new} (changed by the decomp, missing in the port)")
            continue
        base, theirs = tmp / "base", tmp / "theirs"
        base.write_bytes(blob(decomp, frm, old))
        theirs.write_bytes(blob(decomp, to, new))
        r = subprocess.run(["git", "merge-file", "--diff3", "-L", "port", "-L", f"decomp {frm}", "-L", f"decomp {to}",
                            str(ours_new), str(base), str(theirs)])
        (conflicted if r.returncode else clean).append(new)
    if strict.exists():
        strict.write_text(strict_text)
    for name, items in (("renamed", renamed), ("added", added), ("deleted", deleted), ("merged cleanly", clean),
                        ("kept (needs a decision)", kept), ("CONFLICTS", conflicted)):
        print(f"{name}: {len(items)}")
        if name in ("kept (needs a decision)", "CONFLICTS"):
            for i in items:
                print("   ", i)
    return 1 if conflicted or kept else 0


if __name__ == "__main__":
    sys.exit(main())
