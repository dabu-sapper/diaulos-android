# Move comparison fixes and validation, 2026-12-04

**Visual acceptance is still in progress.** The execution results below are not
a claim that all moves passed the agreed mean RGB limit of **6/255**. Shared
timeouts, missing actual effects and checkpoints above that limit remain
unverified. The fresh instrumented campaign is under `build/comparisons/parity-v2`,
and corrected replays and the 251-move ledger are under `build/comparisons/parity-v5`.

Surf's terrain initializer also supplied a single `f32` to a helper that writes
a three-component anchor. It now supplies a `Vec3f`. An AddressSanitizer fixture
compiling the actual initializer reproduces `stack-buffer-overflow` in the old
source and passes both left/right initialization branches with the fix
(`tools/test_terrain_anchor.py`). The affected 36-checkpoint Surf replay in
`build/comparisons/parity-v24` completes and matches S/Q battle state, but retains
nine visual outliers (maximum 18.455/255). This memory-safety fix does not resolve
or waive those rendering findings.

The current isolated sweep is `build/comparisons/parity-v19/isolated`, with
eight workers and all 251 prerequisite-aware routes. Its provenance locks both
binaries, routes, ROM, cache and audit sources. Acceptance uses the user's
animation-plus-matching-end-state scope: timestamped post-move command-menu tails
are retained but excluded, and animation images cannot match reference menu
frames. Missing end boundaries stay unresolved. Older counts below use older
binaries or full-clip acceptance and do not establish current coverage.

The v17 natural-clock sweep was superseded after 47 audited cases; its directory
and incomplete status are retained. An independent v18 control found a six-frame
global render-counter offset at Screech's presentation (port 2188, ares 2182).
Resetting this texture clock on both sides at each move presentation, explicitly
as a deterministic fixture, changed Screech from three animation outliers
(maximum 7.760/255) to zero (maximum 3.622/255, 30 animation checkpoints plus six
retained menu checkpoints). All measured R/A/E/V/S/Q streams were unchanged
between the natural and controlled runs. This is a fixture correction, not a
claim about ordinary gameplay timing. v19 records `@effect_clock 0` in every
route, preserves incoming/reset clocks, and freezes its audit source alongside
its binary provenance.

The original ROM's Sketch script is `[1,2,61,255]`; dispatch entry 61 is
0x8412D2D4 (`BattleAnim_Table_84185F10_037`), which does not copy a move. Its
expected no-copy result is now audited explicitly rather than requiring a
copy unsupported by this original handler. Nightmare now checks the original
handler's volatile flag (battle-row 0xD bit 0), with sleep as a prerequisite,
instead of requiring residual HP loss before the following turn.

Before this sweep, the v17 cached Transform reference was independently compared
with a fresh boot: all R/A/E/V/S/Q streams matched, and all 612 captured reference
frames passed a +/-4-frame comparison (maximum mean RGB 0.362/255). Both controls
passed Transform's animation and copied battle-state checks, with 14 animation
checkpoints and 22 retained menu checkpoints. The cache is before battle loading
and random-seed/fixture application; its state, binary, ROM, prefix and seed are
checked on every use. These controls validate cache use, not the other 250 moves.

The subsequent camera-shake correction (`258c47a`) matches the ROM's `lhu` at
0x84110BBC: convert the signed phase to `u16` before indexing the cosine table.
The independent Ember control improves from three outliers (maximum 10.905/255)
to zero outliers across 36 checkpoints (maximum 3.719/255), with identical move
execution and HP/status/move/PP snapshots. Other visual findings remain open.

The revised charging route starts at `exec1` for 180 frames, then synchronizes
at the attack presentation. A fresh Fly control reaches all three sync points
without timeouts and pairs all 48 captures; five visual outliers remain, so it
is not visually accepted. Earlier `_hit` captures that timed out do not prove
charging-attack coverage.

Further effect-rendering corrections are being replayed in `parity-v15`:

- The shared effect scratch area was allocated from an eight-record trail
  declaration (6,976 host bytes), although other effects and its reset use the
  full 0x5C90-byte N64 region. The 7,200-byte host ripple grid overwrote the
  following shared matrix. Reserve twice the N64 scratch capacity for host
  expansion, retaining the original N64 symbol extent and neighbouring aliases.
