"""Export native effect glyphs + imagegen additions with measured native metrics.

No system font is involved. Existing letter faces come from ef.png; missing
letter faces and numbers come from the archived imagegen sheets. All share
the native 20px cap height and 6px face-to-face tracking, including numbers.
"""
from pathlib import Path
import json
import numpy as np
from PIL import Image, ImageFilter

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'content/combat-text-v1-20261220'
OUT = ROOT / 'output/combat-text-20261220'
CAP = 20


def groups(values):
    return [g for g in np.split(values, np.where(np.diff(values) > 1)[0] + 1) if len(g)]


def faces(image):
    a = np.array(image.convert('RGBA'))
    return (a[:, :, 0] > 230) & (a[:, :, 1] > 215) & (a[:, :, 2] > 180) & (a[:, :, 3] > 200)


def letters(image, word):
    m = faces(image)
    xs = groups(np.where(m.any(0))[0])
    assert len(xs) == len(word), (word, len(xs))
    result = {}
    for char, x in zip(word, xs):
        mask = Image.fromarray(m[:, x[0]:x[-1]+1].astype('uint8') * 255)
        mask = mask.crop(mask.getbbox())
        if char not in result:
            result[char] = mask
    return result


def paint(mask, palette):
    # Fixed strokes at the original atlas's export density, never a runtime font.
    mask = mask.resize((mask.width, CAP), Image.Resampling.NEAREST)
    ink = Image.new('L', (mask.width + 12, CAP + 12))
    ink.paste(mask, (6, 5))
    rim = ink.filter(ImageFilter.MaxFilter(9))
    inside = ink.filter(ImageFilter.MaxFilter(5))
    art = Image.new('RGBA', ink.size)
    shadow = Image.new('L', ink.size)
    shadow.paste(rim, (0, 2))
    art.paste(palette[0], (0, 0, *ink.size), shadow)
    art.paste(palette[1], (0, 0, *ink.size), rim)
    art.paste(palette[2], (0, 0, *ink.size), inside)
    art.paste((255, 250, 226, 255), (0, 0, *ink.size), ink)
    return art


