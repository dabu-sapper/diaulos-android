#!/usr/bin/env python3
"""Compile the real warm-up parser/recipe handlers against legacy and modern IDs."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


def function(path, signature):
    text = path.read_text()
    start = text.index(signature)
    opening = text.index('{', start)
    depth = 1
    end = opening + 1
    while depth:
        depth += (text[end] == '{') - (text[end] == '}')
        end += 1
    return text[start:end]


class ShaderWarmupIds(unittest.TestCase):
    def test_actual_parser_and_vulkan_recipes_preserve_modern_features(self):
        parser = function(ROOT / 'src/port/shader_warmup.cpp', 'void Parse(')
        reader = function(ROOT / 'src/port/shader_warmup.cpp', 'std::string ReadText(')
        recorder = function(ROOT / 'src/port/shader_warmup.cpp', 'void Record(')
        vk = ROOT / 'libultraship/src/fast/backends/gfx_vulkan.cpp'
        recipes = function(vk, 'void GfxRenderingAPIVK::AddPipelineRecipe(')
        recorded = function(vk, 'void GfxRenderingAPIVK::AddRecordedPipeline(')
        source = r'''
#include <fast/shader_options.h>
#include <algorithm>
#include <cassert>
#include <cinttypes>
#include <cstdio>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using ShaderId = std::pair<uint64_t,uint64_t>;
std::set<ShaderId> sKnown;
std::string sListPath;
''' + parser + '\n' + reader + '\n' + recorder + r'''
namespace Fast {
class GfxRenderingAPIVK {
public:
 std::map<ShaderId,std::vector<uint32_t>> mPipelineList;
 std::set<std::tuple<uint64_t,uint64_t,uint32_t>> mKnownPipelines;
 void AddPipelineRecipe(uint64_t,uint64_t,uint32_t);
 void AddRecordedPipeline(uint64_t,uint64_t,uint32_t);
};
''' + recipes + '\n' + recorded + r'''
}
int main(int argc, char** argv) {
 assert(argc==2);sListPath=argv[1];
 const uint64_t legacy = 0xfffffffffffe0011ULL;
 const uint64_t canonical = 0x1fffe0011ULL;
 const uint64_t modern[] = {canonical | (1ULL<<34), canonical | (17ULL<<43),
                           canonical | (1ULL<<58) | (3ULL<<59), 1ULL<<63};
 std::vector<ShaderId> parsed;
 Parse("1 fffffffffffe0011\n1 00000001fffe0011\ninvalid\n",parsed);
 assert(parsed.size()==1 && parsed[0]==ShaderId(1,canonical));
 std::string roundtrip;
 for (uint64_t key : modern) {
   assert(Fast::NormalizeLegacyShaderOptions(key)==key);
   char line[80];snprintf(line,sizeof(line),"%llx %016llx\n",2ULL,(unsigned long long)key);
   roundtrip += line;
 }
 Parse(roundtrip,parsed);
 assert(parsed.size()==5);
 for (size_t i=0;i<4;i++) assert(parsed[i+1]==ShaderId(2,modern[i]));
 sKnown.clear();std::vector<ShaderId> again;Parse(roundtrip,again);
 for (size_t i=0;i<4;i++) assert(again[i]==ShaderId(2,modern[i]));
 sKnown.clear();
 for (uint64_t key : modern) Record(2,key);
 Record(1,legacy);
 std::string disk = ReadText(sListPath);
 sKnown.clear();std::vector<ShaderId> diskIds;Parse(disk,diskIds);
 assert(diskIds.size()==5 && diskIds.back()==ShaderId(1,canonical));
 for (size_t i=0;i<4;i++) assert(diskIds[i]==ShaderId(2,modern[i]));
 Fast::GfxRenderingAPIVK vk;
 vk.AddPipelineRecipe(1,legacy,0x10);vk.AddPipelineRecipe(1,canonical,0x10);
 assert(vk.mPipelineList.size()==1 && vk.mPipelineList.at({1,canonical}).size()==1);
 vk.AddRecordedPipeline(1,legacy,0x11);vk.AddRecordedPipeline(1,canonical,0x11);
 assert(vk.mKnownPipelines.size()==1 && vk.mKnownPipelines.count({1,canonical,0x11}));
 for (uint64_t key : modern) {vk.AddRecordedPipeline(2,key,0x11);assert(vk.mPipelineList.count({2,key}));}
}
'''
        with tempfile.TemporaryDirectory() as tmp:
            cpp = Path(tmp) / 'check.cpp'
            exe = Path(tmp) / 'check'
            cpp.write_text(source)
            subprocess.run(['c++', '-std=c++17', '-I', str(ROOT / 'libultraship/include'),
                            str(cpp), '-o', str(exe)], check=True, capture_output=True, text=True)
            subprocess.run([str(exe), str(Path(tmp) / 'shaders.txt')], check=True)


if __name__ == '__main__':
    unittest.main()
