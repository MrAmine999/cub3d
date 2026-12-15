"""Create a documentation illustration from map.cub and its XPM textures.

This is an independent static visualization, not a screenshot of the C executable.
Requires Python 3 and Pillow. Run from any directory.
"""
from pathlib import Path
import math
import re
from PIL import Image, ImageDraw, ImageFont, ImageColor

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "docs" / "images" / "project-overview.png"


def font(size, bold=False):
    candidates = [
        Path("C:/Windows/Fonts/seguisb.ttf" if bold else "C:/Windows/Fonts/segoeui.ttf"),
        Path("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf" if bold
             else "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"),
        Path("/System/Library/Fonts/Supplemental/Arial.ttf"),
    ]
    for candidate in candidates:
        if candidate.exists():
            return ImageFont.truetype(str(candidate), size)
    return ImageFont.load_default(size=size)


def read_xpm(path):
    # The project's wall XPMs use X11 grayNN names, which Pillow's XPM
    # loader does not handle consistently. Decode their palette directly.
    strings = re.findall(r'^"(.*)"', path.read_text().replace("\r", ""), re.M)
    width, height, count, cpp = map(int, strings[0].split()[:4])
    palette = {}
    for line in strings[1:count + 1]:
        key = line[:cpp]
        color = re.search(r"\bc\s+(.+)", line[cpp:]).group(1).strip()
        if re.fullmatch(r"gr[ae]y\d+", color, re.I):
            level = round(int(re.search(r"\d+", color).group()) * 255 / 100)
            rgb = (level, level, level)
        else:
            rgb = ImageColor.getrgb(color)
        palette[key] = rgb
    image = Image.new("RGB", (width, height))
    pixels = [palette[row[x:x + cpp]] for row in strings[count + 1:count + 1 + height]
              for x in range(0, width * cpp, cpp)]
    assert len(pixels) == width * height
    image.putdata(pixels)
    return image


def load_world():
    lines = (ROOT / "map.cub").read_text().splitlines()
    start = next(i for i, line in enumerate(lines)
                 if re.fullmatch(r"[ 01NSEW]+", line) and "1" in line)
    rows = lines[start:]
    width = max(map(len, rows))
    grid = [line.ljust(width) for line in rows]
    player = [(x + .5, y + .5, char)
              for y, row in enumerate(grid)
              for x, char in enumerate(row) if char in "NSEW"]
    assert len(player) == 1
    textures = {}
    colors = {}
    for line in lines[:start]:
        fields = line.split()
        if fields and fields[0] in ("NO", "SO", "WE", "EA"):
            textures[fields[0]] = read_xpm(ROOT / fields[1])
        if fields and fields[0] in ("F", "C"):
            colors[fields[0]] = tuple(map(int, fields[1].split(",")))
    return grid, player[0], textures, colors


GRID, (PX, PY, FACING), TEXTURES, COLORS = load_world()
ANGLE = {"E": 0, "S": math.pi / 2, "W": math.pi, "N": 3 * math.pi / 2}[FACING]
FOV = math.radians(60)


def hit(angle):
    dx, dy = math.cos(angle), math.sin(angle)
    mx, my = int(PX), int(PY)
    delta_x = abs(1 / dx) if abs(dx) > 1e-10 else 1e30
    delta_y = abs(1 / dy) if abs(dy) > 1e-10 else 1e30
    sx, sy = (-1 if dx < 0 else 1), (-1 if dy < 0 else 1)
    dist_x = (PX - mx if dx < 0 else mx + 1 - PX) * delta_x
    dist_y = (PY - my if dy < 0 else my + 1 - PY) * delta_y
    for _ in range(500):
        if dist_x < dist_y:
            distance, side = dist_x, "x"
            dist_x += delta_x
            mx += sx
        else:
            distance, side = dist_y, "y"
            dist_y += delta_y
            my += sy
        if not (0 <= my < len(GRID) and 0 <= mx < len(GRID[0])):
            raise ValueError("Ray left the enclosed map")
        if GRID[my][mx] == "1":
            x, y = PX + dx * distance, PY + dy * distance
            direction = ("WE" if dx < 0 else "EA") if side == "x" else ("NO" if dy < 0 else "SO")
            fraction = (y if side == "x" else x) % 1
            return distance, x, y, direction, fraction
    raise ValueError("Ray did not meet a wall")


