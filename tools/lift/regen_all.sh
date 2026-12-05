#!/bin/sh
# Regenerates every table built from the decomp's link map: the data lifter (lift_data.c, abs_syms.S, lift_aliases.ld)
# and the function table (port_func_table.c), from the map committed at tools/lift/decomp_map/. Run it after a merge
# instead of picking a side of a conflict in src/port/generated/ (the Lift tables workflow does the same on GitHub).
# port_fragment_entries.c is left alone: it also needs the decomp's fragment headers, and only changes with a decomp sync.
# Needs build/ configured and its libraries built (`ninja -C build -k 0 diaulos`) and libclang (`pip install libclang`).
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
sh "$root/tools/lift/regen_lift.sh" "$root/tools/lift/decomp_map/pokestadiumgs-us.map"
PORT_DECOMP_MAP="$root/tools/lift/decomp_map/pokestadiumgs-us.map" python3 "$root/tools/gen_func_table.py"
