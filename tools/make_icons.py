#!/usr/bin/env python3
"""Draw the app icons (public/icons/*.png) in the vector-monitor style.

The motif is the in-game spare-tank icon (src/render/gameRender.ts LIFE_ICON) on a
ground line. Everything stays inside the central 80% circle, so the 512 px icon also
works as a maskable icon. Needs Pillow:  python3 tools/make_icons.py
"""

from pathlib import Path

from PIL import Image, ImageChops, ImageDraw, ImageFilter

OUT = Path(__file__).resolve().parent.parent / 'public' / 'icons'
GREEN = (70, 255, 120)
SS = 4  # supersampling factor

# Spare-tank icon in its own units (x right, y up), as in gameRender.ts.
W, SLOPE_H = 12.0, 10.0
H = SLOPE_H * 0.75
TOP_X = W * H / SLOPE_H
TANK = [
    ((0, 0), (W, 0)),
    ((W, 0), (W, H)),
    ((W, H), (TOP_X, H)),
    ((TOP_X, H), (0, 0)),
    ((W / 2, SLOPE_H / 2), (0, SLOPE_H / 2)),
]


def render(size: int) -> Image.Image:
    n = size * SS
    beam = Image.new('RGB', (n, n), (0, 0, 0))
    d = ImageDraw.Draw(beam)
    unit = n * 0.05  # tank units -> pixels
    ox = n / 2 - W * unit / 2
    base_y = n * 0.6
    width = max(SS, round(n * 0.012))

    def pt(x: float, y: float) -> tuple[float, float]:
        return (ox + x * unit, base_y - y * unit)

    for a, b in TANK:
        d.line([pt(*a), pt(*b)], fill=GREEN, width=width)
    # Ground line, dimmer.
    dim = tuple(int(c * 0.45) for c in GREEN)
    gy = base_y + n * 0.07
    d.line([(n * 0.14, gy), (n * 0.86, gy)], fill=dim, width=width)

    glow = beam.filter(ImageFilter.GaussianBlur(n * 0.02))
    img = ImageChops.add(beam, ImageChops.add(glow, glow))
    return img.resize((size, size), Image.LANCZOS)


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    for name, size in [('icon-512.png', 512), ('icon-192.png', 192), ('apple-touch-icon.png', 180)]:
        render(size).save(OUT / name, optimize=True)
        print(OUT / name)


if __name__ == '__main__':
    main()
