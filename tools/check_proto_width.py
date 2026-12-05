#!/usr/bin/env python3 -I
"""Finds declarations whose parameter or return widths disagree with the function's definition in another file.

The decomp declares most functions in each calling file, often with s32 where the definition takes a pointer. Within
one file clang reports the conflict; across files it cannot, and the call silently cuts a 64-bit pointer to 32 bits.
This compares every declaration with the definition (libclang over every game TU) and prints, per mismatch:
    decl_file:line  name  param#  declared-type  defined-type  (def_file:line)
Only pointer-vs-32-bit-integer mismatches are reported.

With --fix, a declaration that has a 32-bit integer where the definition has a pointer is replaced by the
definition's own prototype (and a PORT note). The other direction (the definition cuts the pointer) is only reported.

With --abi, reports instead every declaration whose argument count or argument classes (pointer, integer, float,
struct, union) disagree with the definition: a struct passed by value where the definition takes scalars (or the
reverse) puts every argument in the wrong register on the host, as ParticleMath_RotateVec3fY's callers did.

With --apple, reports what breaks only on Apple arm64 (macOS on Apple Silicon), whose calling convention differs
from AAPCS64 and x86-64 in two ways: the variadic arguments of a call go on the stack (a declaration without `...` of a
function defined with one, or the other way round, passes them where the callee does not look), and arguments past
the eighth integer or float register go on the stack at their own size (an s16 takes 2 bytes, not 8), so a
declaration or a K&R call whose stack arguments have other sizes than the definition's moves every later one.

Usage: tools/check_proto_width.py [--fix | --abi | --apple] [path filter substring]..."""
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

def abi(t):
    t = t.get_canonical()
    if t.kind in (K.POINTER, K.INCOMPLETEARRAY, K.CONSTANTARRAY): return 'ptr'
    if t.kind in (K.FLOAT, K.DOUBLE): return 'float'
    if t.kind == K.RECORD:
        return 'union' if t.get_declaration().kind == ci.CursorKind.UNION_DECL else 'struct'
    if t.kind == K.VOID: return 'void'
    return 'int'

def apple_sig(types):
    # (class, size) per argument: 'f' goes to the float registers, 'g' to the integer ones
    return [('f' if t.get_canonical().kind in (K.FLOAT, K.DOUBLE) else 'g', t.get_canonical().get_size()) for t in types]

def apple_promote(t):
    # an argument of a call through a K&R declaration: default argument promotions
    t = t.get_canonical()
    if t.kind == K.FLOAT: return ('f', 8)
    if t.kind in (K.POINTER, K.INCOMPLETEARRAY, K.CONSTANTARRAY, K.FUNCTIONPROTO, K.FUNCTIONNOPROTO): return ('g', 8)
    size = t.get_size()
    return ('f', size) if t.kind == K.DOUBLE else ('g', max(size, 4))

def apple_stack(sig):
    # the arguments that go on the stack (index, size): the 9th and later of each register class
    ng = nf = 0; out = []
    for i, (cls, size) in enumerate(sig):
        if cls == 'f': nf += 1; on = nf > 8
        else: ng += 1; on = ng > 8
        if on: out.append((i, size))
    return out

def scan_apple(path):
    out = []
    tu = ci.Index.create().parse(str(path), args=args)
    for c in tu.cursor.walk_preorder():
        if c.location.file is None: continue
        f = c.location.file.name
        if c.kind == ci.CursorKind.CALL_EXPR:
            ref = c.referenced
            if ref is not None and ref.kind == ci.CursorKind.FUNCTION_DECL and ref.type.kind == K.FUNCTIONNOPROTO:
                out.append(('call', ref.spelling, f, c.location.line, False, [apple_promote(a.type) for a in c.get_arguments()]))
            continue
        if c.kind != ci.CursorKind.FUNCTION_DECL or c.type.kind != K.FUNCTIONPROTO: continue
        t = c.type
        out.append(('def' if c.is_definition() else 'decl', c.spelling, f, c.location.line, t.is_function_variadic(),
                    apple_sig(t.argument_types())))
    return out

