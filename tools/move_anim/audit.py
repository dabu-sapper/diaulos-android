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
CONDITIONAL = HEALING | {68, 102, 114, 117, 138, 144, 160, 164, 166, 171, 173, 174, 176, 180, 187, 214, 217, 220, 243, 244}
CALLED = {118, 119, 214}  # Metronome / Mirror Move / Sleep Talk call another animation.
DISPLAY_TAIL_FRAMES = 8  # CPU boundaries precede the reference's queued VI presentation.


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
    if move == 171:
        # Nightmare is a volatile flag. With a faster sleeping opponent, its
        # first residual HP loss occurs on the following turn, after this menu.
        for interval in command_intervals({'S': log.get('Q', [])}, move):
            try:
                before = [int(v) for v in interval[0]['flags2'].split(',')]
                after = [int(v) for v in interval[-1]['flags2'].split(',')]
            except (KeyError, ValueError):
                continue
            asleep = any(int(s['p2'].split(',')[3]) & 7 for states in command_intervals(log, move)
                         for s in states[:1] if 'p2' in s)
            if asleep and not before[0] & 1 and after[0] & 1:
                return True
        # Older snapshots can only prove this through actual residual damage.
    if move in {102, 114, 144, 160, 174, 176, 187, 244}:
        for interval in command_intervals({'S': log.get('Q', [])}, move):
            try:
                before = [int(v) for v in interval[0]['b1'].split(',')]
                target = [int(v) for v in interval[0]['b2'].split(',')]
                after = [int(v) for v in interval[-1]['b1'].split(',')]
            except (KeyError, ValueError):
                continue
            if move in {160, 176}:
                if before[1:3] != after[1:3]:
                    return True
            elif move == 187:
                if len(after) >= 18 and len(before) >= 18 and after[11] > before[11]:
                    return True
            elif move == 244:
                if len(target) >= 18 and len(after) >= 18 and before[11:18] != target[11:18] and after[11:18] == target[11:18]:
                    return True
            elif move == 114:
                final_target = [int(v) for v in interval[-1]['b2'].split(',')]
                if (len(target) >= 18 and len(final_target) >= 18 and target[11:18] != [7] * 7 and
                    final_target[11:18] == [7] * 7 and after[11:18] == [7] * 7):
                    return True
            elif move == 174:
                if len(before) >= 18 and len(after) >= 18 and before[11:18] != after[11:18]:
                    return True
            elif move == 102:
                if (len(before) >= 7 and len(after) >= 7 and len(target) >= 7 and
                    before[3:7] != after[3:7] and any(n in target[3:7] and n > 0 for n in after[3:7] if n not in before[3:7])):
                    return True
            elif (len(before) >= 19 and len(after) >= 19 and len(target) >= 19 and
                any(after[i] == target[i] and before[i] != target[i] for i in (0, 18)) and
                after[3:7] == target[3:7]):
                return True
        return False
    for interval in command_intervals(log, move, complete=move not in CALLED | {217}):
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
        elif move == 164:
            if before[0][1] - after[0][1] == before[0][2] // 4 and after[0][1] > 0:
                return True
        elif move == 166:
            # Stadium 2's original command 61 (8412D2D4) clears last-move
            # bookkeeping and presents Sketch, but never copies a move.
            if (166 in before[0][4:8] and before[0][4:8] == after[0][4:8] and
                any(a < b for a, b in zip(after[0][8:12], before[0][8:12]))):
                return True
        elif move == 180:
            if any(a < b for a, b in zip(after[1][8:12], before[1][8:12])):
                return True
        elif move == 217:
            if after[1][1] != before[1][1]:
                return True
        elif move == 220:
            if before[0][1] != before[1][1] and (after[0][1], after[1][1]) != (before[0][1], before[1][1]):
                return True
        elif after[1][1] < before[1][1]:
            if move == 173 and not before[0][3] & 7:
                continue
            if move in {138, 171} and not before[1][3] & 7:
                continue
            return True
    return False


def events(path):
    result = {kind: [] for kind in ('R', 'A', 'E', 'V', 'S', 'Q')}
    result['timeline'] = []
    # Lockstep native capture waits for the submitted graphics task and reads
    # its current framebuffer; original screenshots come from queued VI output.
    result['display_tail_frames'] = 0 if path.name.startswith('port_') else DISPLAY_TAIL_FRAMES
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
            if kind == 'S':
                fields = dict(t.split('=', 1) for t in tokens[1:] if '=' in t)
                if 'frame' in fields:
                    result['timeline'].append(dict(fields, frame=int(fields['frame'])))
        else:
            fields = dict(t.split('=', 1) for t in tokens[1:] if '=' in t)
            result[kind].append((int(fields['side']), int(fields['move']) if 'move' in fields else None))
    return result