def perspective(width=712, height=401):
    image = Image.new("RGB", (width, height), COLORS["C"])
    draw = ImageDraw.Draw(image)
    draw.rectangle((0, height // 2, width, height), fill=COLORS["F"])
    plane = width / 2 / math.tan(FOV / 2)
    for column in range(width):
        angle = ANGLE - FOV / 2 + FOV * column / width
        distance, _, _, direction, fraction = hit(angle)
        wall_height = plane / max(1e-5, distance * math.cos(angle - ANGLE))
        top = height / 2 - wall_height / 2
        bottom = height / 2 + wall_height / 2
        texture = TEXTURES[direction]
        tx = min(texture.width - 1, int(fraction * texture.width))
        for y in range(max(0, math.ceil(top)), min(height, math.ceil(bottom))):
            ty = max(0, min(texture.height - 1, int((y - top) / wall_height * texture.height)))
            image.putpixel((column, y), texture.getpixel((tx, ty)))
    return image


def main():
    image = Image.new("RGB", (1280, 820), "#0b1220")
    draw = ImageDraw.Draw(image)
    draw.rounded_rectangle((1, 1, 1278, 818), 22, outline="#26364d", width=2)
    draw.text((42, 29), "1337 / 42 NETWORK  ·  C + MINILIBX", font=font(16, True), fill="#66e4bd")
    draw.text((38, 55), "cub3D", font=font(80, True), fill="#f2f6ff")
    draw.text((43, 155), "From a 2D grid to a first-person world.", font=font(27), fill="#bbc9dd")
    draw.text((43, 205), "Built together by Mr. Amin and Hamza Dazia", font=font(18), fill="#8297b4")
    draw.rounded_rectangle((30, 258, 495, 742), 14, fill="#101c2e", outline="#273b54")
    draw.rounded_rectangle((511, 258, 1250, 742), 14, fill="#101c2e", outline="#273b54")
    draw.text((48, 274), "01 / THE MAP", font=font(16, True), fill="#66e4bd")
    draw.text((531, 274), "02 / THE PROJECTION", font=font(16, True), fill="#66e4bd")
    scale = min(427 / len(GRID[0]), 389 / len(GRID))
    left, top = 48, 320
    for y, row in enumerate(GRID):
        for x, char in enumerate(row):
            if char != " ":
                color = "#354b66" if char == "1" else "#17283e"
                draw.rectangle((left + x * scale, top + y * scale,
                                left + (x + 1) * scale - .7, top + (y + 1) * scale - .7), fill=color)
    for i in range(17):
        angle = ANGLE - FOV / 2 + FOV * i / 16
        _, hx, hy, _, _ = hit(angle)
        draw.line((left + PX * scale, top + PY * scale,
                   left + hx * scale, top + hy * scale), fill="#efb55d", width=1)
    cx, cy = left + PX * scale, top + PY * scale
    draw.ellipse((cx - 4, cy - 4, cx + 4, cy + 4), fill="#66e4bd")
    image.paste(perspective(), (525, 321))
    draw.text((48, 716), "map.cub · walls / floor / player", font=font(14), fill="#98adc8")
    draw.text((42, 768), "DOCUMENTATION ILLUSTRATION", font=font(14, True), fill="#66e4bd")
    draw.text((310, 765), "Generated from this repository's map and textures; not a gameplay capture.",
              font=font(16), fill="#98adc8")
    OUT.parent.mkdir(parents=True, exist_ok=True)
    image.save(OUT, optimize=True)
    print(f"Created {OUT.relative_to(ROOT)} ({image.width} x {image.height})")


if __name__ == "__main__":
    main()
