# Vendored decomp

This directory is the `src/`, `include/` and `lib/ultralib/` of the Pokémon Stadium 2 decompilation,
[team-hippodrome/pokestadiumgs](https://github.com/team-hippodrome/pokestadiumgs), with the port's changes edited in
place (marked `PORT` where they are port-only).

Last synced with: `e35a843` (`master`, decomp PR #2824)

Also taken ahead of the sync: decomp PR #2798 (merge `9ca4d700`, the GB Tower fragment
`src/fragments/gb_tower_emulator/`), whose diff only adds files and applies cleanly on `78fd1791`. The Game Boy CPU,
LCD and SGB core stays hand-written asm upstream; the port's native core replacing it is
`src/fragments/gb_tower_emulator/gb_tower_emulator_core.c`. A later sync that reaches #2798 merges no-op there.

`README.md` is the decomp's own README.

To sync with a newer decomp commit, three-way merge the decomp's changes since the commit above into this directory,
then update the commit above. Go one decomp PR (first-parent merge on `master`) at a time:

1. `tools/sync_decomp.py --hold-layout <names> <pokestadiumgs> <from> <to>`: merges each changed file (renames followed)
   with the port's copy as "ours"; conflicts keep diff3 markers. It never takes the decomp side of a hunk the port
   changed. `<names>` lists the structs whose host layout differs from the N64's (`tools/layout_diff.py`, first column):
   a function the decomp changed that uses one of them keeps its old text, and so does a changed definition of one of
   them whose field types changed, because the decomp's form may read N64-layout memory (lifted data, blocks allocated
   with N64 sizes) through the struct. Those are listed in `build/sync_held.txt`; append them to `sync_held.txt` here,
   under the step, as follow-ups to port by hand (host-typed, the way the rest of the port is).
2. `tools/sync_resolve_decls.py $(grep -rl '^<<<<<<< port' game)`: resolves the hunks where the decomp only deleted
   lines or only changed declarations, keeping every line the port added. Resolve what is left by hand.
