"""Author Diana's flat catalog in star envelopes; runtime apply is explicit."""
from pathlib import Path
import argparse,csv,json,re,sys,hashlib,shutil
import numpy as np
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/diana-flat-v1-20261220'
OUT=ROOT/'output/diana-flat-v1-20261220'
DEST=ROOT/'asset_library/production/diana-flat-v1-20261220'
sys.path.insert(0,str(ROOT/'tools/swords'))
from review_natural_source_growth import extract
AREAS=[850,1030,1250,1450,1700,1950,2200,2450,2700,2900,3000,3250,3500,3700,3950,4050,4200,4350,4450,4700,5000,5350,5700,6100,6500,6800,7100,7500,8200,8800,9500,10200,11000,11800,13000]
def shape(star):return {1:(1,2),2:(1,2),3:(1,3),4:(2,2),5:(2,3),6:(2,4)}[star]
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def physical_path(sources,stars):
    history=[];last=None;previous_shape=None
    for n in range(1,36):
        source=sources[n];cols,rows=shape(stars[34+n])
        sword=Image.open(ROOT/f'content/swords/approved-b-v10-20261220/art/w0_{n}.png').convert('RGBA')
        sword_area=int(np.count_nonzero(np.array(sword.getchannel('A'))>32));candidates=[]
        for h in range(24,rows*64-7):
            w=round(source.width*h/source.height)
            if not 1<=w<=cols*64-8:continue
            im=source.resize((w,h),Image.Resampling.NEAREST)
            area=int(np.count_nonzero(np.array(im.getchannel('A'))>32))
            if sword_area*.35<=area<sword_area*.9:candidates.append((h,area,sword_area))
        costs=np.full(len(candidates),np.inf);parents=np.full(len(candidates),-1,dtype=int)
        for j,(h,area,_) in enumerate(candidates):
            own=((area-AREAS[n-1])/AREAS[n-1])**2
            if last is None:costs[j]=own;continue
            valid=last[0][:,1]*1.002<area
            if previous_shape==(cols,rows):valid&=last[0][:,0]<h
            trials=np.where(valid,last[1],np.inf);idx=int(np.argmin(trials))
            costs[j]=trials[idx]+own;parents[j]=idx
        if not np.any(np.isfinite(costs)):raise ValueError(f'ID{n}: repaint needed for progressive height/painted area within star envelope')
        history.append((candidates,costs,parents));last=(np.array(candidates),costs);previous_shape=(cols,rows)
    idx=int(np.argmin(history[-1][1]));path=[]
    for candidates,costs,parents in reversed(history):path.append(candidates[idx]);idx=parents[idx]
    return list(reversed(path))
