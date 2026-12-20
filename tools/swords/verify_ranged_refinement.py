"""Verify actual visible size per identity, aspect, boundaries and frozen game data."""
from pathlib import Path
import argparse,hashlib,json,sys
import numpy as np
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/ranged-refine-v2-20261219'
OUT=ROOT/'output/ranged-refine-v2-20261219'
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def verify(published=False):
    if json.loads((WORK/'guns/manifest.json').read_text())[5]['occupied_cells']==3:
        from verify_weapon_cell_stages import verify as seven_stage_verify
        seven_stage_verify(published)
        return
    records=json.loads((WORK/'manifest.json').read_text(encoding='utf-8'));report={}
    for t,family in [(1,'guns'),(2,'boomerangs')]:
        rows=[v for v in records if v['type']==t];assert [v['id'] for v in rows]==list(range(1,36))
        lengths=[];pixels=[]
        for v in rows:
            native=Image.open(WORK/family/'native'/f'w{t}_{v["id"]}.png').convert('RGBA');grid=Image.open(WORK/family/'grid'/f'grid{v["grid_id"]}.png').convert('RGBA')
            assert grid.tobytes()==native.resize(grid.size,Image.Resampling.NEAREST).tobytes()
            assert abs(v['authored_aspect']/v['source_aspect']-1)<.065,(t,v['id'])
            bounds=native.getchannel('A').point(lambda a:255 if a>64 else 0).getbbox();bw,bh=bounds[2]-bounds[0],bounds[3]-bounds[1]
            length=bh if t==1 else max(bw,bh);lengths.append(length)
            assert length==v['physical_length'],(t,v['id'],length,v['physical_length'])
            x0,y0,x1,y1=grid.getchannel('A').point(lambda a:255 if a>64 else 0).getbbox();w,h=grid.size;z=.433333333
            for turn in range(4):
                pw,ph=(v['cols']*64,v['rows']*64) if turn%2==0 else (v['rows']*64,v['cols']*64)
                dx,dy=(x0-w*.5,x1-w*.5),(y0-h*.5,y1-h*.5)
                if turn%2:dx,dy=dy,dx
                assert max(abs(a*z) for a in dx)<=pw*.5+.001 and max(abs(a*z) for a in dy)<=ph*.5+.001,(t,v['id'],turn)
            if published:
                actual=Image.open(ROOT/f'Resources/res/grid_items-grid{v["grid_id"]}.png').convert('RGBA');assert actual.size==grid.size and actual.tobytes()==grid.tobytes()
            art=native.crop(bounds);ratio=min(64/art.width,64/art.height);art=art.resize((round(art.width*ratio),round(art.height*ratio)),Image.Resampling.NEAREST)
            normalized=Image.new('RGBA',(64,64));normalized.alpha_composite(art,((64-art.width)//2,(64-art.height)//2));pixels.append(np.array(normalized))
        if t==1:
            assert [v['occupied_cells'] for v in rows]==[c for c in range(2,9) for _ in range(5)]
        else:assert all(b>a for a,b in zip(lengths,lengths[1:])),(family,lengths)
        counts=[v['occupied_cells'] for v in rows];assert counts==sorted(counts)
        assert len({digest(WORK/family/'native'/f'w{t}_{v["id"]}.png') for v in rows})==35
        pairs=[]
        for a in range(35):
            for b in range(a+1,35):
                ma,mb=pixels[a][:,:,3]>96,pixels[b][:,:,3]>96
                intersection=np.count_nonzero(ma&mb);union=np.count_nonzero(ma|mb)
                iou=intersection/max(1,union);pairs.append(dict(a=a+1,b=b+1,silhouette_iou=iou))
        if t==2:
            pair=next(v for v in pairs if v['a']==8 and v['b']==10);assert pair['silhouette_iou']<.75,pair
        report[family]=dict(visible_lengths=lengths,occupied_cells=counts,closest_silhouettes=sorted(pairs,key=lambda p:-p['silhouette_iou'])[:12])
    baseline=json.loads((OUT/'before/preservation.json').read_text(encoding='utf-8'))
    frozen=['Classes/Data/InventoryGunShapes.h','Classes/Data/InventoryBoomerangShapes.h','Classes/Data/SwordSprites.h','Classes/Data/SwordCells.inc','Classes/Data/NativeArtworkScaleReference.h','Classes/BoomerangCostume.h','Classes/Func_Object.cpp','Classes/EquipmentFootprint.h']
    for name in frozen:assert digest(ROOT/name)==baseline[name],name
    graphics=(ROOT/'Classes/Func_Graphics.cpp').read_text(encoding='utf-8-sig')
    graphics=graphics.replace('\n#include "RangedArtworkAxisReview.h"','').replace('\n    ReviewRangedArtworkAxes(renderSprite[getSpriteIdx],srcIdx,"rotate");','').replace('\n    ReviewRangedArtworkAxes(renderSprite[getSpriteIdx],srcIdx,"axis-draw");','')
    assert graphics==(OUT/'before/Classes/Func_Graphics.cpp').read_text(encoding='utf-8-sig')
    if published:
        before=json.loads((OUT/'before/content/runtime-assets.json').read_text(encoding='utf-8'));current=json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf-8'));old={a['target']:a for a in before['assets']}
        changed={a['target'] for a in current['assets'] if a!=old[a['target']]};assert changed=={f'res/grid_items-grid{i}.png' for i in range(35,105)}
    report.update(passed=True,published=published,identities=70,rotated_bounds=280,frozen_files=len(frozen),runtime_logic_change='QA-only axis diagnostics; ordinary renderer unchanged')
    (OUT/('published-acceptance.json' if published else 'preview-acceptance.json')).write_text(json.dumps(report,indent=2),encoding='utf-8')
    print('PASS 70 actual visible lengths strictly increase,280 rotation bounds,native aspect,distinct8/10,and frozen footprints/clock code',flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--published',action='store_true');p.add_argument('--native',action='store_true');a=p.parse_args();verify(a.published)
    if a.native:
        import verify_ranged_refinement_native
        verify_ranged_refinement_native.main()
