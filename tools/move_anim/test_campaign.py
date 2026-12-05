"""A failed port must retain its captures, run ares, and produce a failed-batch report."""
import json
import os
import runpy
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

RUNNER = Path(__file__).with_name('move_anim.py')


class CampaignFailure(unittest.TestCase):
    def test_reference_windows_cover_the_gaps_between_checkpoints(self):
        campaign = runpy.run_path(str(RUNNER))
        self.assertGreaterEqual(sum(campaign['WINDOW']) + 1, campaign['STEP'])

    def test_charging_route_captures_execution_then_attack(self):
        campaign = runpy.run_path(str(RUNNER))
        move = campaign['resolve'](['FLY'], campaign['load_moves']())
        with tempfile.TemporaryDirectory() as tmp:
            route = Path(tmp) / 'fly.route'
            route.write_text(''.join(campaign['make_route'](move, 1)))
            parse = runpy.run_path(str(RUNNER.parent.parent / 'screen_diff/run.py'))['parse_route']
            data = parse(str(route))
            self.assertEqual([event for _, event in data['syncs']], ['cmd', 'exec1', 'record1'])
            charge = [(f, name) for f, name in data['shots'] if '_hit_' not in name]
            hit = [(f, name) for f, name in data['shots'] if '_hit_' in name]
            self.assertEqual(len(charge), 12)
            self.assertEqual(len(hit), 36)
            self.assertLess(charge[-1][0], data['syncs'][-1][0])
            self.assertEqual(hit[0][0], data['syncs'][-1][0])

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

    def test_zero_exit_with_missing_captures_is_incomplete(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            ares = root / 'ares_ref'
            ares.write_text('#!/bin/sh\nexit 0\n')
            ares.chmod(0o755)
            out = root / 'campaign'
            env = dict(os.environ, ROM=str(root / 'rom.z64'), PORT_BIN='/usr/bin/true',
                       ARES_REF_BUILD=str(root), ARES_REF_SRC=str(root))
            result = subprocess.run([sys.executable, '-I', str(RUNNER), 'run', str(out), 'FLY', '--jobs', '1'],
                                    env=env, capture_output=True, text=True, timeout=20)
            self.assertNotEqual(result.returncode, 0)
            validation = json.loads((out / 'b00_fly/validation.json').read_text())
            self.assertFalse(validation['complete'])
            self.assertIn('port recorded 0/3 sync points', validation['issues'])
            sheets = root / 'sheets'
            subprocess.run([sys.executable, '-I', str(RUNNER.with_name('sheets.py')), str(out), str(sheets)],
                           check=True, capture_output=True, text=True, timeout=20)
            self.assertTrue((sheets / '019_FLY_hit.jpg').exists())


    def test_sync_checkpoint_waits_until_after_event(self):
        parse = runpy.run_path(str(RUNNER.parent.parent / 'screen_diff/run.py'))['parse_route']
        with tempfile.TemporaryDirectory() as tmp:
            route = Path(tmp) / 'case.route'
            route.write_text('A 10 sync:anim1 shot:start 15 shot:later\n')
            data = parse(str(route))
            start = data['syncs'][0][0]
            self.assertEqual(data['port_shots'], [(start + 1, 'start'), (start + 15, 'later')])

    def test_reused_reference_still_checks_sync_outcomes(self):
        runner = runpy.run_path(str(RUNNER.parent.parent / 'screen_diff/run.py'))
        main = runner['main']
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            route = root / 'case.route'
            route.write_text('sync:cmd\nshot:checkpoint\n')
            for side in ('port', 'ares'):
                folder = root / side
                folder.mkdir()
                if side == 'port':
                    (folder / 'checkpoint.ppm').write_bytes(b'P6\n1 1\n255\n\0\0\0')
                else:
                    (folder / 'checkpoint').mkdir()
                    (folder / 'checkpoint/f_000.ppm').write_bytes(b'P6\n1 1\n255\n\0\0\0')
            (root / 'port_sync.txt').write_text('sync 0 cmd 1 waited 1 timeout\n')
            (root / 'ares_sync.txt').write_text('sync 0 cmd 1 waited 1\n')
            with patch.dict(os.environ, ROM='synthetic.z64'), \
                 patch.object(sys, 'argv', ['run.py', str(route), str(root), '--reuse-ares']), \
                 patch.dict(main.__globals__, run_port=lambda *args: None,
                            run_ares=lambda *args: self.fail('reference must be reused')):
                with self.assertRaises(SystemExit) as result:
                    main()
                self.assertEqual(result.exception.code, 1)
                validation = json.loads((root / 'validation.json').read_text())
                self.assertEqual(validation['issues'], ['port and ares timed out at different sync points'])
                self.assertTrue(validation['ares_reused'])
                (root / 'ares_sync.txt').write_text((root / 'port_sync.txt').read_text())
                main()  # Matching expected failures are a completed comparison.
                self.assertTrue(json.loads((root / 'validation.json').read_text())['complete'])


if __name__ == '__main__':
    unittest.main()