def main(apply=False):
    OUT.mkdir(parents=True,exist_ok=True)
    for d in ['art','grid','runtime']:(WORK/d).mkdir(exist_ok=True)
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((ln for ln in f if not ln.startswith('#')),delimiter='\t')}
    sources={};origins={}
    for job in json.loads((WORK/'jobs.json').read_text()):
        path=WORK/f'source-{job["name"]}.png'
        if path.exists():
            tiles,_=extract(path,len(job['ids']),job['columns'])
            for n,im in zip(job['ids'],tiles):sources[n]=im;origins[n]=dict(source=path.name,new_flat_repaint=True)
        else:
            assert job['name']=='early'
            for n in job['ids']:
                p=WORK/'before'/f'grid{34+n}.png';im=Image.open(p).convert('RGBA');im=im.crop(im.getbbox())
                sources[n]=im;origins[n]=dict(source=f'before/grid{34+n}.png',new_flat_repaint=False,reason='imagegen output filter rejected twice; retain original identity pending user choice')
    legacy=[tuple(map(int,v)) for v in re.findall(r'\{(\d+),(\d+),(\d+),(\d+)\}',(WORK/'before/Classes/Data/DianaGunData.h').read_text())]
    assert len(legacy)==35
    for n,im in sources.items():
        im=im.convert('RGBA');a=np.array(im.getchannel('A'));a[a<=32]=0;a[a>32]=255;im.putalpha(Image.fromarray(a));sources[n]=im.crop(im.getbbox())
    path=physical_path(sources,stars)
    records=[];grips=[]
    for n in range(1,36):
        star=stars[34+n];cols,rows=shape(star);source=sources[n]
        height,area,sword_area=path[n-1]
        art=source.resize((round(source.width*height/source.height),height),Image.Resampling.NEAREST)
        art.save(WORK/'art'/f'w1_{n}.png')
        canvas=Image.new('RGBA',(cols*64,rows*64));left=(canvas.width-art.width)//2;top=(canvas.height-art.height)//2
        canvas.alpha_composite(art,(left,top));canvas.save(WORK/'grid'/f'w1_{n}.png')
        runtime=canvas.resize((cols*148,rows*148),Image.Resampling.NEAREST);runtime.save(WORK/'runtime'/f'grid{34+n}.png')
        # Native aliases retain their established dimensions and actor hand
        # contacts. Re-register a real opaque lower-right grip in that view.
        lw,lh,_,_=legacy[n-1];alpha=np.array(runtime.getchannel('A'));tx=(left+art.width*.82)*148/64;ty=(top+art.height*.88)*148/64
        viable=[]
        for gy in range(lh):
            for gx in range(lw):
                px=round(gx/lw*runtime.width);py=round(gy/lh*runtime.height)
                if px<runtime.width and py<runtime.height and alpha[py,px]>160:
                    viable.append(((px-tx)**2+(py-ty)**2,gx,gy,px,py))
        _,gx,gy,px,py=min(viable);grips.append((lw,lh,gx,gy))
        records.append(dict(id=n,type=1,grid_id=34+n,native_star=star,cols=cols,rows=rows,cells=0x33 if cols==rows==2 else 0,occupied_cells=cols*rows,width=cols*37,height=rows*37,art_width=art.width,art_height=art.height,opaque_area=area,sword_area=sword_area,area_ratio=area/sword_area,source_aspect=source.width/source.height,authored_aspect=art.width/art.height,legacy_view=[lw,lh],grip=[gx/lw,gy/lh],grip_pixel=[px,py],source=origins[n],runtime_source=f'runtime/grid{34+n}.png'))
    shapes='#pragma once\n// Diana star envelopes aligned with approved sword progression.\nstruct InventoryGunShape { int cols, rows; unsigned short cells; };\nstatic const InventoryGunShape kInventoryGunShapes[35] = {\n'+''.join(f'    {{{r["cols"]}, {r["rows"]}, 0x{r["cells"]:X}}}, // w1_{r["id"]}\n' for r in records)+'};\n'
    (WORK/'InventoryGunShapes.h').write_text(shapes)
    gunh='#pragma once\n// Flat Diana catalog; unchanged legacy alias sizes and animated hand contacts.\nstruct DianaGunInfo { int width,height; int gripX,gripY; };\nstatic const DianaGunInfo kDianaGuns[35]={\n'+''.join('{'+','.join(map(str,g))+'},\n' for g in grips)+'};\n'
    (WORK/'DianaGunData.h').write_text(gunh)
    atlas=Image.open(WORK/'before/i8.png').convert('RGBA')
    for r in records:
        item=512+r['id']-1;x=(1+item%8*33)*8;y=(1+(item%64)//8*33)*8
        old=atlas.crop((x,y,x+256,y+256));x0,y0,x1,y1=old.getbbox()
        art=Image.open(WORK/'art'/f'w1_{r["id"]}.png').convert('RGBA')
        scale=min((x1-x0)/art.width,(y1-y0)/art.height)
        art=art.resize((round(art.width*scale),round(art.height*scale)),Image.Resampling.NEAREST)
        icon=Image.new('RGBA',(256,256));icon.alpha_composite(art,(x0+(x1-x0-art.width)//2,y0+(y1-y0-art.height)//2))
        icon.save(WORK/'runtime'/f'item{item}.png');atlas.paste(icon,(x,y))
        r.update(icon_id=item,icon_rect=[x,y,256,256])
    atlas.save(WORK/'runtime/i8.png')
    (WORK/'manifest.json').write_text(json.dumps(records,indent=2))
    if apply:
        prior=json.loads((OUT/'install.json').read_text()) if (OUT/'install.json').exists() else {}
        original_approved='--allow-original-early' in sys.argv or prior.get('user_authorized_original_early',False)
        if not all(r['source']['new_flat_repaint'] for r in records) and not original_approved:
            raise RuntimeError('Early10 original art retained: explicit user choice needed before partial-style installation')
        sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
        from optimize_images import encode
        data=runtime_assets.load();selected={a['target']:a for a in data['assets']};proofs=[];DEST.mkdir(parents=True,exist_ok=True)
        for r in records:
            p=DEST/f'grid{r["grid_id"]}.png';shutil.copy2(WORK/r['runtime_source'],p)
            target=f'res/grid_items-grid{r["grid_id"]}.png'
            entry,proof=encode(dict(target=target,source=p.relative_to(ROOT).as_posix()));selected[target]=entry;proofs.append(proof)
        p=DEST/'i8.png';shutil.copy2(WORK/'runtime/i8.png',p)
        entry,proof=encode(dict(target='res/i8.png',source=p.relative_to(ROOT).as_posix()));selected['res/i8.png']=entry;proofs.append(proof)
        data['assets']=list(selected.values());runtime_assets.save(data)
        for name in ['InventoryGunShapes.h','DianaGunData.h']:shutil.copy2(WORK/name,ROOT/'Classes/Data'/name)
        runtime_assets.stage(ROOT/'Resources')
        sys.path.insert(0,str(ROOT/'tools/items'));from build_weapon_card_bounds import main as bounds;bounds()
        (OUT/'install.json').write_text(json.dumps(dict(applied=True,items=35,new_repaints=sum(r['source']['new_flat_repaint'] for r in records),original_early_retained=not all(r['source']['new_flat_repaint'] for r in records),user_authorized_original_early=original_approved,selected_targets=[f'res/grid_items-grid{r["grid_id"]}.png' for r in records]+['res/i8.png']),indent=2))
        (OUT/'encoding-proof.json').write_text(json.dumps(proofs,indent=2))
    print(f'PREPARED35 gun star shapes; {sum(r["source"]["new_flat_repaint"] for r in records)} new repaints;35 smaller painted areas than swords;applied={apply}')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--apply',action='store_true');p.add_argument('--allow-original-early',action='store_true');main(p.parse_args().apply)
