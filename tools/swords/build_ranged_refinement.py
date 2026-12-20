"""Native-tone original identities with gradual physical growth; no runtime fitting."""
from pathlib import Path
import argparse,json,re,shutil,sys
import cv2
import numpy as np
from PIL import Image,ImageDraw
import build_sword_grandeur as source_art
import weapon_cell_stages as stages

ROOT=source_art.ROOT
WORK=ROOT/'content/weapons/ranged-refine-v2-20261219'
OUT=ROOT/'output/ranged-refine-v2-20261219'

def extract(atlas,count):
    alpha=np.array(atlas.getchannel('A'))
    total,labels,stats,_=cv2.connectedComponentsWithStats((alpha>160).astype('uint8'),8)
    bodies=[(i,tuple(map(int,stats[i]))) for i in range(1,total) if stats[i,4]>500]
    if len(bodies)!=count:raise ValueError(f'Expected {count} isolated weapons, got {len(bodies)}: {[v[1] for v in bodies]}')
    if count==35:
        bodies.sort(key=lambda v:v[1][1]+v[1][3]*.5)
        ordered=[]
        for start in range(0,35,7):ordered+=sorted(bodies[start:start+7],key=lambda v:v[1][0]+v[1][2]*.5)
    else:ordered=sorted(bodies,key=lambda v:v[1][0]+v[1][2]*.5)
    result=[]
    for label,(x,y,w,h,_) in ordered:
        bounds=(max(0,x-2),max(0,y-2),min(atlas.width,x+w+2),min(atlas.height,y+h+2))
        selected=cv2.dilate((labels==label).astype('uint8'),np.ones((3,3),dtype='uint8'),iterations=2)>0
        selected&=(labels==0)|(labels==label)
        tile=np.array(atlas.crop(bounds));tile[:,:,3][~selected[bounds[1]:bounds[3],bounds[0]:bounds[2]]]=0
        image=source_art.legacy.clean_cell(Image.fromarray(tile))
        image=image.crop(image.getchannel('A').point(lambda a:255 if a>64 else 0).getbbox())
        result.append(image)
    return result

def length(t,n):
    if t==1:
        c,r,_=stages.shape(n)
        return r*37-12+(n-1)%5*2
    if n<=3:return 28+(n-1)*2
    if n<=20:return round(34+(n-4)*26/16)
    if n<=29:return round(62+(n-21)*10/8)
    return round(79+(n-30)*30/5)

def shapes(t):
    if t==1:return [stages.shape(n) for n in range(1,36)]
    name='Boomerang'
    text=(ROOT/f'Classes/Data/Inventory{name}Shapes.h').read_text(encoding='utf-8-sig')
    found=[tuple(int(v,0) for v in m) for m in re.findall(r'\{(\d+), (\d+), (0x[0-9A-Fa-f]+)\}',text)]
    assert len(found)==35
    return found

