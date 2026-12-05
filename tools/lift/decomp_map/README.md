# Decomp link map

`pokestadiumgs-us.map` is the GNU ld link map of the decomp build the vendored `game/` is synced with
(`game/UPSTREAM.md`: `edc73b6` (pokestadiumgs PR #2781) + PR #2798). It holds section and symbol names, addresses and sizes
only, nothing from the ROM. The generated tables in `src/port/generated/` are built from it
(`tools/lift/regen_all.sh`), so they can be regenerated, here or by the Lift tables workflow on GitHub, without
building the decomp and without a ROM.

Update it with every decomp sync (UPSTREAM.md step 5): build the decomp at the new commit (`make extract && make rom`,
md5-matching), copy its `build/pokestadiumgs-us.map` here, and run `tools/lift/regen_all.sh` plus
`PORT_DECOMP_DIR=<decomp checkout> tools/gen_fragment_entries.py`.
