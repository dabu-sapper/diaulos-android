"""Visual scores alone cannot establish actual execution or state parity."""
from pathlib import Path
import runpy
import tempfile
import unittest

AUDIT = runpy.run_path(str(Path(__file__).with_name('audit.py')))


class Acceptance(unittest.TestCase):
    def test_conditional_animation_does_not_prove_success(self):
        log = {'E': [(1, 243)], 'V': [(1, 243)], 'S': [
            'event=execute side=1 move=243 p1=24,287,287,0 p2=63,231,231,0',
            'event=present side=1 move=243 p1=24,287,287,0 p2=63,231,231,0',
            'event=cmd side=1 move=0 p1=24,287,287,0 p2=63,231,231,0']}
        status = AUDIT['move_status']([{'score': 0, 'threshold': 6}], 243, log, log, True, False)
        self.assertFalse(status['accepted'])
        self.assertIn('port_conditional_effect_not_observed', status['reasons'])

    def test_healing_requires_injury_and_increased_hp(self):
        log = {'S': ['event=execute side=1 move=105 p1=24,143,287,0 p2=63,231,231,0',
                     'event=present side=1 move=105 p1=24,286,287,0 p2=63,231,231,0',
                     'event=cmd side=1 move=0 p1=24,286,287,0 p2=63,231,231,0']}
        self.assertTrue(AUDIT['effect_observed'](log, 105))
        log['S'][0] = log['S'][0].replace('143,287', '287,287')
        self.assertFalse(AUDIT['effect_observed'](log, 105))

    def logs(self):
        return {'E': [(1, 52)], 'V': [(1, 52)]}

    def test_timeout_cannot_pass_with_identical_images(self):
        row = {'score': 0, 'threshold': 6}
        status = AUDIT['move_status']([row], 52, self.logs(), self.logs(), True, True)
        self.assertFalse(status['accepted'])
        self.assertIn('presentation_sync_timeout', status['reasons'])

    def test_missing_execution_and_state_evidence_cannot_pass(self):
        status = AUDIT['move_status']([{'score': 0, 'threshold': 6}], 52,
                                     {'E': [], 'V': []}, self.logs(), None, False)
        self.assertFalse(status['accepted'])
        self.assertIn('port_execution_not_observed', status['reasons'])
        self.assertIn('state_not_verified', status['reasons'])

    def test_margin_includes_boundary_but_not_rounded_outliers(self):
        for score, accepted in [(6, True), (6.0004, False)]:
            status = AUDIT['move_status']([{'score': score, 'threshold': 6}], 52,
                                         self.logs(), self.logs(), True, False)
            self.assertEqual(status['accepted'], accepted)

    def test_parser_retains_move_ids_state_and_ignores_frame_numbers(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'events.txt'
            path.write_text('A side=1 move=52 frame=100\nE side=1 move=52\n'
                            'V side=1 move=52\nS event=cmd side=1 move=0 p1=24,287,287,0 frame=123\n')
            result = AUDIT['events'](path)
            self.assertEqual(result['A'], [(1, 52)])
            self.assertEqual(result['E'], [(1, 52)])
            self.assertEqual(result['S'], ['event=cmd side=1 move=0 p1=24,287,287,0'])


if __name__ == '__main__':
    unittest.main()
