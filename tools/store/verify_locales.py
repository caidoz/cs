"""Scope new safety copy and current SKU names; preserve unrelated locale audits."""
from pathlib import Path
import json,re,sys
from fontTools.ttLib import TTFont
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root/'tools/settings'))
from authored_store_review import rows as authored
values={r[0]:r[1:] for r in (line.split('\t') for line in (root/'content/locales/game.tsv').read_text(encoding='utf-8').splitlines() if line and not line.startswith('#'))}
format=re.compile(r'%[-+ #0]*(?:\d+)?(?:\.(?:\d+))?(?:ll|l)?[diusf]')
glyphs=set().union(*(set(TTFont(root/'Resources/fonts'/font).getBestCmap()) for font in ['neodgm.ttf','unifont-16.0.01.otf']))
for source in authored():
 row=values[source];assert len(row)==12 and all(row)
 for text in row:
  assert format.findall(source)==format.findall(text),(source,text)
  assert all(ord(c) in glyphs or ord(c)<32 for c in text),(source,'glyph missing')
# All localized quantity titles must match the actual server amount.
import csv
with (root/'docs/store/play_products_20261206.csv').open(encoding='utf-8',newline='') as stream:
 products=[r for r in csv.DictReader(stream) if r['status']=='active' and re.fullmatch(r'coin_0[1-6]',r['product_id'])]
for product in products:
 expected=str(int(product['server_grant'].split()[1]))
 for text in values[product['title_ko']]:assert ''.join(re.findall(r'\d',text))==expected,(product['product_id'],text)
report=dict(status='passed',new_safety_strings=len(authored()),quantity_titles=len(products),locales=12,format_and_glyphs=True,scope='New review UI and current six currency SKUs only. Existing full-game locale audit is separate.')
(root/'output/store-review/locales.json').write_text(json.dumps(report,indent=2),encoding='utf-8');print(report)
