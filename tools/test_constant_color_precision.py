"""Exercise the production precision selector with distinct RDP draw states."""
from pathlib import Path
import re
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class ConstantColorPrecision(unittest.TestCase):
    def test_only_proven_opaque_rgba16_constants_select_storage_ceiling(self):
        text = (ROOT / 'libultraship/src/fast/interpreter.cpp').read_text()
        start = text.index('static const RGBA* OpaqueRgba16Constant(')
        end = text.index('\n}\n', start) + 3
        selector = text[start:end]
        header = (ROOT / 'libultraship/include/fast/interpreter.h').read_text()
        rgba = re.search(r'struct RGBA\s*\{.*?\};', header, re.S).group()
        source = '''#include <cassert>
#include <cstdint>
#include "fast/lus_gbi.h"
'''+rgba+'''
struct RDP {
 uint32_t color_image_format, color_image_size, other_mode_h, other_mode_l;
 uint64_t combine_mode;
 RGBA prim_color, env_color;
};
'''+selector+'''
int main() {
 RDP draw{};
 draw.color_image_format=G_IM_FMT_RGBA; draw.color_image_size=G_IM_SIZ_16b;
 draw.other_mode_h=G_CYC_2CYCLE; draw.other_mode_l=0x0c184240;
 // Actual original white-flash combiner: FCFFFFFF / FFFEFA38.
 draw.combine_mode=0x001ff1fffbffbfffULL;
 draw.env_color={255,255,255,255}; draw.prim_color={255,255,255,255};
 assert(OpaqueRgba16Constant(&draw)==&draw.env_color);
 auto rejected=[&](RDP candidate) {assert(OpaqueRgba16Constant(&candidate)==nullptr);};
 RDP candidate=draw; candidate.env_color.a=254; rejected(candidate);
 candidate=draw; candidate.color_image_size=G_IM_SIZ_32b; rejected(candidate);
 candidate=draw; candidate.color_image_format=G_IM_FMT_IA; rejected(candidate);
 candidate=draw; candidate.other_mode_h=G_CYC_1CYCLE; rejected(candidate);
 candidate=draw; candidate.other_mode_l=0x00504240; rejected(candidate);
 candidate=draw; candidate.other_mode_l=0xc41041c8; rejected(candidate);
 // A shade-dependent output is a gradient, even when these test vertices are white.
 candidate=draw; candidate.combine_mode &= ~((uint64_t(7)<<13)|(uint64_t(7)<<25));
 candidate.combine_mode |= (uint64_t(G_CCMUX_SHADE)<<13)|(uint64_t(G_ACMUX_SHADE)<<25);
 rejected(candidate);
 // A second cycle that replaces the first result is not a proven passthrough.
 candidate=draw; candidate.combine_mode |= uint64_t(G_CCMUX_ENVIRONMENT)<<(28+13);
 rejected(candidate);
 // Format is part of saved RDP state, so a copied RGBA32 state cannot inherit eligibility.
 candidate=draw; candidate.color_image_size=G_IM_SIZ_32b;
 RDP restored=candidate; rejected(restored);
}
'''
        with tempfile.TemporaryDirectory() as d:
            base = Path(d)
            (base / 'precision.cpp').write_text(source)
            subprocess.run(['c++', '-std=c++17', '-I'+str(ROOT / 'libultraship/include'),
                            str(base / 'precision.cpp'), '-o', str(base / 'precision')],
                           check=True, capture_output=True)
            subprocess.run([str(base / 'precision')], check=True)


if __name__ == '__main__':
    unittest.main()
