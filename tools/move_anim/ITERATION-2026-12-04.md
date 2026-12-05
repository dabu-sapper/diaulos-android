# Move comparison parity checkpoint

**Current PR #46 update:** the colour-noise experiment from `7fe03ae1` is rolled
back to preserve white arena markings. Sand Attack and Sleep Powder remain
known visual differences; see [KNOWN_DIFFERENCES.md](KNOWN_DIFFERENCES.md).
The results below describe the historical pinned build, not current PR coverage.

The fresh **251/251-move full sweep passes on one final combined build**.
All 5,996 in-scope animation checkpoints meet the mean RGB limit <=6/255
with timing alignment, and every fixture has matching seed, execution and
recorded battle-state evidence. The worst score is Razor Wind at 5.550/255.
The complete clips contain 10,405 checkpoints; later idle menus and post-move
replacement presentation remain outside the agreed animation scope.

Verified game source: `c67dc439ced459d808627b606f8e8bf1dbef7eac`.
Renderer: `547a8daebdd1e34ee692798bd2082b42a4f58a3f`.
Frozen native SHA-256:
`c092daa249ed2d2164b3218ba5ec354b81b1b757dd7c6833969d450bc5a90140`.
The sweep used the default 4x MSAA Metal renderer and eight workers. It
completed in 42.9 minutes. Reports, per-case provenance and the strict ledger
are under `build/comparisons/final-sweep-v2`; `current-ledger` now points to
these single-build results rather than combining historical targeted attempts.

All raw captures were removed after audit: 187,290 files, 64,530,021,978 bytes
(60.1 GiB). Reports, scores, logs, retention manifests and comparison panels
remain. The final audit-integrity check verified every saved report hash,
complete replay, state check, default MSAA setting and raw-capture cleanup.
The sweep process exited successfully. Native/reference builds, comparison
regressions, renderer arithmetic/selector tests and the independent MSAA GPU
probe also passed. No GitHub Actions runs were triggered for the pushed branches.

Historical targeted campaigns and unsuccessful experiments remain separate;
none were used to fill gaps in this full sweep.

## Confirmed shared renderer causes

| Change | Fresh paired evidence | Previous maximum | Passing maximum |
| --- | --- | --- | --- |
| Preserve shade opacity when fog uses register alpha | Charm | 7.327 | 4.876 |
| Same fog fix | Smokescreen | 7.045 | 3.136 |
| Same fog fix | Leer | 7.209 | 4.928 |
| Discrete signed RDP color noise | Sand Attack | 7.082 | 3.828 |
| Same noise fix | Mist | 6.023 | 3.517 |
| Same noise fix | Poison Gas | 6.513 | 3.516 |
| Compose both forced standard alpha blend cycles | Surf | 18.455 | 3.132 |
| Pass actual float coordinates and scale to Strip400 | Bind | 7.591 | 4.524 |
| Same four-caller argument fix | Wrap | 7.589 | 4.525 |
| Same four-caller argument fix | Disable | 6.524 | 3.640 |
| Respect opaque constant RGBA16 saturation | Confuse Ray | 6.021 | 4.290 |
| Same constant-write precision fix | Flash | 6.020 | 4.846 |

All listed moves passed every in-scope checkpoint and matched post-move state.
Artifacts are under `build/comparisons/fog-alpha-fix-v1`, `noise-fix-v1`, and
`double-blend-v2`, and `strip400-fix-v1`; immutable binaries and provenance retain the exact tested
versions. Raw captures are removed after audit; scores, logs and failure panels
remain. Controls from earlier shader versions and unsuccessful experiments remain
distinct from accepted attempts.

The reflection material uses `FOG_PRIM_A`: fog-register alpha supplies the fog
factor, while vertex shade alpha is still actual opacity. Forcing it to 1 made
reflected scenery opaque. RDP color noise has eight values, including signed
9-bit values; uniform floating noise altered cloud brightness.

The Surf trace proved matching camera/wave/quad/matrix data and visible original
RDP triangles. Read-only GPU pixel probes then proved the original blended layer
remained in its framebuffer through full sync. The original renderer applies
both blend stages; the port applied one. The new option uses a free bit after
the 16-bit Prism field. Shader caches now preserve both 64-bit IDs, and default
Prism packing no longer sign-extends into unrelated feature bits.

The final combined source also models the reference's five-bit blend weights and
final-cycle alpha-255 shortcut. That precision refinement is reference-derived;
it is not a claim that the seven older passing captures used that final source.
The Strip400 regression compiles all four real callers against a checking
callee; passing float bit patterns as integer values fails its coordinate/scale
assertions, while the corrected float arguments pass.
The new cache-key check exercises the production enum, macro, decoder and each
backend's cache key type, including high-bit variant separation and the Prism
sentinel. The unused combiner-key field is zero-initialized before comparison.

An older Stadion workaround initializing the beam strand phase to zero was
tested and rejected as a parity fix: it worsened Ice Beam. Original stack-write
traces show several semantic sources for that stale retail local. Investigation
continues without replacing original behavior with a constant in the reference.

