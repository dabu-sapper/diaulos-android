"""Compare the production UV grid selector with integer RDP tile left shifts."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class TextureCoordinatePrecision(unittest.TestCase):
    def test_shift_grid_matches_quantization_before_tile_transform(self):
        text = (ROOT / 'libultraship/src/fast/interpreter.cpp').read_text()
        start = text.index('static unsigned TextureCoordinatePrecisionMode(')
        end = text.index('\n}\n', start) + 3
        source = '#include <cassert>\n#include <cmath>\n#include <initializer_list>\n' + text[start:end] + r'''
int main() {
    for (unsigned shift=0;shift<=10;++shift) assert(TextureCoordinatePrecisionMode(shift,3,true)==0);
    assert(TextureCoordinatePrecisionMode(16,3,true)==0);
    for (unsigned shift=11;shift<=15;++shift) for (unsigned origin : {0u,1u,2u,3u,37u,1023u,4095u}) {
        for (bool linear : {false,true}) for (float st : {-1000.9f,-1.5f,-0.01f,0.f,0.01f,0.5f,0.99f,1.f,1000.9f}) {
            const unsigned mode=TextureCoordinatePrecisionMode(shift,origin,linear);
            assert(mode>0 && mode<32);
            const float step=std::exp2(1.f-float(mode&7));
            const float phase=float(mode>>3)*0.25f;
            const float factor=float(1u<<(16-shift));
            const float coordinate=st/32.f*factor-float(origin)/4.f+(linear?0.5f:0.f);
            const float actual=std::floor((coordinate-phase)/step)*step+phase;
            const float rdp=std::floor(st)/32.f*factor-float(origin)/4.f+(linear?0.5f:0.f);
            assert(std::abs(actual-rdp)<0.0001f);
        }
    }
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            p=Path(tmp);(p/'uv.cpp').write_text(source)
            subprocess.run(['c++','-std=c++17',str(p/'uv.cpp'),'-o',str(p/'uv')],check=True)
            subprocess.run([str(p/'uv')],check=True)

    def test_upload_dimensions_survive_nested_cache_scopes(self):
        text = (ROOT / 'libultraship/src/fast/interpreter.cpp').read_text()
        start = text.index('thread_local TextureCacheValue* sTextureUploadTarget')
        end = text.index('} // namespace', start)
        source = r'''
#include <cstdint>
#include <cassert>
namespace Fast {
struct TextureCacheValue { uint32_t uploaded_width=0,uploaded_height=0; };
struct GfxRenderingAPI { void UploadTexture(const uint8_t*,uint32_t,uint32_t) {} };
struct TimeRenderCall { explicit TimeRenderCall(int) {} };
int sUploadTiming=0;
''' + text[start:end] + r'''
}
int main() {
 using namespace Fast; TextureCacheValue one,two; GfxRenderingAPI api;
 assert(one.uploaded_width==0 && one.uploaded_height==0);
 {
  TextureUploadScope outer(&one); UploadTimed(&api,nullptr,32,32);
  { TextureUploadScope inner(&two); UploadTimed(&api,nullptr,64,16); }
  assert(sTextureUploadTarget==&one);
  UploadTimed(&api,nullptr,128,64);
 }
 assert(sTextureUploadTarget==nullptr);
 UploadTimed(&api,nullptr,1,1);
 assert(one.uploaded_width==128 && one.uploaded_height==64);
 assert(two.uploaded_width==64 && two.uploaded_height==16);
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            p=Path(tmp);(p/'uploads.cpp').write_text(source)
            subprocess.run(['c++','-std=c++17',str(p/'uploads.cpp'),'-o',str(p/'uploads')],check=True)
            subprocess.run([str(p/'uploads')],check=True)

    def test_all_shader_templates_parse_and_uv_block_expands(self):
        prism = ROOT / 'build/_deps/prism-build/libprism.a'
        spdlog = ROOT / 'build/_deps/spdlog-build/libspdlog.a'
        if not prism.exists() or not spdlog.exists():
            self.skipTest('requires the configured native build dependencies')
        shader_root = ROOT / 'libultraship/src/fast/shaders'
        metal = (shader_root / 'metal/default.shader.metal').read_text()
        first = metal.index('            // RDP S10.5 is quantized')
        last = metal.index('            @if(!s && !t)', first)
        snippet = metal.splitlines()[0] + '\n\n' + metal[first:last]
        source = r'''
#include <prism/processor.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cassert>
int main(int argc,char**argv) {
 for(int i=1;i<argc;++i) {
  std::ifstream in(argv[i]);std::stringstream text;text<<in.rdbuf();
  prism::Processor p;p.parse(p.parse_header(text.str()));
 }
 int modes[2][2]={{3,17},{0,0}};
 prism::Processor p;p.populate({{"i",0},{"o_tex_coord_precision",M_ARRAY(modes,int,2,2)}});
 p.load(R"UVBLOCK(''' + snippet + r''')UVBLOCK");
 auto generated=p.process();
 assert(generated.find("@{")==std::string::npos);
 assert(generated.find("in.texCoord0.x")!=std::string::npos);
 assert(generated.find("in.texCoord0.y")!=std::string::npos);
 assert(generated.find("float(3)")!=std::string::npos);
 assert(generated.find("float(1)")!=std::string::npos);
 assert(generated.find("float(2) * 0.25")!=std::string::npos);
 std::cout<<generated;
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            path=Path(tmp);(path/'prism.cpp').write_text(source)
            binary=path/'prism'
            subprocess.run(['c++','-std=c++20','-I'+str(ROOT/'build/_deps/prism-src/src'),
                            str(path/'prism.cpp'),str(prism),str(spdlog),'-o',str(binary)],check=True)
            generated = subprocess.run([str(binary),*[str(shader_root/n) for n in
                            ['metal/default.shader.metal','opengl/default.shader.glsl',
                             'vulkan/default.shader.glsl','directx/default.shader.hlsl']]],check=True,
                             stdout=subprocess.PIPE,text=True).stdout
            # Compile and execute the real expanded arithmetic too: Prism has
            # different precedence and interpolation rules from C++/MSL.
            expanded = '#include <cmath>\n#include <cassert>\nusing namespace std;\n'
            expanded += 'int main(){ struct V{float x,y;}; struct {V texCoord0;} in{{0.1f,0.1f}}; V texSize0{32,32};\n'
            expanded += generated
            expanded += 'assert(abs(in.texCoord0.x-0.09375f)<0.00001f); assert(abs(in.texCoord0.y-0.078125f)<0.00001f); }\n'
            (path/'expanded.cpp').write_text(expanded)
            subprocess.run(['c++','-std=c++17',str(path/'expanded.cpp'),'-o',str(path/'expanded')],check=True)
            subprocess.run([str(path/'expanded')],check=True)


if __name__ == '__main__':
    unittest.main()
