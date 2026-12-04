#!/usr/bin/env python3 -I
"""Prints a decomp struct's N64 layout (32-bit big-endian MIPS): every field, nested ones included, with its N64 offset
and the C path to reach it. Used to turn the decomp's raw-offset accesses (`*(s16 *)((u8 *)node + 0x1E)`) into the
decomp's own typed fields, which keep their meaning when pointers grow on the host.

Usage: tools/n64_layout.py <type name> [<source file to parse, default game/include/229E0.h>] [--find 0xOFF]
Needs libclang (`pip install libclang`)."""
import sys, pathlib
import clang.cindex as ci
root = pathlib.Path(__file__).resolve().parent.parent
args = [a for a in sys.argv[1:] if not a.startswith('--')]
find = None
if '--find' in sys.argv:
    find = int(sys.argv[sys.argv.index('--find') + 1], 16)
    args = [a for a in args if a != sys.argv[sys.argv.index('--find') + 1]]
name = args[0]
src = args[1] if len(args) > 1 else str(root / 'game/include/229E0.h')
flags = ['-target', 'mips-unknown-linux-gnu', '-x', 'c', '-std=gnu11', '-D_LANGUAGE_C', '-DF3DEX_GBI_2', '-DVERSION_US=1',
         '-DNON_MATCHING', '-DPORT_N64_LAYOUT=1', '-ffreestanding']
# the pip libclang has no builtin headers of its own: use the system clang's, or the host libc's stdint.h is found
import glob
flags += ['-isystem' + d for d in sorted(glob.glob('/usr/lib/llvm-*/lib/clang/*/include'))[-1:]]
for d in ['game/include', 'game/src', 'src/port/sdk', 'src/port/sdk/PR', 'src/port', 'libultraship/include',
          'libultraship/include/libultraship', 'game/lib/ultralib/include', 'game']:
    flags.append('-I' + str(root / d))
tu = ci.Index.create().parse(src, args=flags)
target = None
for c in tu.cursor.walk_preorder():
    if c.kind in (ci.CursorKind.TYPEDEF_DECL,) and c.spelling == name:
        target = c.underlying_typedef_type.get_canonical(); break
    if c.kind in (ci.CursorKind.STRUCT_DECL, ci.CursorKind.UNION_DECL) and c.spelling == name and c.is_definition():
        target = c.type.get_canonical(); break
if target is None:
    sys.exit('type %s not found in %s' % (name, src))
def walk(t, base, path, depth):
    t = t.get_canonical()
    decl = t.get_declaration()
    if t.kind == ci.TypeKind.RECORD:
        for f in decl.get_children():
            if f.kind in (ci.CursorKind.STRUCT_DECL, ci.CursorKind.UNION_DECL) and f.is_anonymous():
                # an anonymous member (Color_RGBA8_u32's named bytes): its fields are reached as the parent's
                for g in f.get_children():
                    if g.kind == ci.CursorKind.FIELD_DECL and g.spelling:
                        gt = g.type.get_canonical()
                        yield base + t.get_offset(g.spelling) // 8, gt.get_size(), gt.spelling, (path + '.' if path else '') + g.spelling
                continue
            if f.kind != ci.CursorKind.FIELD_DECL or not f.spelling:
                continue
            off = base + f.get_field_offsetof() // 8
            ft = f.type.get_canonical()
            p = (path + '.' if path else '') + (f.spelling or '<anon>')
            yield off, ft.get_size(), ft.spelling, p
            if ft.kind in (ci.TypeKind.RECORD,):
                yield from walk(ft, off, p, depth + 1)
            elif ft.kind == ci.TypeKind.CONSTANTARRAY and ft.element_type.get_canonical().kind == ci.TypeKind.RECORD:
                et = ft.element_type.get_canonical()
                for i in range(min(ft.element_count, 16)):
                    yield from walk(et, off + i * et.get_size(), '%s[%d]' % (p, i), depth + 1)
print('%s: N64 size 0x%X' % (name, target.get_size()))
for off, size, ty, p in walk(target, 0, '', 0):
    if find is None or off == find:
        print('  0x%03X\t%s\t%s\t%s' % (off, hex(size) if size > 0 else '?', ty, p))