def report_apple(files, filt):
    defs, uses = {}, []
    with ProcessPoolExecutor() as ex:
        for res in ex.map(scan_apple, files, chunksize=4):
            for what, name, f, line, variadic, sig in res:
                if what == 'def': defs[name] = (f, line, variadic, sig)
                elif '/game/' in f: uses.append((what, name, f, line, variadic, sig))
    n = 0
    for what, name, f, line, variadic, sig in sorted(set((w, nm, f, l, v, tuple(s)) for w, nm, f, l, v, s in uses), key=lambda u: (u[2], u[3])):
        if name not in defs or (filt and not any(x in f for x in filt)): continue
        df, dl, dvar, dsig = defs[name]
        if (df, dl) == (f, line): continue
        rel = str(pathlib.Path(f).relative_to(root)) if f.startswith(str(root)) else f
        drel = str(pathlib.Path(df).relative_to(root)) if df.startswith(str(root)) else df
        bad = []
        if what == 'call':
            if dvar and len(sig) > len(dsig): bad.append('K&R call to a variadic function')
        elif dvar and not variadic:
            bad.append('declared without ..., defined variadic')
        elif variadic and not dvar and len(sig) < len(dsig):
            bad.append('declared variadic, defined with %d fixed arguments' % len(dsig))
        n_fixed = len(dsig) if dvar else None
        a = apple_stack(sig[:n_fixed] if n_fixed is not None else sig)
        b = apple_stack(dsig)
        if not bad and a != b and (what != 'call' or len(sig) >= len(dsig)):
            bad.append('stack arguments %s, defined %s' % (a, b))
        for msg in bad:
            print(f'{rel}:{line}\t{name}\t{what}\t{msg}\t({drel}:{dl})'); n += 1
    print(f'{n} Apple arm64 mismatches', file=sys.stderr)

def scan(path):
    out = []
    tu = ci.Index.create().parse(str(path), args=args)
    for c in tu.cursor.walk_preorder():
        if ABI and c.kind == ci.CursorKind.CALL_EXPR and c.location.file is not None:
            # a call through a K&R declaration (`extern s32 f();`): the compiler passes whatever the call lists
            ref = c.referenced
            if ref is not None and ref.kind == ci.CursorKind.FUNCTION_DECL and ref.type.kind == K.FUNCTIONNOPROTO:
                n = sum(1 for _ in c.get_arguments())
                out.append((ref.spelling, None, c.location.file.name, c.location.line, None, None, n, None, None, None))
            continue
        if c.kind != ci.CursorKind.FUNCTION_DECL or c.location.file is None: continue
        t = c.type
        if t.kind != K.FUNCTIONPROTO: continue
        f = c.location.file.name
        if '/game/' not in f: continue
        ks = [abi(a) for a in t.argument_types()] if ABI else [kind(a) for a in t.argument_types()]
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
        out.append((c.spelling, c.is_definition(), f, c.location.line, abi(t.get_result()) if ABI else kind(t.get_result()), t.get_result().spelling, ks, sp,
                    (e.start.line, e.start.column, e.end.line, e.end.column), proto))
    return out

ABI = '--abi' in sys.argv

if __name__ == '__main__':
    fix = '--fix' in sys.argv
    filt = [a for a in sys.argv[1:] if a not in ('--fix', '--abi', '--apple')]
    files = sorted((root/'game/src').rglob('*.c'))
    if '--apple' in sys.argv:
        report_apple(files + sorted((root/'src/port').glob('*.c')), filt)
        sys.exit(0)
    defs, decls, calls = {}, {}, {}
    with ProcessPoolExecutor() as ex:
        for res in ex.map(scan, files, chunksize=4):
            for name, isdef, f, line, rk, rs, ks, sp, ext, proto in res:
                if isdef is None: calls.setdefault(name, set()).add((f, line, ks)); continue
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
            if ABI:
                if len(ks) != len(dks):
                    bad.append(('argc', str(len(ks)), str(len(dks)), None))
                if rk != drk and 'void' not in (rk, drk) and {rk, drk} != {'ptr', 'int'}:
                    bad.append(('return', rs, drs, None))
                for i, (a, b) in enumerate(zip(ks, dks)):
                    if a != b and {a, b} != {'ptr', 'int'}: bad.append((f'arg{i}', sp[i], dsp[i], None))
                for what, have, want, k in bad:
                    print(f'{rel}:{line}\t{name}\t{what}\t{have}\t{want}\t({drel}:{dl})'); n += 1
                continue
            if {rk, drk} == {'ptr', 'i32'}: bad.append(('return', rs, drs, rk))
            for i, (a, b) in enumerate(zip(ks, dks)):
                if {a, b} == {'ptr', 'i32'}: bad.append((f'arg{i}', sp[i], dsp[i], a))
            for what, have, want, k in bad:
                print(f'{rel}:{line}\t{name}\t{what}\t{have}\t{want}\t({drel}:{dl})'); n += 1
            if fix and bad and all(k == 'i32' for *_, k in bad) and dproto and f != df and ext[0] == ext[2]:
                fixes.setdefault(f, []).append((ext, dproto, drel, name))
    for name, cs in sorted(calls.items()):
        if name not in defs: continue
        df, dl, *_ = defs[name]
        want = len(defs[name][4])
        for f, line, have in sorted(cs):
            if have == want or (filt and not any(x in f for x in filt)): continue
            rel = str(pathlib.Path(f).relative_to(root)) if f.startswith(str(root)) else f
            drel = str(pathlib.Path(df).relative_to(root))
            print(f'{rel}:{line}\t{name}\tcall-argc\t{have}\t{want}\t({drel}:{dl})'); n += 1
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
