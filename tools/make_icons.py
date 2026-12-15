#!/usr/bin/env python3 -I
"""Draws the desktop icons from the Android launcher icon (android/app/src/main/res/drawable/ic_launcher.xml: a teal
"D" on navy, 48-unit viewport) as a rounded tile: tools/launcher/assets/diaulos.png (256 px, AppImage),
tools/launcher/assets/diaulos.ico (16-256 px, the Windows executable) and tools/macos/AppIcon.png (1024 px canvas,
824 px tile with the macOS margin). Needs Pillow.

Usage: tools/make_icons.py
"""
import os

from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAVY, TEAL = "#112345", "#59E1CD"


def tile(px, ss=4):
    size = px * ss
    k = size / 48  # Android viewport units
    im = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    ImageDraw.Draw(im).rounded_rectangle([0, 0, size - 1, size - 1], radius=int(size * 0.22), fill=NAVY)
    mask = Image.new("L", (size, size), 0)
    d = ImageDraw.Draw(mask)
    # M12,10 h11 a14,14 0 0 1 0,28 h-11 z, minus M19,17 v14 h4 a7,7 0 0 0 0,-14 z
    d.rectangle([12 * k, 10 * k, 23 * k, 38 * k], fill=255)
    d.pieslice([9 * k, 10 * k, 37 * k, 38 * k], -90, 90, fill=255)
    d.rectangle([19 * k, 17 * k, 23 * k, 31 * k], fill=0)
    d.pieslice([16 * k, 17 * k, 30 * k, 31 * k], -90, 90, fill=0)
    im.paste(Image.new("RGBA", (size, size), TEAL), (0, 0), mask)
    return im.resize((px, px), Image.LANCZOS)


def main():
    assets = os.path.join(ROOT, "tools", "launcher", "assets")
    t = tile(256)
    t.save(os.path.join(assets, "diaulos.png"))
    t.save(os.path.join(assets, "diaulos.ico"), sizes=[(s, s) for s in (16, 24, 32, 48, 64, 128, 256)])
    canvas = Image.new("RGBA", (1024, 1024), (0, 0, 0, 0))
    canvas.paste(tile(824), (100, 100))
    canvas.save(os.path.join(ROOT, "tools", "macos", "AppIcon.png"))


if __name__ == "__main__":
    main()