def party_intervals(log, move):
    """Interactive replacement menus require both ready and accepted-choice events."""
    active, start, result = False, None, []
    for state in log.get('timeline', []):
        if state.get('event') == 'execute' and state.get('side') == '1' and state.get('move') == str(move):
            active = True
        if not active:
            continue
        if state.get('event') == 'cmd':
            active, start = False, None
        elif state.get('event') == 'party' and state.get('side') == '1':
            start = state['frame']
        elif state.get('event') == 'party_choice' and state.get('side') == '1' and start is not None:
            result.append((start, state['frame']))
            start = None
    return result


def post_effect_records(log, move):
    """Only a proven visual drain followed by final state closes move visuals.

    Keep the declared display delay after CPU completion (eight VI for ares).
    Missing completion/drain evidence conservatively leaves the clip in scope.
    """
    active, end, result, ordinal = False, None, [], -1
    tail = log.get('display_tail_frames', DISPLAY_TAIL_FRAMES)
    for state in log.get('timeline', []):
        if state.get('event') == 'execute' and state.get('side') == '1' and state.get('move') == str(move):
            ordinal += 1
            active, end = True, None
        elif active and state.get('event') == 'visual_end' and state.get('side') == '1' and state.get('move') == str(move):
            end = state['frame'] + tail
        elif active and state.get('event') == 'cmd':
            if end is not None and end < state['frame'] + tail:
                result.append((ordinal, end, state['frame'] + tail))
            active, end = False, None
    return result


def post_effect_intervals(log, move):
    return [(first, last) for _, first, last in post_effect_records(log, move)]


def paired_visual_scope(port, ares, move):
    """Pair proven execution ordinals; unproven charge turns keep old scope."""
    executions = [sum(s.get('event') == 'execute' and s.get('side') == '1' and s.get('move') == str(move)
                      for s in log.get('timeline', [])) for log in (port, ares)]
    if not executions[0] or executions[0] != executions[1]:
        return set()
    return ({n for n, _, _ in post_effect_records(port, move)} &
            {n for n, _, _ in post_effect_records(ares, move)})


def phase_at(log, move, frame, visual_scope=True):
    """Timestamped boundaries distinguish menus from move/switch presentation."""
    if not log.get('timeline'):
        return 'unknown'
    if any(first <= frame < last for first, last in party_intervals(log, move)):
        return 'party_menu'
    if visual_scope and any(first <= frame < last and (visual_scope is True or ordinal in visual_scope)
                            for ordinal, first, last in post_effect_records(log, move)):
        return 'post_move_presentation'
    started, last = False, None
    for state in log['timeline']:
        if state['frame'] > frame:
            break
        if state.get('event') == 'execute' and state.get('side') == '1' and state.get('move') == str(move):
            started = True
        if started:
            last = state
    if last is None:
        return 'pre_move'
    return ('post_move_menu' if last['event'] == 'cmd' and
            frame >= last['frame'] + log.get('display_tail_frames', DISPLAY_TAIL_FRAMES) else 'animation')


def move_durations(log, move):
    start, result = None, []
    for state in log.get('timeline', []):
        if state['event'] == 'execute' and state.get('side') == '1' and state.get('move') == str(move):
            if start is None:
                start = state['frame']
        elif state['event'] == 'cmd' and start is not None:
            result.append(state['frame'] - start)
            start = None
    return result


def state_evidence(port, ares):
    core = port['S'] == ares['S'] if port['S'] and ares['S'] else None
    battle = port.get('Q') == ares.get('Q') if port.get('Q') and ares.get('Q') else None
    return (False if battle is False else core), battle


def move_status(rows, move, port, ares, state_matches, timed_out):
    reasons = []
    rows = [row for row in rows if row.get('in_scope', True)]
    if not rows:
        reasons.append('animation_not_captured')
    if any(r['score'] is None for r in rows):
        reasons.append('missing_capture')
    if any(r['score'] is not None and r['score'] > r['threshold'] for r in rows):
        reasons.append('visual_outliers')
    if any(r.get('phase') == 'animation' and r.get('ares_frame') is not None and
           phase_at(ares, move, r['ares_frame'], paired_visual_scope(port, ares, move)) in
           ('pre_move', 'post_move_menu', 'party_menu', 'post_move_presentation') for r in rows):
        reasons.append('reference_frame_outside_animation')
    if timed_out:
        reasons.append('presentation_sync_timeout')
    for side, log in [('port', port), ('ares', ares)]:
        if log.get('timeline'):
            executions = sum(s['event'] == 'execute' and s.get('side') == '1' and
                             s.get('move') == str(move) for s in log['timeline'])
            if len(move_durations(log, move)) < executions or not executions:
                reasons.append(side + '_post_move_end_state_not_observed')
        if (1, move) not in log['E']:
            reasons.append(side + '_execution_not_observed')
        if (1, move) not in log['V'] and not (move in CALLED | {144, 164, 174} and effect_observed(log, move)):
            reasons.append(side + '_animation_record_not_observed')
        if not effect_observed(log, move):
            reasons.append(side + '_conditional_effect_not_observed')
    if state_matches is not True:
        reasons.append('state_mismatch' if state_matches is False else 'state_not_verified')
    return {'accepted': not reasons, 'reasons': reasons}


