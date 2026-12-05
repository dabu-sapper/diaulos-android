"""Validate a pre-battle reference cache and preserve original route coordinates.

Cache manifests are local artifacts, never game data committed to the repository.
Only use a state independently checked against a fresh-boot reference.
"""
import hashlib
import json
from pathlib import Path
import re
import shutil


def digest(path, algorithm='sha256'):
    return hashlib.new(algorithm, Path(path).read_bytes()).hexdigest()


def prefix(lines, frame):
    return ''.join(' '.join(line.split()) + '\n' for line in lines
                   if line.split() and line.split()[0] == 'hold' and int(line.split()[1]) <= frame)


def prepare(lines, manifest_path, binary, rom, out, seed):
    manifest_path, out = Path(manifest_path), Path(out)
    manifest = json.loads(manifest_path.read_text())
    frame = int(manifest['frame'])
    if frame <= 0:
        raise ValueError('reference cache frame must be positive')
    state = (manifest_path.parent / manifest['state']).resolve()
    checks = {'state_sha256': digest(state), 'reference_sha256': digest(binary),
              'rom_md5': digest(rom, 'md5'),
              'prefix_sha256': hashlib.sha256(prefix(lines, frame).encode()).hexdigest()}
    for key, value in checks.items():
        if manifest.get(key) != value:
            raise ValueError('reference boot cache mismatch: ' + key)
    if str(manifest.get('seed')) != str(seed):
        raise ValueError('reference boot cache mismatch: seed')
    shifted = []
    for line in lines:
        tokens = line.split()
        if not tokens:
            continue
        command = tokens[0]
        if command == 'hold':
            start, end = map(int, tokens[1:3])
            if end <= frame:
                continue
            tokens[1:3] = [str(max(1, start - frame)), str(end - frame)]
        elif command == 'window':
            if int(tokens[1]) <= frame:
                raise ValueError('reference cache would skip a capture')
            tokens[1:3] = [str(int(v) - frame) for v in tokens[1:3]]
        elif command in ('sync', 'end'):
            if int(tokens[1]) <= frame:
                raise ValueError('reference cache would skip a sync or route end')
            tokens[1] = str(int(tokens[1]) - frame)
        else:
            raise ValueError('unsupported command in cached reference: ' + command)
        shifted.append(' '.join(tokens) + '\n')
    script = out / 'ares_cached.txt'
    script.write_text(''.join(shifted))
    (out / 'ares_boot_cache.json').write_text(json.dumps(dict(
        manifest=str(manifest_path.resolve()), manifest_sha256=digest(manifest_path),
        frame=frame, state=str(state), seed=seed, **checks), indent=2) + '\n')
    return str(script), ['--load', str(state)], frame


def restore(out, frame):
    """Retain cached logs and restore frame labels to the original input route."""
    out = Path(out)
    for folder in (out / 'ares').iterdir():
        if not folder.is_dir():
            continue
        for path in sorted(folder.glob('f_*.ppm'), key=lambda p: int(p.stem[2:]), reverse=True):
            path.rename(path.with_name('f_%06d.ppm' % (int(path.stem[2:]) + frame)))
    sync = out / 'ares_sync.txt'
    if sync.exists():
        shutil.copyfile(sync, out / 'ares_sync_cached.txt')
        lines = []
        for line in sync.read_text().splitlines():
            tokens = line.split()
            if tokens and tokens[0] == 'sync':
                tokens[3] = str(int(tokens[3]) + frame)
            lines.append(' '.join(tokens) + '\n')
        sync.write_text(''.join(lines))
    rng = out / 'ares_rng.txt'
    if rng.exists():
        shutil.copyfile(rng, out / 'ares_rng_cached.txt')
        rng.write_text(re.sub(r'\bframe=(\d+)', lambda m: 'frame=' + str(int(m[1]) + frame), rng.read_text()))
