#!/usr/bin/env python3
"""Contact sheets of a move_anim report, one per move, for reviewing a type by eye.

Usage: tools/move_anim/sheets.py <out dir> <dest dir> [--every N]

<out dir> is a `move_anim.py run` output (its report/ must exist). For every move it writes <dest>/<id>_<NAME>.jpg:
the report's port | ares | difference pictures every N frames (default 45) in a two-column grid, each labelled
with its frame and score, and <dest>/summary.md: per move, the score of every picture (0 = identical) and its
worst picture. Run logs that show a move did not play on one side are listed at the top of summary.md.
Needs Pillow. Never commit the pictures (they come from the ROM).
"""
import json, os, re, sys
from PIL import Image, ImageDraw

PANEL = (240, 180)  # each of port, ares, difference
LABEL_H = 16


def main():
    args = sys.argv[1:]
    if len(args) < 2:
        sys.exit(__doc__)
    out, dest = args[0], args[1]
    every = int(args[args.index("--every") + 1]) if "--every" in args else 45
    report = os.path.join(out, "report")
    entries = json.load(open(os.path.join(report, "report.json")))
    os.makedirs(dest, exist_ok=True)

    moves = {}
    for e in entries:
        m = re.match(r"(\d+_[A-Z0-9_]+?(?:_hit)?)_(\d+)$", e["label"])
        if not m:
            continue
        moves.setdefault(m.group(1), []).append((int(m.group(2)), e))

    lines = ["# Move animations: port vs ares", "",
             "Score = mean RGB difference 0-255 after a slight blur (0 = identical). With the arena matching ares, most "
             "pictures of a correct move score 2-6; a picture well above its neighbours is worth a look.",
             "Pictures: port | ares | difference (red where they differ), every %d frames from \"X used Y!\"." % every,
             ""]
    for run in sorted({e["run"] for e in entries}):
        log = os.path.join(out, run, "run.log")
        if os.path.exists(log):
            for l in open(log):
                line = "- %s: %s" % (run, l.strip())
                if "sync points reached" in l and line not in lines:
                    lines.append(line)
    lines.append("")

    for name in sorted(moves):
        shots = sorted(moves[name], key=lambda s: s[0])
        picked = [s for s in shots if s[0] % every == 0]
        cols = 2
        rows = (len(picked) + cols - 1) // cols
        cw, ch = PANEL[0] * 3, PANEL[1] + LABEL_H
        sheet = Image.new("RGB", (cw * cols + 8, ch * rows), (32, 32, 32))
        draw = ImageDraw.Draw(sheet)
        for i, (frame, e) in enumerate(picked):
            x, y = (i % cols) * (cw + 8), (i // cols) * ch
            if e.get("score") is None or not e.get("picture"):
                draw.text((x + 4, y + 2), "frame %d   missing %s" % (frame, e.get("missing", "comparison")),
                          fill=(255, 160, 160))
                continue
            im = Image.open(os.path.join(report, e["picture"])).convert("RGB").resize((PANEL[0] * 3, PANEL[1]))
            draw.text((x + 4, y + 2), "frame %d   score %.0f" % (frame, e["score"]), fill=(255, 255, 255))
            sheet.paste(im, (x, y + LABEL_H))
        sheet.save(os.path.join(dest, name + ".jpg"), quality=90)
        scored = [s for s in shots if s[1].get("score") is not None]
        lines.append("## %s" % name)
        lines.append("")
        if scored:
            worst = max(scored, key=lambda s: s[1]["score"])
            lines.append("Sheet: %s.jpg. Worst picture: frame %d (score %.0f; %s)." %
                         (name, worst[0], worst[1]["score"], "; ".join(worst[1]["hints"][:3])))
        else:
            lines.append("Sheet: %s.jpg. No paired captures available." % name)
        lines.append("")
        lines.append("Scores by frame: " + " ".join(
            "%d:%.0f" % (f, e["score"]) if e.get("score") is not None else
            "%d:missing-%s" % (f, e.get("missing", "comparison")) for f, e in shots))
        lines.append("")
    open(os.path.join(dest, "summary.md"), "w").write("\n".join(lines))
    print("%d moves -> %s" % (len(moves), dest))


if __name__ == "__main__":
    main()
