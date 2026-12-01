#!/usr/bin/env python3 -I
"""After a decomp sync: makes the decomp's per-file headers agree with the port's host-typed functions.

Reads clang logs (tools/syntax_check.sh) for `conflicting types for 'X'` errors. When the earlier declaration is in
one of the port's central headers (memmap.h, main_pool.h, port_types.h), the later one is replaced by a note, as
tools/strip_local_decls.py does. Otherwise the earlier declaration (the decomp's header) takes the signature of the
later one (the port's retyped definition or declaration) and is marked PORT.

Usage: tools/sync_header_prototypes.py <syntax log dir>"""
import pathlib, re, sys
PORT_HEADERS = ('memmap.h', 'main_pool.h', 'port_types.h')
root = pathlib.Path(__file__).resolve().parent.parent
err = re.compile(r"^(\S+?):(\d+):\d+: error: conflicting types for '(\w+)'")
note = re.compile(r"^(\S+?):(\d+):\d+: note: previous (?:declaration|definition) is here")
edits = {}
for log in sorted(pathlib.Path(sys.argv[1]).glob('*.log')):
    lines = log.read_text(errors='replace').split('\n')
    for i, l in enumerate(lines):
        m = err.match(l)
        if not m:
            continue
        for l2 in lines[i + 1:i + 8]:
            n = note.match(l2)
            if n:
                break
        else:
            continue
        edits[(m.group(1), int(m.group(2)), m.group(3))] = (n.group(1), int(n.group(2)))
files = {}
def get(p):
    if p not in files:
        files[p] = (root / p).read_text(errors='surrogateescape').split('\n')
    return files[p]
for (later, ln, name), (earlier, eln) in sorted(edits.items()):
    if pathlib.Path(earlier).name in PORT_HEADERS:
        L = get(later)
        s = L[ln - 1]
        if s.rstrip().endswith(';') and name in s and '{' not in s:
            indent = s[:len(s) - len(s.lstrip())]
            L[ln - 1] = indent + '// PORT: %s is declared in %s' % (name, pathlib.Path(earlier).name)
            print('stripped', later, ln, name)
        else:
            print('MANUAL', later, ln, name, '(vs %s:%d)' % (earlier, eln))
        continue
    src = get(later)[ln - 1]
    if later.endswith('.c') and earlier.endswith('.h') and src.rstrip().endswith(';') and '{' not in src \
            and re.search(r'\b%s\s*\(' % name, src):
        # a file-local redeclaration: the header (whose types the definition is checked against) wins
        indent = src[:len(src) - len(src.lstrip())]
        get(later)[ln - 1] = indent + '// PORT: %s is declared in %s' % (name, pathlib.Path(earlier).name)
        print('stripped', later, ln, name)
        continue
    sig = re.match(r'^\s*(?:extern\s+|static\s+)?(.*?\b%s\s*)\(' % name, src)
    if sig:
        depth = 0
        for k in range(sig.end() - 1, len(src)):
            depth += {'(': 1, ')': -1}.get(src[k], 0)
            if depth == 0:
                break
        sig = re.match(r'^\s*(?:extern\s+|static\s+)?(.*)', src[:k + 1])
    E = get(earlier)
    old = E[eln - 1]
    if not sig or not re.search(r'\b%s\s*\(' % name, old) or not old.rstrip().endswith(';') or 'static' in src.split(name)[0]:
        print('MANUAL', later, ln, name, '(vs %s:%d)' % (earlier, eln))
        continue
    indent = old[:len(old) - len(old.lstrip())]
    ext = 'extern ' if old.lstrip().startswith('extern') else ''
    E[eln - 1] = indent + ext + sig.group(1) + '; // PORT: host types, as in %s' % pathlib.Path(later).name
    print('synced', earlier, eln, name)
for p, L in files.items():
    (root / p).write_text('\n'.join(L), errors='surrogateescape')
