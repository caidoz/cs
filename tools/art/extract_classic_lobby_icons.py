"""Cut the four classic bottom-menu icons out of their blue tiles.

The tile paint behind an icon made a rectangle that the icon outline pass framed.
Only tile-coloured pixels connected to the cut edge are removed; the art is not repainted.
Slots: 0 shop, 1 equipment, 2 unused (adventure has its own art), 3 companions, 4 castle.
"""
from collections import deque
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'asset_library/work/lobby-nav-classic-20261201'
OUT.mkdir(parents=True, exist_ok=True)
source = Image.open(ROOT / 'asset_library/reference/Resources/res/bottomMenu.png').convert('RGBA')
# slot: (tile column, x, y, width, height) inside the 128px tile
CUTS = {0: (2, 16, 16, 96, 96), 1: (0, 16, 16, 96, 96), 3: (1, 12, 16, 104, 96), 4: (3, 12, 16, 104, 96)}

atlas = Image.new('RGBA', (640, 128))
for slot, (column, left, top, width, height) in CUTS.items():
    tile = source.crop((column * 128, 0, column * 128 + 128, 128))
    icon = tile.crop((left, top, left + width, top + height))
    pixels = icon.load()
    # Tile paint changes from top to bottom only; sample it beside the cut.
    paint = [tile.getpixel((9, top + y)) for y in range(height)]

    def backdrop(x, y):
        r, g, b, a = pixels[x, y]
        if a == 0:
            return True
        near = sum(abs(c - d) for c, d in zip((r, g, b), paint[y])) < 40
        shade = b > r + 30 and b > g + 22 and b < 165 and r < 100
        return near or shade

    queue = deque((x, y) for y in range(height) for x in range(width)
                  if (x in (0, width - 1) or y in (0, height - 1)) and backdrop(x, y))
    seen = set(queue)
    while queue:
        x, y = queue.popleft()
        pixels[x, y] = pixels[x, y][:3] + (0,)
        for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if 0 <= nx < width and 0 <= ny < height and (nx, ny) not in seen and backdrop(nx, ny):
                seen.add((nx, ny))
                queue.append((nx, ny))
    # Drop specks left from the tile bevel.
    visited = set()
    for y in range(height):
        for x in range(width):
            if (x, y) in visited or not pixels[x, y][3]:
                continue
            part, queue = [], deque([(x, y)])
            visited.add((x, y))
            while queue:
                cx, cy = queue.popleft()
                part.append((cx, cy))
                for nx, ny in ((cx - 1, cy), (cx + 1, cy), (cx, cy - 1), (cx, cy + 1)):
                    if 0 <= nx < width and 0 <= ny < height and (nx, ny) not in visited and pixels[nx, ny][3]:
                        visited.add((nx, ny))
                        queue.append((nx, ny))
            if len(part) < 40:
                for cx, cy in part:
                    pixels[cx, cy] = pixels[cx, cy][:3] + (0,)
    atlas.alpha_composite(icon, (slot * 128 + (128 - width) // 2, (128 - height) // 2))
    box = icon.getchannel('A').getbbox()
    print(slot, 'bounds in slot', tuple(v + o for v, o in zip(box, ((128 - width) // 2, (128 - height) // 2) * 2)))

atlas.save(OUT / 'lobby-nav-classic.png')
preview = Image.new('RGBA', (640, 256), (255, 0, 200, 255))
preview.paste((58, 71, 117, 255), (0, 128, 640, 256))
preview.alpha_composite(atlas, (0, 0))
preview.alpha_composite(atlas, (0, 128))
preview.resize((1280, 512), Image.NEAREST).save(OUT / 'preview.png')
