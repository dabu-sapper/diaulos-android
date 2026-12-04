#!/usr/bin/env python3
"""Audit visual margin, actual move coverage and semantic state snapshots.

Usage: python -I tools/move_anim/audit.py RUN OUT [--threshold 6] [--window 60]
A completed replay is not an accepted move. Missing execution/state evidence and
any checkpoint above the margin remain explicit unresolved findings.
"""
import argparse
from functools import lru_cache
import json
from pathlib import Path
import re
import runpy
import statistics

import numpy as np
from PIL import Image

COMPARE = runpy.run_path(str(Path(__file__).parent.parent / 'screen_diff/compare.py'))
HEALING = {105, 135, 156, 208, 234, 235, 236}
CONDITIONAL = HEALING | {68, 117, 138, 144, 173, 214, 220, 243}
CALLED = {118, 214}  # Metronome / Sleep Talk execute another move's animation.


def command_intervals(log, move, complete=True):
    """Own move execution through the next command menu, including called moves."""
    states = [dict(t.split('=', 1) for t in line.split()) for line in log.get('S', [])]
    for i, state in enumerate(states):
        if state.get('event') != 'execute' or state.get('side') != '1' or state.get('move') != str(move):
            continue
        for j in range(i + 1, len(states)):
            if states[j].get('event') == 'cmd':
                yield states[i:j + 1]
                break
        else:
            if not complete:
                yield states[i:]


def effect_observed(log, move):
    """Verify prerequisites and an actual effect for failure-prone fixtures."""
    if move not in CONDITIONAL | CALLED:
        return True
    if move == 144:
        for interval in command_intervals({'S': log.get('Q', [])}, move):
            try:
                before = [int(v) for v in interval[0]['b1'].split(',')]
                target = [int(v) for v in interval[0]['b2'].split(',')]
                after = [int(v) for v in interval[-1]['b1'].split(',')]
            except (KeyError, ValueError):
                continue
            if (len(before) >= 19 and len(after) >= 19 and len(target) >= 19 and
                any(after[i] == target[i] and before[i] != target[i] for i in (0, 18)) and
                after[3:7] == target[3:7]):
                return True
        return False
    for interval in command_intervals(log, move, complete=move not in CALLED):
        try:
            before = [[int(v) for v in interval[0]['p' + str(n)].split(',')] for n in (1, 2)]
            after = [[int(v) for v in interval[-1]['p' + str(n)].split(',')] for n in (1, 2)]
        except (KeyError, ValueError):
            continue
        if move in CALLED:
            nested = {int(s['move']) for s in interval[1:] if s.get('event') == 'execute' and s.get('side') == '1'}
            if any((1, n) in log['V'] for n in nested) and (move != 214 or before[0][3] & 7):
                return True
        elif move in HEALING:
            if before[0][1] < before[0][2] and after[0][1] > before[0][1]:
                return True
        elif move == 220:
            if before[0][1] != before[1][1] and (after[0][1], after[1][1]) != (before[0][1], before[1][1]):
                return True
        elif after[1][1] < before[1][1]:
            if move == 173 and not before[0][3] & 7:
                continue
            if move == 138 and not before[1][3] & 7:
                continue
            return True
    return False


def events(path):
    result = {kind: [] for kind in ('R', 'A', 'E', 'V', 'S', 'Q')}
    if not path.exists():
        return result
    for line in path.read_text().splitlines():
        tokens = line.split()
        if not tokens or tokens[0] not in result:
            continue
        kind = tokens[0]
        if kind == 'R':
            result[kind].append(tokens[1:5])
        elif kind in ('S', 'Q'):
            result[kind].append(' '.join(t for t in tokens[1:] if not t.startswith('frame=')))
        else:
            fields = dict(t.split('=', 1) for t in tokens[1:] if '=' in t)
            result[kind].append((int(fields['side']), int(fields['move']) if 'move' in fields else None))
    return result


def state_evidence(port, ares):
    core = port['S'] == ares['S'] if port['S'] and ares['S'] else None
    battle = port.get('Q') == ares.get('Q') if port.get('Q') and ares.get('Q') else None
    return (False if battle is False else core), battle


def move_status(rows, move, port, ares, state_matches, timed_out):
    reasons = []
    if any(r['score'] is None for r in rows):
        reasons.append('missing_capture')
    if any(r['score'] is not None and r['score'] > r['threshold'] for r in rows):
        reasons.append('visual_outliers')
    if timed_out:
        reasons.append('presentation_sync_timeout')
    for side, log in [('port', port), ('ares', ares)]:
        if (1, move) not in log['E']:
            reasons.append(side + '_execution_not_observed')
        if (1, move) not in log['V'] and not (move in CALLED | {144} and effect_observed(log, move)):
            reasons.append(side + '_animation_record_not_observed')
        if not effect_observed(log, move):
            reasons.append(side + '_conditional_effect_not_observed')
    if state_matches is not True:
        reasons.append('state_mismatch' if state_matches is False else 'state_not_verified')
    return {'accepted': not reasons, 'reasons': reasons}


