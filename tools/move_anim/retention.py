"""Remove regenerable raw captures only after a completed audit is saved."""
import hashlib
import json
import os
from pathlib import Path


def cleanup_captures(run, audit_dir):
    run, audit_dir = Path(run), Path(audit_dir)
    report = audit_dir / 'audit.json'
    audit = json.loads(report.read_text())
    validation = json.loads((run / 'validation.json').read_text())
    if (audit.get('run') != run.name or not audit.get('moves') or
            not audit.get('checkpoints') or not validation.get('complete')):
        raise ValueError('raw capture cleanup requires a complete replay and saved audit')
    # Never follow reference symlinks: their owner controls their retention.
    files = []
    for side in ('port', 'ares'):
        root = run / side
        if root.is_symlink():
            continue
        for directory, dirs, names in os.walk(root, followlinks=False):
            parent = Path(directory)
            dirs[:] = [d for d in dirs if not (parent / d).is_symlink()]
            files.extend(p for n in names if (p := parent / n).suffix.lower() in ('.ppm', '.png')
                         and p.is_file() and not p.is_symlink())
    manifest = dict(audit=str(report.resolve()), audit_sha256=hashlib.sha256(report.read_bytes()).hexdigest(),
                    policy='raw captures removed after audit; logs, scores and failure panels retained; rerun to re-audit',
                    files=len(files), bytes=sum(p.stat().st_size for p in files), status='planned')
    target = run / 'capture-retention.json'
    if not files and target.exists():
        return json.loads(target.read_text())
    target.write_text(json.dumps(manifest, indent=2) + '\n')
    for p in files:
        p.unlink()
    manifest['status'] = 'complete'
    target.write_text(json.dumps(manifest, indent=2) + '\n')
    return manifest
