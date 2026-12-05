"""Preserve line-pair comparison and battle/minigame replay behavior together."""
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
COMPARE = runpy.run_path(str(HERE / 'compare.py'))
RUNNER = runpy.run_path(str(HERE / 'run.py'))


class MergedReplay(unittest.TestCase):
    def test_line_pairs_keep_coverage_rounding_and_both_field_candidates(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'fields.png'
            pixels = np.zeros((480, 320, 3), dtype=np.uint8)
            pixels[1::2] = 255
            Image.fromarray(pixels).save(path)
            self.assertTrue((COMPARE['load'](path, blur=False, field=0) == 0).all())
            self.assertTrue((COMPARE['load'](path, blur=False, field=1) == 255).all())
            self.assertTrue((COMPARE['load'](path, blur=False, field='pairs0') == 128).all())
            shifted = COMPARE['load'](path, blur=False, field='pairs1')
            self.assertTrue((shifted[:-1] == 128).all())
            self.assertTrue((shifted[-1] == 255).all())  # extend, never wrap the last line
            self.assertEqual([f for f, _ in COMPARE['fields'](path)], [0, 1, 'pairs0', 'pairs1'])

    def test_battle_and_minigame_sync_events_allow_controller_two(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'mixed.route'
            events = ('cmd', 'move', 'anim1', 'exec1', 'record1', 'party1', 'seed', 'load')
            path.write_text('@rng 1\n@effect_clock_ready 0\nA@2\n' +
                            '\n'.join('1 sync:' + event for event in events) + '\n')
            route = RUNNER['parse_route'](path)
            self.assertEqual([e for _, e in route['syncs']], list(events))
            self.assertEqual(RUNNER['pads_used'](route), 2)
            self.assertEqual(route['fixture'], {'effect_clock_ready': 0})

    def test_hung_port_keeps_captures_and_raises_failure(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            binary = root / 'fake_port'
            binary.write_text('#!' + sys.executable + '\n'
                'import os,pathlib,time\n'
                'frame=int(os.environ["PORT_SHOT_AT"].split(",")[0])\n'
                'path=pathlib.Path(os.environ["PORT_SCREENSHOT_DIR"])/("stop_%05d.ppm" % frame)\n'
                'path.write_bytes(b"P6\\n1 1\\n255\\n\\0\\0\\0")\n'
                'print("[freeze] frame 30001: picture unchanged since frame 0",flush=True)\n'
                'time.sleep(60)\n')
            binary.chmod(0o755)
            path = root / 'case.route'
            path.write_text('@boot_offset 0\n1 shot:001_POUND_000\n1\n')
            route = RUNNER['parse_route'](path)
            with patch.dict(os.environ, ROM=str(root / 'rom.z64'), PORT_BIN=str(binary),
                            SCREEN_DIFF_PORT_HANG='10', SCREEN_DIFF_TIMEOUT='5'):
                with self.assertRaises(subprocess.CalledProcessError):
                    RUNNER['run_port'](route, tmp, {})
            self.assertTrue((root / 'port/001_POUND_000.ppm').exists())
            self.assertIn('*** hang', (root / 'port.log').read_text())
            self.assertFalse((root / 'port_raw').exists())


if __name__ == '__main__':
    unittest.main()