def audit_run(run, out, threshold=6.0, window=60):
    run, out = Path(run), Path(out)
    out.mkdir(parents=True, exist_ok=True)
    shots = []
    for line in (run / 'route.txt').read_text().splitlines():
        tokens = line.split()
        if tokens and tokens[0] == 'shot':
            shots.append((int(tokens[1]), tokens[2]))
    port, ares = events(run / 'port_rng.txt'), events(run / 'ares_rng.txt')
    state_matches, battle_rows_match = state_evidence(port, ares)
    validation = json.loads((run / 'validation.json').read_text()) if (run / 'validation.json').exists() else {}
    timeout_frames = set()
    for side in ('port', 'ares'):
        path = run / (side + '_sync.txt')
        if path.exists():
            for line in path.read_text().splitlines():
                tokens = line.split()
                if 'timeout' in tokens:
                    timeout_frames.add(int(tokens[3]) - (side == 'ares'))
    groups = {}
    for frame, label in shots:
        group = re.sub(r'_[0-9]+$', '', label)
        for path in (run / 'ares' / label).glob('f_*'):
            if path.suffix in ('.png', '.ppm'):
                groups.setdefault(group, {}).setdefault(int(path.stem[2:]), path)
    load = lru_cache(maxsize=192)(COMPARE['load'])
    rows = []
    for frame, label in shots:
        pp = run / 'port' / (label + '.ppm')
        group = re.sub(r'_[0-9]+$', '', label)
        row = {'label': label, 'frame': frame, 'threshold': threshold, 'score': None}
        nominal = sorted(p for p in (run / 'ares' / label).glob('f_*') if p.suffix in ('.png', '.ppm'))
        if not pp.exists() or not nominal:
            rows.append(row)
            continue
        candidates = COMPARE['fields'](str(pp))
        best = None
        seen = set()

        def consider(path):
            nonlocal best
            if path in seen:
                return
            seen.add(path)
            a = load(str(path))
            for field, p in candidates:
                p = COMPARE['unborder'](p, a)
                score = float(np.abs(p - a).mean())
                if best is None or score < best[0]:
                    best = (score, path, a, field, p)

        for path in nominal:
            consider(path)
        nominal_score = best[0]
        # Already within the agreed margin: retain the nominal match. Search
        # wider only for actual outliers, keeping the original score visible.
        if nominal_score > threshold:
            for n, path in sorted(groups[group].items()):
                if abs(n - frame - 1) <= window:
                    consider(path)
        score, path, a, field, p = best
        row.update(score=score, nominal_score=nominal_score,
                   ares_frame=int(path.stem[2:]), ares_offset=int(path.stem[2:]) - frame - 1,
                   aligned=path.parent.name != label)
        if score > threshold:
            p0 = COMPARE['load'](str(pp), blur=False, field=field)
            a0 = COMPARE['load'](str(path), blur=False)
            panels = np.concatenate([p0.astype(np.uint8), a0.astype(np.uint8), COMPARE['heat'](p, a)], axis=1)
            picture = label + '.png'
            Image.fromarray(panels).resize((panels.shape[1] * 2, panels.shape[0] * 2), Image.Resampling.NEAREST).save(out / picture)
            row['picture'] = picture
        rows.append(row)
    moves = []
    for move in sorted({int(r['label'].split('_', 1)[0]) for r in rows}):
        selected = [r for r in rows if int(r['label'].split('_', 1)[0]) == move]
        first_frames = [f for f, label in shots if int(label.split('_', 1)[0]) == move and label.endswith('_000')]
        timed_out = any(f in timeout_frames for f in first_frames)
        status = move_status(selected, move, port, ares, state_matches, timed_out)
        if not validation.get('complete'):
            status['accepted'] = False
            status['reasons'].append('incomplete_replay')
        if not port['R'] or port['R'] != ares['R']:
            status['accepted'] = False
            status['reasons'].append('seed_mismatch_or_missing')
        if not port['E'] or port['E'] != ares['E']:
            status['accepted'] = False
            status['reasons'].append('execution_sequence_mismatch_or_missing')
        scores = [r['score'] for r in selected if r['score'] is not None]
        moves.append(dict(id=move, checkpoints=len(selected), above_margin=sum(s > threshold for s in scores),
                          maximum=max(scores) if scores else None, median=statistics.median(scores) if scores else None,
                          **status))
    result = dict(run=run.name, threshold=threshold, timing_window=window, moves=moves, checkpoints=rows,
                  state_matches=state_matches, state_records=len(port['S']),
                  battle_rows_match=battle_rows_match,
                  seeds_match=port['R'] == ares['R'] if port['R'] and ares['R'] else None,
                  execution_sequences_match=port['E'] == ares['E'] if port['E'] and ares['E'] else None)
    (out / 'audit.json').write_text(json.dumps(result, indent=2) + '\n')
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('run')
    parser.add_argument('out')
    parser.add_argument('--threshold', type=float, default=6)
    parser.add_argument('--window', type=int, default=60)
    args = parser.parse_args()
    if args.threshold < 0 or args.window < 0:
        parser.error('threshold and window must be nonnegative')
    result = audit_run(args.run, args.out, args.threshold, args.window)
    print(result['run'], 'accepted', sum(m['accepted'] for m in result['moves']), '/', len(result['moves']),
          'outliers', sum(m['above_margin'] for m in result['moves']), flush=True)


if __name__ == '__main__':
    main()
