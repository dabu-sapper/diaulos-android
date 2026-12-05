"""Regression checks for lifted and C-owned Mach-O offset aliases."""
import pathlib
import subprocess
import sys
import tempfile
import unittest

GEN = pathlib.Path(__file__).with_name('gen_macho_aliases.py')


class MachoAliases(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = pathlib.Path(self.tmp.name)
        self.generated = self.root / 'src/port/generated'
        self.generated.mkdir(parents=True)
        self.game = self.root / 'game/src'
        self.game.mkdir(parents=True)
        self.out = self.root / 'build/generated'
        self.ld = self.generated / 'lift_aliases.ld'
        self.lift = self.generated / 'lift_data.c'
        self.ld.write_text('lift_alias = lifted + 4;\nhost_alias = owned + 3;\n')
        self.lift.write_text('#define LIFT_STORAGE(n, s) unsigned char n[s]\nLIFT_STORAGE(lifted, 16);\n')
        self.owner = self.game / 'owner.c'
        self.owner.write_text('unsigned char owned[16] = { 1 };\n')

    def generate(self):
        return subprocess.run([sys.executable, str(GEN), str(self.ld), str(self.lift),
                               str(self.out / 'aliases.txt'), str(self.out / 'lift.c')],
                              capture_output=True, text=True)

    def test_lifted_and_host_aliases(self):
        result = self.generate()
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('_lifted + 4', (self.out / 'lift.c').read_text())
        self.assertIn('_owned + 3', (self.out / 'owner_aliases.h').read_text())
        self.assertIn(str(self.owner), (self.out / 'lift.cmake').read_text())
        if sys.platform == 'darwin':
            # Link and execute the generated assembly, checking the actual addresses.
            subprocess.run(['clang', '-c', str(self.owner), '-include', str(self.out / 'owner_aliases.h'),
                            '-o', str(self.out / 'owner.o')], check=True, capture_output=True)
            main = self.out / 'main.c'
            main.write_text('extern char lifted[], lift_alias[], owned[], host_alias[];\n'
                            'int main(void) { return lift_alias != lifted + 4 || host_alias != owned + 3; }\n')
            exe = self.out / 'check'
            subprocess.run(['clang', '-fno-common', str(self.out / 'lift.c'), str(self.out / 'owner.o'), str(main),
                            '-o', str(exe)], check=True, capture_output=True)
            subprocess.run([str(exe)], check=True)

    def test_missing_owner_fails(self):
        self.owner.unlink()
        result = self.generate()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('found 0', result.stderr)

    def test_ambiguous_owner_fails(self):
        (self.game / 'duplicate.c').write_text(self.owner.read_text())
        result = self.generate()
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('found 2', result.stderr)


if __name__ == '__main__':
    unittest.main()