3. Build with `ninja -k 0`. Clashes between the decomp's per-file headers and the port's host-typed prototypes:
   `tools/strip_local_decls.py <port header> <names>` for names the port centralizes (port_types.h, main_pool.h,
   memmap.h); otherwise the decomp header takes the port definition's signature, with a `PORT` note. Calls the decomp
   leaves undeclared (IDO's implicit declarations) get the port's old declaration back.
4. `tools/check_proto_width.py` (libclang) and `tools/audit_width.py <build dir>` on the old and new trees: no new
   declaration/definition width mismatches, and every new pointer/integer warning explained.
5. Build the decomp at `<to>` (`make extract && make rom`), copy its `build/pokestadiumgs-us.map` to
   `tools/lift/decomp_map/` (the tables are regenerated from that copy), then `tools/lift/regen_lift.sh`, `tools/gen_func_table.py`
   and `tools/gen_fragment_entries.py` with `PORT_DECOMP_DIR` pointing at it.
6. Boot to game frame 1540 (`PORT_SHOT_AT=300,600,900,1200,1540 PORT_STOP_AT=1540`) and byte-compare the pictures
   with the same run of the tree before the sync; the boot is deterministic at those frames.

Host-layout exceptions to the hold list: the port allocates these at their host size (GeoNode_Create* use
`sizeof`, the load context and results are host objects), so the decomp's typed code on them is right and they are left
out of `<names>`: the scene-graph nodes in `include/geo.h` (S1_GraphNode, S1_unk_D_86002F34_*, S1_unk_D_8690A610,
S1_unk_func_80011B94, the display object S1_unk_D_86002F58_004_000 and its parts), SceneDirectionalLight,
SceneBackgroundRequest, SceneLoadQueue, SceneLoadContext, SceneLoadResult, and Gfx. Still held: the graph commands
(S1_unk_D_800ABE00_cmd*), the animation context S1_unk_D_800ABCC0*, S1_unk_func_80016B30_arg0,
S1_unk_D_86002F34_000_014 and SceneAnimationBank, which are read from N64-layout data. Display objects that live in
storage the lifter sizes for the N64 (`unsigned char[N64 size]` in lift_data.c, e.g. fragment 53's D_86510010) are
not host objects: code that indexes them stays in the port's form until the lift gives them host-sized storage.

Shared globals (decomp PR #2777): the decomp moved most local `extern` declarations into central headers
(variables.h, fragment30_globals.h, fragment64_shared.h). Where a central type would change how the port's code or the
data lifter treats a global, the port keeps its own view, with a PORT note:
- `D_80126420` is declared in geo.h as `S1_GraphNode[1]` (the decomp's `u8[]` would let the lifter place the
  0x30-byte host node in 0x18 N64 bytes).
- `D_88006020` is `F29TextMask[1]` (moved to fragment30_globals.h) so it is lifted in host layout.
- `D_87F11980` is `u8 *` and `D_87F119DC` is `void *`: both objects are read at N64 byte offsets and their decomp
  types have pointer fields.
When a global's central type becomes a pointer, check the port's own lines for integer arithmetic on it
(`X += 8` on a `Gfx *` skips 8 commands).

State structs (decomp PR #2778): the decomp typed fragment state blocks (lab PC, minigame select, Mr. Mime, area
select, ...) with structs that hold pointers, but the blocks are still allocated with their N64 sizes
(`Util_Malloc(0x144)`). Those structs are on the hold list, their globals are `u8 *` in the port, and functions that
reach them through `G->` keep the port text (listed in sync_held.txt). Porting one means allocating it with `sizeof`
and typing every access in the same change.

Extern unify (decomp PR #2779): the decomp removed the remaining local `extern` declarations, so each global now has
one type, and the data lifter sizes and byte-swaps its storage from that type alone. After a sync step like this one,
diff `lift_data.c` against the previous step (storage sizes, element types, aliases) and give the central declaration
the port's type where the lift got worse, with a PORT note: `D_8418CA20[256]` (unsized, the table was clipped to 31
entries) and `D_8AB11D08` as `void *` (it holds a pointer; as `u32` it had 4 bytes of storage). Also check the port's
own lines that used a removed local declaration with a different element size; `wrapold.py` in the sync notes casts
those uses back to the old view.

Battle engine raw offsets (decomp PR #2781, Dec 2026): the port's fragment 79 is host-typed (ActivePokemon and friends)
well past the decomp's typing, and the line-level merge of this PR silently dropped whole port functions (diff3 on
reformatted code). This step was merged function by function instead (`fmerge.py` in the sync notes): a function takes
the decomp's text only if the port had left it as the decomp base had it (identifier renames allowed, PORT comments
not) and the new text uses no layout-divergent struct; every other function and all top-level declarations keep the
port's text. fragment79.h stays the port's, with the decomp's new typedefs appended at its end (unused by port code
until someone ports them). Check a sync result with `lost_lines.py` (port lines that disappeared without the decomp
deleting them) before building.

Deslop sweep (decomp PRs #2783 to #2791, Dec 2026): merged the same way, function by function, with three more rules.
Headers keep the port's text; the decomp's new typedefs and declarations are appended only when the port names them
nowhere (the decomp's new `variables.h` externs are left out: the port declares those objects where it owns them). A
decomp function that newly declares a function-scope `static`, or names a data symbol the port never names, keeps the
port's text: the data migration (#2791) turns labelled data into statics, which the port's lifted data would no longer
reach. A function that the build rejects after the merge goes back to the port's text. func_86106784 (Gutsy Golbat),
hand assembly until #2783, is ported from the decomp's new C with host types.

The data migration also drops labels from the link map and adds new ones, which would re-cut the lifted storage. The
lift keeps the cuts of the map before the migration (`edc73b6` + PR #2798), committed as
tools/lift/decomp_map/keep-labels-from.map next to this step's map (`3a9853a` + PR #2798): regen_lift.sh reads it
through tools/lift/keep_labels.py, so tools/lift/regen_all.sh and the Lift tables workflow cut the data the same way.
That is safe while the ROM stays byte-identical.

Macros, fakes, GB Tower split, annotations (decomp PRs #2814 to #2823, Dec 2026): merged the same way. The decomp's new
`#define`s are appended to the port's headers where the port names them nowhere, its new headers (items.h, moves.h,
pokemon.h, types.h) are added whole, and a function taken from the decomp brings its new `#include` lines along.
`M_PI` is defined in math.h when libultraship's gu.h doesn't define it. The GB Tower files (#2798) are the port's own
since PR #35, so they are not merged. #2823 took the Diaulos names in tools/port_names.txt upstream, so those lines are
gone. The committed map is now `71c7527`'s; keep-labels-from.map
stays the pre-migration one, and keep_labels.py takes the newer map's name where only a label's name changed.

#2824 (Dec 2026) only added function comments that came from this directory, so every hunk resolved to the port's
side and nothing in game/ changed. It moved no symbol, so the committed map stays `71c7527`'s and the generated tables
are unchanged.
