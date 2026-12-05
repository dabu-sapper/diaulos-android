#!/usr/bin/env python3 -I
"""Reads the link map of a Stadium 2 decomp build (pokestadiumgs: `make rom`, build/pokestadiumgs-us.map) into the
per-image symbol table the lifter generator reads (tools/lift/gen_lift.py): for every image (resident, fragment1..88
and the extra data segments such as fragment25_data2) its ROM offset, link address, loaded and bss ranges, and every
symbol it defines. Names the decomp's aliases.ld assigns (`D_x = D_y + n`) are listed under "provided" with their
address. The output holds names and addresses only, nothing from the ROM.

Usage: tools/lift/read_map.py <pokestadiumgs checkout, or its build/pokestadiumgs-us.map> <out.json>"""
import json, re, sys, pathlib

dec = pathlib.Path(sys.argv[1])
mp = (dec if dec.is_file() else dec / "build/pokestadiumgs-us.map").read_text(errors="replace").splitlines()
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent))
from port_names import rename_lines  # Diaulos-only names (tools/port_names.txt)
mp = rename_lines(mp)

sec_hdr = re.compile(r"^\.([A-Za-z_0-9]+)(?:\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)(?:\s+load address 0x([0-9a-f]+))?)?\s*$")
sec_cont = re.compile(r"^\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)(?:\s+load address 0x([0-9a-f]+))?\s*$")
sym = re.compile(r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_.$][\w.$]*)\s*$")
assign = re.compile(r"^\s+0x([0-9a-f]{8,16})\s+([A-Za-z_]\w*)\s+=\s+(.*)$")


def image_of(section):
    if section in ("text", "text_bss") or section.startswith("audio_"):
        return "resident"
    m = re.match(r"^(fragment\d+|gb_tower_emulator)(_bss|_relocations)?$", section)
    if m:
        return m.group(1)
    m = re.match(r"^(fragment\d+_data\d*)$", section)
    if m:
        return m.group(1)
    m = re.match(r"^(fragment\d+)_", section)  # placed statics (.fragment1_statics_data and the like)
    if m:
        return m.group(1)
    return None


images = {}
cur = None
cur_sec = None
pending = None  # a section header whose address and size are on the next line
in_discard = False
for line in mp:
    m = sec_hdr.match(line)
    if m and not line.startswith(". "):
        name = m.group(1)
        cur_sec = name
        cur = image_of(name)
        if cur is not None:
            images.setdefault(cur, {"vram": None, "rom": 0, "parts": [], "nobits": [], "defined": {}, "provided": {}})
        if m.group(2) is None:
            pending = name
        else:
            pending = None
            va, size, load = int(m.group(2), 16), int(m.group(3), 16), m.group(4)
            if cur is not None:
                images[cur]["_secs"] = images[cur].get("_secs", []) + [(name, va, size, int(load, 16) if load else None)]
        continue
    if line.startswith("/DISCARD/"):
        cur = None
        continue
    if pending is not None:
        m = sec_cont.match(line)
        if m:
            va, size, load = int(m.group(1), 16), int(m.group(2), 16), m.group(3)
            if cur is not None:
                images[cur]["_secs"] = images[cur].get("_secs", []) + [(pending, va, size, int(load, 16) if load else None)]
            pending = None
            continue
    if cur is None:
        continue
    m = sym.match(line)
    if m:
        images[cur]["defined"].setdefault(m.group(2), int(m.group(1), 16))
        continue
    m = assign.match(line)
    if m:
        name, a, expr = m.group(2), int(m.group(1), 16), m.group(3)
        # linker bookkeeping (section bounds, __romPos, asserts) is not game data
        if name.startswith("_") or re.search(r"_(ROM|VRAM|TEXT|DATA|RODATA|BSS)_?(START|END|SIZE)?$", name) \
                or name.endswith("_VRAM") or "ASSERT" in expr:
            continue
        images[cur]["provided"].setdefault(name, a)

# The decomp's aliases (aliases.ld) are evaluated outside any section: they appear at the top of the map's script
# listing, so find them by name in the whole map.
absolute = {}
for line in mp:
    m = assign.match(line)
    if not m:
        continue
    name, a, expr = m.group(2), int(m.group(1), 16), m.group(3).strip()
    if not re.match(r"^D_[0-9A-Fa-f]+\w*$|^func_[0-9A-Fa-f]+$|^[A-Za-z_]\w*$", name) or (name.startswith("_") and name != "_gp"):
        continue
    if re.match(r"^\(?[A-Za-z_]\w*(\s*\+\s*(0x[0-9a-fA-F]+|\d+))?\)?;?$", expr):
        placed = False
        for v in images.values():
            for _, va, size, _ in v.get("_secs", []):
                if va <= a < va + max(size, 1):
                    v["provided"].setdefault(name, a)
                    placed = True
        # outside every section: a segment address, or another name for an address the decomp assigns outright
        # (D_86728408x = D_86728408, where D_86728408 = 0x86728408 is fragment55 bss with no section)
        if not placed and (a < 0x10000000 or name.startswith("D_")):
            absolute[name] = a
    elif re.match(r"^0x[0-9a-fA-F]+;?$", expr):
        absolute[name] = a  # an absolute value: a segment address or ROM offset (D_437610 = 0x437610)

for name, v in images.items():
    secs = v.pop("_secs", [])
    for sname, va, size, load in secs:
        if sname.endswith("_bss") or sname == "text_bss" or load is None:
            if size:
                v["nobits"].append([va, size])
        elif size:
            v["parts"].append([va, load, size])
    if name == "resident":
        v["rom"] = 0  # parts carry ROM offsets
    elif v["parts"]:
        base = min(p[1] for p in v["parts"])
        v["rom"] = base
        v["parts"] = [[va, load - base, size] for va, load, size in v["parts"]]
    v["vram"] = min([p[0] for p in v["parts"]] + [n[0] for n in v["nobits"]]) if (v["parts"] or v["nobits"]) else None

# placed statics sections (.fragment1_statics_data at 0x83503cdc) lie inside their fragment's loaded part; they are
# C data the host defines, so drop parts nested in another part of the same image
for v in images.values():
    parts = sorted(v["parts"], key=lambda p: (p[0], -p[2]))
    kept = []
    for p in parts:
        if kept and kept[-1][0] <= p[0] and p[0] + p[2] <= kept[-1][0] + kept[-1][2]:
            continue
        kept.append(p)
    v["parts"] = kept
    v["nobits"] = [n for n in v["nobits"] if not any(p[0] <= n[0] < p[0] + p[2] for p in kept)]

images["absolute"] = {"vram": 0, "rom": 0, "parts": [], "nobits": [], "defined": {}, "provided": absolute}

# every label is also a name the lifter may give storage to (gen_lift.py reads "provided" for that)
for v in images.values():
    for n, a in v["defined"].items():
        v["provided"].setdefault(n, a)

json.dump(images, open(sys.argv[2], "w"), indent=1, sort_keys=True)
print(len(images), "images,", sum(len(v["defined"]) for v in images.values()), "defined symbols,",
      sum(len(v["provided"]) for v in images.values()), "assigned names")
