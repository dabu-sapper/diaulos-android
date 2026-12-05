"""A retry must keep the most complete run and show its missing checkpoints."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

from PIL import Image


class Sheets(unittest.TestCase):
    def test_retry_keeps_missing_frame_placeholders_and_safe_summary(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            report = out / 'report'
            report.mkdir()
            Image.new('RGB', (960, 240), 'gray').save(report / 'ok.png')
            entries = []
            for frame in (0, 45):
                entries.append(dict(label='001_POUND_%03d' % frame, run='short', score=None,
                                    picture=None, missing='port', hints=[]))
            for frame in (0, 45, 90):
                missing = frame == 45
                entries.append(dict(label='001_POUND_%03d' % frame, run='retry',
                                    score=None if missing else 2, picture=None if missing else 'ok.png',
                                    missing='port' if missing else None, hints=[]))
            (report / 'report.json').write_text(json.dumps(entries))
            sheets = out / 'sheets'
            subprocess.run([sys.executable, '-I', str(Path(__file__).with_name('sheets.py')),
                            str(out), str(sheets)], check=True, capture_output=True)
            with Image.open(sheets / '001_POUND.jpg') as image:
                self.assertEqual(image.height, 2 * (180 + 16))
            summary = (sheets / 'summary.md').read_text()
            self.assertIn('45:missing-port', summary)
            self.assertIn('from frame 45', summary)
            self.assertNotIn('0:missing-port', summary)


if __name__ == '__main__':
    unittest.main()
