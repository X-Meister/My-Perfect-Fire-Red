"""Playtest note 54: turn Jesus's tutor_menu.png mockup (240x160 RGBA, 5 colors) into
graphics/mpfr_tutor_menu/tiles.png (unique 8x8 tiles, 16-color palette) and tilemap.bin.
Usage: python3 tools/mpfr_tutor_menu/make_gfx.py <mockup.png>"""
import struct, sys
from PIL import Image

src = Image.open(sys.argv[1]).convert('RGBA')
assert src.size == (240, 160)
px = src.load()
# Jesus (Dec 21): the type-icon slot is 32 px, not 16: extend the gray slot over the white row body
for y in range(40, 136):
    for x in range(32, 48):
        if px[x, y][:3] == (255, 255, 255):
            px[x, y] = (164, 164, 172, 255)
# palette index 0 = backdrop (black); the mockup's transparent pixels map to it
PAL = [(0, 0, 0), (63, 63, 116), (91, 110, 225), (112, 96, 192), (164, 164, 172), (255, 255, 255)]
def idx(c):
    if c[3] == 0:
        return 0
    rgb = c[:3]
    for i, p in enumerate(PAL):
        if i and p == rgb:
            return i
    raise SystemExit('unexpected color %r' % (c,))
tiles, order = {}, []
tilemap = [0] * (32 * 32)  # BG screen is 32x32 tiles
for ty in range(20):
    for tx in range(30):
        t = tuple(idx(px[tx * 8 + i, ty * 8 + j]) for j in range(8) for i in range(8))
        if t not in tiles:
            tiles[t] = len(order); order.append(t)
        tilemap[ty * 32 + tx] = tiles[t]
W = 16
rows = (len(order) + W - 1) // W
out = Image.new('P', (W * 8, rows * 8), 0)
flat = []
for p in PAL: flat += p
flat += [0, 0, 0] * (16 - len(PAL))
out.putpalette(flat)
op = out.load()
for n, t in enumerate(order):
    bx, by = (n % W) * 8, (n // W) * 8
    for j in range(8):
        for i in range(8):
            op[bx + i, by + j] = t[j * 8 + i]
out.save('graphics/mpfr_tutor_menu/tiles.png')
open('graphics/mpfr_tutor_menu/tilemap.bin', 'wb').write(b''.join(struct.pack('<H', t) for t in tilemap))
print('tiles', len(order))
