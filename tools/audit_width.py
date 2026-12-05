#!/usr/bin/env python3 -I
"""Lists the 64-bit pointer/integer warnings of the game code, normalized so two trees can be compared.

    tools/audit_width.py <build dir> <out.txt>

Re-runs every game source's compile command from <build dir> (ninja -t commands diaulos_game) with -fsyntax-only and
the warnings that catch a truncated host pointer turned on (the game build silences some of them). Each warning is
written as "file<TAB>flag<TAB>source line" (no line numbers), sorted, so after a decomp sync

    diff <(tools/audit_width.py old/build -) <(tools/audit_width.py new/build -)

shows exactly the pointer casts and pointer/int mixes that the sync added or removed.
"""
import concurrent.futures, os, re, shlex, subprocess, sys

FLAGS = ["-fsyntax-only", "-Wno-error", "-Wint-conversion", "-Wpointer-to-int-cast", "-Wint-to-pointer-cast",
         "-Wshorten-64-to-32", "-Wincompatible-pointer-types", "-Wincompatible-function-pointer-types",
         "-ferror-limit=0"]
CHECKED = ("int-conversion", "pointer-to-int-cast", "int-to-pointer-cast", "shorten-64-to-32",
           "incompatible-pointer-types", "incompatible-function-pointer-types", "void-pointer-to-int-cast",
           "pointer-integer-compare")
warn = re.compile(r"^(\S+?):(\d+):\d+: (?:warning|error): .*\[-W([\w-]+)")


def run(cmd, cwd):
    args = shlex.split(cmd)
    # drop the output: "-o x.o", dependency files
    out, skip = [], False
    for a in args:
        if skip:
            skip = False
            continue
        if a in ("-o", "-MF", "-MT", "-MQ"):
            skip = True
            continue
        if a in ("-MD", "-MMD", "-c"):
            continue
        out.append(a)
    r = subprocess.run(out + FLAGS, cwd=cwd, capture_output=True, text=True, errors="replace")
    return r.stderr


def main():
    build, dest = sys.argv[1], sys.argv[2]
    root = os.path.realpath(os.path.join(build, ".."))
    cmds = [c for c in subprocess.run(["ninja", "-C", build, "-t", "commands", "diaulos_game"], capture_output=True,
                                      text=True).stdout.splitlines() if " -c " in c and "/game/" in c]
    lines = set()
    srcs = {}
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as ex:
        for err in ex.map(lambda c: run(c, build), cmds):
            for l in err.splitlines():
                m = warn.match(l)
                if not m or m.group(3) not in CHECKED:
                    continue
                path = os.path.realpath(os.path.join(build, m.group(1)))
                if path not in srcs:
                    try:
                        srcs[path] = open(path, errors="replace").read().split("\n")
                    except OSError:
                        srcs[path] = []
                text = srcs[path][int(m.group(2)) - 1].strip() if srcs[path] else ""
                lines.add(f"{os.path.relpath(path, root)}\t{m.group(3)}\t{text}")
    out = sys.stdout if dest == "-" else open(dest, "w")
    out.write("\n".join(sorted(lines)) + "\n")


if __name__ == "__main__":
    main()
