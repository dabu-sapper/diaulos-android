import json
from pathlib import Path
import runpy
import tempfile
import unittest

cleanup = runpy.run_path(str(Path(__file__).with_name('retention.py')))['cleanup_captures']


class Retention(unittest.TestCase):
    def test_cleanup_keeps_evidence_and_does_not_follow_shared_references(self):
        with tempfile.TemporaryDirectory() as d:
            b=Path(d); run=b/'case'; run.mkdir(); audit=b/'audit'; audit.mkdir()
            (run/'port').mkdir(); (run/'port/frame.ppm').write_bytes(b'raw')
            (run/'port/log.txt').write_text('log'); shared=b/'shared'; shared.mkdir()
            (shared/'frame.png').write_bytes(b'reference'); (run/'ares').symlink_to(shared, target_is_directory=True)
            (audit/'failure.png').write_bytes(b'panel')
            (audit/'audit.json').write_text(json.dumps(dict(run='case',moves=[{'id':1}],checkpoints=[{'score':7}])))
            (run/'validation.json').write_text(json.dumps(dict(complete=True)))
            result=cleanup(run,audit)
            self.assertEqual(result['bytes'],3)
            self.assertFalse((run/'port/frame.ppm').exists())
            self.assertTrue((run/'port/log.txt').exists())
            self.assertTrue((shared/'frame.png').exists())
            self.assertTrue((audit/'failure.png').exists())
            self.assertEqual(cleanup(run,audit),result)

    def test_incomplete_audit_cannot_delete_images(self):
        with tempfile.TemporaryDirectory() as d:
            b=Path(d); (b/'audit.json').write_text(json.dumps(dict(run=b.name,moves=[1],checkpoints=[1])))
            (b/'validation.json').write_text(json.dumps(dict(complete=False)))
            (b/'port').mkdir(); image=b/'port/frame.ppm'; image.write_bytes(b'raw')
            with self.assertRaises(ValueError):cleanup(b,b)
            self.assertTrue(image.exists())
