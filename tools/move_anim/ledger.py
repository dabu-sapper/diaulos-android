#!/usr/bin/env python3
"""Build an explicit 251-move ledger from audited comparison campaigns.

Usage: ledger.py OUT --campaign RUN_ROOT AUDIT_ROOT [--campaign RUN_ROOT AUDIT_ROOT ...]
Re-evaluates semantic acceptance from the original logs, including conditional
effects; an older audit's accepted flag is never treated as authoritative.
"""
import argparse
import hashlib
import json
from pathlib import Path
import runpy

AUDIT = runpy.run_path(str(Path(__file__).with_name('audit.py')))
MOVES = runpy.run_path(str(Path(__file__).with_name('move_anim.py')))['load_moves']()


def summarize(campaigns, required_binary=None):
    attempts = {move['id']: [] for move in MOVES}
    for runs, audits in campaigns:
        provenance_path = Path(runs) / 'provenance.json'
        provenance = json.loads(provenance_path.read_text()) if provenance_path.exists() else {}
        binary = provenance.get('port_sha256')
        for path in sorted(Path(audits).glob('*/audit.json')):
            audit = json.loads(path.read_text())
            run = Path(runs) / audit['run']
            port, ares = [AUDIT['events'](run / (side + '_rng.txt')) for side in ('port', 'ares')]
            state_matches, battle_rows_match = AUDIT['state_evidence'](port, ares)
            validation = json.loads((run / 'validation.json').read_text())
            for move in audit['moves']:
                mid = move['id']
                rows = [r for r in audit['checkpoints'] if int(r['label'].split('_', 1)[0]) == mid]
                status = AUDIT['move_status'](rows, mid, port, ares, state_matches,
                                            'presentation_sync_timeout' in move['reasons'])
                if audit['threshold'] != 6:
                    status['reasons'].append('different_visual_threshold')
                if not validation.get('complete'):
                    status['reasons'].append('incomplete_replay')
                if not port['R'] or port['R'] != ares['R']:
                    status['reasons'].append('seed_mismatch_or_missing')
                if not port['E'] or port['E'] != ares['E']:
                    status['reasons'].append('execution_sequence_mismatch_or_missing')
                if required_binary and binary != required_binary:
                    status['reasons'].append('different_or_unrecorded_port_binary')
                status['accepted'] = bool(rows) and not status['reasons']
                attempts[mid].append(dict(run=str(run.resolve()), audit=str(path.resolve()),
                                          expected_outcome=move.get('expected_outcome', 'move_effect'),
                                          port_sha256=binary, maximum=move['maximum'], above_margin=move['above_margin'], **status))
    result = []
    for move in MOVES:
        cases = attempts[move['id']]
        passed = [case for case in cases if case['accepted']]
        selected = min(passed or cases, key=lambda case: (
            sum(reason != 'visual_outliers' for reason in case['reasons']),
            case['maximum'] if case['maximum'] is not None else float('inf'))) if cases else None
        result.append(dict(**move, accepted=bool(passed), best=selected, attempts=cases))
    return dict(threshold=6, metric='mean absolute RGB at 320x240 using screen_diff VI-border and blur normalization',
                required_port_sha256=required_binary,
                total=len(result), accepted=sum(m['accepted'] for m in result),
                pending=sum(not m['accepted'] for m in result), moves=result)


def write_ledger(result, out):
    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)
    (out / 'ledger.json').write_text(json.dumps(result, indent=2) + '\n')
    lines = ['# Move comparison acceptance ledger\n\n',
             '**%d/%d moves have a passing attempt; %d unresolved.**\n\n' % (result['accepted'], result['total'], result['pending']),
             ('Required port SHA-256: `%s`.\n\n' % result['required_port_sha256']) if result['required_port_sha256'] else
             'Historical attempts are combined here. This does not establish coverage of the latest build. '
             'Use --port-binary to require one exact build before claiming full validation.\n\n',
             'Limit: mean RGB difference <=6/255 with the existing VI/filter normalization. '
             'Every in-scope animation checkpoint must pass after the recorded timing search. '
             'Timestamped post-move command-menu tails remain in the audit and do not fail the animation '
             'when both sides have reached matching post-move state. Missing execution, '
             'state, conditional effect, capture or sync evidence blocks acceptance. '
             'All attempts and artifact paths are retained in ledger.json.\n\n',
             '| ID | Move | Result | Maximum | Remaining findings |\n',
             '| --- | --- | --- | --- | --- |\n']
    for move in result['moves']:
        best = move['best']
        maximum = '%.3f' % best['maximum'] if best and best['maximum'] is not None else '-'
        reasons = ', '.join(best['reasons']) if best else 'not yet audited'
        lines.append('| %d | %s | %s | %s | %s |\n' %
                     (move['id'], move['name'], 'accepted' if move['accepted'] else 'unresolved', maximum, reasons))
    (out / 'ledger.md').write_text(''.join(lines))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('out')
    parser.add_argument('--campaign', nargs=2, action='append', required=True, metavar=('RUN_ROOT', 'AUDIT_ROOT'))
    parser.add_argument('--port-binary', type=Path, help='require the exact tested binary SHA-256 from campaign provenance')
    args = parser.parse_args()
    required_binary = hashlib.sha256(args.port_binary.read_bytes()).hexdigest() if args.port_binary else None
    result = summarize(args.campaign, required_binary)
    write_ledger(result, args.out)
    print('%d/%d moves accepted; %d unresolved' % (result['accepted'], result['total'], result['pending']))


if __name__ == '__main__':
    main()