## Opaque constant RGBA16 precision

The remaining full-screen white flashes use actual color-buffer triangles with
an ENV constant, a first-stage NOP blender and final standard alpha blending.
Their depth-buffer clear is unrelated. The reference stores saturated channels
as five bits; a uniform maximum channel reconstructs to 248 before VI gamma
dither, while the host RGBA8 target previously kept 255. Only proven constant
PRIM/ENV, opaque, two-cycle passthrough writes to RGBA16 receive the saturation
ceiling. Midtones, translucent writes, textures, shade gradients, fog, grayscale,
RGBA32 and custom Prism shaders remain outside this rule. This changes the game
renderer, not the comparison threshold or image normalization.

`constant-rgba16-v1` contains the complete paired Confuse Ray and Flash evidence.
Substitute did not pass this constant-color fix alone. It now passes with the
ordered RGBA16 blend/store path described below. The production-selector regression
at `tools/test_constant_color_precision.py` covers eligible constants and rejects
other formats, blend paths, translucent inputs and nonconstant combiners.

## Beam state and coherent comparison inputs

The explicit retail beam-phase cache reproduces 1,157/1,157 original stack reads
across Ice Beam, Hyper Beam and a second Ice Beam seed. The original word is
left by color interpolation, emitter arguments, a saved controller address and
the audio projection angle. Recording those semantic writes replaces host stack
undefined behavior. Ice Beam then passed its full replay at max4.706/255.
The tested call paths are the guarantee; arbitrary outside-battle stack depths
have not been established by this evidence.

`@effect_clock_ready 0` is an explicit paired fixture input, not a production
pacing fix. It resets at the first resource-ready callback after presentation on
both cores. The original loader can take one additional game tick. Derived
particle counters are refreshed, and actor curve/event update stamps are
invalidated without changing animation frames. A matched nonzero-clock control
proved that an old stamp collision caused Aeroblast's differing joint anchor;
the coherent fixture passed its full replay at max3.577/255. Production gameplay
does not enable these forced-clock inputs.

## Move visuals versus subsequent battle presentation

Opt-in `PORT_XCHECK_VISUAL=1` / `ARES_REF_VISUAL=1` producers record a completion
only after both actors finish the same move, visual activity has actually been
observed, and every effect callback/script/pending/particle/spawn queue drains.
The audit uses the boundary only when both implementations have complete,
matching evidence through the next command state. Bounds pair each execution
ordinal separately, so a charging turn cannot borrow a later hit turn's boundary.
The original renderer retains an eight-VI display tail; native task completion
and readback use the current frame. Missing evidence keeps conservative scope.

Fresh full-coverage Hyper Beam, Selfdestruct and Explosion runs passed within
the agreed move-animation and matching-end-state scope (max3.393,5.476,5.476).
Their later KO/replacement presentation still has large image differences;
full-clip scores and panels remain recorded and are not claimed to match.
Recover also passed at max3.283 after allowing the reference's queued move
frames that remain visible shortly after the CPU reaches command state.
Shadow Ball passed its full 96-checkpoint replay with paired visual completion
and matching final state at max4.095; later presentation differences remain in
the full-clip report.

## Final targeted cases

Quantizing interpolated coordinates to the original S10.5 grid before tile left
shifts fixed Razor Wind (5.475), Whirlwind (4.858), Roar (4.823) and Meditate
(5.432). Eligibility excludes scaled replacements, framebuffer textures and
uploaded dimensions that differ from logical dimensions.

The supported Apple Metal main RGBA16 target now performs ordered integer
blend/store for the proven two-cycle NOP/final-standard path. It preserves
five-bit destination precision and ordered RGB dither between draws. Unsupported
formats, blend modes, noise dithering and device/target variants retain their
existing path. Substitute passed a complete production-default replay at 3.085.
The selector and exhaustive integer arithmetic regressions accompany the change.

The game defaults to 4x MSAA. A conservative single-sample guard caused one
Substitute regression in the first combined sweep (7.096); that sweep stopped
after 16 actual replays, with the other 15 passing. Independent Apple M4 GPU
probes checked every sample after partially covered, repeated translucent draws
and proved exact RGB5 recurrence at 1x, 2x and 4x. The store path supports those
sample counts using the same fragment library and separate pipeline variants.
Unsupported sample configurations retain the ordinary renderer. The reference
pre-battle cache was also checked against a fresh cold boot: all R/A/E/V/S/Q
streams matched and all 612 images passed, with a maximum of 0.363/255.
The corrected default-4x Substitute replay passed all 36 checkpoints at a maximum
of 3.086/255, with matching final state. The subsequent full combined sweep passed all 251 fixtures on the corrected
build; the earlier stopped sweep remains a separate failed attempt.

Guillotine passed its full 72-checkpoint replay at 4.693 with matching battle
state. Its later KO/replacement presentation remains outside the agreed scope
and is retained in the full-clip report.
