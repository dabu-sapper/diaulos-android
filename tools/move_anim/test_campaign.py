"""A failed port must retain its captures, run ares, and produce a failed-batch report."""
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

RUNNER = Path(__file__).with_name('move_anim.py')


class CampaignFailure(unittest.TestCase):
    def test_reference_and_partial_capture_survive_port_failure(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            port = root / 'port'
            port.write_text('#!' + sys.executable + '\n'
                            'import os,pathlib,sys\n'
                            'frame=int(os.environ["PORT_SHOT_AT"].split(",")[0])\n'
                            'p=pathlib.Path(os.environ["PORT_SCREENSHOT_DIR"])/("stop_%05d.ppm" % frame)\n'
                            'p.write_bytes(b"P6\\n1 1\\n255\\n\\0\\0\\0")\n'
                            'sys.exit(7)\n')
            port.chmod(0o755)
            ares = root / 'ares_ref'
            ares.write_text('#!/bin/sh\necho reference-ran\n')
            ares.chmod(0o755)
            out = root / 'campaign'
            env = dict(os.environ, ROM=str(root / 'rom.z64'), PORT_BIN=str(port),
                       ARES_REF_BUILD=str(root), ARES_REF_SRC=str(root))
            result = subprocess.run([sys.executable, '-I', str(RUNNER), 'run', str(out), 'EMBER', '--jobs', '1'],
                                    env=env, capture_output=True, text=True, timeout=20)
            self.assertNotEqual(result.returncode, 0, result.stdout + result.stderr)
            batch = out / 'b00_ember'
            self.assertIn('reference-ran', (batch / 'ares.log').read_text())
            self.assertTrue((batch / 'port/052_EMBER_000.ppm').exists())
            self.assertIn('port failed:', (batch / 'run.log').read_text())
            self.assertEqual(json.loads((out / 'failures.json').read_text()),
                             [dict(batch='b00_ember', exit_code=1)])
            self.assertTrue((out / 'report/report.md').exists())
            sheets = out / 'sheets'
            subprocess.run([sys.executable, '-I', str(RUNNER.with_name('sheets.py')), str(out), str(sheets)],
                           check=True, capture_output=True, text=True, timeout=20)
            self.assertTrue((sheets / '052_EMBER.jpg').exists())
            self.assertIn('No paired captures available.', (sheets / 'summary.md').read_text())


if __name__ == '__main__':
    unittest.main()
