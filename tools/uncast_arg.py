#!/usr/bin/env python3 -I
"""Drops an integer cast ((s32), (u32), (int)) from one argument of every call to a function in game/src, for the
arguments the port declares as pointers: `func(a, b, (s32)tex)` becomes `func(a, b, tex)`. Calls on one line only.

Usage: tools/uncast_arg.py <function> <argument index from 0>..."""
import pathlib, re, sys

pairs = [(sys.argv[i], int(sys.argv[i + 1])) for i in range(1, len(sys.argv), 2)]
root = pathlib.Path(__file__).resolve().parent.parent / 'game' / 'src'
cast = re.compile(r'^\s*\((?:s32|u32|int|M2C_UNK)\)\s*')
total = 0
for f in sorted(root.rglob('*.c')):
    text = f.read_text(errors='surrogateescape')
    orig = text
    for name, idx in pairs:
        out = []
        pos = 0
        for m in re.finditer(r'\b%s\s*\(' % re.escape(name), text):
            if m.start() < pos:
                continue
            i = m.end()
            depth = 1
            args = []
            start = i
            while i < len(text) and depth:
                c = text[i]
                if c in '([':
                    depth += 1
                elif c in ')]':
                    depth -= 1
                    if depth == 0:
                        args.append((start, i))
                elif c == ',' and depth == 1:
                    args.append((start, i))
                    start = i + 1
                elif c in ';{}':
                    break
                i += 1
            if depth or idx >= len(args):
                continue
            a, b = args[idx]
            arg = text[a:b]
            mm = cast.match(arg)
            if mm:
                out.append((a, a + mm.end(), arg[:len(arg) - len(arg.lstrip())]))
        for a, b, ws in reversed(out):
            text = text[:a] + ws + text[b:]
            total += 1
    if text != orig:
        f.write_text(text, errors='surrogateescape')
        print(f.relative_to(root.parent.parent))
print(total, 'casts dropped')