def audit_run(run, out, threshold=6.0, window=60, scope='animation'):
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
        move = int(label.split('_', 1)[0])
        frame_path = pp.with_suffix('.frame')
        port_frame = int(frame_path.read_text()) if frame_path.exists() else frame
        visual_scope = paired_visual_scope(port, ares, move)
        phase = phase_at(port, move, port_frame, visual_scope)
        completed_both = bool(move_durations(port, move) and move_durations(ares, move))
        menu = phase in ('post_move_menu', 'post_move_presentation') or (phase == 'party_menu' and bool(party_intervals(ares, move)))
        row = {'label': label, 'frame': frame, 'port_frame': port_frame, 'threshold': threshold, 'score': None, 'phase': phase,
               'in_scope': not (scope == 'animation' and menu and completed_both)}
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
            if (scope == 'animation' and phase == 'animation' and
                phase_at(ares, move, int(path.stem[2:]), visual_scope) in
                ('pre_move', 'post_move_menu', 'party_menu', 'post_move_presentation')):
                return
            a = load(str(path))
            for field, p in candidates:
                p = COMPARE['unborder'](p, a)
                score = float(np.abs(p - a).mean())
                if best is None or score < best[0]:
                    best = (score, path, a, field, p)

        for path in nominal:
            consider(path)
        nominal_score = best[0] if best is not None else None
        # Already within the agreed margin: retain the nominal match. Search
        # wider only for actual outliers, keeping the original score visible.
        if nominal_score is None or nominal_score > threshold:
            for n, path in sorted(groups[group].items()):
                if abs(n - frame - 1) <= window:
                    consider(path)
        if best is None:
            row['finding'] = 'no_aligned_reference_animation_frame'
            rows.append(row)
            continue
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
        scoped = [r for r in selected if r.get('in_scope', True)]
        scores = [r['score'] for r in scoped if r['score'] is not None]
        all_scores = [r['score'] for r in selected if r['score'] is not None]
        pd, ad = move_durations(port, move), move_durations(ares, move)
        moves.append(dict(id=move, checkpoints=len(selected), above_margin=sum(s > threshold for s in scores),
                          expected_outcome='original_game_no_copy' if move == 166 else 'move_effect',
                          maximum=max(scores) if scores else None, median=statistics.median(scores) if scores else None,
                          animation_checkpoints=len(scoped),
                          excluded_post_move_checkpoints=sum(not r.get('in_scope', True) and r.get('phase') == 'post_move_menu' for r in selected),
                          excluded_party_menu_checkpoints=sum(not r.get('in_scope', True) and r.get('phase') == 'party_menu' for r in selected),
                          excluded_post_effect_checkpoints=sum(not r.get('in_scope', True) and r.get('phase') == 'post_move_presentation' for r in selected),
                          clip_maximum=max(all_scores) if all_scores else None,
                          clip_above_margin=sum(s > threshold for s in all_scores),
                          duration_delta_frames=[p - a for p, a in zip(pd, ad)],
                          **status))
    result = dict(run=run.name, threshold=threshold, timing_window=window, scope=scope, moves=moves, checkpoints=rows,
                  display_tail_frames={side: log.get('display_tail_frames', DISPLAY_TAIL_FRAMES)
                                       for side, log in [('port', port), ('ares', ares)]},
                  paired_visual_executions={str(m['id']): sorted(paired_visual_scope(port, ares, m['id'])) for m in moves},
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
    parser.add_argument('--scope', choices=('animation', 'clip'), default='animation')
    parser.add_argument('--keep-captures', action='store_true',
                        help='retain raw images for debugging; by default keep audit scores and failure panels only')
    args = parser.parse_args()
    if args.threshold < 0 or args.window < 0:
        parser.error('threshold and window must be nonnegative')
    result = audit_run(args.run, args.out, args.threshold, args.window, args.scope)
    if not args.keep_captures:
        retention = runpy.run_path(str(Path(__file__).with_name('retention.py')))
        # Incomplete runs still need their captures for diagnosis.
        validation = Path(args.run) / 'validation.json'
        if validation.exists() and json.loads(validation.read_text()).get('complete'):
            retention['cleanup_captures'](args.run, args.out)
    print(result['run'], 'accepted', sum(m['accepted'] for m in result['moves']), '/', len(result['moves']),
          'outliers', sum(m['above_margin'] for m in result['moves']), flush=True)


if __name__ == '__main__':
    main()
