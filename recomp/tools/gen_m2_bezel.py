#!/usr/bin/env python3
"""Generate the 1920x1080 M2 ShotTriggers-style functional gadget bezel artwork & layout INI
for BusterGear (Hyper Duel — Sega Saturn, T-1809G)."""
import math
import pathlib
from PIL import Image, ImageDraw, ImageFont

W, H = 1920, 1080
S = 2  # 2x supersampling for crisp anti-aliased bevels and typography
SW, SH = W * S, H * S

WIN_X0, WIN_Y0, WIN_X1, WIN_Y1 = 240, 0, 1679, 1079

# Exact M2 gadget panel rects in 1920x1080 coordinates: (x0, y0, x1, y1, title, accent_rgb, tag)
LEFT_PANELS = [
    ("panel.stage",      12,  70, 226, 188, "MISSION",       ( 64, 212, 255), "STG"),
    ("panel.weapons",    12, 200, 226, 514, "BUSTER GEAR",   (255, 196,  62), "FRM"),
    ("panel.speed",      12, 526, 226, 636, "PILOT / UNIT",  ( 72, 228, 255), "UNT"),
    ("panel.craw",       12, 648, 226, 780, "TRACER SQUAD",  ( 64, 236, 184), "TRC"),
    ("panel.stock",      12, 792, 226, 976, "UNIT STOCK",    ( 64, 212, 255), "SHP"),
]

RIGHT_PANELS = [
    ("panel.score",      1694,  70, 1908, 266, "SCORE / RATE",  (255, 196,  64), "SCR"),
    ("panel.overweapon", 1694, 278, 1908, 444, "BUSTER GAUGE",  (255, 152,  52), "CHG"),
    ("panel.threat",     1694, 456, 1908, 620, "THREAT / BOSS", (255,  76,  72), "ALT"),
    ("panel.input",      1694, 632, 1908, 874, "INPUT MONITOR", ( 96, 196, 255), "PAD"),
    ("panel.system",     1694, 886, 1908,1064, "SYSTEM",        (128, 176, 214), "SYS"),
]


def load_font(paths, size):
    for p in paths:
        if pathlib.Path(p).exists():
            return ImageFont.truetype(p, size)
    return ImageFont.load_default()


FONT_COND = [
    "/usr/share/fonts/gsfonts/NimbusSansNarrow-Bold.otf",
    "/usr/share/fonts/liberation/LiberationSans-Bold.ttf",
    "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
]
FONT_MONO = [
    "/usr/share/fonts/Adwaita/AdwaitaMono-Bold.ttf",
    "/usr/share/fonts/liberation/LiberationMono-Bold.ttf",
    "/usr/share/fonts/TTF/DejaVuSansMono-Bold.ttf",
]


def chamfer_poly(x0, y0, x1, y1, c):
    return [
        (x0 + c, y0), (x1 - c, y0),
        (x1, y0 + c), (x1, y1 - c),
        (x1 - c, y1), (x0 + c, y1),
        (x0, y1 - c), (x0, y0 + c),
    ]


