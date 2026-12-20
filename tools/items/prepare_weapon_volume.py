"""Prepare existing silhouettes for a material-only imagegen paint pass."""
from pathlib import Path
import json,shutil,hashlib
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/material-volume-v2-20261220'
SWORDS=[2,5,6,8,9,10,12,14,16,17,18,19,22,23,24,25,26,29,31,32,33,34,35]
JOBS=[('gun-three',1,list(range(11,16)),5),('gun-four',1,list(range(16,23)),7),('gun-five',1,list(range(23,30)),7),('gun-six',1,list(range(30,36)),6),('sword-early',0,[2,5,6,8,9,10,12,14],4),('sword-four',0,[16,17,18,19,22],5),('sword-five',0,[23,24,25,26,29],5),('sword-six',0,[31,32,33,34,35],5)]
def main():
    WORK.mkdir(parents=True,exist_ok=True);before=WORK/'before';before.mkdir(exist_ok=True)
    p=before/'runtime-assets.json'
    if not p.exists():shutil.copy2(ROOT/'content/runtime-assets.json',p)
    protected=['Classes/Data/SwordSprites.h','Classes/Data/SwordCells.inc','Classes/Data/DianaGunData.h','Classes/Data/InventoryGunShapes.h','Classes/Data/NativeArtworkScaleReference.h','Classes/Data/WeaponCardBounds.h','Classes/EquipmentFootprint.h','Classes/MergeRouletteModel.h']
    hashes={p:hashlib.sha256((ROOT/p).read_bytes()).hexdigest() for p in protected}
    if not (before/'protected.json').exists():(before/'protected.json').write_text(json.dumps(hashes,indent=2))
    jobs=[]
    for name,kind,ids,cols in JOBS:
        sheet=Image.new('RGBA',(cols*256,((len(ids)+cols-1)//cols)*352))
        for i,n in enumerate(ids):
            gid=35*kind+n-1;p=before/f'grid{gid}.png'
            if not p.exists():Image.open(ROOT/f'Resources/res/grid_items-grid{gid}.png').convert('RGBA').save(p)
            im=Image.open(p).convert('RGBA');im=im.crop(im.getbbox());z=292/max(im.size)
            im=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
            sheet.alpha_composite(im,(i%cols*256+(256-im.width)//2,i//cols*352+(352-im.height)//2))
        sheet.save(WORK/f'reference-{name}.png');jobs.append(dict(name=name,type=kind,ids=ids,cols=cols))
    ref=Image.new('RGBA',(840,520))
    for i,n in enumerate([20,28,30]):
        im=Image.open(ROOT/f'Resources/res/grid_items-grid{n-1}.png').convert('RGBA');im=im.crop(im.getbbox());z=470/max(im.size);im=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
        ref.alpha_composite(im,(i*280+(280-im.width)//2,(520-im.height)//2))
    ref.save(WORK/'current-sword-shading-reference.png');(WORK/'jobs.json').write_text(json.dumps(jobs,indent=2))
    print('Prepared25 guns and23 flat swords; exact old alpha, pivots, scale and grids archived')
if __name__=='__main__':main()
