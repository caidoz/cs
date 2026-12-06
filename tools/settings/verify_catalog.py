"""Validate locale completeness and the shipped pixel fonts' glyph coverage."""
from pathlib import Path
import hashlib,json
from fontTools.ttLib import TTFont
root=Path(__file__).resolve().parents[2]
path=root/'content/locales/ui.tsv'
rows=[line.split('\t') for line in path.read_text(encoding='utf-8').splitlines() if line and not line.startswith('#')]
assert len(rows)>=58 and all(len(r)==12 and all(r) for r in rows)
assert len({r[0] for r in rows})==len(rows)
fonts=[root/'Resources/fonts'/n for n in ('neodgm.ttf','unifont-16.0.01.otf')]
glyphs=set().union(*(set(TTFont(p).getBestCmap()) for p in fonts))
names=['한국어','English','日本語','简体中文','繁體中文','Español','Português','Français','Deutsch','ภาษาไทย','Bahasa Indonesia','Tiếng Việt']
characters=set(''.join(''.join(r) for r in rows)+''.join(names))
missing=characters-set(map(chr,glyphs));assert not missing,repr(missing)
out=root/'output/qa-settings-20261206';out.mkdir(parents=True,exist_ok=True)
result=dict(passed=True,entries=len(rows),locales=12,unique_characters=len(characters),missing_glyphs=[],catalog_sha256=hashlib.sha256(path.read_bytes()).hexdigest(),font_sha256={p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in fonts},scope='Settings/common navigation/local reminders; uncatalogued text keeps its original language. Native-language editorial review remains outstanding.')
(out/'catalog.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(result,ensure_ascii=True))
