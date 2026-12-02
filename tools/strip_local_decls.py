#!/usr/bin/env python3 -I
"""Replaces the decomp's per-file declarations of the given functions with a note: the port declares them once, with
host types, in a header that global.h includes (memmap.h, main_pool.h, port_types.h). The decomp declares most
functions in each file that calls them, often with s32 for an address; with one declaration the compiler checks every
caller.

Usage: tools/strip_local_decls.py <header name for the note> <function>..."""
import pathlib, re, sys

header, names = sys.argv[1], sys.argv[2:]
alt = '|'.join(map(re.escape, names))
# a declaration (not a definition): return type, name, parameter list (one level of nested parentheses), semicolon
decl = re.compile(r'(?:extern\s+)?[A-Za-z_][\w\s\*]*?\b(%s)\s*\([^;{()]*(?:\([^()]*\)[^;{()]*)*\)\s*;' % alt)
root = pathlib.Path(__file__).resolve().parent.parent / 'game'
total = 0
for f in sorted(list((root / 'src').rglob('*.c')) + list((root / 'src').rglob('*.h')) + list((root / 'include').rglob('*.h'))):
    if f.name == header:
        continue
    lines = f.read_text(errors='surrogateescape').split('\n')
    n = 0
    for i, line in enumerate(lines):
        st = line.strip()
        if st.startswith(('return', '//', '/*', '*')):
            continue
        indent = line[:len(line) - len(line.lstrip())]
        if indent and not st.startswith('extern'):
            continue  # inside a function only `extern` lines are declarations
        m = decl.match(st)
        if not m:
            continue
        note = 'PORT: %s is declared in %s' % (m.group(1), header)
        if m.end() == len(st):
            lines[i] = indent + '// ' + note
        else:
            lines[i] = line.replace(m.group(0), '/* %s */' % note, 1)
        n += 1
    if n:
        f.write_text('\n'.join(lines), errors='surrogateescape')
        print(f.relative_to(root.parent), n)
        total += n
print(total, 'declarations')
