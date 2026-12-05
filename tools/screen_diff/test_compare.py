"""Timing alignment preserves nominal scores and cannot cross move/turn boundaries."""
import json
from pathlib import Path
import runpy
import tempfile
import unittest
from PIL import Image

COMPARE = runpy.run_path(str(Path(__file__).with_name('compare.py')))['compare_run']


class TimingWindow(unittest.TestCase):
    def test_alignment_stays_within_move_and_keeps_nominal_score(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / 'port').mkdir()
            (root / 'cmp').mkdir()
            labels = ['019_FLY_000', '019_FLY_015', '019_FLY_hit_000', '052_EMBER_000']
            (root / 'route.txt').write_text(''.join('shot %d %s\n' % (100 + i * 15, label)
                                                 for i, label in enumerate(labels)))
            for i, label in enumerate(labels):
                Image.new('RGB', (320, 240), 'white').save(root / 'port' / (label + '.ppm'))
                (root / 'port' / (label + '.frame')).write_text(str(100 + i * 15))
                folder = root / 'ares' / label
                folder.mkdir(parents=True)
                Image.new('RGB', (320, 240), 'black').save(folder / ('f_%06d.png' % (101 + i * 15)))
            # A matching frame belongs to Fly's charge turn, 20 frames later.
            Image.new('RGB', (320, 240), 'white').save(root / 'ares/019_FLY_015/f_000121.png')
            # Overlapping checkpoint windows must retain the nominal frame/path.
            Image.new('RGB', (320, 240), 'black').save(root / 'ares/019_FLY_015/f_000101.png')
            strict = COMPARE(str(root), str(root / 'cmp'))
            aligned = COMPARE(str(root), str(root / 'cmp'), 60)
            self.assertGreater(strict[0]['score'], 200)
            self.assertEqual(aligned[0]['score'], 0)
            self.assertEqual(aligned[0]['nominal_score'], strict[0]['score'])
            self.assertEqual(aligned[0]['ares_offset'], 20)
            self.assertTrue(aligned[0]['timing_adjusted'])
            # Neither the attack turn nor Ember may borrow Fly's white frame.
            self.assertGreater(aligned[2]['score'], 200)
            self.assertGreater(aligned[3]['score'], 200)
            json.dumps(aligned)


if __name__ == '__main__':
    unittest.main()
