#!/usr/bin/env python3
"""Generate the 1920x1080 bespoke Armored Mecha Cockpit 16:9 bezel artwork & layout INI
for BusterGear (Hyper Duel — Sega Saturn, T-1809G).

Distinct gunmetal-titanium bulkhead aesthetic with diagonal hazard chevrons,
hydraulic viewport clamps, riveted armor plates, Japanese katakana stencil accents,
and 10 asymmetric cockpit instrument bays tailored to Hyper Duel's transforming
Buster Gear mecha.
"""
import math
import pathlib
from PIL import Image, ImageDraw, ImageFont

W, H = 1920, 1080
S = 2  # 2x supersampling for crisp anti-aliased bevels, rivets, and typography
SW, SH = W * S, H * S

WIN_X0, WIN_Y0, WIN_X1, WIN_Y1 = 240, 0, 1679, 1079

# 10 cockpit instrument bays in 1920x1080 coordinates:
# (ini_key, x0, y0, x1, y1, title, accent_rgb, code)
LEFT_PANELS = [
    ("panel.stage",      10,  70, 218, 192, "SORTIE",        (245, 184,  46), "01"),
    ("panel.weapons",    10, 202, 218, 522, "BUSTER GEAR",   ( 68, 168, 255), "02"),
    ("panel.speed",      10, 532, 218, 638, "PILOT / UNIT",  (245, 184,  46), "03"),
    ("panel.craw",       10, 648, 218, 780, "TRACER SQUAD",  ( 52, 224, 172), "04"),
    ("panel.stock",      10, 790, 218, 976, "HANGAR STOCK",  ( 78, 186, 255), "05"),
]

RIGHT_PANELS = [
    ("panel.score",      1702,  70, 1910, 266, "FLIGHT SCORE", (245, 184,  46), "06"),
    ("panel.overweapon", 1702, 276, 1910, 444, "BUSTER CORE",  (255, 136,  42), "07"),
    ("panel.threat",     1702, 454, 1910, 620, "TACTICAL RDR", (238,  68,  62), "08"),
    ("panel.input",      1702, 630, 1910, 874, "CONTROL DECK", ( 82, 176, 255), "09"),
    ("panel.system",     1702, 884, 1910,1068, "SYSTEM BUS",   (160, 178, 198), "10"),
]


def load_font(paths, size):
    for p in paths:
        if pathlib.Path(p).exists():
            return ImageFont.truetype(p, size)
    return ImageFont.load_default()


FONT_COND = [
    "/usr/share/fonts/TTF/RobotoCondensed-Bold.ttf",
    "/usr/share/fonts/TTF/OpenSans-CondensedExtraBold.ttf",
    "/usr/share/fonts/gsfonts/NimbusSansNarrow-Bold.otf",
    "/usr/share/fonts/liberation/LiberationSans-Bold.ttf",
    "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
]
FONT_MONO = [
    "/usr/share/fonts/liberation/LiberationMono-Bold.ttf",
    "/usr/share/fonts/Adwaita/AdwaitaMono-Bold.ttf",
    "/usr/share/fonts/TTF/DejaVuSansMono-Bold.ttf",
]
FONT_JP = [
    "/usr/share/fonts/droid/DroidSansJapanese.ttf",
    "/usr/share/fonts/noto-cjk/NotoSansCJK-Bold.ttc",
]


def asym_bay_poly(x0, y0, x1, y1, c_big, c_small):
    """Asymmetric armored mecha polygon: larger cut on top-right & bottom-left."""
    return [
        (x0 + c_small, y0),
        (x1 - c_big,   y0),
        (x1,           y0 + c_big),
        (x1,           y1 - c_small),
        (x1 - c_small, y1),
        (x0 + c_big,   y1),
        (x0,           y1 - c_big),
        (x0,           y0 + c_small),
    ]


