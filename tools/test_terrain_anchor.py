"""Surf's initializer must provide all three floats written by its anchor helper."""
from pathlib import Path
import os
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parent.parent


def initializer(source):
    start = source.index('void BattleAnim_StartEffect34TerrainGrid_Init(void)')
    brace = source.index('{', start)
    depth = 1
    end = brace + 1
    while depth:
        depth += (source[end] == '{') - (source[end] == '}')
        end += 1
    return source[start:end]


FIXTURE = r'''
#include <assert.h>
typedef unsigned char u8;
typedef float f32;
typedef double f64;
typedef struct { float x, y, z; } Vec3f;
static float anchor_x;
static int orientation, resets;
__attribute__((noinline)) void BattleAnim_EffectSecondaryOwnerAnchorPosition(float *out) {
    out[0] = anchor_x; out[1] = 27.0f; out[2] = -91.0f;
}
void BattleAnim_ResetSharedEffectMatrix(void) { resets++; }
void BattleAnim_InitializeTerrainGrid(int side, short warmup, int duration) {
    orientation = side; assert(warmup == 0); assert(duration == 0x4650);
}
FUNCTION
int main(void) {
    anchor_x = -150.0f; BattleAnim_StartEffect34TerrainGrid_Init(); assert(orientation == 1);
    anchor_x = 150.0f; BattleAnim_StartEffect34TerrainGrid_Init(); assert(orientation == -1);
    assert(resets == 2); return 0;
}
'''


def check_source(source, folder):
    path = Path(folder) / 'terrain.c'
    exe = Path(folder) / 'terrain'
    path.write_text(FIXTURE.replace('FUNCTION', initializer(source)))
    subprocess.run([shutil.which('clang'), '-O1', '-fno-inline', '-g', '-fsanitize=address',
                    '-fno-omit-frame-pointer', str(path), '-o', str(exe)], check=True, capture_output=True)
    return subprocess.run([str(exe)], env=dict(os.environ, ASAN_OPTIONS='detect_leaks=0'),
                          capture_output=True, text=True)


class TerrainAnchor(unittest.TestCase):
    def test_actual_initializer_accepts_the_three_float_anchor(self):
        if not shutil.which('clang'):
            self.skipTest('clang is required for the native address-sanitizer fixture')
        source = (ROOT / 'game/src/fragments/battle_engine/fragment79_3C60B0.c').read_text()
        with tempfile.TemporaryDirectory() as tmp:
            result = check_source(source, tmp)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)


if __name__ == '__main__':
    unittest.main()