- That shared matrix, `D_841A4D08`, was also declared as bytes. Graphics translation
  consequently byte-swapped a matrix already written in native word order,
  placing the ripple grid outside the viewport. Declare it as `Mtx[1]` and give
  its generated symbol matrix metadata. Screech's purple overlay is restored;
  its 36-checkpoint control improves from 10 outliers (maximum 24.363/255) to
  three (maximum 7.759/255). Those remaining stat-lowering outliers stay open.
- The model-relative camera at 0x8410E8E4 also needs unsigned rotation indices,
  matching the ROM's `lhu` instructions at 0x8410E930 and 0x8410E984.

`tools/test_effect_scratch.py` compiles the real ripple initializer/update with
a next-global canary: the old allocation overwrites it; the enlarged storage
preserves it. The data-lifter fixture checks raw versus native classification.
Temporary GPU vertex tracing was removed, and libultraship remains at its
original pinned commit.

The isolated Bide route now explicitly commands four storing/release turns
against Tackle: 144/144 checkpoints pass (maximum 5.847/255), with matching
state and actual release damage. Counter, Sleep Talk and the standalone Splash
control also have passing prerequisite-aware attempts. These findings do not
establish full coverage of a later binary: the ledger can require an exact
binary SHA-256 using `--port-binary`.

The `parity-v16` instrumented controls add matching active battle-row `Q`
snapshots. Transform passes all 36 checkpoints and copies Abra's species,
types, moves and stats on both implementations. A `record1` attack sync resolves
Dig's missing presentation event: its charge/hit control pairs all 48 captures
without a timeout and passes the visual margin. Snore also passes all 36
checkpoints after restoring the shared effect matrix. A fresh Screech reference
with continuous capture still has the same three stat-effect outliers; its
active battle-row snapshots agree exactly. These remain visual findings.

The comparison integration is `comparison/moves-2026-12-04`; fixes are on
`fix/move-comparison-parity`. See `TRIAGE-2026-12-04.md` for the preserved initial findings.
The reference remains ares `9408cb43d4948fc3ea6e152a307a34348df3fe04`, libultraship remains
`257a05c4cfafeec485a4d3b25dba8cf9823a07fe`, and the USA ROM MD5 is
`1561c75d11cedf356a8ddb1a4a5f9d5d`. No ROM data or game pictures are committed.

## Changes

| Initial finding | Cause and correction |
| --- | --- |
| 20 batches crash in battle command dispatch | A byte stream beginning at a preceding symbol's N64 end resolved to the preceding host allocation's end, which held an unrelated pointer table. Lift the new object independently, including same-type boundaries. |
| Thundershock and Milk Drink resource crashes | A cached raw block was reused as a native pointer-bearing effect record at the same address, skipping endian conversion and relocation. Apply type compatibility checks at block starts and permit independent typed views of named byte data. |
| Six apparent TMEM crashes | Radial-effect initialization wrote ten large states beyond a small lifted allocation, corrupting the heap. Give all readers/writers one typed ten-element pool and a consistent layout with widened vertex pointers. |
| Wrong attack camera/pose | Species/preset membership tables had mixed byte and word declarations. Scan constant lists in original N64 halfword order. |
| Sky instead of the fainted Pokemon | Two raw camera selector tables were read as native halfwords. The fainting table selected 4352 instead of 17, placing the eye and target together. Read both selectors in big-endian order. |
| Substitute hangs after the Tri Attack crash is fixed | Converted geometry filled all 61,440 bytes of the special-model pool, leaving no animation buffer. Scale special-model capacity for widened host pointers; do not wait for a rejected animation request without an outstanding completion. |
| Metronome silently exits with missing pictures | The screenshot monitor terminated an unchanged screen before the shared 6000-retrace sync timeouts could expire. Disable that early exit in comparison runs; retain process timeouts and completion checks. |
| Animation frame zero shows the preceding menu | The request was consumed while the route clock waited at its sync point. Capture on the first route tick after that wait. |
| Incomplete runs appear successful; charging attack sheets absent | Record capture/sync counts and timeout indices in `validation.json`, fail incomplete or asymmetric runs, and recognize `_hit` labels in contact sheets. |