def draw_hex_bolt(draw, cx, cy, r):
    """Recessed machined armor bolt with subtle top-left highlight."""
    draw.ellipse([cx - r - S, cy - r - S, cx + r + S, cy + r + S], fill=(9, 10, 13))
    draw.ellipse([cx - r, cy - r, cx + r, cy + r], fill=(48, 54, 64), outline=(74, 82, 96))
    draw.ellipse([cx - r * 0.45, cy - r * 0.45, cx + r * 0.45, cy + r * 0.45], fill=(22, 25, 30))
    draw.point((int(cx - r * 0.5), int(cy - r * 0.5)), fill=(120, 132, 150))


def draw_hazard_strip(draw, x0, y0, x1, y1, stripe_w=10, amber=(235, 172, 34), dark=(18, 20, 24)):
    """Diagonal amber/charcoal industrial caution chevron strip clipped to [x0,y0,x1,y1]."""
    w = int(x1 - x0)
    h = int(y1 - y0)
    if w <= 0 or h <= 0:
        return
    draw.rectangle([x0, y0, x1, y1], fill=dark)
    sw = stripe_w * S
    # Draw diagonal stripes clipped via polygon intersection with rect
    step = sw * 2
    for sx in range(-h - step, w + h + step, step):
        pts = [
            (x0 + sx,          y1),
            (x0 + sx + sw,     y1),
            (x0 + sx + sw + h, y0),
            (x0 + sx + h,      y0),
        ]
        # Clip against [x0, x1] using a tiny mask or simple polygon clip
        clipped = clip_poly_rect(pts, x0, y0, x1, y1)
        if len(clipped) >= 3:
            draw.polygon(clipped, fill=amber)


def clip_poly_rect(poly, xmin, ymin, xmax, ymax):
    """Sutherland-Hodgman polygon clip against axis-aligned rectangle."""
    def clip_edge(pts, inside, intersect):
        if not pts:
            return []
        out = []
        prev = pts[-1]
        prev_in = inside(prev)
        for cur in pts:
            cur_in = inside(cur)
            if cur_in:
                if not prev_in:
                    out.append(intersect(prev, cur))
                out.append(cur)
            elif prev_in:
                out.append(intersect(prev, cur))
            prev, prev_in = cur, cur_in
        return out

    def inter_x(p1, p2, x):
        dx = p2[0] - p1[0]
        t = 0.0 if abs(dx) < 1e-6 else (x - p1[0]) / dx
        return (x, p1[1] + t * (p2[1] - p1[1]))

    def inter_y(p1, p2, y):
        dy = p2[1] - p1[1]
        t = 0.0 if abs(dy) < 1e-6 else (y - p1[1]) / dy
        return (p1[0] + t * (p2[0] - p1[0]), y)

    pts = clip_edge(poly, lambda p: p[0] >= xmin, lambda a, b: inter_x(a, b, xmin))
    pts = clip_edge(pts,  lambda p: p[0] <= xmax, lambda a, b: inter_x(a, b, xmax))
    pts = clip_edge(pts,  lambda p: p[1] >= ymin, lambda a, b: inter_y(a, b, ymin))
    pts = clip_edge(pts,  lambda p: p[1] <= ymax, lambda a, b: inter_y(a, b, ymax))
    return pts


