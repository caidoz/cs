"""Archive current gun identities and prepare repaint references; no runtime writes."""
from pathlib import Path
import json,shutil,hashlib
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/diana-flat-v1-20261220'
JOBS=[('early',list(range(1,11)),5),('three',list(range(11,16)),5),('four',list(range(16,23)),7),('five',list(range(23,30)),7),('six',list(range(30,36)),6)]
def main():
    WORK.mkdir(parents=True,exist_ok=True);before=WORK/'before';before.mkdir(exist_ok=True)
    names=['content/runtime-assets.json','Classes/Data/InventoryGunShapes.h','Classes/Data/DianaGunData.h','Classes/Data/NativeArtworkScaleReference.h','Classes/Data/SwordSprites.h','Classes/Data/SwordCells.inc','Classes/Data/RangedWeaponGrowth.h','Classes/ItemSeriesArt.h','Classes/MergeRouletteModel.h','Classes/EquipmentFootprint.h','Classes/Func_Object.cpp','Classes/Func_Battle.cpp','Classes/Func_Item.cpp']
    snapshot={}
    for name in names:
        p=ROOT/name;dest=before/name;dest.parent.mkdir(parents=True,exist_ok=True)
        if not dest.exists():shutil.copy2(p,dest)
        snapshot[name]=hashlib.sha256(dest.read_bytes()).hexdigest()
    for n in range(35):
        p=ROOT/f'Resources/res/grid_items-grid{35+n}.png';dest=before/f'grid{35+n}.png'
        if not dest.exists():Image.open(p).convert('RGBA').save(dest)
    catalog=json.loads((before/'content/runtime-assets.json').read_text())
    atlas=next(e for e in catalog['assets'] if e['target']=='res/i8.png')
    if not (before/'i8.png').exists():Image.open(ROOT/atlas.get('original_source',atlas['source'])).convert('RGBA').save(before/'i8.png')
    for job,ids,columns in JOBS:
        sheet=Image.new('RGBA',(columns*256,((len(ids)+columns-1)//columns)*288))
        for i,n in enumerate(ids):
            im=Image.open(before/f'grid{34+n}.png').convert('RGBA');im=im.crop(im.getchannel('A').getbbox())
            z=230/max(im.size);im=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
            sheet.alpha_composite(im,(i%columns*256+(256-im.width)//2,i//columns*288+(288-im.height)//2))
        sheet.save(WORK/f'reference-{job}.png')
    (before/'protected.json').write_text(json.dumps(snapshot,indent=2))
    (WORK/'jobs.json').write_text(json.dumps([dict(name=j,ids=ids,columns=c) for j,ids,c in JOBS],indent=2))
    print('Prepared35 current gun identities; archived catalog, textures, grips, masks and protected source')
if __name__=='__main__':main()
