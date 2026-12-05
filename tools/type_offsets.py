#!/usr/bin/env python3 -I
"""Rewrites the decomp's raw N64-offset accesses through one base expression into the decomp's own struct fields.

The decomp often reaches fields as `*(s16 *)((u8 *)node + 0x1E)`. On the host every pointer in the struct is 8 bytes,
so the fields after it move and the raw offset lands elsewhere. Given the base and the decomp struct it points to, this
computes the struct's N64 layout (tools/n64_layout.py) and replaces each access whose offset and access size match a
field exactly, e.g. `((S1_unk_D_86002F58_004_000 *)node)->unk_01E.x`. Accesses that match no field are listed and left
alone: those need a person (no struct is guessed).

Usage: tools/type_offsets.py <file.c> <base expression> <struct type> [--func NAME]... [--header H] [--dry]
  --func limits the rewrite to the bodies of the named functions (default: the whole file)."""
import re, sys, pathlib, subprocess
root = pathlib.Path(__file__).resolve().parent.parent
argv = sys.argv[1:]
def opt(name, multi=False):
    vals = []
    while name in argv:
        i = argv.index(name); vals.append(argv[i + 1]); del argv[i:i + 2]
    return vals if multi else (vals[0] if vals else None)
funcs = opt('--func', True); header = opt('--header'); dry = '--dry' in argv
argv = [a for a in argv if a not in ('--dry', '--index', '--bare')]
path, base, stype = argv
lay = subprocess.run([sys.executable, '-I', str(root / 'tools/n64_layout.py'), stype] + ([header] if header else []),
                     capture_output=True, text=True)
if lay.returncode:
    sys.exit(lay.stderr or lay.stdout)
fields = []  # (offset, size, ctype, path)
for l in lay.stdout.split('\n')[1:]:
    c = l.strip().split('\t')
    if len(c) == 4:
        fields.append((int(c[0], 16), int(c[1], 16) if c[1] != '?' else 0, c[2], c[3]))
SIZES = {'u8': 1, 's8': 1, 'char': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'f32': 4, 'int': 4, 'void *': 4,
         'f64': 8, 'u64': 8, 's64': 8}
def kind(ct):
    ct = ct.strip()
    if ct.endswith('*') or '(*)' in ct: return 'ptr'
    if ct in ('float', 'f32'): return 'float'
    if ct in ('double', 'f64'): return 'double'
    return 'int'
def lookup(off, ctype):
    """The deepest field at `off` whose size is the access size (and float-ness matches)."""
    size = 4 if ctype.endswith('*') else SIZES.get(ctype)
    if size is None: return None
    hits = [f for f in fields if f[0] == off and f[1] == size and (kind(f[2]) == 'ptr' or not f[2].startswith(('struct', 'union'))) and '[' not in f[2]]
    if ctype.endswith('*') and ctype not in ('u8 *', 's8 *', 'void *'):
        pass
    k = kind(ctype)
    good = [f for f in hits if (kind(f[2]) == 'float') == (k == 'float')]
    if not good:
        return None
    # a pointer access needs a pointer field, an integer access an integer one
    exact = [f for f in good if (kind(f[2]) == 'ptr') == (k == 'ptr')]
    return (exact or good)[-1]
def outer(off):
    """The innermost struct field starting at off (the object a whole-struct access copies)."""
    hits = [f for f in fields if f[0] == off and f[2].startswith(('struct', 'union'))]
    return max(hits, key=lambda f: f[3].count('.'))[3] if hits else None
def field_start(off):
    hits = [f for f in fields if f[0] == off]
    return hits[-1] if hits else None
