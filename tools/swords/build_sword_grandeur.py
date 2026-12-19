"""Sword-only authored growth: visual bulk and occupied cells advance together.

Identity IDs never move in saves. The explicitly separate growth presentation
puts both four-cell polearms before the original five-cell tree.
"""
from pathlib import Path
import argparse,json,shutil
import cv2
import numpy as np
from PIL import Image,ImageDraw
import build_growth_swords as legacy

ROOT=legacy.ROOT
WORK=ROOT/'content/swords/grandeur-v3-20261219'
OUT=ROOT/'output/sword-grandeur-20261219'
ORDER=list(range(1,21))+[26,21]+list(range(22,26))+list(range(27,36))
SOURCE_CELL=37  # One authored source-pixel unit for every revised sword.


def shape(n):
    if n<=3:return 1,2
    if n in (18,26):return 1,4
    if n==21:return 3,3
    if n<21:return 2,2
    if n<30:return 2,3
    return 2,4


def box(n):
    if n<=3:return (30+2*(n-1),60+3*(n-1))
    if n in (18,26):return 32,116
    if n<21:
        rank=[i for i in range(4,21) if i!=18].index(n)
        return 62+round(rank*10/15),66+round(rank*6/15)
    if n<30:
        rank=[22,23,24,25,27,28,29].index(n)
        return 68+round(rank*4/6),104+round(rank*5/6)
    return 70+round((n-30)*2/5),140+round((n-30)*6/5)


def extract_atlas(atlas):
    # Broad blades need not share the exact same global gutter. Segment complete
    # opaque silhouettes instead of slicing through blades at a guessed grid line.
    alpha=np.array(atlas.getchannel('A'))
    total,labels,stats,_=cv2.connectedComponentsWithStats((alpha>200).astype('uint8'),8)
    bodies=[(i,tuple(map(int,stats[i]))) for i in range(1,total) if stats[i,4]>2000]
    if len(bodies)!=35:raise ValueError(f'Expected35 distinct whole weapons, found{len(bodies)}')
    bodies.sort(key=lambda row:row[1][1]+row[1][3]/2)
    ordered=[]
    for start in range(0,35,7):ordered+=sorted(bodies[start:start+7],key=lambda row:row[1][0]+row[1][2]/2)
    result=[]
    for identity,(label,(x,y,w,h,area)) in enumerate(ordered,1):
        bounds=(max(0,x-2),max(0,y-2),min(atlas.width,x+w+2),min(atlas.height,y+h+2))
        tile=atlas.crop(bounds)
        owned=cv2.dilate((labels==label).astype('uint8'),np.ones((3,3),dtype='uint8'),iterations=2)>0
        owned&=(labels==0)|(labels==label)
        selected=owned[bounds[1]:bounds[3],bounds[0]:bounds[2]]
        rgba=np.array(tile);rgba[:,:,3][~selected]=0
        tile=Image.fromarray(rgba)
        result.append(legacy.clean_cell(tile))
    return result


def count(r):return r['cells'].bit_count() if r['cells'] else r['cols']*r['rows']


