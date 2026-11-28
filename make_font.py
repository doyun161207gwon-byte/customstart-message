from PIL import Image, ImageFont, ImageDraw
import math
import os

FONT_PATH = "resources/neodgm.ttf"
OUT_FNT = "resources/neodgm.fnt"
OUT_PNG = "resources/neodgm.png"

FONT_SIZE = 16
CELL = 24
PAD = 2
ATLAS_W = 4096
ATLAS_H = 2048
COLS = ATLAS_W // CELL

font = ImageFont.truetype(FONT_PATH, FONT_SIZE)
ascent, descent = font.getmetrics()

chars = list(range(32, 127)) + list(range(0xAC00, 0xD7A4))
rows = math.ceil(len(chars) / COLS)

img = Image.new("RGBA", (ATLAS_W, ATLAS_H), (255, 255, 255, 0))
draw = ImageDraw.Draw(img)

lines = []
for i, cid in enumerate(chars):
    ch = chr(cid)
    cell_x = (i % COLS) * CELL
    cell_y = (i // COLS) * CELL

    bbox = font.getbbox(ch, anchor="ls")
    left, top, right, bottom = bbox
    w = right - left
    h = bottom - top

    draw.text(
        (cell_x + PAD - left, cell_y + PAD - top),
        ch,
        font=font,
        fill=(255, 255, 255, 255),
        anchor="ls"
    )

    x = cell_x + PAD
    y = cell_y + PAD
    xoffset = left
    yoffset = ascent + top
    xadvance = round(font.getlength(ch))

    lines.append(
        f"char id={cid} x={x} y={y} width={w} height={h} "
        f"xoffset={xoffset} yoffset={yoffset} "
        f"xadvance={xadvance} page=0 chnl=15"
    )

img.save(OUT_PNG)

with open(OUT_FNT, "w", encoding="utf-8") as f:
    f.write(
        f'info face="NeoDGM" size={FONT_SIZE} bold=0 italic=0 '
        f'charset="" unicode=1 stretchH=100 smooth=1 aa=1 '
        f'padding=0,0,0,0 spacing=0,0\n'
    )
    f.write(
        f'common lineHeight={ascent + descent} base={ascent} '
        f'scaleW={ATLAS_W} scaleH={ATLAS_H} pages=1 packed=0\n'
    )
    f.write('page id=0 file="neodgm.png"\n')
    f.write(f'chars count={len(chars)}\n')
    for line in lines:
        f.write(line + "\n")
    f.write("kernings count=0\n")

print("새 BMFont 생성 완료!")
print("글리프 수:", len(chars))
print("아틀라스 크기:", ATLAS_W, "x", ATLAS_H)