def main():
    WORK.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    native = Image.open(ROOT / 'Resources/res/ef.png').convert('RGBA')
    glyphs = {}
    for word, box in [('CRITICAL!!', (0, 376, 179, 408)),
                      ('GUARD', (0, 410, 110, 443)),
                      ('PIERCE', (111, 410, 224, 443)),
                      ('EXTRA', (225, 410, 331, 443))]:
        for char, mask in letters(native.crop(box), word).items():
            if char not in glyphs:
                glyphs[char] = mask
    source = Image.open(WORK / 'source-words-v2.png').convert('RGBA')
    row_groups = groups(np.where(faces(source).any(1))[0])
    words = ['HPUP', 'STRUP', 'DEFUP', 'SPDUP', 'PLAYERTURN', 'ENEMYTURN', 'HEAL', 'SHIELD']
    assert len(row_groups) == len(words)
    missing = {}
    for row, word in zip(row_groups, words):
        for char, mask in letters(source.crop((0, int(row[0]), source.width, int(row[-1])+1)), word).items():
            if char not in glyphs and char not in missing:
                # Match the native alphabet's advance widths, not model-generated tracking.
                width = {'H':16, 'F':14, 'N':16, 'Y':16, 'M':20}.get(char, 16)
                missing[char] = mask.resize((width, CAP), Image.Resampling.NEAREST)
    glyphs.update(missing)
    digits = Image.open(WORK / 'source-numbers.png').convert('RGBA')
    for char, mask in letters(digits, '0123456789+-').items():
        width = 8 if char == '1' else 12 if char in '+-' else 14
        height = 4 if char == '-' else 14 if char == '+' else CAP
        face = mask.resize((width, height), Image.Resampling.NEAREST)
        tile = Image.new('L', (width, CAP))
        tile.paste(face, (0, (CAP-height)//2 if char in '+-' else 0))
        glyphs[char] = tile
    palettes = [((95,28,27,255),(163,49,38,255),(236,114,73,255)),
                ((28,67,82,255),(34,111,146,255),(95,189,222,255)),
                ((30,73,40,255),(56,130,65,255),(116,196,102,255)),
                ((75,38,87,255),(124,57,151,255),(192,118,218,255))]
    chars = ''.join(sorted(glyphs))
    atlas = Image.new('RGBA', (1024, len(palettes)*40))
    records = []
    cursor = 0
    for char in chars:
        mask = glyphs[char]
        # Native glyph height may differ by a pixel; the common baseline is fixed.
        mask = mask.resize((mask.width, CAP), Image.Resampling.NEAREST)
        for color, palette in enumerate(palettes):
            atlas.alpha_composite(paint(mask, palette), (cursor, color*40))
        records.append(dict(char=char, x=cursor, y=0, w=mask.width+12, h=32, advance=mask.width+6))
        cursor += mask.width+14
    assert cursor <= atlas.width
    target = WORK / 'combat-text-native.png'
    atlas.save(target)
    meta = dict(cap_height=CAP, face_tracking=6, word_space=12, baseline=25, chars=records,
                native_letters=sorted(set(glyphs)-set(missing)-set('0123456789+-')), added_letters=sorted(missing))
    (WORK/'metrics.json').write_text(json.dumps(meta, indent=2), encoding='utf-8')
    header = ['#pragma once', '// Exported by tools/ui/build_combat_text.py; native atlas metrics.',
              'namespace CombatTextArt {', 'struct Glyph {char value; int x,w,advance;};',
              'static const Glyph Glyphs[] = {']
    header += ["{'%s',%d,%d,%d}," % (r['char'],r['x'],r['w'],r['advance']) for r in records]
    header += ['};', 'constexpr int Height=32, ColorStride=40, Space=12;', '}']
    (ROOT/'Classes/Data/CombatTextArt.h').write_text('\n'.join(header)+'\n', encoding='utf-8')
    def word(text, color=0):
        width = sum(12 if c==' ' else next(r['advance'] for r in records if r['char']==c) for c in text)+8
        im = Image.new('RGBA', (width, 32)); x=0
        for c in text:
            if c==' ': x+=12; continue
            r=next(r for r in records if r['char']==c)
            im.alpha_composite(atlas.crop((r['x'],color*40,r['x']+r['w'],color*40+32)), (x,0));x+=r['advance']
        return im
    samples=[('HP UP +122',2),('STR UP +37',0),('DEF UP +64',1),('PLAYER TURN',1),('ENEMY TURN',0)]
    review=Image.new('RGBA',(640,310),(21,28,40,255))
    ref=native.crop((0,376,179,408));review.alpha_composite(ref,(20,14))
    for n,(text,color) in enumerate(samples):review.alpha_composite(word(text,color),(20,66+n*46))
    review.save(OUT/'native-comparison.png')
    for text,color in samples:word(text,color).save(OUT/(text.split(' +')[0].lower().replace(' ','-')+'.png'))
    (OUT/'index.html').write_text('''<!doctype html><meta charset="utf-8"><title>Castle Survivor combat text</title>
<style>body{margin:32px;background:#151c28;color:#eee;font:16px system-ui}img{image-rendering:pixelated}button{padding:12px;margin:6px;background:#29435a;color:white;border:1px solid #587389;border-radius:6px;cursor:pointer}.arena{position:relative;width:640px;height:130px;overflow:hidden;background:#101722;border:1px solid #394856}.turn{position:absolute;top:44px;left:50%;transform:translateX(-50%)}.sweep{animation:sweep .5s linear both}@keyframes sweep{0%{translate:640px;opacity:0}9%{opacity:1}24%,72%{translate:0;opacity:1}100%{translate:-640px;opacity:0}}</style>
<h2>전투 문구 · 원본 글자 골격 / 자간 / 장평</h2><p>맨 위는 기존 CRITICAL, 아래는 실제 런타임 글자 시트로 조합한 예시입니다.</p>
<img src="native-comparison.png" width="640"><p>턴 알림: 진입 0.12초 · 유지 0.24초 · 퇴장 0.14초 = 총 0.5초</p>
<button onclick="play('player')">PLAYER TURN</button><button onclick="play('enemy')">ENEMY TURN</button>
<div class="arena"><img id="turn" class="turn" hidden></div>
<script>function play(side){let im=document.getElementById('turn');im.hidden=false;im.classList.remove('sweep');im.src=side+'-turn.png';im.height=Math.round(32*1.15);im.removeAttribute('width');void im.offsetWidth;im.classList.add('sweep')}</script>''',encoding='utf-8')
    print(json.dumps(dict(glyphs=len(records),atlas=str(target),native=meta['native_letters'],added=meta['added_letters'])))


if __name__ == '__main__':
    main()
