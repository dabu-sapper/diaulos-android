"""Coverage routes must supply the prerequisites missing in the original batch."""
from pathlib import Path
import runpy
import tempfile
import unittest

ROUTES = runpy.run_path(str(Path(__file__).with_name('verification_routes.py')))
MOVES = ROUTES['CAMPAIGN']['load_moves']()
PARSE = runpy.run_path(str(Path(__file__).parent.parent / 'screen_diff/run.py'))['parse_route']


class VerificationRoutes(unittest.TestCase):
    def test_special_presentations_start_at_execution(self):
        for mid in (226, 251):
            self.assertEqual(self.route(mid)['syncs'][-1][1], 'exec1')

    def test_party_ready_is_a_supported_sync_event(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'party.route'
            path.write_text('1 sync:party1 120 CU\n')
            self.assertEqual(PARSE(str(path))['syncs'][-1][1], 'party1')

    def test_isolated_fixtures_match_the_global_texture_clock_phase(self):
        self.assertEqual(self.route(103)['fixture']['effect_clock'], 0)

    def test_clock_requires_a_seed_and_accepts_the_full_halfword(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'clock.route'
            path.write_text('@effect_clock 65535\n60\n')
            with self.assertRaisesRegex(ValueError, 'requires @rng'):
                PARSE(str(path))
            path.write_text('@rng 1\n@effect_clock 65535\n60\n')
            self.assertEqual(PARSE(str(path))['fixture']['effect_clock'], 65535)

    def route(self, mid):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / 'case.route'
            path.write_text(ROUTES['make_case'](MOVES[mid - 1], 1))
            return PARSE(str(path))

    def test_recover_and_rest_start_injured(self):
        for mid in (105, 156):
            self.assertEqual(self.route(mid)['fixture']['hp1'], 50)

    def test_counter_and_mirror_coat_have_damaging_opponents(self):
        self.assertEqual(self.route(68)['moves'][1], '33,0,0,0')
        self.assertEqual(self.route(243)['moves'][1], '55,0,0,0')

    def test_sleep_talk_has_sleep_and_a_callable_move(self):
        route = self.route(214)
        self.assertEqual(route['fixture']['status1'], 3)
        self.assertEqual(route['moves'][0], '214,33,0,0')
        self.assertEqual(route['syncs'][-1][1], 'exec1')

    def test_bide_commands_subsequent_storing_and_release_turns(self):
        route = self.route(117)
        self.assertEqual([event for _, event in route['syncs']], ['cmd', 'exec1'] * 4)
        self.assertEqual(len(route['shots']), 144)


if __name__ == '__main__':
    unittest.main()
