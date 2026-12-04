"""Exercise production shader option/key types at the first post-Prism bit."""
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
        source += '\nconstexpr size_t SHADER_ID_SHIFT=17;\n' + unmask + '\nint main() {\n'
        source += 'constexpr auto flag = SHADER_OPT(BLEND_ALPHA_TWICE); static_assert(flag == (uint64_t(1) << 33));\n'
        source += 'constexpr uint64_t base = (uint64_t(0xffff) << 17) | SHADER_OPT(ALPHA); static_assert(!(base & flag));\n'
        source += 'static_assert(ShaderIdUnmask(base|flag)==-1); static_assert(ShaderIdUnmask((uint64_t(0x4000)<<17)|flag)==0x4000);\n'
        for i, name in enumerate(['gfx_metal.h', 'gfx_opengl.h', 'gfx_direct3d_common.h']):
            text = (ROOT / 'include/fast/backends' / name).read_text()
            key = re.search(r'std::(?:unordered_)?map<\s*(std::pair<[^>]+>)\s*,[^;]+mShaderProgramPool', text, re.S).group(1)
            source += f'using Key{i} = {key}; std::map<Key{i}, int> cache{i};\n'
            source += f'cache{i}[{{123,base}}]=1; cache{i}[{{123,base|flag}}]=2;\n'
            source += f'assert(cache{i}.size()==2); assert((cache{i}[{{123,base}}]==1)); assert((cache{i}[{{123,base|flag}}]==2));\n'
        source += '}\n'
        with tempfile.TemporaryDirectory() as d:
            path = Path(d); (path / 'keys.cpp').write_text(source)
            subprocess.run(['c++', '-std=c++17', str(path / 'keys.cpp'), '-o', str(path / 'keys')], check=True, capture_output=True)
            subprocess.run([str(path / 'keys')], check=True)


if __name__ == '__main__':
    unittest.main()