def main(apply=False):
    if (ROOT/'output/diana-flat-v1-20261220/install.json').exists():
        sys.path.insert(0,str(ROOT/'tools/items'))
        from build_diana_flat import main as current_diana
        return current_diana(apply)
    OUT.mkdir(parents=True,exist_ok=True)
    legacy=[tuple(map(int,m)) for m in re.findall(r'\{(\d+),(\d+)\}',(ROOT/'Classes/WeaponArtworkView.h').read_text())][:105]
    records=[];guns=[];grips=[]
    for t,family in [(1,'guns'),(2,'boomerangs')]:
        work=WORK/family
        for sub in ['native','grid','extracted']:(work/sub).mkdir(parents=True,exist_ok=True)
        if t==1:
            tiles=[]
            for row in range(1,6):tiles+=extract(Image.open(work/f'source-row-{row}.png').convert('RGBA'),7)
        else:tiles=extract(Image.open(work/'source-atlas.png').convert('RGBA'),35)
        rows=[]
        for n,(tile,(c,r,mask)) in enumerate(zip(tiles,shapes(t)),1):
            override=work/'overrides'/f'w{t}_{n}.png'
            if override.exists():tile=extract(Image.open(override).convert('RGBA'),1)[0]
            tile.save(work/'extracted'/f'w{t}_{n}.png')
            w,h=c*37,r*37;target=length(t,n)
            # Author a physical length, rather than filling a footprint. One scalar
            # only; every exported pixel subsequently uses the same frozen zoom.
            scale=target/(tile.height if t==1 else max(tile.size))
            if t==1:scale=min(scale,(w-3)/tile.width,(h-3)/tile.height)
            aw,ah=round(tile.width*scale),round(tile.height*scale)
            if aw>w-2 or ah>h-2:raise ValueError(f'w{t}_{n} original aspect requires redraw, not fitting: {aw}x{ah} in {w}x{h}')
            item=tile.resize((aw,ah),Image.Resampling.NEAREST)
            if t==1:native,x,y,aw,ah=stages.place(item,c,r,mask)
            else:
                native=Image.new('RGBA',(w,h));x,y=(w-aw)//2,(h-ah)//2
                native.alpha_composite(item,(x,y))
            alpha=np.array(native.getchannel('A'));ys,xs=np.where(alpha>150)
            tx,ty=(x+aw*.78,y+ah*.86) if t==1 else (w*.5,h*.5)
            if t==1:
                lw,lh=legacy[35+n-1];candidates=[]
                for gy in range(lh):
                    for gx in range(lw):
                        px=min(w-1,round(gx/lw*w));py=min(h-1,round(gy/lh*h))
                        if alpha[py,px]>150:candidates.append(((px-tx)**2+(py-ty)**2,gx,gy))
                _,gx,gy=min(candidates);guns.append((lw,lh,gx,gy));grip=[gx/lw,gy/lh]
            else:
                best=int(np.argmin((xs-tx)**2+(ys-ty)**2));grip=[1-(float(xs[best])+.5)/w,1-(float(ys[best])+.5)/h];grips.append(grip)
            gid=t*35+n-1;grid=native.resize((w*4,h*4),Image.Resampling.NEAREST)
            native.save(work/'native'/f'w{t}_{n}.png');grid.save(work/'grid'/f'grid{gid}.png')
            bounds=native.getchannel('A').point(lambda a:255 if a>64 else 0).getbbox()
            record=dict(type=t,id=n,grid_id=gid,cols=c,rows=r,cells=mask,occupied_cells=mask.bit_count(),width=w,height=h,
                source_aspect=tile.width/tile.height,authored_aspect=aw/ah,authored_bounds=[aw,ah],alpha_bounds=bounds,
                physical_length=ah if t==1 else target,grip=grip,opaque_area=int(np.count_nonzero(alpha>96)))
            rows.append(record);records.append(record)
        sheet=Image.new('RGBA',(1540,1570),'#263538');draw=ImageDraw.Draw(sheet)
        draw.text((14,10),family.upper()+' / ORIGINAL IDENTITIES / ACTUAL PHYSICAL GROWTH / ONE SCALE',fill='#e8d49d')
        for i,v in enumerate(rows):
            ox,oy=i%7*220,40+i//7*304;c,r=v['cols'],v['rows'];left,top=ox+(220-c*64)//2,oy+38
            draw.text((ox+8,oy+8),f'{v["id"]:02d} / {c}x{r} / {v["occupied_cells"]}c / L{v["physical_length"]}',fill='#e8d49d')
            for cy in range(r):
                for cx in range(c):
                    if v['cells']&(1<<((r-1-cy)*4+cx)):draw.rectangle((left+cx*64,top+cy*64,left+(cx+1)*64-1,top+(cy+1)*64-1),outline='#5b7580',fill='#102129')
            image=Image.open(work/'grid'/f'grid{v["grid_id"]}.png');image=image.resize((round(image.width*.433333333),round(image.height*.433333333)),Image.Resampling.NEAREST)
            if t==2:image=image.transpose(Image.Transpose.ROTATE_180)
            sheet.alpha_composite(image,(left+(c*64-image.width)//2,top+(r*64-image.height)//2))
        sheet.convert('RGB').save(OUT/f'{family}-35-growth-order.png')
        (work/'manifest.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
    (WORK/'manifest.json').write_text(json.dumps(records,indent=2),encoding='utf-8')
    gunh='#pragma once\n// Generated by build_ranged_refinement.py; full alias rectangles and native grips.\nstruct DianaGunInfo { int width,height; int gripX,gripY; };\nstatic const DianaGunInfo kDianaGuns[35]={\n'+''.join('{'+','.join(map(str,g))+'},\n' for g in guns)+'};\n'
    (WORK/'DianaGunData.h').write_text(gunh)
    header='#pragma once\n// Original identity order; opaque grips, no per-item runtime zoom.\nnamespace RangedWeaponGrowth {\nstatic const float BoomerangGrips[35][2]={\n'+''.join(f'{{{x:.8f}f,{y:.8f}f}},\n' for x,y in grips)+'};\n'
    for name in ['Gun','Boomerang']:header+=f'static const int {name}Order[35]={{'+','.join(map(str,range(35)))+'};\n'
    (WORK/'RangedWeaponGrowth.h').write_text(header+'}\n')
    if apply:
        sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets,optimize_images
        data=runtime_assets.load();selected=[]
        for entry in data['assets']:
            m=re.fullmatch(r'res/grid_items-grid(\d+)\.png',entry['target'])
            if not m or not 35<=int(m[1])<105:selected.append(entry);continue
            gid=int(m[1]);family='guns' if gid<70 else 'boomerangs';source=ROOT/'asset_library/production/ranged-refine-v2-20261219'/f'grid{gid}.png';source.parent.mkdir(parents=True,exist_ok=True)
            shutil.copy2(WORK/family/'grid'/f'grid{gid}.png',source)
            new,_=optimize_images.encode(dict(target=entry['target'],source=source.relative_to(ROOT).as_posix()));selected.append(new);shutil.copy2(ROOT/new['source'],ROOT/'Resources'/new['target'])
        data['assets']=selected;runtime_assets.save(data);runtime_assets.load()
        shape_header='#pragma once\nstruct InventoryGunShape { int cols, rows; unsigned short cells; };\nstatic const InventoryGunShape kInventoryGunShapes[35] = {\n'+''.join(f'    {{{c}, {r}, 0x{mask:X}}}, // w1_{n}\n' for n,(c,r,mask) in enumerate(shapes(1),1))+'};\n'
        (ROOT/'Classes/Data/InventoryGunShapes.h').write_text(shape_header)
        for name in ['DianaGunData.h','RangedWeaponGrowth.h']:shutil.copy2(WORK/name,ROOT/'Classes/Data'/name)
    print('APPLIED' if apply else 'PREPARED','70 original-identity native-tone weapons',flush=True)

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--apply',action='store_true');main(p.parse_args().apply)
