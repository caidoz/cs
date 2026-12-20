"""Capture the active 120 designs without changing their runtime geometry."""
from pathlib import Path
import json, hashlib, shutil
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/equipment/approved-flat-body-20261220'
def main():
    WORK.mkdir(parents=True,exist_ok=True)
    entries=json.loads((ROOT/'output/square-gear/catalog.json').read_text())['entries']
    catalog=json.loads((ROOT/'content/runtime-assets.json').read_text())
    assets={e['target']:e for e in catalog['assets']}
    records=[]
    for e in entries:
        e=dict(e)
        for kind,target in [('grid',f'res/grid_items-grid{e["grid"]}.png'),('icon',f'res/items-item{e["item"]}.png')]:
            a=assets.get(target)
            source=ROOT/a.get('original_source',a['source']) if a else ROOT/f'asset_library/reference/Resources/res/items/item{e["item"]}.png'
            dest=WORK/'before'/f'{kind}{e[kind if kind=="grid" else "item"]}.png'
            dest.parent.mkdir(exist_ok=True)
            if not dest.exists(): Image.open(source).convert('RGBA').save(dest)
            e[kind+'_target']=target
            e[kind+'_before']=dest.relative_to(ROOT).as_posix()
        e['icon_target']=f'res/i{e["item"]//64}.png'
        records.append(e)
    for group in ['helm','armor','gloves','pants','boots']:
        sheet=Image.new('RGBA',(2048,768))
        for e in [r for r in records if r['group']==group]:
            im=Image.open(ROOT/e['grid_before']).convert('RGBA');im=im.crop(im.getbbox())
            scale=210/max(im.size);im=im.resize((round(im.width*scale),round(im.height*scale)),Image.Resampling.NEAREST)
            x,y=e['cell']%8*256,e['cell']//8*256
            sheet.alpha_composite(im,(x+(256-im.width)//2,y+(256-im.height)//2))
        sheet.save(WORK/f'reference-{group}.png')
    (WORK/'catalog.json').write_text(json.dumps({'entries':records},indent=2))
    before=WORK/'before/runtime-assets.json'
    if not before.exists():shutil.copy2(ROOT/'content/runtime-assets.json',before)
    print(WORK)
if __name__=='__main__':main()