src = pathlib.Path(path).read_text(errors='surrogateescape')
# function bodies to touch
spans = []
if funcs:
    for fn in dict.fromkeys(funcs):
        m = re.search(r'^[^\n;]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(fn), src, re.M)
        if not m:
            sys.exit('function %s not found' % fn)
        depth = 0
        for i in range(m.end() - 1, len(src)):
            if src[i] == '{': depth += 1
            elif src[i] == '}':
                depth -= 1
                if depth == 0: break
        spans.append((m.start(), i + 1))
    spans.sort()  # the bodies are copied in file order, whatever order --func named them in
    merged = []
    for a, b in spans:  # a body found through #ifdef'd braces can contain another: keep the outer one
        if merged and a < merged[-1][1]:
            merged[-1] = (merged[-1][0], max(merged[-1][1], b))
        else:
            merged.append((a, b))
    spans = merged
else:
    spans = [(0, len(src))]
B = re.escape(base)
bx = r'(?:\(\s*%s\s*\)|%s)' % (B, B)                       # base or (base)
cast = r'\(\s*(?:u8|s8|char|void)\s*\*\s*\)'
basep = r'(?:\(\s*%s\s*%s\s*\)|%s\s*\(\s*(?:\(\s*void\s*\*\s*\)\s*)?%s\s*\)|%s\s*%s|%s)' % (cast, bx, cast, bx, cast, bx, bx)
num = r'(?:\(\s*(?P<n1>0x[0-9A-Fa-f]+|\d+)\s*\)|(?P<n2>0x[0-9A-Fa-f]+|\d+))'
ty = r'([A-Za-z_]\w*(?:\s*\*)*)'
# *(T *)(BASE + OFF), with optional extra parentheses
deref = re.compile(r'\*\s*\(\s*%s\s*\*\s*\)\s*\(\s*%s\s*\+\s*%s\s*\)' % (ty, basep, num))
index = re.compile(r'(?<![\w\]\)])%s\s*\[\s*(?P<n2>0x[0-9A-Fa-f]+|\d+)\s*\]' % B)
# (T *)(BASE + OFF) or BASE + OFF without a dereference: an address inside the struct
addr = re.compile(r'(\(\s*%s\s*\*\s*\)\s*)?\(\s*%s\s*\+\s*%s\s*\)' % (ty, basep, num))
P = '((%s *)%s)' % (stype, base)
out = []; pos = 0; done = 0; missed = []
for a, b in spans:
    out.append(src[pos:a]); body = src[a:b]
    def d(m):
        global done
        t = re.sub(r'\s+', ' ', m.group(1)).strip(); off = int(m.group('n1') or m.group('n2'), 0)
        f = lookup(off, t)
        if not f and t not in SIZES and not t.endswith('*'):
            # a whole-struct access (*(Vec3f *)(base + 0x48)): through the address of the field that starts there,
            # keeping the access's own type (the struct's members hold no pointers, or it would not be copied so)
            g = outer(off)
            if g:
                done += 1
                return '*(%s *)&%s->%s' % (t, P, g)
        if not f:
            missed.append('*(%s *)(+0x%X)' % (t, off)); return m.group(0)
        done += 1
        lead = '(' if m.group(0).startswith('(') and m.group(0).endswith(')') and m.group(0).count('(') > m.group(0).count(')') else ''
        return '%s->%s' % (P, f[3])
    body2 = deref.sub(d, body)
    def ad(m):
        global done
        off = int(m.group('n1') or m.group('n2'), 0)
        f = field_start(off)
        if not f:
            missed.append('&(+0x%X)' % off); return m.group(0)
        done += 1
        if m.group(1):
            return '%s&%s->%s' % (m.group(1), P, f[3])
        return '((u8 *)&%s->%s)' % (P, f[3])  # keeps the parentheses it matched (they may be a call's)
    body2 = addr.sub(ad, body2)
    if '--index' in sys.argv:
        def ix(m):
            global done
            off = int(m.group('n2'), 0); f = lookup(off, 'u8')
            if not f:
                missed.append('%s[0x%X]' % (base, off)); return m.group(0)
            done += 1
            return '%s->%s' % (P, f[3])
        body2 = index.sub(ix, body2)
    if '--bare' in sys.argv:
        bare = re.compile(r'(?:\(\s*%s\s*%s\s*\)|%s\s*%s|(?<![\w>.])%s)\s*\+\s*(?P<n2>0x[0-9A-Fa-f]+|\d+)(?![\w\[]|\s*[*/])' % (cast, bx, cast, bx, B))
        def bd(m):
            global done
            off = int(m.group('n2'), 0)
            f = field_start(off)
            if not f:
                missed.append('bare +0x%X' % off); return m.group(0)
            done += 1
            return '((u8 *)&%s->%s)' % (P, f[3])
        body2 = bare.sub(bd, body2)
    out.append(body2); pos = b
out.append(src[pos:])
res = ''.join(out)
print('%s: %d accesses typed through %s as %s' % (path, done, base, stype))
for x in sorted(set(missed)):
    print('  no field for', x)
if not dry:
    pathlib.Path(path).write_text(res, errors='surrogateescape')
