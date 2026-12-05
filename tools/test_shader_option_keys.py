"""Exercise production blend selectors and extended shader cache keys."""
from pathlib import Path
import re
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1] / 'libultraship'


class ShaderOptionKeys(unittest.TestCase):
    def test_high_option_survives_each_backend_cache_key(self):
        header = (ROOT / 'include/fast/interpreter.h').read_text()
        enum = re.search(r'enum class ShaderOpts\s*\{.*?\};', header, re.S).group()
        macro = next(l for l in header.splitlines() if l.startswith('#define SHADER_OPT('))
        unmask = re.search(r'constexpr int16_t ShaderIdUnmask\([^)]*\)\s*\{.*?\}', header, re.S).group()
        source = '#include <cstdint>\n#include <map>\n#include <cassert>\n' + enum + '\n' + macro
        implementation = (ROOT / 'src/fast/interpreter.cpp').read_text()
        start = implementation.index('    if (use_2cyc && (mRdp->other_mode_l & FORCE_BL) &&')
        stop = start
        while True:
            brace = implementation.index('{', stop)
            depth, stop = 1, brace + 1
            while depth:
                depth += (implementation[stop] == '{') - (implementation[stop] == '}')
                stop += 1
            next_statement = stop + len(implementation[stop:]) - len(implementation[stop:].lstrip())
            if implementation.startswith('else', next_statement):
                stop = next_statement
            else:
                break
        force = next(l for l in (ROOT / 'include/fast/lus_gbi.h').read_text().splitlines()
                     if l.startswith('#define FORCE_BL '))
        source += '\n' + force + '\nstruct RDP { uint32_t other_mode_l; uint32_t other_mode_h; };\n'
        source += 'uint64_t BlendOptions(bool use_2cyc,uint32_t mode,uint32_t high=0) { RDP state{mode,high}; RDP* mRdp=&state; uint64_t cc_options=0;\n'
        source += implementation[start:stop] + 'return cc_options; }\n'
        source += '\nconstexpr size_t SHADER_ID_SHIFT=17;\n' + unmask + '\nint main() {\n'
        source += 'constexpr auto flag = SHADER_OPT(BLEND_ALPHA_TWICE); static_assert(flag == (uint64_t(1) << 33));\n'
        source += 'constexpr auto finalFlag = SHADER_OPT(STANDARD_BLEND_ALPHA_5BIT); static_assert(finalFlag == (uint64_t(1) << 34));\n'
        source += 'assert(BlendOptions(true,0x00504240)==flag); assert(BlendOptions(true,0x0c1841c8)==finalFlag);\n'
        source += 'assert(BlendOptions(true,0xc41041c8)==finalFlag); assert(BlendOptions(true,0x0c1801c8)==0);\n'
        source += 'for (uint64_t d=0;d<8;++d) assert(BlendOptions(true,0x0c1841c8,d<<4)==(finalFlag|(d<<35)));\n'
        source += 'assert(BlendOptions(false,0x0c1841c8)==0); assert(BlendOptions(true,0x0c0041c8)==0);\n'
        source += 'constexpr uint64_t ditherFlag = uint64_t(5) << 35; static_assert(!(ditherFlag & (flag|finalFlag)));\n'
        source += 'constexpr uint64_t uvFlag = uint64_t(31) << 53; static_assert(!(uvFlag & (flag|finalFlag|ditherFlag)));\n'
        source += 'constexpr uint64_t base = (uint64_t(0xffff) << 17) | SHADER_OPT(ALPHA); static_assert(!(base & flag));\n'
        source += 'static_assert(ShaderIdUnmask(base|flag)==-1); static_assert(ShaderIdUnmask((uint64_t(0x4000)<<17)|flag)==0x4000);\n'
        for i, name in enumerate(['gfx_metal.h', 'gfx_opengl.h', 'gfx_direct3d_common.h']):
            text = (ROOT / 'include/fast/backends' / name).read_text()
            key = re.search(r'std::(?:unordered_)?map<\s*(std::pair<[^>]+>)\s*,[^;]+mShaderProgramPool', text, re.S).group(1)
            source += f'using Key{i} = {key}; std::map<Key{i}, int> cache{i};\n'
            source += f'cache{i}[{{123,base}}]=1; cache{i}[{{123,base|flag}}]=2; cache{i}[{{123,base|finalFlag}}]=3; cache{i}[{{123,base|finalFlag|ditherFlag}}]=4; cache{i}[{{123,base|uvFlag}}]=5;\n'
            source += f'assert(cache{i}.size()==5); assert((cache{i}[{{123,base}}]==1)); assert((cache{i}[{{123,base|flag}}]==2));\n'
        source += '}\n'
        with tempfile.TemporaryDirectory() as d:
            path = Path(d); (path / 'keys.cpp').write_text(source)
            subprocess.run(['c++', '-std=c++17', str(path / 'keys.cpp'), '-o', str(path / 'keys')], check=True, capture_output=True)
            subprocess.run([str(path / 'keys')], check=True)


if __name__ == '__main__':
    unittest.main()
