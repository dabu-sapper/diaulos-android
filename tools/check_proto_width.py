#!/usr/bin/env python3 -I
"""Finds declarations whose parameter or return widths disagree with the function's definition in another file.

The decomp declares most functions in each calling file, often with s32 where the definition takes a pointer. Within
one file clang reports the conflict; across files it cannot, and the call silently cuts a 64-bit pointer to 32 bits.
This compares every declaration with the definition (libclang over every game TU) and prints, per mismatch:
    decl_file:line  name  param#  declared-type  defined-type  (def_file:line)
Only pointer-vs-32-bit-integer mismatches are reported.

With --fix, a declaration that has a 32-bit integer where the definition has a pointer is replaced by the
definition's own prototype (and a PORT note). The other direction (the definition cuts the pointer) is only reported.

Usage: tools/check_proto_width.py [--fix] [path filter substring]..."""
import clang.cindex as ci, pathlib, sys, json
from concurrent.futures import ProcessPoolExecutor
root = pathlib.Path(__file__).resolve().parent.parent
flags = [l.strip() for l in open(root/'tools/compile_flags.txt') if l.strip()]
args = []
for f in flags:
    if f.startswith('-I'): args.append('-I' + str(root / f[2:]))
    elif f.endswith('port_compat.h'): args.append(str(root / f))
    else: args.append(f)
args = [a for a in args if not (a.startswith('-W') and not a.startswith('-Wno-'))] + ['-w', '-isystem', '/usr/lib/llvm-18/lib/clang/18/include']
K = ci.TypeKind
INT32 = {K.INT, K.UINT}

def kind(t):
    t = t.get_canonical()
    if t.kind in (K.POINTER, K.INCOMPLETEARRAY, K.CONSTANTARRAY): return 'ptr'
    if t.kind in INT32: return 'i32'
    return None

def scan(path):
    out = []
    tu = ci.Index.create().parse(str(path), args=args)
    for c in tu.cursor.walk_preorder():
        if c.kind != ci.CursorKind.FUNCTION_DECL or c.location.file is None: continue
        t = c.type
        if t.kind != K.FUNCTIONPROTO: continue
        f = c.location.file.name
        if '/game/' not in f: continue
        ks = [kind(a) for a in t.argument_types()]
        sp = [a.spelling for a in t.argument_types()]
        e = c.extent
        proto = None
        if c.is_definition():
            body = next((k for k in c.get_children() if k.kind == ci.CursorKind.COMPOUND_STMT), None)
            if body is not None:
                src = open(f, errors='surrogateescape').read().split('\n')
                if body.extent.start.line == e.start.line:
                    proto = src[e.start.line-1][e.start.column-1:body.extent.start.column-1]
                else:
                    lines = src[e.start.line-1:body.extent.start.line]
                    lines[0] = lines[0][e.start.column-1:]
                    lines[-1] = lines[-1][:body.extent.start.column-1]
                    proto = ' '.join(l.strip() for l in lines)
                proto = ' '.join(proto.split())
        out.append((c.spelling, c.is_definition(), f, c.location.line, kind(t.get_result()), t.get_result().spelling, ks, sp,
                    (e.start.line, e.start.column, e.end.line, e.end.column), proto))
    return out

if __name__ == '__main__':
    fix = '--fix' in sys.argv
    filt = [a for a in sys.argv[1:] if a != '--fix']
    files = sorted((root/'game/src').rglob('*.c'))
    defs, decls = {}, {}
    with ProcessPoolExecutor() as ex:
        for res in ex.map(scan, files, chunksize=4):
            for name, isdef, f, line, rk, rs, ks, sp, ext, proto in res:
                if isdef: defs[name] = (f, line, rk, rs, ks, sp, proto)
                else: decls.setdefault(name, set()).add((f, line, rk, rs, tuple(ks), tuple(sp), ext))
    n = 0; nfix = 0; fixes = {}
    for name, ds in sorted(decls.items()):
        if name not in defs: continue
        df, dl, drk, drs, dks, dsp, dproto = defs[name]
        for f, line, rk, rs, ks, sp, ext in sorted(ds):
            if filt and not any(x in f for x in filt): continue
            rel = str(pathlib.Path(f).relative_to(root)) if f.startswith(str(root)) else f
            drel = str(pathlib.Path(df).relative_to(root))
            bad = []
            if {rk, drk} == {'ptr', 'i32'}: bad.append(('return', rs, drs, rk))
            for i, (a, b) in enumerate(zip(ks, dks)):
                if {a, b} == {'ptr', 'i32'}: bad.append((f'arg{i}', sp[i], dsp[i], a))
            for what, have, want, k in bad:
                print(f'{rel}:{line}\t{name}\t{what}\t{have}\t{want}\t({drel}:{dl})'); n += 1
            if fix and bad and all(k == 'i32' for *_, k in bad) and dproto and f != df and ext[0] == ext[2]:
                fixes.setdefault(f, []).append((ext, dproto, drel, name))
    for f, fl in fixes.items():
        src = open(f, errors='surrogateescape').read().split('\n')
        for (l0, c0, l1, c1), proto, drel, name in sorted(fl, reverse=True):
            line = src[l0-1]
            # the extent ends at the closing parenthesis; take the semicolon after it too
            end = c1 - 1
            rest = line[end:]
            semi = rest.find(';')
            if semi < 0: continue
            decl = line[c0-1:end+semi+1]
            if 'static' in decl: continue
            new = ('extern ' if decl.lstrip().startswith('extern') else '') + proto.strip() + ';'
            tail = line[end+semi+1:]
            src[l0-1] = line[:c0-1] + new + tail + (' ' if tail.strip() else '') + f'// PORT: as defined in {drel}'
            nfix += 1
        open(f, 'w', errors='surrogateescape').write('\n'.join(src))
    print(f'{n} mismatches' + (f', {nfix} declarations rewritten' if fix else ''), file=sys.stderr)