def draw_wing_chassis(img, draw, x0, x1, is_right):
    for y in range(SH):
        t = y / SH
        base_r = int(10 + 5 * math.sin(t * math.pi))
        base_g = int(15 + 7 * math.sin(t * math.pi))
        base_b = int(24 + 11 * math.sin(t * math.pi))
        if (y // 2) % 2 == 0:
            base_r += 1; base_g += 1; base_b += 2
        draw.line([(x0, y), (x1, y)], fill=(base_r, base_g, base_b))

    for gx in range(x0 + 16 * S, x1, 24 * S):
        draw.line([(gx, 0), (gx, SH)], fill=(18, 26, 38), width=1)
    for gy in range(24 * S, SH, 32 * S):
        draw.line([(x0, gy), (x1, gy)], fill=(16, 24, 35), width=1)

    if not is_right:
        pts = [(x0, 0), (x0 + 90 * S, 0), (x0, 90 * S)]
        draw.polygon(pts, fill=(18, 28, 44))
    else:
        pts = [(x1, 0), (x1 - 90 * S, 0), (x1, 90 * S)]
        draw.polygon(pts, fill=(18, 28, 44))

    if not is_right:
        edge = x1
        for dx, col in [
            (10, (14, 20, 30)), (9, (22, 32, 48)), (8, (34, 48, 70)),
            (7, (48, 68, 96)),  (6, (32, 46, 66)), (5, (20, 30, 44)),
            (4, (12, 18, 26)),  (3, (8, 12, 18)),  (2, (5, 7, 11)), (1, (3, 4, 6)),
        ]:
            draw.line([(edge - dx * S, 0), (edge - dx * S, SH)], fill=col, width=S)
        draw.line([(edge - 7 * S, 24 * S), (edge - 7 * S, SH - 24 * S)], fill=(64, 178, 232), width=S)
        for ty in (24, 270, 540, 810, 1056):
            draw.rectangle([edge - 11 * S, ty * S - S, edge - 5 * S, ty * S + S], fill=(255, 198, 64))
    else:
        edge = x0
        for dx, col in [
            (10, (14, 20, 30)), (9, (22, 32, 48)), (8, (34, 48, 70)),
            (7, (48, 68, 96)),  (6, (32, 46, 66)), (5, (20, 30, 44)),
            (4, (12, 18, 26)),  (3, (8, 12, 18)),  (2, (5, 7, 11)), (1, (3, 4, 6)),
        ]:
            draw.line([(edge + dx * S, 0), (edge + dx * S, SH)], fill=col, width=S)
        draw.line([(edge + 7 * S, 24 * S), (edge + 7 * S, SH - 24 * S)], fill=(64, 178, 232), width=S)
        for ty in (24, 270, 540, 810, 1056):
            draw.rectangle([edge + 5 * S, ty * S - S, edge + 11 * S, ty * S + S], fill=(255, 198, 64))

    rim_x = (x0 + 2 * S) if not is_right else (x1 - 3 * S)
    draw.line([(rim_x, 12 * S), (rim_x, SH - 12 * S)], fill=(30, 44, 64), width=S)


def draw_header_plate(draw, x0, y0, x1, y1, title, subtitle, accent):
    sx0, sy0, sx1, sy1 = x0 * S, y0 * S, x1 * S, y1 * S
    poly = chamfer_poly(sx0, sy0, sx1, sy1, 5 * S)
    draw.polygon(poly, fill=(14, 21, 32), outline=(44, 64, 92))
    draw.rectangle([sx0 + 3 * S, sy0 + 6 * S, sx0 + 7 * S, sy1 - 6 * S], fill=accent)
    f_big = load_font(FONT_COND, 19 * S)
    f_sub = load_font(FONT_MONO, 10 * S)
    draw.text((sx0 + 14 * S, sy0 + 5 * S), title, font=f_big, fill=(232, 242, 255))
    draw.text((sx0 + 14 * S, sy0 + 28 * S), subtitle, font=f_sub, fill=(126, 162, 198))


def draw_gadget_bay(draw, x0, y0, x1, y1, title, accent, tag):
    sx0, sy0, sx1, sy1 = x0 * S, y0 * S, x1 * S, y1 * S
    c = 6 * S
    draw.polygon(chamfer_poly(sx0 - S, sy0 - S, sx1 + S, sy1 + S, c + S), fill=(5, 7, 11))
    draw.polygon(chamfer_poly(sx0, sy0, sx1, sy1, c), fill=(9, 13, 21), outline=(38, 54, 78))
    hh = 24 * S
    draw.polygon(
        [(sx0 + c, sy0 + S), (sx1 - c, sy0 + S), (sx1 - S, sy0 + c), (sx1 - S, sy0 + hh), (sx0 + S, sy0 + hh), (sx0 + S, sy0 + c)],
        fill=(18, 27, 40)
    )
    draw.rectangle([sx0 + c + 2 * S, sy0 + S, sx1 - c - 2 * S, sy0 + 3 * S], fill=accent)
    draw.line([(sx0 + S, sy0 + hh), (sx1 - S, sy0 + hh)], fill=(40, 58, 82), width=S)

    f_hdr = load_font(FONT_COND, 14 * S)
    f_tag = load_font(FONT_MONO, 10 * S)
    draw.rectangle([sx0 + 8 * S, sy0 + 8 * S, sx0 + 12 * S, sy0 + 18 * S], fill=accent)
    draw.text((sx0 + 17 * S, sy0 + 5 * S), title, font=f_hdr, fill=(220, 236, 252))

    tw = draw.textlength(tag, font=f_tag)
    px0 = int(sx1 - tw - 14 * S)
    draw.rectangle([px0, sy0 + 6 * S, sx1 - 7 * S, sy0 + 19 * S], fill=(12, 18, 28), outline=(48, 68, 92))
    draw.text((px0 + 4 * S, sy0 + 7 * S), tag, font=f_tag, fill=accent)

    body_y0 = sy0 + hh + 2 * S
    for gy in range(body_y0 + 10 * S, sy1 - 4 * S, 12 * S):
        draw.line([(sx0 + 6 * S, gy), (sx1 - 6 * S, gy)], fill=(13, 19, 29), width=1)

    draw.line([(sx0 + c, sy1 - S), (sx0 + c + 14 * S, sy1 - S)], fill=(54, 78, 108), width=S)
    draw.line([(sx1 - c - 14 * S, sy1 - S), (sx1 - c, sy1 - S)], fill=(54, 78, 108), width=S)


def main():
    repo = pathlib.Path(__file__).resolve().parents[2]
    out_dir = repo / "recomp" / "assets" / "bezel"
    out_dir.mkdir(parents=True, exist_ok=True)

    img = Image.new("RGB", (SW, SH), (0, 0, 0))
    draw = ImageDraw.Draw(img)

    draw_wing_chassis(img, draw, 0, WIN_X0 * S, is_right=False)
    draw_wing_chassis(img, draw, (WIN_X1 + 1) * S, SW, is_right=True)
    draw.rectangle([WIN_X0 * S, WIN_Y0 * S, (WIN_X1 + 1) * S - 1, (WIN_Y1 + 1) * S - 1], fill=(0, 0, 0))

    draw_header_plate(draw, 12, 14, 226, 58, "BUSTER GEAR", "HYPER DUEL // SATURN", (255, 196, 62))
    draw_header_plate(draw, 1694, 14, 1908, 58, "TACTICAL HUD", "SHOTTRIGGERS TELEMETRY", (64, 212, 255))

    for _, x0, y0, x1, y1, title, acc, tag in LEFT_PANELS:
        draw_gadget_bay(draw, x0, y0, x1, y1, title, acc, tag)
    for _, x0, y0, x1, y1, title, acc, tag in RIGHT_PANELS:
        draw_gadget_bay(draw, x0, y0, x1, y1, title, acc, tag)

    sx0, sy0, sx1, sy1 = 12 * S, 990 * S, 226 * S, 1064 * S
    draw.polygon(chamfer_poly(sx0, sy0, sx1, sy1, 5 * S), fill=(11, 16, 25), outline=(32, 46, 66))
    f_st1 = load_font(FONT_COND, 13 * S)
    f_st2 = load_font(FONT_MONO, 10 * S)
    draw.text((sx0 + 12 * S, sy0 + 10 * S), "BUSTERGEAR RECOMP", font=f_st1, fill=(178, 208, 236))
    draw.text((sx0 + 12 * S, sy0 + 30 * S), "SEGA SATURN // T-1809G", font=f_st2, fill=(96, 132, 166))
    draw.text((sx0 + 12 * S, sy0 + 48 * S), "ARCADE + SATURN 60HZ", font=f_st2, fill=(72, 108, 138))
    for i in range(6):
        bx = sx1 - (14 + i * 8) * S
        draw.rectangle([bx, sy0 + 12 * S, bx + 4 * S, sy0 + 22 * S],
                       fill=(255, 196, 62) if i < 4 else (30, 46, 66))

    final = img.resize((W, H), Image.Resampling.LANCZOS)
    jpg_path = out_dir / "bustergear_16x9.jpg"
    final.save(jpg_path, "JPEG", quality=94, subsampling=0)
    print(f"Wrote {jpg_path} ({jpg_path.stat().st_size} bytes)")

    ini_lines = [
        "# M2 ShotTriggers-style functional gadget bezel layout for bustergear_16x9.jpg (1920x1080).",
        "# All coordinates are pixels of the image itself; the host scales them with the image.",
        "image=bustergear_16x9.jpg",
        "",
        "# Pure 4:3 screen opening (x0,y0,x1,y1, inclusive): 1440x1080 centred in 1920x1080.",
        f"window={WIN_X0},{WIN_Y0},{WIN_X1},{WIN_Y1}",
        "",
        "# Modular M2 gadget content areas (x0,y0,x1,y1 below the 24px panel header bar).",
    ]
    for key, x0, y0, x1, y1, title, _, _ in LEFT_PANELS + RIGHT_PANELS:
        ini_lines.append(f"{key}={x0 + 6},{y0 + 28},{x1 - 6},{y1 - 6}")
    ini_path = out_dir / "bustergear_16x9.ini"
    ini_path.write_text("\n".join(ini_lines) + "\n")
    print(f"Wrote {ini_path}")


if __name__ == "__main__":
    main()
