# Optional original-renderer diagnostics

The normal reference build needs only `ares-host-hooks.patch`, applied by
`build.sh`. Two additional read-only diagnostics used for move parity are
available as opt-in patches against the pinned ares checkout. They do not alter
ordinary reference runs unless their environment switches are enabled.

Apply either patch from the diaulos root, then rebuild `ares_ref`:

```sh
git -C build/ares/ares apply --unidiff-zero ../../../tools/ares_ref/ares-rdp-diagnostics.patch
cmake --build build/ares/build --target ares_ref -j4
```

`ARES_REF_RDP_TRACE=PATH` records the exact RDP command words submitted to the
original GPU backend. `ARES_REF_RDP_FIRST` and `ARES_REF_RDP_LAST` select route
ticks (defaults 12330–12334). `ARES_REF_RDP_PROBE=PATH` additionally samples the
tracked color image and three battle framebuffers before/after the Surf cyan
triangles and full sync. `ARES_REF_RDP_PROBE_FRAME` selects the route tick
(default 12331). The probe waits for GPU completion; it is diagnostic, not a
performance benchmark.

The independent `ares-beam-stack-watch.patch` observes writes overlapping
physical stack addresses `0xAA7B8..0xAA7BF` in this battle fixture:

```sh
git -C build/ares/ares apply --unidiff-zero ../../../tools/ares_ref/ares-beam-stack-watch.patch
cmake --build build/ares/build --target ares_ref -j4
```

`ARES_REF_BEAM_WRITES=PATH` enables the watch and JIT store slow path;
`ARES_REF_BEAM_WRITES_FIRST/LAST` select route ticks (defaults 12000–12205).
`ARES_REF_BEAM_TRACE=1` records the value actually read by the beam update in
the ordinary xcheck log. Generic `ARES_REF_PEEK` hooks can attribute writer PCs
to callers via their RA/SP fields. This watch is specific to the documented ROM
and call stack, not a general memory watch API.

Freeze each diagnostic binary with its source/patch hashes before running it.
Use `git apply --unidiff-zero -R` with the same patch after the build to restore the core, and
retain ordinary controls to check that R/A/E/V/S/Q streams are unchanged.
Auditing removes regenerable captures by default while preserving logs, scores
and failure panels.