def draw_wing_bulkhead(img, draw, x0, x1, is_right):
    """Brushed gunmetal-titanium mecha cockpit bulkhead with armor seams and hydraulic clamp rail."""
    # 1. Warm gunmetal gradient with subtle brushed machined scan texture
    for y in range(SH):
        t = y / SH
        wave = math.sin(t * math.pi)
        r = int(20 + 7 * wave)
        g = int(23 + 8 * wave)
        b = int(28 + 10 * wave)
        if (y // 2) % 3 == 0:
            r += 2; g += 2; b += 2
        elif (y // 2) % 3 == 1:
            r -= 1; g -= 1; b -= 1
        draw.line([(x0, y), (x1, y)], fill=(r, g, b))

    # 2. Angled armor plate division seams (mecha hull paneling)
    seam_ys = [197, 527, 785] if not is_right else [271, 625, 879]
    for sy in seam_ys:
        yy = sy * S
        draw.line([(x0, yy), (x1, yy)], fill=(10, 12, 15), width=2 * S)
        draw.line([(x0, yy + 2 * S), (x1, yy + 2 * S)], fill=(44, 50, 60), width=S)

    # Diagonal structural chamfer ribs in upper/lower outer corners
    if not is_right:
        draw.polygon([(x0, 0), (x0 + 64 * S, 0), (x0, 64 * S)], fill=(30, 35, 43))
        draw.line([(x0 + 64 * S, 0), (x0, 64 * S)], fill=(54, 62, 74), width=S)
        draw.polygon([(x0, SH), (x0 + 52 * S, SH), (x0, SH - 52 * S)], fill=(30, 35, 43))
        draw.line([(x0 + 52 * S, SH), (x0, SH - 52 * S)], fill=(54, 62, 74), width=S)
    else:
        draw.polygon([(x1, 0), (x1 - 64 * S, 0), (x1, 64 * S)], fill=(30, 35, 43))
        draw.line([(x1 - 64 * S, 0), (x1, 64 * S)], fill=(54, 62, 74), width=S)
        draw.polygon([(x1, SH), (x1 - 52 * S, SH), (x1, SH - 52 * S)], fill=(30, 35, 43))
        draw.line([(x1 - 52 * S, SH), (x1, SH - 52 * S)], fill=(54, 62, 74), width=S)

    # 3. Heavy armored mechanical viewport rail bordering the 4:3 screen
    # 18px wide sculpted titanium clamp with recessed dark gutter & 3 hydraulic clamp blocks
    rail_w = 18 * S
    if not is_right:
        rx0, rx1 = x1 - rail_w, x1
        draw.rectangle([rx0, 0, rx1, SH], fill=(24, 28, 34))
        # Outer dark seam
        draw.line([(rx0, 0), (rx0, SH)], fill=(10, 11, 14), width=2 * S)
        draw.line([(rx0 + 2 * S, 0), (rx0 + 2 * S, SH)], fill=(62, 70, 84), width=S)
        # Beveled titanium ridge
        draw.rectangle([rx0 + 4 * S, 0, rx0 + 11 * S, SH], fill=(38, 44, 54))
        draw.line([(rx0 + 4 * S, 0), (rx0 + 4 * S, SH)], fill=(78, 88, 104), width=S)
        # Optical light slit channel (reactive glow drawn here by bezel.cpp)
        draw.rectangle([rx0 + 7 * S, 56 * S, rx0 + 9 * S, SH - 56 * S], fill=(12, 16, 22))
        # Inner shadow slope into the 4:3 CRT viewport
        for dx, col in [(6, (28, 32, 40)), (5, (20, 23, 28)), (4, (14, 16, 20)),
                        (3, (9, 10, 13)), (2, (5, 6, 8)), (1, (2, 2, 3))]:
            draw.line([(rx1 - dx * S, 0), (rx1 - dx * S, SH)], fill=col, width=S)
        # Top & bottom hazard chevron caps on the rail
        draw_hazard_strip(draw, rx0 + 3 * S, 8 * S, rx0 + 13 * S, 46 * S, stripe_w=6)
        draw_hazard_strip(draw, rx0 + 3 * S, SH - 46 * S, rx0 + 13 * S, SH - 8 * S, stripe_w=6)
        # 3 armored hydraulic clamp brackets
        for cy in (200, 540, 880):
            cy_s = cy * S
            pts = [
                (rx0 - 3 * S, cy_s - 26 * S), (rx0 + 13 * S, cy_s - 20 * S),
                (rx0 + 13 * S, cy_s + 20 * S), (rx0 - 3 * S, cy_s + 26 * S),
            ]
            draw.polygon(pts, fill=(46, 52, 64), outline=(88, 98, 114))
            draw.rectangle([rx0 + 1 * S, cy_s - 10 * S, rx0 + 9 * S, cy_s + 10 * S],
                           fill=(26, 30, 38), outline=(66, 74, 88))
            draw.rectangle([rx0 + 3 * S, cy_s - 4 * S, rx0 + 7 * S, cy_s + 4 * S], fill=(245, 184, 46))
    else:
        rx0, rx1 = x0, x0 + rail_w
        draw.rectangle([rx0, 0, rx1, SH], fill=(24, 28, 34))
        draw.line([(rx1, 0), (rx1, SH)], fill=(10, 11, 14), width=2 * S)
        draw.line([(rx1 - 2 * S, 0), (rx1 - 2 * S, SH)], fill=(62, 70, 84), width=S)
        draw.rectangle([rx1 - 11 * S, 0, rx1 - 4 * S, SH], fill=(38, 44, 54))
        draw.line([(rx1 - 4 * S, 0), (rx1 - 4 * S, SH)], fill=(78, 88, 104), width=S)
        draw.rectangle([rx1 - 9 * S, 56 * S, rx1 - 7 * S, SH - 56 * S], fill=(12, 16, 22))
        for dx, col in [(6, (28, 32, 40)), (5, (20, 23, 28)), (4, (14, 16, 20)),
                        (3, (9, 10, 13)), (2, (5, 6, 8)), (1, (2, 2, 3))]:
            draw.line([(rx0 + dx * S, 0), (rx0 + dx * S, SH)], fill=col, width=S)
        draw_hazard_strip(draw, rx1 - 13 * S, 8 * S, rx1 - 3 * S, 46 * S, stripe_w=6)
        draw_hazard_strip(draw, rx1 - 13 * S, SH - 46 * S, rx1 - 3 * S, SH - 8 * S, stripe_w=6)
        for cy in (200, 540, 880):
            cy_s = cy * S
            pts = [
                (rx1 + 3 * S, cy_s - 26 * S), (rx1 - 13 * S, cy_s - 20 * S),
                (rx1 - 13 * S, cy_s + 20 * S), (rx1 + 3 * S, cy_s + 26 * S),
            ]
            draw.polygon(pts, fill=(46, 52, 64), outline=(88, 98, 114))
            draw.rectangle([rx1 - 9 * S, cy_s - 10 * S, rx1 - 1 * S, cy_s + 10 * S],
                           fill=(26, 30, 38), outline=(66, 74, 88))
            draw.rectangle([rx1 - 7 * S, cy_s - 4 * S, rx1 - 3 * S, cy_s + 4 * S], fill=(245, 184, 46))

    # 4. Outer chassis beveled trim & corner bolts
    rim_x = (x0 + 3 * S) if not is_right else (x1 - 4 * S)
    draw.line([(rim_x, 8 * S), (rim_x, SH - 8 * S)], fill=(54, 62, 74), width=S)
    bx = (x0 + 18 * S) if not is_right else (x1 - 18 * S)
    for by in (64, 527, 983):
        draw_hex_bolt(draw, bx, by * S, 3 * S)


def draw_wing_header(draw, x0, y0, x1, y1, title, subtitle, accent, jp_sub=None):
    sx0, sy0, sx1, sy1 = x0 * S, y0 * S, x1 * S, y1 * S
    poly = asym_bay_poly(sx0, sy0, sx1, sy1, 10 * S, 4 * S)
    draw.polygon(poly, fill=(28, 33, 42), outline=(74, 84, 100))

    # Top industrial hazard stripe bar
    draw_hazard_strip(draw, sx0 + 6 * S, sy0 + 2 * S, sx1 - 14 * S, sy0 + 7 * S, stripe_w=7, amber=accent)

    # Vertical accent block on left
    draw.rectangle([sx0 + 5 * S, sy0 + 12 * S, sx0 + 10 * S, sy1 - 7 * S], fill=accent)

    f_big = load_font(FONT_COND, 20 * S)
    f_sub = load_font(FONT_MONO, 9 * S)
    draw.text((sx0 + 16 * S, sy0 + 10 * S), title, font=f_big, fill=(242, 246, 252))

    if jp_sub and any(pathlib.Path(p).exists() for p in FONT_JP):
        f_jp = load_font(FONT_JP, 10 * S)
        draw.text((sx0 + 16 * S, sy0 + 33 * S), jp_sub, font=f_jp, fill=accent)
        # Compact ASCII tag to the right
        tw = draw.textlength(subtitle, font=f_sub)
        draw.text((sx1 - tw - 10 * S, sy0 + 34 * S), subtitle, font=f_sub, fill=(148, 162, 180))
    else:
        draw.text((sx0 + 16 * S, sy0 + 34 * S), subtitle, font=f_sub, fill=(154, 168, 186))


def draw_cockpit_bay(draw, x0, y0, x1, y1, title, accent, code):
    """Recessed armored mecha instrument bay with slanted nameplate & metallic corner brackets."""
    sx0, sy0, sx1, sy1 = x0 * S, y0 * S, x1 * S, y1 * S
    cb, cs = 9 * S, 4 * S

    # Outer drop shadow & armored housing
    draw.polygon(asym_bay_poly(sx0 - S, sy0 - S, sx1 + S, sy1 + S, cb + S, cs + S), fill=(8, 9, 12))
    draw.polygon(asym_bay_poly(sx0, sy0, sx1, sy1, cb, cs), fill=(11, 13, 18), outline=(56, 64, 78))

    # Brushed titanium header bar (24px tall)
    hh = 24 * S
    hdr_poly = [
        (sx0 + cs, sy0 + S),
        (sx1 - cb, sy0 + S),
        (sx1 - S,  sy0 + cb),
        (sx1 - S,  sy0 + hh),
        (sx0 + S,  sy0 + hh),
        (sx0 + S,  sy0 + cs),
    ]
    draw.polygon(hdr_poly, fill=(28, 33, 42))
    draw.line([(sx0 + S, sy0 + hh), (sx1 - S, sy0 + hh)], fill=(66, 76, 92), width=S)

    # Colored slanted status tab on top-left of header
    tab_poly = [
        (sx0 + cs,      sy0 + S),
        (sx0 + 32 * S,  sy0 + S),
        (sx0 + 25 * S,  sy0 + hh),
        (sx0 + S,       sy0 + hh),
        (sx0 + S,       sy0 + cs),
    ]
    draw.polygon(tab_poly, fill=accent)

    f_code = load_font(FONT_MONO, 10 * S)
    f_hdr  = load_font(FONT_COND, 14 * S)
    draw.text((sx0 + 6 * S, sy0 + 6 * S), code, font=f_code, fill=(12, 14, 18))
    draw.text((sx0 + 34 * S, sy0 + 4 * S), title, font=f_hdr, fill=(232, 238, 246))

    # Top-right micro-vents (3 slanted machined slits)
    for i in range(3):
        vx = sx1 - (28 - i * 6) * S
        draw.line([(vx, sy0 + 16 * S), (vx + 4 * S, sy0 + 8 * S)], fill=(78, 88, 104), width=2 * S)

    # Recessed glass instrument well subtle horizontal micro-lines
    body_y0 = sy0 + hh + 2 * S
    for gy in range(body_y0 + 8 * S, sy1 - 4 * S, 10 * S):
        draw.line([(sx0 + 5 * S, gy), (sx1 - 5 * S, gy)], fill=(15, 18, 24), width=1)

    # Subtle vertical center crosshair tick in well
    mid_x = (sx0 + sx1) // 2
    draw.line([(mid_x, body_y0 + 2 * S), (mid_x, body_y0 + 6 * S)], fill=(38, 46, 58), width=S)
    draw.line([(mid_x, sy1 - 7 * S), (mid_x, sy1 - 3 * S)], fill=(38, 46, 58), width=S)

    # Metallic corner brackets along bottom edge
    draw.line([(sx0 + cb, sy1 - S), (sx0 + cb + 18 * S, sy1 - S)], fill=accent, width=2 * S)
    draw.line([(sx1 - cs - 14 * S, sy1 - S), (sx1 - cs, sy1 - S)], fill=(84, 96, 114), width=S)


def draw_serial_plate(draw, x0, y0, x1, y1):
    """Engraved gunmetal serial & status plate at bottom of left wing."""
    sx0, sy0, sx1, sy1 = x0 * S, y0 * S, x1 * S, y1 * S
    draw.polygon(asym_bay_poly(sx0, sy0, sx1, sy1, 8 * S, 4 * S), fill=(24, 28, 36), outline=(64, 74, 88))
    draw.rectangle([sx0 + 6 * S, sy0 + 6 * S, sx1 - 12 * S, sy0 + 10 * S], fill=(245, 184, 46))

    f_st1 = load_font(FONT_COND, 13 * S)
    f_st2 = load_font(FONT_MONO, 9 * S)
    draw.text((sx0 + 10 * S, sy0 + 16 * S), "BUSTERGEAR // RECOMP", font=f_st1, fill=(224, 232, 242))
    draw.text((sx0 + 10 * S, sy0 + 35 * S), "TECHNOSOFT  T-1809G", font=f_st2, fill=(146, 162, 182))
    draw.text((sx0 + 10 * S, sy0 + 50 * S), "SATURN + ARCADE 60HZ", font=f_st2, fill=(108, 124, 146))

    # 5 angled power-bus LED bars on bottom-right
    for i in range(5):
        bx = sx1 - (14 + i * 8) * S
        col = (245, 184, 46) if i < 2 else ((68, 168, 255) if i < 4 else (42, 48, 58))
        draw.rectangle([bx, sy0 + 18 * S, bx + 4 * S, sy0 + 28 * S], fill=col)

    draw_hex_bolt(draw, sx1 - 12 * S, sy1 - 12 * S, 2.5 * S)


def main():
    repo = pathlib.Path(__file__).resolve().parents[2]
    out_dir = repo / "recomp" / "assets" / "bezel"
    out_dir.mkdir(parents=True, exist_ok=True)

    img = Image.new("RGB", (SW, SH), (0, 0, 0))
    draw = ImageDraw.Draw(img)

    # Left & Right armored cockpit bulkheads
    draw_wing_bulkhead(img, draw, 0, WIN_X0 * S, is_right=False)
    draw_wing_bulkhead(img, draw, (WIN_X1 + 1) * S, SW, is_right=True)
    # Pure black 4:3 screen cutout
    draw.rectangle([WIN_X0 * S, WIN_Y0 * S, (WIN_X1 + 1) * S - 1, (WIN_Y1 + 1) * S - 1], fill=(0, 0, 0))

    # Top wing nameplates
    draw_wing_header(draw, 10, 10, 218, 60, "BUSTER GEAR", "BG-OS", (245, 184, 46), jp_sub="ハイパーデュエル")
    draw_wing_header(draw, 1702, 10, 1910, 60, "TACTICAL CORE", "SATURN // 60HZ", (68, 168, 255))

    # 10 cockpit instrument bays
    for _, x0, y0, x1, y1, title, acc, code in LEFT_PANELS:
        draw_cockpit_bay(draw, x0, y0, x1, y1, title, acc, code)
    for _, x0, y0, x1, y1, title, acc, code in RIGHT_PANELS:
        draw_cockpit_bay(draw, x0, y0, x1, y1, title, acc, code)

    # Left bottom serial plate
    draw_serial_plate(draw, 10, 988, 218, 1068)

    final = img.resize((W, H), Image.Resampling.LANCZOS)
    jpg_path = out_dir / "bustergear_16x9.jpg"
    final.save(jpg_path, "JPEG", quality=95, subsampling=0)
    print(f"Wrote {jpg_path} ({jpg_path.stat().st_size} bytes)")

    ini_lines = [
        "# Armored Mecha Cockpit 16:9 bezel layout for bustergear_16x9.jpg (1920x1080).",
        "# All coordinates are pixels of the image itself; the host scales them with the image.",
        "image=bustergear_16x9.jpg",
        "",
        "# Pure 4:3 screen opening (x0,y0,x1,y1, inclusive): 1440x1080 centred in 1920x1080.",
        f"window={WIN_X0},{WIN_Y0},{WIN_X1},{WIN_Y1}",
        "",
        "# Cockpit instrument content areas (x0,y0,x1,y1 below the 24px titanium header bar).",
    ]
    for key, x0, y0, x1, y1, title, _, _ in LEFT_PANELS + RIGHT_PANELS:
        ini_lines.append(f"{key}={x0 + 5},{y0 + 27},{x1 - 5},{y1 - 5}")
    ini_path = out_dir / "bustergear_16x9.ini"
    ini_path.write_text("\n".join(ini_lines) + "\n")
    print(f"Wrote {ini_path}")


if __name__ == "__main__":
    main()
