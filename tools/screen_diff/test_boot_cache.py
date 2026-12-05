"""A reference cache must match its inputs and retain original frame labels."""
import hashlib
import json
from pathlib import Path
import runpy
import tempfile
import unittest

CACHE = runpy.run_path(str(Path(__file__).with_name('boot_cache.py')))


class BootCache(unittest.TestCase):
    def fixture(self, root):
        for name in ('state.bin', 'ares_ref', 'rom.z64'):
            (root / name).write_bytes(name.encode())
        lines = ['hold 1 2 A\n', 'hold 11 12 B\n', 'window 15 17 ' + str(root / 'ares/case') + '\n',
                 'sync 18 cmd\n', 'end 20\n']
        manifest = dict(frame=10, state='state.bin', seed=1,
            state_sha256=CACHE['digest'](root / 'state.bin'),
            reference_sha256=CACHE['digest'](root / 'ares_ref'),
            rom_md5=CACHE['digest'](root / 'rom.z64', 'md5'),
            prefix_sha256=hashlib.sha256(CACHE['prefix'](lines, 10).encode()).hexdigest())
        path = root / 'manifest.json'
        path.write_text(json.dumps(manifest))
        return lines, path

    def prepare(self, root, lines, manifest):
        return CACHE['prepare'](lines, manifest, root / 'ares_ref', root / 'rom.z64', root, '1')

    def test_shifts_only_the_resume_script(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            lines, manifest = self.fixture(root)
            script, args, frame = self.prepare(root, lines, manifest)
            shifted = Path(script).read_text()
            self.assertEqual(frame, 10)
            self.assertEqual(args, ['--load', str((root / 'state.bin').resolve())])
            self.assertIn('hold 1 2 B\n', shifted)
            self.assertNotIn(' A\n', shifted)
            self.assertIn('window 5 7 ', shifted)
            self.assertIn('sync 8 cmd\nend 10\n', shifted)
            self.assertIn('window 15 17 ', ''.join(lines))

    def test_mismatched_binary_or_prefix_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            lines, manifest = self.fixture(root)
            with self.assertRaisesRegex(ValueError, 'prefix_sha256'):
                self.prepare(root, [lines[0].replace(' A', ' B')] + lines[1:], manifest)
            (root / 'ares_ref').write_bytes(b'different build')
            with self.assertRaisesRegex(ValueError, 'reference_sha256'):
                self.prepare(root, lines, manifest)

    def test_capture_before_cache_frame_is_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            lines, manifest = self.fixture(root)
            lines[2] = lines[2].replace('15 17', '8 9')
            with self.assertRaisesRegex(ValueError, 'skip a capture'):
                self.prepare(root, lines, manifest)

    def test_restores_names_without_overwriting_overlapping_frames(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            folder = root / 'ares/case'
            folder.mkdir(parents=True)
            (folder / 'f_000001.ppm').write_bytes(b'first')
            (folder / 'f_000011.ppm').write_bytes(b'second')
            (root / 'ares_sync.txt').write_text('sync 0 cmd 5 waited 1\n')
            (root / 'ares_rng.txt').write_text('A side=1 move=52 frame=7\n')
            CACHE['restore'](root, 10)
            self.assertEqual((folder / 'f_000011.ppm').read_bytes(), b'first')
            self.assertEqual((folder / 'f_000021.ppm').read_bytes(), b'second')
            self.assertEqual((root / 'ares_sync.txt').read_text(), 'sync 0 cmd 15 waited 1\n')
            self.assertIn('frame=17', (root / 'ares_rng.txt').read_text())
            self.assertIn('frame=7', (root / 'ares_rng_cached.txt').read_text())


if __name__ == '__main__':
    unittest.main()
