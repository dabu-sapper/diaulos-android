#!/usr/bin/env python3
"""Lists every function the game sources define, with its signature, as JSON.

Each entry: name -> {"file", "ret", "params": [type spelling...], "variadic", "ret_basic", "params_basic"}.
The *_basic forms rewrite any type that is not a builtin, an N64 SDK typedef (s32, f32, Gfx, ...) or a pointer to one
into a form every translation unit can see (pointers to unknown records become void*), so a prototype built from them
can be pasted into any game source.

Used by tools/add_prototypes.py. Needs libclang (pip install libclang).
Usage: tools/collect_func_defs.py <out.json> [files...]   (default: every game/src/**/*.c)
"""
import json, os, sys, pathlib, multiprocessing
import clang.cindex as ci

root = pathlib.Path(__file__).resolve().parent.parent
FLAGS = [l for l in (root / "tools/compile_flags.txt").read_text().split("\n") if l]
# -include takes the next argument; make paths absolute
args = []
it = iter(FLAGS)
for a in it:
    if a == "-include":
        args += ["-include", str(root / next(it))]
    elif a.startswith("-I"):
        args.append("-I" + str(root / a[2:]))
    else:
        args.append(a)
args = [a for a in args if a not in ("-ferror-limit=0",)]

SDK_TYPES = {"s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "f32", "f64", "vs8", "vu8", "vs16", "vu16", "vs32",
             "vu32", "vs64", "vu64", "vf32", "vf64", "uintptr_t", "intptr_t", "size_t", "Gfx", "Mtx", "Vtx", "MtxF",
             "OSMesgQueue", "OSMesg", "OSThread", "OSTask", "OSIoMesg", "OSPiHandle", "OSContPad", "OSContStatus",
             "OSTimer", "OSTime", "OSPfs", "OSViMode", "Vp", "Lights1", "Light", "LookAt", "Hilite", "OSPri", "OSId",
             "OSEvent", "OSScTask", "Acmd", "ALHeap", "uSprite", "Vec3f", "Vec3s", "Vec3i", "va_list", "OSMesgHdr",
             "OSGbpakId", "bool"}


def basic(t):
    """A spelling of clang type t that any game TU can use."""
    k = t.kind
    can = t.get_canonical()
    if k == ci.TypeKind.ELABORATED or k == ci.TypeKind.TYPEDEF:
        name = t.spelling.replace("const ", "").replace("volatile ", "").strip()
        if name in SDK_TYPES:
            return t.spelling
    if can.kind in (ci.TypeKind.VOID, ci.TypeKind.BOOL, ci.TypeKind.CHAR_U, ci.TypeKind.UCHAR, ci.TypeKind.CHAR_S,
                    ci.TypeKind.SCHAR, ci.TypeKind.USHORT, ci.TypeKind.SHORT, ci.TypeKind.UINT, ci.TypeKind.INT,
                    ci.TypeKind.ULONG, ci.TypeKind.LONG, ci.TypeKind.ULONGLONG, ci.TypeKind.LONGLONG,
                    ci.TypeKind.FLOAT, ci.TypeKind.DOUBLE):
        if k in (ci.TypeKind.ELABORATED, ci.TypeKind.TYPEDEF):
            return can.spelling
        return t.spelling
    if can.kind == ci.TypeKind.POINTER:
        pt = t.get_pointee() if k == ci.TypeKind.POINTER else can.get_pointee()
        if pt.get_canonical().kind == ci.TypeKind.FUNCTIONPROTO or pt.get_canonical().kind == ci.TypeKind.FUNCTIONNOPROTO:
            return "void*"
        inner = basic(pt)
        if inner is None or "(" in inner:
            return "void*"
        return inner + "*"
    if can.kind == ci.TypeKind.ENUM:
        return "s32"
    return None


def collect(path):
    idx = ci.Index.create()
    try:
        tu = idx.parse(str(path), args=args)
    except ci.TranslationUnitLoadError:
        return {}
    out = {}
    for c in tu.cursor.get_children():
        if c.kind != ci.CursorKind.FUNCTION_DECL or not c.is_definition():
            continue
        if c.location.file is None or pathlib.Path(c.location.file.name).resolve() != path.resolve():
            continue
        if c.storage_class == ci.StorageClass.STATIC:
            continue
        ft = c.type
        params = [a.type for a in c.get_arguments()]
        ent = {
            "file": str(path.relative_to(root)),
            "ret": c.result_type.spelling,
            "params": [p.spelling for p in params],
            "variadic": ft.kind == ci.TypeKind.FUNCTIONPROTO and ft.is_function_variadic(),
            "noproto": ft.kind == ci.TypeKind.FUNCTIONNOPROTO,
            "ret_basic": basic(c.result_type),
            "params_basic": [basic(p) for p in params],
        }
        out[c.spelling] = ent
    return out


def main():
    out_path = sys.argv[1]
    files = [pathlib.Path(f).resolve() for f in sys.argv[2:]] or sorted((root / "game/src").rglob("*.c"))
    res = {}
    with multiprocessing.Pool(os.cpu_count()) as pool:
        for d in pool.imap_unordered(collect, files, chunksize=4):
            for k, v in d.items():
                if k in res and res[k]["file"] != v["file"]:
                    v.setdefault("dup", []).append(res[k]["file"])
                res[k] = v
    json.dump(res, open(out_path, "w"), indent=0, sort_keys=True)
    print(f"{len(res)} definitions", file=sys.stderr)


if __name__ == "__main__":
    main()
