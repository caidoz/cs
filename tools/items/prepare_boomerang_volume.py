"""Reference the user's open two-arm boomerangs, not retired ring silhouettes."""
from pathlib import Path
import json,shutil,hashlib
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/boomerang-volume-v3-20261220'
def main():
    WORK.mkdir(parents=True,exist_ok=True);before=WORK/'before';before.mkdir(exist_ok=True)
    files=['content/runtime-assets.json','Classes/Data/InventoryBoomerangShapes.h','Classes/Data/RangedWeaponGrowth.h','Classes/Data/NativeArtworkScaleReference.h','Classes/Data/WeaponCardBounds.h','Classes/ItemSeriesArt.h','Classes/BoomerangCostume.h','Classes/MergeRouletteModel.h','Classes/EquipmentFootprint.h','Classes/Func_Object.cpp','Classes/Func_Battle.cpp','Classes/Data/SwordSprites.h','Classes/Data/InventoryGunShapes.h','Classes/Data/DianaGunData.h']
    snapshot={}
    for name in files:
        src=ROOT/name;dst=before/name;dst.parent.mkdir(parents=True,exist_ok=True)
        if not dst.exists():shutil.copy2(src,dst)
        snapshot[name]=hashlib.sha256(dst.read_bytes()).hexdigest()
    for gid in range(70,105):
        p=before/f'grid{gid}.png'
        if not p.exists():Image.open(ROOT/f'Resources/res/grid_items-grid{gid}.png').convert('RGBA').save(p)
    catalog=json.loads((before/'content/runtime-assets.json').read_text());assets={a['target']:a for a in catalog['assets']}
    for aid in [8,9]:
        a=assets[f'res/i{aid}.png'];p=before/f'i{aid}.png'
        if not p.exists():Image.open(ROOT/a.get('original_source',a['source'])).convert('RGBA').save(p)
    for row in range(1,6):
        shutil.copy2(ROOT/f'content/weapons/dual-growth-v3-20261220/boomerangs/refined/source-row-{row}.png',WORK/f'reference-row-{row}.png')
    ref=Image.new('RGBA',(1000,500))
    for i,gid in enumerate([24,31,51,104]):
        # Approved current swords/gun are the material benchmark; the last
        # panel is intentionally omitted from the shading reference if ring art.
        if i==3:break
        im=Image.open(ROOT/f'Resources/res/grid_items-grid{gid}.png').convert('RGBA');im=im.crop(im.getbbox());z=440/max(im.size);im=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
        ref.alpha_composite(im,(i*330+(330-im.width)//2,(500-im.height)//2))
    ref.save(WORK/'approved-volume-reference.png')
    (before/'protected.json').write_text(json.dumps(snapshot,indent=2));print('Prepared35 open two-arm references and current runtime backups; no runtime changes')
if __name__=='__main__':main()
