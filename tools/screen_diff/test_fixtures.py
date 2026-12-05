"""Fixture headers must reach both implementations with the same values."""
import os
from pathlib import Path
import runpy
import tempfile
import unittest
from unittest.mock import patch

RUNNER = runpy.run_path(str(Path(__file__).with_name('run.py')))


class Fixtures(unittest.TestCase):
    def test_ready_clock_requires_seed_and_valid_range(self):
        with tempfile.TemporaryDirectory() as tmp:
            route = Path(tmp) / 'case.route'
            for contents in ('@effect_clock_ready 0\n1\n',
                             '@rng 1\n@effect_clock_ready -1\n1\n',
                             '@rng 1\n@effect_clock_ready 65536\n1\n'):
                route.write_text(contents)
                with self.assertRaises(ValueError):
                    RUNNER['parse_route'](str(route))

    def test_headers_reach_both_processes(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            route = root / 'case.route'
            route.write_text('@rng 1\n@effect_clock 0\n@effect_clock_ready 0\n@hp1 50\n@status1 0x03\n@hp2 75\n@status2 0\n1\n')
            data = RUNNER['parse_route'](str(route))
            expected = dict(hp1=50, status1=3, hp2=75, status2=0, effect_clock=0, effect_clock_ready=0)
            self.assertEqual(data['fixture'], expected)
            with patch.dict(os.environ, ROM=str(root / 'rom.z64'),
                            ARES_REF_BUILD=tmp, ARES_REF_SRC=tmp), \
                 patch('subprocess.run') as launch:
                calls = []
                def record_port(*args):
                    calls.append(args)
                    Path(args[3]).touch()
                with patch.dict(RUNNER['run_port'].__globals__, wait_port=record_port):
                    RUNNER['run_port'](data, tmp, {})
                port = calls[0][2]
                RUNNER['run_ares'](data, tmp)
                ares = launch.call_args.kwargs['env']
            for key, value in expected.items():
                self.assertEqual(port['PORT_XCHECK_' + key.upper()], str(value))
                self.assertEqual(ares['ARES_REF_' + key.upper()], str(value))

    def test_invalid_fixture_is_rejected_before_launch(self):
        with tempfile.TemporaryDirectory() as tmp:
            route = Path(tmp) / 'case.route'
            for header in ('hp1 0', 'hp2 101', 'status1 -1', 'status2 256'):
                with self.subTest(header=header):
                    route.write_text('@' + header + '\n1\n')
                    with self.assertRaises(SystemExit):
                        RUNNER['parse_route'](str(route))


if __name__ == '__main__':
    unittest.main()
