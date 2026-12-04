"""Visual scores alone cannot establish actual execution or state parity."""
from pathlib import Path
import runpy
import tempfile
import unittest
import json
from PIL import Image

AUDIT = runpy.run_path(str(Path(__file__).with_name('audit.py')))


class Acceptance(unittest.TestCase):
    def test_old_alignment_to_a_pre_execution_frame_cannot_pass(self):
        log = dict(self.logs(), timeline=[dict(event='execute', side='1', move='52', frame=20),
                                         dict(event='cmd', side='1', move='0', frame=40)])
        row = dict(score=0, threshold=6, phase='animation', ares_frame=19)
        status = AUDIT['move_status']([row], 52, log, log, True, False)
        self.assertIn('reference_frame_outside_animation', status['reasons'])
        row['ares_frame'] = 21
        self.assertTrue(AUDIT['move_status']([row], 52, log, log, True, False)['accepted'])

    def test_nightmare_requires_sleep_and_a_new_volatile_flag(self):
        log = {'Q': ['event=execute side=1 move=171 flags2=0,0,0,0,0',
                     'event=cmd side=1 move=0 flags2=1,0,0,0,0'],
               'S': ['event=execute side=1 move=171 p1=24,287,287,0 p2=63,231,231,2',
                     'event=cmd side=1 move=0 p1=24,287,287,0 p2=63,231,231,2']}
        self.assertTrue(AUDIT['effect_observed'](log, 171))
        log['Q'][-1] = log['Q'][-1].replace('flags2=1', 'flags2=0')
        self.assertFalse(AUDIT['effect_observed'](log, 171))

    def test_sketch_checks_the_original_stadium_no_copy_result(self):
        log = {'S': ['event=execute side=1 move=166 p1=24,287,287,0,166,0,0,0,5,0,0,0 p2=63,231,231,0',
                     'event=cmd side=1 move=0 p1=24,287,287,0,166,0,0,0,4,0,0,0 p2=63,231,231,0']}
        self.assertTrue(AUDIT['effect_observed'](log, 166))
        log['S'][-1] = log['S'][-1].replace(',4,0,0,0', ',5,0,0,0')
        self.assertFalse(AUDIT['effect_observed'](log, 166))

    def test_equal_mid_animation_state_is_not_a_verified_end_state(self):
        log = dict(self.logs(), timeline=[dict(event='execute', side='1', move='52', frame=10)])
        status = AUDIT['move_status']([{'score': 0, 'threshold': 6}], 52, log, log, True, False)
        self.assertIn('port_post_move_end_state_not_observed', status['reasons'])
        log['timeline'].append(dict(event='cmd', side='1', move='0', frame=30))
        self.assertTrue(AUDIT['move_status']([{'score': 0, 'threshold': 6}], 52, log, log, True, False)['accepted'])

    def test_excluded_menu_does_not_hide_an_animation_outlier(self):
        rows = [{'score': 3, 'threshold': 6, 'in_scope': True},
                {'score': 25, 'threshold': 6, 'in_scope': False}]
        self.assertTrue(AUDIT['move_status'](rows, 52, self.logs(), self.logs(), True, False)['accepted'])
        rows[0]['score'] = 7
        self.assertFalse(AUDIT['move_status'](rows, 52, self.logs(), self.logs(), True, False)['accepted'])

    def test_phase_requires_timestamped_execution_and_end_boundary(self):
        log = {'timeline': [dict(event='execute', side='1', move='52', frame=100),
                            dict(event='cmd', side='1', move='0', frame=200)]}
        self.assertEqual(AUDIT['phase_at'](log, 52, 99), 'pre_move')
        self.assertEqual(AUDIT['phase_at'](log, 52, 150), 'animation')
        self.assertEqual(AUDIT['phase_at'](log, 52, 220), 'post_move_menu')
        self.assertEqual(AUDIT['phase_at']({}, 52, 220), 'unknown')
        self.assertEqual(AUDIT['move_durations'](log, 52), [100])

    def test_animation_alignment_cannot_borrow_matching_menu_image(self):
        with tempfile.TemporaryDirectory() as tmp:
            run = Path(tmp) / 'run'
            out = Path(tmp) / 'audit'
            (run / 'port').mkdir(parents=True)
            for label in ['052_EMBER_000', '052_EMBER_015']:
                (run / 'ares' / label).mkdir(parents=True)
                Image.new('RGB', (320, 240), 'green').save(run / 'port' / (label + '.ppm'))
            Image.new('RGB', (320, 240), 'red').save(run / 'ares/052_EMBER_000/f_000031.png')
            Image.new('RGB', (320, 240), 'green').save(run / 'ares/052_EMBER_000/f_000051.png')
            Image.new('RGB', (320, 240), 'green').save(run / 'ares/052_EMBER_015/f_000046.png')
            (run / 'route.txt').write_text('shot 30 052_EMBER_000\nshot 45 052_EMBER_015\n')
            (run / 'validation.json').write_text(json.dumps({'complete': True}))
            log = ('R seed 0 0 42\nE side=1 move=52\nV side=1 move=52\n'
                   'S event=execute side=1 move=52 frame=10\nS event=cmd side=1 move=0 frame=40\n')
            for side in ('port', 'ares'):
                (run / (side + '_rng.txt')).write_text(log)
            result = AUDIT['audit_run'](run, out)
            self.assertFalse(result['moves'][0]['accepted'])
            self.assertIn('visual_outliers', result['moves'][0]['reasons'])
            self.assertFalse(result['checkpoints'][1]['in_scope'])
            self.assertEqual(result['checkpoints'][1]['score'], 0)

    def test_transform_requires_copied_species_and_moves(self):
        before = [24, 3, 3, 144, 0, 0, 0] + [5, 0, 0, 0] + [7] * 7 + [24]
        target = [63, 24, 24, 150, 0, 0, 0] + [5, 0, 0, 0] + [7] * 7 + [63]
        encode = lambda row: ','.join(map(str, row))
        log = {'Q': ['event=execute side=1 move=144 b1=' + encode(before) + ' b2=' + encode(target),
                     'event=cmd side=1 move=0 b1=' + encode(target) + ' b2=' + encode(target)]}
        self.assertTrue(AUDIT['effect_observed'](log, 144))
        log['Q'][-1] = log['Q'][-1].replace('b1=' + encode(target), 'b1=' + encode(before))
        self.assertFalse(AUDIT['effect_observed'](log, 144))

    def test_called_move_can_finish_at_a_selection_prompt(self):
        log = {'S': ['event=execute side=1 move=118 p1=24,287,287,0 p2=63,231,231,0',
                     'event=execute side=1 move=226 p1=24,287,287,0 p2=63,231,231,0'],
               'V': [(1, 226)]}
        self.assertTrue(AUDIT['effect_observed'](log, 118))
        log['S'].insert(1, 'event=cmd side=1 move=0 p1=24,287,287,0 p2=63,231,231,0')
        self.assertFalse(AUDIT['effect_observed'](log, 118))

    def test_extra_active_battle_state_mismatch_blocks_acceptance(self):
        port = {'S': ['same'], 'Q': ['different stats']}
        ares = {'S': ['same'], 'Q': ['original stats']}
        self.assertEqual(AUDIT['state_evidence'](port, ares), (False, False))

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
