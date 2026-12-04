"""An older pass flag or absent move must never become verified coverage."""
import json
from pathlib import Path
import runpy
import tempfile
import unittest

LEDGER = runpy.run_path(str(Path(__file__).with_name('ledger.py')))


class Ledger(unittest.TestCase):
    def test_complete_state_evidence_precedes_a_lower_incomplete_visual_score(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, score, complete in [('short', 0.1, False), ('complete', 6.1, True)]:
                run, audit = root / 'runs' / name, root / 'audits' / name
                run.mkdir(parents=True)
                audit.mkdir(parents=True)
                events = ('R seed 0 0 42\nE side=1 move=52\nV side=1 move=52\n'
                          'S event=execute side=1 move=52 frame=10 p1=24,287,287,0\n')
                if complete:
                    events += 'S event=cmd side=1 move=0 frame=30 p1=24,287,287,0\n'
                for side in ('port', 'ares'):
                    (run / (side + '_rng.txt')).write_text(events)
                (run / 'validation.json').write_text('{"complete":true}')
                (audit / 'audit.json').write_text(json.dumps(dict(run=name, threshold=6,
                    moves=[dict(id=52, maximum=score, above_margin=int(score > 6), reasons=[])],
                    checkpoints=[dict(label='052_EMBER_000', score=score, threshold=6)])))
            result = LEDGER['summarize']([(root / 'runs', root / 'audits')])
            ember = next(m for m in result['moves'] if m['id'] == 52)
            self.assertFalse(ember['accepted'])
            self.assertTrue(ember['best']['run'].endswith('/complete'))
            self.assertEqual(ember['best']['reasons'], ['visual_outliers'])

    def test_old_binary_pass_cannot_verify_a_new_binary(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            run, audit = root / 'runs/ember', root / 'audits/ember'
            run.mkdir(parents=True)
            audit.mkdir(parents=True)
            (root / 'runs/provenance.json').write_text('{"port_sha256":"old"}')
            events = 'R seed 0 0 42\nE side=1 move=52\nV side=1 move=52\nS event=cmd side=1 move=0 p1=24,287,287,0\n'
            for side in ('port', 'ares'):
                (run / (side + '_rng.txt')).write_text(events)
            (run / 'validation.json').write_text('{"complete":true}')
            (audit / 'audit.json').write_text(json.dumps(dict(run='ember', threshold=6,
                moves=[dict(id=52, accepted=True, maximum=0, above_margin=0, reasons=[])],
                checkpoints=[dict(label='052_EMBER_000', score=0, threshold=6)])))
            campaigns = [(root / 'runs', root / 'audits')]
            self.assertEqual(LEDGER['summarize'](campaigns, 'old')['accepted'], 1)
            result = LEDGER['summarize'](campaigns, 'new')
            self.assertEqual(result['accepted'], 0)
            ember = next(m for m in result['moves'] if m['id'] == 52)
            self.assertIn('different_or_unrecorded_port_binary', ember['best']['reasons'])

    def test_no_campaign_keeps_all_251_moves_unresolved(self):
        result = LEDGER['summarize']([])
        self.assertEqual((result['total'], result['accepted'], result['pending']), (251, 0, 251))

    def test_rechecks_old_pass_against_actual_conditional_outcome(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            run = root / 'runs/counter'
            audit = root / 'audits/counter'
            run.mkdir(parents=True)
            audit.mkdir(parents=True)
            events = ('R seed 0 0 42\nE side=1 move=68\nV side=1 move=68\n'
                      'S event=execute side=1 move=68 p1=24,287,287,0 p2=63,231,231,0\n'
                      'S event=cmd side=1 move=0 p1=24,287,287,0 p2=63,231,231,0\n')
            for side in ('port', 'ares'):
                (run / (side + '_rng.txt')).write_text(events)
            (run / 'validation.json').write_text('{"complete":true}')
            (audit / 'audit.json').write_text(json.dumps(dict(run='counter', threshold=6,
                moves=[dict(id=68, accepted=True, maximum=0, above_margin=0, reasons=[])],
                checkpoints=[dict(label='068_COUNTER_000', score=0, threshold=6)])))
            result = LEDGER['summarize']([(root / 'runs', root / 'audits')])
            counter = next(m for m in result['moves'] if m['id'] == 68)
            self.assertFalse(counter['accepted'])
            self.assertIn('port_conditional_effect_not_observed', counter['best']['reasons'])


if __name__ == '__main__':
    unittest.main()