def build(apply=False):
    WORK.mkdir(parents=True,exist_ok=True);OUT.mkdir(parents=True,exist_ok=True)
    for name in ('native','grid'):(WORK/name).mkdir(exist_ok=True)
    source=ROOT/'content/swords/growth-v2-20261219'
    for name in ('preserved-tree-grid.png','preserved-tree.json','spears-source.png'):
        shutil.copy2(source/name,WORK/name)
    atlas=Image.open(WORK/'source-atlas.png').convert('RGBA')
    tiles=extract_atlas(atlas)
    poles=Image.open(WORK/'spears-source.png').convert('RGBA');pc=legacy.boundaries(poles,2,0)
    records=[]
    for n in range(1,36):
        cols,rows=shape(n);width,height=cols*SOURCE_CELL,rows*SOURCE_CELL
        if n==21:
            original=json.loads((WORK/'preserved-tree.json').read_text())
            grid=Image.open(WORK/'preserved-tree-grid.png').convert('RGBA')
            width,height=original['sprite']['width'],original['sprite']['height']
            native=grid.resize((width,height),Image.Resampling.NEAREST)
            r=dict(original['sprite'],preserved_original_tree=True,source_file='preserved-tree-grid.png')
        else:
            tile=tiles[n-1]
            override=WORK/'overrides'/f'w0_{n}.png'
            if override.exists():tile=Image.open(override).convert('RGBA')
            if n in (18,26):
                c=0 if n==18 else 1;tile=poles.crop((pc[c],0,pc[c+1],poles.height))
            tile=legacy.clean_cell(tile)
            bounds=tile.getchannel('A').point(lambda a:255 if a>64 else 0).getbbox();assert bounds,n
            tile=tile.crop(bounds)
            bw,bh=box(n);scale=min(bw/tile.width,bh/tile.height)
            aw,ah=round(tile.width*scale),round(tile.height*scale)
            item=tile.resize((aw,ah),Image.Resampling.NEAREST)
            native=Image.new('RGBA',(width,height));left=(width-aw)//2;top=(height-ah)//2
            native.alpha_composite(item,(left,top))
            alpha=native.getchannel('A')
            candidates=[(x,y) for y in range(top+ah-14,top+ah) for x in range(width) if alpha.getpixel((x,y))>96]
            px,py=min(candidates,key=lambda p:abs(p[0]+.5-width/2)*3+abs(p[1]+.5-(top+ah-5)))
            r=dict(id=n,cols=cols,rows=rows,cells=0,width=width,height=height,pivotX=px+.5,pivotY=py+.5,
                   shape=f'{cols}x{rows}',source_aspect=tile.width/tile.height,authored_aspect=aw/ah,
                   target_bounds=[bw,bh],authored_bounds=[aw,ah])
            grid=native.resize((width*4,height*4),Image.Resampling.NEAREST)
        native.save(WORK/'native'/f'w0_{n}.png');grid.save(WORK/'grid'/f'grid{n-1}.png')
        bounds=native.getchannel('A').point(lambda a:255 if a>64 else 0).getbbox()
        r.update(growth_rank=ORDER.index(n)+1,alpha_bounds=bounds,legacy_cooldown_rows=legacy.COOLDOWN_ROWS[n-1])
        r['occupied_cells']=count(r)
        r['opaque_area']=int(np.count_nonzero(np.array(native.getchannel('A'))>96))
        r['display_width_fraction']=(bounds[2]-bounds[0])*4*.433333333/(cols*64)
        r['display_height_fraction']=(bounds[3]-bounds[1])*4*.433333333/(rows*64)
        records.append(r)
    ordered=[records[n-1] for n in ORDER]
    assert [r['occupied_cells'] for r in ordered]==sorted(r['occupied_cells'] for r in ordered)
    (WORK/'manifest.json').write_text(json.dumps(records,indent=2),encoding='utf-8')
    (WORK/'growth-order.json').write_text(json.dumps(ORDER),encoding='utf-8')
    h=legacy.header(records)
    h+='\n// Growth presentation only; persisted item detail IDs stay unchanged.\nstatic const int swordGrowthOrder[35] = {'+','.join(str(n-1) for n in ORDER)+'};\n'
    h+='inline int GetSwordGrowthDetail(int rank){return rank>=0&&rank<35?swordGrowthOrder[rank]:-1;}\n'
    (WORK/'SwordSprites.h').write_text(h,encoding='utf-8')
    sheet=Image.new('RGBA',(1540,1570),'#19272e');draw=ImageDraw.Draw(sheet)
    draw.text((14,10),'SWORD GROWTH / 2 -> 4 -> 5 -> 6 -> 8 CELLS / ONE COMMON SCALE',fill='#e8d49d')
    for i,r in enumerate(ordered):
        tx,ty=i%7*220,40+i//7*304;cols,rows=r['cols'],r['rows']
        draw.text((tx+8,ty+8),f'{i+1:02d} / ID{r["id"]:02d} / {r["occupied_cells"]} cells',fill='#e8d49d')
        left,top=tx+(220-cols*64)//2,ty+38
        for cy in range(rows):
            for cx in range(cols):
                if not r['cells'] or r['cells']&(1<<((rows-1-cy)*4+cx)):
                    draw.rectangle((left+cx*64,top+cy*64,left+(cx+1)*64-1,top+(cy+1)*64-1),outline='#5b7580',fill='#102129')
        art=Image.open(WORK/'grid'/f'grid{r["id"]-1}.png').convert('RGBA')
        art=art.resize((round(art.width*.433333333),round(art.height*.433333333)),Image.Resampling.NEAREST)
        sheet.alpha_composite(art,(left+(cols*64-art.width)//2,top+(rows*64-art.height)//2))
    sheet.convert('RGB').save(OUT/'all-35-growth-order.png')
    (OUT/'visual-metrics.json').write_text(json.dumps(ordered,indent=2))
    if apply:
        legacy.WORK=WORK;legacy.OUT=OUT;legacy.PRODUCTION_VERSION='sword-grandeur-v3'
        legacy.promote(records)
    print(('APPLIED' if apply else 'PREPARED')+' sword-only growth sheet: '+str(OUT),flush=True)


if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--apply',action='store_true');build(p.parse_args().apply)
