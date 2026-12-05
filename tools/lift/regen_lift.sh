#!/bin/sh
# Regenerates the data lifter tables (src/port/generated/lift_data.c, abs_syms.S, lift_aliases.ld).
# Needs: the decomp's link map (default: the copy committed at tools/lift/decomp_map/pokestadiumgs-us.map, which is
# names and addresses only; or a built pokestadiumgs checkout, `make init && make rom`), a configured build/ here
# whose libraries are built (`ninja -C build diaulos` may fail to link; the libraries are enough), and libclang
# (`pip install libclang`). No ROM: the tables only reserve storage that the game fills from the user's ROM at startup.
# Usage: tools/lift/regen_lift.sh [<pokestadiumgs checkout, or its link map>]
set -e
root=$(cd "$(dirname "$0")/../.." && pwd)
tmp=$(mktemp -d)
python3 "$root/tools/lift/read_map.py" "${1:-$root/tools/lift/decomp_map/pokestadiumgs-us.map}" "$tmp/syms.json"
# Keep the data cuts of an older map when a newer decomp dropped or moved labels (tools/lift/keep_labels.py): the map
# committed at tools/lift/decomp_map/keep-labels-from.map, or LIFT_KEEP_LABELS_FROM=<older decomp checkout or map>
# (set it empty to skip).
keep=${LIFT_KEEP_LABELS_FROM-$root/tools/lift/decomp_map/keep-labels-from.map}
if [ -n "$keep" ] && [ -e "$keep" ]; then
    python3 "$root/tools/lift/read_map.py" "$keep" "$tmp/syms_old.json"
    python3 "$root/tools/lift/keep_labels.py" "$tmp/syms.json" "$tmp/syms_old.json"
fi
nm "$root/build/libdiaulos_game.a" > "$tmp/nm.txt"
awk 'NF==2 && $1=="U"{print $2}' "$tmp/nm.txt" | sort -u > "$tmp/u.txt"
awk 'NF==3 && $2 ~ /[TDBRCSVW]/{print $3}' "$tmp/nm.txt" | sort -u > "$tmp/d.txt"
# Also every ROM symbol the sources name: a reference the optimizer drops at one -O level is kept at another
grep -rhowE '[A-Za-z_][A-Za-z0-9_]*' "$root/game/src" "$root/game/include" 2>/dev/null | sort -u > "$tmp/ids.txt"
python3 -c "
import json,sys
d=json.load(open(sys.argv[1])); names=set()
for v in d.values(): names.update(v.get('defined',{})); names.update(v.get('provided',{}))
ids=set(open(sys.argv[2]).read().split())
print('\\n'.join(sorted(names & ids)))" "$tmp/syms.json" "$tmp/ids.txt" > "$tmp/named.txt"
sort -u "$tmp/u.txt" "$tmp/named.txt" | comm -23 - "$tmp/d.txt" > "$tmp/undef.txt"
# names the rest of the host already defines (everything but the generated storage)
( cd "$root/build" && nm libport_os.a libultraship/src/libultraship.a libultraship/libImGui.a \
    $(find CMakeFiles/diaulos.dir -name '*.o' ! -name 'lift_data.c.o' ! -name 'abs_syms.S.o') libdiaulos_game.a 2>/dev/null ) |
    awk 'NF==3 && $2 ~ /[TDBRCSVW]/ {print $3}' | sort -u > "$tmp/host_defined.txt"
python3 "$root/tools/lift/collect_decls.py" "$tmp/undef.txt" "$tmp/decls.json"
python3 "$root/tools/lift/gen_lift.py" "$tmp/syms.json" "$tmp/decls.json" "$tmp/nm.txt" "$tmp/undef.txt" \
    "$root/src/port/generated/lift_data.c" "$root/src/port/generated/abs_syms.S" "$tmp/host_defined.txt"
if [ -n "$LIFT_KEEP" ]; then echo "inputs kept in $tmp"; else rm -rf "$tmp"; fi