The existing `PORT_SPEED=max` replay now also bypasses the presentation limiter. Normal-speed behavior is unchanged.

## Validation and artifacts

The affected set contains **35 original multi-move batches, 140 moves, and 5,148 checkpoints**. It includes all
28 initially crashing batches, the Metronome exit, the three noncrashing divergent batches, and the reported
camera/black-frame routes. The broad replay uses seven parallel workers. Five original fainting/switching sequences
are additionally replayed with the final selector correction, followed by a uniform final-build replay of all
35 affected batches with ten workers. The final provenance identifies the tested binary by SHA-256.

Final uniform-build result: **35/35 batches complete, 5,148/5,148 paired checkpoints, 283 sync records, no game process
failures, no missing captures and no asymmetric timeouts**. All 18 expected timeout points agree. The 70 initial seed
draws and 270 move-presentation side events match ares exactly. No animation request was rejected.

Artifacts are local and ignored by git:

- `build/comparisons/fixes/final-port-vs-ares/summary.json`: aggregate execution, capture, synchronization and event checks.
- `build/comparisons/fixes/final-port-vs-ares/provenance.json`: the final binary SHA-256, baseline versions, exact route selection,
  runner hash and concurrency settings.
- `build/comparisons/fixes/final-port-vs-ares/report/report.md`: strict checkpoint comparisons.
- `build/comparisons/fixes/final-port-vs-ares/timing-aligned-report/report.md`: separate timing search for the five original
  camera/transition reproducers; nominal scores and offsets remain available.
- `build/comparisons/fixes/final-port-vs-ares/sheets/summary.md`: contact sheets, including charging attack turns.
- `build/comparisons/fixes/ice-punch-final-wide/report/report.md`: a fresh ares replay of the original Ice Punch sequence
  with a wider trailing capture window.

Original ares captures are reused only for the exact original routes, ROM, seed and reference build. Fresh paired
single-move controls and the wider Ice Punch reference provide independent checks. The preserved original campaign
and failed intermediate builds remain available; they are not overwritten by the final result collection.
The final strict report combines five parallel per-batch report workers; their logs are retained in `report-parts`.
Redundant intermediate serial report jobs were stopped after their captures had been preserved.

The black-frame outliers were real transition frames paired at different times: ares has Twister's transition
48 frames later (difference about 0.7/255) and Ice Punch's 56 frames later (about 4.9/255 with the wider reference).
They do not demonstrate a missing arena. The strict report deliberately retains these timing differences.
After the selector correction, the original Megahorn fainting checkpoint at frame 450 improves from about 37 to
3.3/255. Fresh Sweet Scent and Aeroblast controls improve from median differences around 13 and 16 to around 3.

Heap/stack sanitizer replays cover Bind, Twister, the original Milk Drink sequence, and the original Substitute
sequence. The final special-model fix completes Substitute's 144 checkpoints. Sanitizer runs disable leak checks,
container annotations and global redzones because unrelated startup checks in those areas fail before battle;
this is not a claim that those checks passed.

Regression checks:

```sh
clang -std=c11 -Isrc/port src/port/data_lift.c tools/test_data_lift.c -o build/test_data_lift
build/test_data_lift
build-tools/bin/python -I tools/move_anim/test_campaign.py
build-tools/bin/python -I tools/screen_diff/test_compare.py
build-tools/bin/python -I tools/test_gen_macho_aliases.py
cmake --build build -j 4
git diff --check
```

The synthetic lifter fixture covers independent boundary objects, genuine image-end pointers, incompatible cached
views and image reloads. Campaign tests cover process failure preservation, missing captures despite zero exit,
sync-boundary capture timing, reference reuse, asymmetric timeouts and `_hit` sheets. Timing-search tests ensure
alignment cannot borrow frames from another move or charge/attack turn and preserves nominal scores.

Completion and matching seed/move-event sequences establish the tested route outcomes, not bitwise equality of all
battle RAM. Renderer/filter differences and within-animation timing drift remain visible in the image reports.
No GitHub workflows or open project issues were configured at the time of validation.
