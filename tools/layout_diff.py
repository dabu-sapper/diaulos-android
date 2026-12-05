#!/usr/bin/env python3 -I
"""Lists the game's structs whose host layout differs from their N64 layout.

    tools/layout_diff.py [file substring]...    (needs libclang: pip install libclang)

Parses every game TU (or those matching a substring) twice with libclang, once for the host and once for big-endian
MIPS32 (the N64's ILP32 layout), and prints each named record whose size or field offsets differ:
    name  n64-size host-size  first differing field (n64 offset -> host offset)  (file:line)
A struct listed here that is used to read memory kept in N64 layout (lifted data, ROM files, blocks allocated with N64
sizes) reads the wrong bytes on the host; such memory needs raw offsets/handles or a host-typed copy. During a decomp
sync, check every struct the decomp starts using against this list.
"""
import clang.cindex as ci, pathlib, sys
from concurrent.futures import ProcessPoolExecutor
root = pathlib.Path(__file__).resolve().parent.parent
flags = [l.strip() for l in open(root / 'tools/compile_flags.txt') if l.strip()]
args = []
for f in flags:
    if f.startswith('-I'): args.append('-I' + str(root / f[2:]))
    elif f.endswith('port_compat.h'): args.append(str(root / f))
    else: args.append(f)
args = [a for a in args if not (a.startswith('-W') and not a.startswith('-Wno-'))] + ['-w', '-isystem',
                                                                                      '/usr/lib/llvm-18/lib/clang/18/include']
TARGETS = {'host': [], 'n64': ['-target', 'mips-linux-gnu', '-m32']}


def layouts(path):
    res = {}
    for tname, extra in TARGETS.items():
        idx = ci.Index.create()
        try:
            tu = idx.parse(str(path), args=args + extra)
        except ci.TranslationUnitLoadError:
            continue
        for c in tu.cursor.walk_preorder():
            if c.kind not in (ci.CursorKind.STRUCT_DECL, ci.CursorKind.UNION_DECL) or not c.is_definition():
                continue
            t = c.type
            name = t.spelling
            if 'unnamed' in name or 'anonymous' in name:
                # a typedef'd anonymous struct: use the typedef's name
                p = c.semantic_parent
                continue
            loc = c.location
            key = (name, str(loc.file) if loc.file else '', loc.line)
            fields = []
            for fc in c.get_children():
                if fc.kind == ci.CursorKind.FIELD_DECL:
                    off = t.get_offset(fc.spelling) if fc.spelling else -1
                    fields.append((fc.spelling, off // 8 if off >= 0 else off, fc.type.get_size()))
            res.setdefault(key, {})[tname] = (t.get_size(), fields)
    return res


def main():
    filt = sys.argv[1:]
    srcs = [p for p in sorted((root / 'game/src').rglob('*.c')) if not filt or any(s in str(p) for s in filt)]
    merged = {}
    with ProcessPoolExecutor() as ex:
        for r in ex.map(layouts, srcs, chunksize=4):
            for k, v in r.items():
                merged.setdefault(k, {}).update(v)
    out = []
    for (name, f, line), v in merged.items():
        if 'host' not in v or 'n64' not in v:
            continue
        (hs, hf), (ns, nf) = v['host'], v['n64']
        if hs == ns and hf == nf:
            continue
        first = next(((a[0], b[1], a[1]) for a, b in zip(hf, nf) if a[1] != b[1] or a[2] != b[2]), None)
        why = f"field {first[0]} at {first[1]:#x} -> {first[2]:#x}" if first else "size only"
        rel = f.replace(str(root) + '/', '')
        out.append(f"{name}\t{ns:#x}\t{hs:#x}\t{why}\t({rel}:{line})")
    print('\n'.join(sorted(set(out))))


if __name__ == '__main__':
    main()
