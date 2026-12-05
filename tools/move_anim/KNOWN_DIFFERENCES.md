# Known move comparison differences

Before PR #46 lands, the colour-noise changes from libultraship `7fe03ae1`
are removed. The renderer uses its previous uniform NOISE input again;
OpenGL also uses its previous multiplier clamp. Arena markings must stay white.
The fog-opacity, two-cycle blending and shader-key fixes from that commit remain.

| Move | Current review status |
| --- | --- |
| 28 — Sand Attack | Known visual difference from ares; unresolved. |
| 79 — Sleep Powder | Known visual difference from ares; unresolved. |

Do not report either move as visually fixed merely because its whole-frame mean
RGB score falls below 6/255. A metric pass and matching recorded battle state do
not resolve these known visual differences. The threshold is unchanged.

The 251-move sweep in `ITERATION-2026-12-04.md` is historical evidence for its
explicitly pinned renderer, which included the noise experiment. It does not
certify this rollback or establish that all moves currently match. Keep its
artifacts and provenance unchanged. No new full-sweep claim is made here.

Focused before/after captures cover the arena, Sand Attack and Sleep Powder.
Comparison images and their capture provenance are kept locally, outside Git.
