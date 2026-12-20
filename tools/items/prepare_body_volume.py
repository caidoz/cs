"""Archive active body gear and prepare material-only imagegen references."""
from pathlib import Path
import json,hashlib,shutil
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/equipment/body-volume-v2-20261220'
GROUPS=['helm','armor','gloves','pants','boots']
def main():
    WORK.mkdir(parents=True,exist_ok=True);before=WORK/'before';before.mkdir(exist_ok=True)
    if not (before/'runtime-assets.json').exists():shutil.copy2(ROOT/'content/runtime-assets.json',before/'runtime-assets.json')
    catalog=json.loads((before/'runtime-assets.json').read_text());assets={e['target']:e for e in catalog['assets']}
    records=json.loads((ROOT/'content/equipment/approved-flat-body-20261220/catalog.json').read_text())['entries']
    for e in records:
        p=before/f'grid{e["grid"]}.png'
        if not p.exists():Image.open(ROOT/'Resources'/e['grid_target']).convert('RGBA').save(p)
    for aid in [3,4,5,9]:
        p=before/f'i{aid}.png';a=assets[f'res/i{aid}.png']
        if not p.exists():Image.open(ROOT/a.get('original_source',a['source'])).convert('RGBA').save(p)
    protected=['Classes/Data/NativeArtworkScaleReference.h','Classes/Data/WeaponCardBounds.h','Classes/ItemSeriesArt.h','Classes/Data/SwordSprites.h','Classes/Data/SwordCells.inc','Classes/Data/DianaGunData.h','Classes/Data/InventoryGunShapes.h','Classes/Data/InventoryBoomerangShapes.h','Classes/Data/RangedWeaponGrowth.h','Classes/BoomerangCostume.h','Classes/EquipmentFootprint.h','Classes/MergeRouletteModel.h','Classes/Func_Graphics.cpp','Classes/Func_Object.cpp','Classes/Func_Battle.cpp','Classes/Func_MergeRoulette.cpp']
    if not (before/'protected.json').exists():(before/'protected.json').write_text(json.dumps({p:hashlib.sha256((ROOT/p).read_bytes()).hexdigest() for p in protected},indent=2))
    for group in GROUPS:
        sheet=Image.new('RGBA',(2048,768))
        for e in [r for r in records if r['group']==group]:
            im=Image.open(before/f'grid{e["grid"]}.png').convert('RGBA');im=im.crop(im.getbbox());z=210/max(im.size);im=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
            x=e['cell']%8*256;y=e['cell']//8*256;sheet.alpha_composite(im,(x+(256-im.width)//2,y+(256-im.height)//2))
        sheet.save(WORK/f'reference-{group}.png')
    ref=Image.new('RGBA',(1320,520))
    for i,gid in enumerate([24,31,51,104]):
        im=Image.open(ROOT/f'Resources/res/grid_items-grid{gid}.png').convert('RGBA');im=im.crop(im.getbbox());z=450/max(im.size);im=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
        ref.alpha_composite(im,(i*330+(330-im.width)//2,(520-im.height)//2))
    ref.save(WORK/'approved-weapon-volume-reference.png');(WORK/'catalog.json').write_text(json.dumps(records,indent=2));print('Prepared120 active body gear references; complete weapon/atlas/header baselines archived')
if __name__=='__main__':main()
