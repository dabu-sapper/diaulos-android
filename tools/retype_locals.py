#!/usr/bin/env python3 -I
"""Retypes the s32/u32 locals that receive a function's pointer result: for each `<var> = <func>(` in game/src, the
nearest earlier `s32 <var>;` / `u32 <var>;` (or `s32 <var> = ...;`) declaration in the same function becomes `void *`.
The decomp keeps such results (a stage context, an archive, a texture) in 32-bit locals, which truncates host
pointers.

Usage: tools/retype_locals.py <function>..."""
import pathlib, re, sys

names = sys.argv[1:]
root = pathlib.Path(__file__).resolve().parent.parent / 'game' / 'src'
assign = re.compile(r'\b(\w+)\s*=\s*(?:\([^()]*\)\s*)?(%s)\s*\(' % '|'.join(map(re.escape, names)))
total = 0
for f in sorted(root.rglob('*.c')):
    lines = f.read_text(errors='surrogateescape').split('\n')
    changed = 0
    for i, line in enumerate(lines):
        for m in assign.finditer(line):
            var = m.group(1)
            decl = re.compile(r'^(\s*)(?:s32|u32|int|M2C_UNK)\s+%s\s*(;|=)' % re.escape(var))
            for j in range(i - 1, max(-1, i - 200), -1):
                if re.match(r'^\S.*\)\s*\{?\s*$', lines[j]) and not lines[j].startswith((' ', '\t')):
                    break  # the function's first line
                d = decl.match(lines[j])
                if d:
                    lines[j] = re.sub(r'^(\s*)(?:s32|u32|int|M2C_UNK)\s+', r'\1void *', lines[j], count=1)
                    if '// PORT' not in lines[j]:
                        lines[j] += ' // PORT: a pointer (was 32-bit)'
                    changed += 1
                    break
            # an assignment cast to an integer type keeps truncating: drop the cast
        new = re.sub(r'=\s*\((?:s32|u32|int)\)\s*(%s)\s*\(' % '|'.join(map(re.escape, names)), r'= \1(', line)
        if new != line:
            lines[i] = new
            changed += 1
    if changed:
        f.write_text('\n'.join(lines), errors='surrogateescape')
        total += changed
        print(f.relative_to(root.parent.parent), changed)
print(total, 'changes')
