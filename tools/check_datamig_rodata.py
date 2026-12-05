#!/usr/bin/env python3
"""Find decomp switch statements whose case labels disagree with the retail jump table.

Usage: tools/check_datamig_rodata.py <decomp build tree> <retail rom.z64> [path filter]

The decomp pins some C files' .rodata at their retail addresses with NOLOAD sections (linker_scripts/us/
datamig_bss.ld) and takes the bytes there from the ROM's data blob. The compiled jump tables are then never part
of the built ROM, so the build matches even when the C case labels send a state to the wrong body (fragment21's
func_82503F28: states 3 to 6 were scrambled, found in ares). The port compiles those switches from the C labels.

This compares, for every object whose .rodata the map places inside a loaded section, each word of that .rodata
that is relocated against the object's own .text (a jump table entry) with the retail word at the same address.
A mismatch prints the function, the case index and both targets.
"""
import os
import re
import struct
import subprocess
import sys


def sh(*args):
    return subprocess.run(args, check=True, capture_output=True, text=True).stdout


def parse_map(path):
    loads = []      # (vaddr, size, rom offset) of loaded output sections
    places = {}     # (object, input section) -> vaddr
    funcs = []      # (vaddr, name)
    cur_obj = None
    for line in open(path, errors="replace"):
        m = re.match(r"^(\.\S+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+load address 0x([0-9a-f]+)", line)
        if m:
            loads.append((int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16)))
            continue
        m = re.match(r"^ (\.\w+)\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+\.o)$", line.rstrip())
        if m:
            sec, addr, size, obj = m.group(1), int(m.group(2), 16), int(m.group(3), 16), m.group(4)
            if size and addr:
                places.setdefault((obj, sec), addr)
            continue
        m = re.match(r"^\s+0x([0-9a-f]{8,16})\s+(func_[0-9A-Fa-f]+|[A-Za-z_]\w*)\s*$", line)
        if m:
            funcs.append((int(m.group(1), 16), m.group(2)))
    funcs.sort()
    return loads, places, funcs


def rom_offset(loads, vaddr):
    for start, size, off in loads:
        if start <= vaddr < start + size:
            return off + vaddr - start
    return None


def function_at(funcs, addr):
    best = None
    for a, name in funcs:
        if a <= addr:
            best = (a, name)
        else:
            break
    return best


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    tree, rom_path = sys.argv[1], sys.argv[2]
    only = sys.argv[3] if len(sys.argv) > 3 else ""
    build = os.path.join(tree, "build")
    maps = [f for f in os.listdir(build) if f.endswith(".map")]
    loads, places, funcs = parse_map(os.path.join(build, maps[0]))
    rom = open(rom_path, "rb").read()
    bad = 0
    checked = 0
    for (obj, sec), addr in sorted(places.items(), key=lambda kv: kv[1]):
        if sec != ".rodata" or only not in obj:
            continue
        rom_at = rom_offset(loads, addr)
        text_at = places.get((obj, ".text"))
        path = os.path.join(tree, obj)
        if rom_at is None or text_at is None or not os.path.exists(path):
            continue
        relocs = sh("llvm-readelf", "-r", path)
        part = relocs.split("Relocation section '.rel.rodata'")
        if len(part) < 2:
            continue
        entries = []
        for line in part[1].split("\n")[2:]:
            f = line.split()
            if len(f) < 5 or not f[0][0] in "0123456789abcdef":
                break
            if f[2] == "R_MIPS_32" and f[4] == ".text":
                entries.append(int(f[0], 16))
        if not entries:
            continue
        tmp = "/tmp/_rodata.bin"
        subprocess.run(["llvm-objcopy", "-O", "binary", "--only-section=.rodata", path, tmp], check=True)
        data = open(tmp, "rb").read()
        for off in entries:
            mine = text_at + struct.unpack(">I", data[off:off + 4])[0]
            retail = struct.unpack(">I", rom[rom_at + off:rom_at + off + 4])[0]
            checked += 1
            if mine != retail:
                bad += 1
                fn = function_at(funcs, mine)
                fr = function_at(funcs, retail)
                print("%s: table word at 0x%08X: C label -> 0x%08X (%s+0x%X), retail -> 0x%08X (%s+0x%X)" % (
                    obj, addr + off, mine, fn[1] if fn else "?", mine - fn[0] if fn else 0,
                    retail, fr[1] if fr else "?", retail - fr[0] if fr else 0))
    print("%d jump table words checked, %d differ from retail" % (checked, bad))


if __name__ == "__main__":
    main()
