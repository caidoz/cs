"""Audit actual C++-accepted codepoints against each shipped font selected by the renderer."""
from pathlib import Path
import hashlib
import json
import subprocess
from fontTools.ttLib import TTFont

root=Path(__file__).resolve().parents[2]
raw=subprocess.check_output([str(root/'output/nickname/policy.exe'),'--glyphs'],text=True)
points=[int(s) for s in raw.splitlines()]
fonts={name:TTFont(root/'Resources/fonts'/name).getBestCmap() for name in ['neodgm.ttf','unifont-16.0.01.otf']}
missing=[]
for point in points:
    selected='neodgm.ttf' if point<128 or 0xAC00<=point<=0xD7A3 or 0x3130<=point<=0x318F else 'unifont-16.0.01.otf'
    if point not in fonts[selected]:missing.append((hex(point),selected))
assert not missing,missing
assert all(c not in points for c in [0x1F600,0x200B,0x202E,0xFE0F,0x7C,0x3C,0x40,0x20])
assert all(ord(c) in points for c in '_.-')
report=dict(accepted_codepoints=len(points),missing_glyphs=missing,emoji_not_accepted=True,
            font_sha256={name:hashlib.sha256((root/'Resources/fonts'/name).read_bytes()).hexdigest() for name in fonts},
            scope='Cmap coverage and parser agreement, not universal Unicode/shaping or device IME certification')
out=root/'output/nickname/glyph-policy.json';out.write_text(json.dumps(report,indent=2))
print(f'PASS {len(points)} accepted codepoints covered by the selected shipped fonts; emoji/control/markup excluded')
