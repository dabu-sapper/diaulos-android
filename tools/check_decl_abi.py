#!/usr/bin/env python3
"""Find call sites whose declaration does not match the function's definition.

The decomp declares most functions locally (extern ... in each file), so a caller can
see a prototype that differs from the definition. Some differences work on Linux and
macOS by accident and break only on Windows x64, which leaves the upper bits of
u8/u16/s8/s16 arguments and return values undefined (SysV callers and callees extend
them). PR #113 (rental list stripes) was one of these.

The check compiles every game C file to LLVM IR with the build's own flags and compares
each `declare` against the matching `define`, so macros, typedefs and headers are all
resolved by the compiler.

Usage: tools/check_decl_abi.py [build dir] [--list KIND]
  build dir   a configured Ninja build (default: build)
  --list KIND print every call site of one kind (e.g. NARROW_ARG)

Kinds:
  NARROW_ARG   declared parameter narrower than the definition's (Windows-only garbage)
  RET_WIDER    declared return type wider than the definition's (Windows-only garbage)
  TYPE_ARG     float vs integer parameter (wrong register on every platform)
  PTR_INT_ARG  pointer vs integer parameter (64-bit truncation)
  FEWER_ARGS   declared with fewer parameters than defined (callee reads garbage)
  RET_FROM_VOID  declared to return a value, defined void (the missing-return trap)
  RET_SIGN     same width, different signedness of the return value
  K&R definitions take promoted (int) arguments and truncate themselves, so a narrow
  prototype for one shows up as NARROW_ARG but is harmless.
"""
import collections
import concurrent.futures as cf
import json
import os
import re
import shlex
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def emit_ir(build, outdir):
    cdb = subprocess.run(["ninja", "-C", build, "-t", "compdb"], capture_output=True, text=True, check=True).stdout
    jobs = []
    for e in json.loads(cdb):
        f = e["file"]
        if not f.endswith(".c") or "/generated/" in f or not ("/game/" in f or "/src/port/" in f):
            continue
        args, skip = [], False
        for x in shlex.split(e["command"]):
            if skip:
                skip = False
                continue
            if x in ("-o", "-MF", "-MT", "-MQ"):
                skip = True
                continue
            if x in ("-c", "-MD", "-MMD", "-flto") or x.startswith("-O") or x.startswith("-g"):
                continue
            args.append(x)
        out = os.path.join(outdir, f.replace("/", "_") + ".ll")
        args += ["-S", "-emit-llvm", "-O0", "-Xclang", "-disable-llvm-passes", "-w", "-o", out]
        jobs.append((e["directory"], args, f, out))

    def run(j):
        r = subprocess.run(j[1], cwd=j[0], capture_output=True, text=True)
        return j[2], j[3], r.returncode

    files = {}
    with cf.ThreadPoolExecutor(os.cpu_count() or 4) as ex:
        for src, out, rc in ex.map(run, jobs):
            if rc:
                print("failed to compile", src, file=sys.stderr)
            else:
                files[out] = os.path.relpath(src, ROOT)
    return files


HDR = re.compile(r"^(define|declare)\s+(.*?)@(\"?[\w.$]+\"?)\((.*)\)(.*)$")
WIDTH = {"i8": 8, "i16": 16, "i32": 32, "i64": 64}
SKIPW = {"dso_local", "noundef", "internal", "private", "linkonce_odr", "weak", "hidden",
         "local_unnamed_addr", "signext", "zeroext", "inreg", "noalias", "nonnull"}


def split_params(s):
    out, depth, cur = [], 0, ""
    for c in s:
        if c in "({[<":
            depth += 1
        if c in ")}]>":
            depth -= 1
        if c == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += c
    if cur.strip():
        out.append(cur.strip())
    return out


def param(p):
    ext = "s" if "signext" in p else "z" if "zeroext" in p else ""
    return (p.split()[0], ext)


def ret(pre):
    toks = [x for x in pre.split() if not x.startswith("#")]
    ext = "s" if "signext" in toks else "z" if "zeroext" in toks else ""
    internal = "internal" in toks
    toks = [x for x in toks if x not in SKIPW and not x.startswith(("dereferenceable", "align"))]
    return (toks[-1] if toks else "?", ext), internal


def scan(files):
    defs, decls = {}, collections.defaultdict(list)
    for ll, src in files.items():
        for line in open(ll, errors="ignore"):
            if not line.startswith(("define", "declare")):
                continue
            m = HDR.match(line.rstrip())
            if not m or m.group(3).startswith("llvm."):
                continue
            kind, pre, name, params = m.group(1), m.group(2), m.group(3), m.group(4)
            r, internal = ret(pre)
            ps = split_params(params)
            var = "..." in ps
            rec = (src, r, [param(p) for p in ps if p != "..."], var)
            if kind == "define":
                if not internal:
                    defs[name] = rec
            else:
                decls[name].append(rec)

    res = collections.defaultdict(list)
    for name, (dsrc, dr, dp, dv) in defs.items():
        for src, r, p, v in decls.get(name, []):
            if v and not p:
                continue  # unprototyped
            for i, (a, b) in enumerate(zip(p, dp)):
                if a == b:
                    continue
                if a[0] in WIDTH and b[0] in WIDTH:
                    if WIDTH[a[0]] < WIDTH[b[0]]:
                        res["NARROW_ARG"].append((name, src, dsrc, f"arg{i} {a[0]} vs {b[0]}"))
                elif "ptr" in (a[0], b[0]) and (a[0] in WIDTH or b[0] in WIDTH):
                    res["PTR_INT_ARG"].append((name, src, dsrc, f"arg{i} {a[0]} vs {b[0]}"))
                elif a[0] != b[0]:
                    res["TYPE_ARG"].append((name, src, dsrc, f"arg{i} {a[0]} vs {b[0]}"))
            if len(p) < len(dp) and not v:
                res["FEWER_ARGS"].append((name, src, dsrc, f"{len(p)} vs {len(dp)}"))
            if r != dr:
                a, b = r, dr
                if b[0] == "void" and a[0] != "void":
                    res["RET_FROM_VOID"].append((name, src, dsrc, f"{a[0]} vs void"))
                elif a[0] in WIDTH and b[0] in WIDTH and WIDTH[a[0]] > WIDTH[b[0]]:
                    res["RET_WIDER"].append((name, src, dsrc, f"{a[0]} vs {b[0]}"))
                elif a[0] in WIDTH and b[0] in WIDTH and WIDTH[a[0]] == WIDTH[b[0]] and a[1] != b[1]:
                    res["RET_SIGN"].append((name, src, dsrc, f"{a[0]}{a[1]} vs {b[0]}{b[1]}"))
    return res


def main():
    args = sys.argv[1:]
    listing = None
    if "--list" in args:
        i = args.index("--list")
        listing = args[i + 1]
        del args[i:i + 2]
    build = args[0] if args else os.path.join(ROOT, "build")
    with tempfile.TemporaryDirectory() as tmp:
        res = scan(emit_ir(build, tmp))
    for kind in sorted(res):
        v = res[kind]
        print(f"{kind}: {len(v)} call-site declarations, {len({x[0] for x in v})} functions")
    if listing:
        for name, src, dsrc, what in sorted(res.get(listing, [])):
            print(f"  {name}  {what}  caller {src}  def {dsrc}")


if __name__ == "__main__":
    main()
