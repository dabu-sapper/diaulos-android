# Remaining-move renderer fixes

Validation continues only for previously non-passing moves. The acceptance rule
remains mean RGB difference <=6/255 after timing alignment, with matching battle
state and complete execution/capture evidence. Historical passes across different
binaries do not establish full coverage of the latest build. A full sweep is
deferred until the remaining cases pass.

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
Substitute still failed and remains unresolved. The production-selector regression
at `tools/test_constant_color_precision.py` covers eligible constants and rejects
other formats, blend paths, translucent inputs and nonconstant combiners.
