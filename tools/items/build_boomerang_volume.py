"""Author open boomerangs in exact user-selected star cell counts."""
from pathlib import Path
import argparse,csv,json,sys,re,shutil,hashlib,itertools,functools
import numpy as np
import cv2
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/boomerang-volume-v3-20261220'
OUT=ROOT/'output/boomerang-volume-v3-20261220'
DEST=ROOT/'asset_library/production/boomerang-volume-v3-20261220'
sys.path.insert(0,str(ROOT/'tools/swords'))
from review_natural_source_growth import extract
COUNTS={1:2,2:2,3:3,4:4,5:6,6:8}
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def connected(cells):
    seen={next(iter(cells))}
    while True:
        new=seen|{p for p in cells if any((p[0]+dx,p[1]+dy) in seen for dx,dy in [(1,0),(-1,0),(0,1),(0,-1)])}
        if new==seen:return len(seen)==len(cells)
        seen=new
def mask_for(art,cols,rows,count):
    a=np.array(art.getchannel('A'));yy,xx=np.where(a>160)
    # Include a subpixel margin for148px exports at the unchanged runtime zoom.
    xx=xx+.5-art.width/2+cols*32;yy=yy+.5-art.height/2+rows*32
    cells=set()
    for dx in [-.35,.35]:
        for dy in [-.35,.35]:cells|=set(zip(np.floor((xx+dx)/64).astype(int),np.floor((yy+dy)/64).astype(int)))
    if any(x<0 or x>=cols or y<0 or y>=rows for x,y in cells) or len(cells)>count:return None
    while len(cells)<count:
        candidates=[(x,y) for y in range(rows) for x in range(cols) if (x,y) not in cells and any((x+dx,y+dy) in cells for dx,dy in [(1,0),(-1,0),(0,1),(0,-1)])]
        if not candidates:return None
        cells.add(min(candidates,key=lambda p:(p[0]+.5-cols/2)**2+(p[1]+.5-rows/2)**2))
    if not connected(cells):return None
    mask=sum(1<<((rows-1-y)*4+x) for x,y in cells)
    if len(cells)==cols*rows and cols!=rows:mask=0
    return int(mask)
@functools.lru_cache(None)
def templates(cols,rows,count):
    out=[]
    for selected in itertools.combinations([(x,y) for y in range(rows) for x in range(cols)],count):
        cells=set(selected)
        if not connected(cells) or min(x for x,y in cells)!=0 or max(x for x,y in cells)!=cols-1 or min(y for x,y in cells)!=0 or max(y for x,y in cells)!=rows-1:continue
        allowed=np.zeros((rows*64,cols*64),dtype='uint8')
        for x,y in cells:allowed[y*64:(y+1)*64,x*64:(x+1)*64]=1
        allowed=cv2.erode(allowed,np.ones((3,3),dtype='uint8'),borderType=cv2.BORDER_CONSTANT,borderValue=0)
        mask=sum(1<<((rows-1-y)*4+x) for x,y in cells)
        if count==cols*rows and cols!=rows:mask=0
        out.append((mask,1-allowed))
    return out
def place_art(art,cols,rows,count):
    if count==cols*rows:return (cols*64-art.width)//2,(rows*64-art.height)//2,(0x33 if cols==rows==2 else 0)
    alpha=(np.array(art.getchannel('A'))>160).astype('float32');best=None
    cx=(cols*64-art.width)/2;cy=(rows*64-art.height)/2
    for mask,forbidden in templates(cols,rows,count):
        overlap=cv2.matchTemplate(forbidden.astype('float32'),alpha,cv2.TM_CCORR)
        yy,xx=np.where(overlap<.04)
        if len(xx)==0:continue
        cost=(xx-cx)**2+(yy-cy)**2;pick=int(np.argmin(cost));candidate=(float(cost[pick]),int(xx[pick]),int(yy[pick]),mask)
        if best is None or candidate<best:best=candidate
        if best[0]<.6:break
    return (best[1],best[2],best[3]) if best else None
def rotate_source(source,angle):
    if angle:source=source.rotate(angle,Image.Resampling.BICUBIC,expand=True)
    im=source.copy();a=np.array(im.getchannel('A'));a[a<=128]=0;a[a>128]=255;im.putalpha(Image.fromarray(a));return im.crop(im.getbbox())
def candidates(source,star,n):
    count=COUNTS[star];bent=n>10 and source.width/source.height>.52
    shapes={2:[(1,2)],3:([(2,2)] if bent else [(1,3)]),4:([(2,3)] if bent else [(1,4),(2,3)]),6:([(3,3)] if bent else [(2,3)]),8:([(3,3)] if bent else [(2,4)])}[count]
    result=[]
    for cols,rows in shapes:
        for angle in ([0,-15,15,-30,30,-45,45] if bent else [0]):
            src=rotate_source(source,angle)
            for h in range(40,rows*64-7):
                w=round(src.width*h/src.height)
                if not 4<=w<=cols*64-8:continue
                art=src.resize((w,h),Image.Resampling.NEAREST)
                placement=place_art(art,cols,rows,count)
                if placement is None:continue
                left,top,mask=placement
                area=int(np.count_nonzero(np.array(art.getchannel('A'))>160))
                result.append(dict(cols=cols,rows=rows,cells=mask,height=h,width=w,left=left,top=top,opaque_area=area,author_angle=angle,bent=bent,source_aspect=src.width/src.height))
    return result
def physical_path(sources,stars):
    history=[];last=None
    for n,source in enumerate(sources,1):
        star=stars[69+n];choices=candidates(source,star,n)
        target=([1000+130*(n-1)] if n<=10 else [2600+250*(n-11)] if star==3 else [4000+300*(n-16)] if star==4 else [6300+350*(n-23)] if star==5 else [8900+700*(n-30)])[0]
        costs=np.full(len(choices),np.inf);parents=np.full(len(choices),-1,dtype=int)
        for j,v in enumerate(choices):
            own=((v['opaque_area']-target)/target)**2+.035*(v['author_angle']/45)**2
            if last is None:costs[j]=own;continue
            valid=last[0][:,1]*1.012<v['opaque_area']
            same=(last[0][:,2]==v['cols'])&(last[0][:,3]==v['rows'])
            valid&=(~same)|(last[0][:,0]<v['height'])
            trial=np.where(valid,last[1],np.inf);idx=int(np.argmin(trial));costs[j]=trial[idx]+own;parents[j]=idx
        print(f'candidate ID{n:02}: {len(choices)} choices, {int(np.isfinite(costs).sum())} feasible paths',flush=True)
        if not np.any(np.isfinite(costs)):raise ValueError(f'ID{n}: source needs redraw for star count and natural growth')
        history.append((choices,costs,parents));last=(np.array([(v['height'],v['opaque_area'],v['cols'],v['rows']) for v in choices]),costs)
    idx=int(np.argmin(history[-1][1]));path=[]
    for choices,costs,parents in reversed(history):path.append(choices[idx]);idx=parents[idx]
    return list(reversed(path))
def main(apply=False):
    OUT.mkdir(parents=True,exist_ok=True)
    for d in ['art','grid','runtime']:(WORK/d).mkdir(exist_ok=True)
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((ln for ln in f if not ln.startswith('#')),delimiter='\t')}
    sources=[]
    for row in range(1,6):sources+=extract(WORK/f'source-row-{row}.png',7,7)[0]
    assert len(sources)==35
    fingerprint=hashlib.sha256(('placement-v2'+''.join(sha(WORK/f'source-row-{row}.png') for row in range(1,6))).encode()).hexdigest()
    cache=WORK/'author-path.json';saved=json.loads(cache.read_text()) if cache.exists() else {}
    path=saved['path'] if saved.get('fingerprint')==fingerprint else physical_path(sources,stars)
    cache.write_text(json.dumps(dict(fingerprint=fingerprint,path=path),indent=2));records=[];grips=[]
    atlases={aid:Image.open(WORK/'before'/f'i{aid}.png').convert('RGBA') for aid in [8,9]}
    for n,(source,v) in enumerate(zip(sources,path),1):
        src=rotate_source(source,v['author_angle']);art=src.resize((v['width'],v['height']),Image.Resampling.NEAREST);art.save(WORK/'art'/f'w2_{n}.png')
        c,r=v['cols'],v['rows'];grid=Image.new('RGBA',(c*64,r*64));grid.alpha_composite(art,(v['left'],v['top']));grid.save(WORK/'grid'/f'w2_{n}.png')
        runtime=grid.resize((c*148,r*148),Image.Resampling.NEAREST);runtime.save(WORK/'runtime'/f'grid{69+n}.png')
        alpha=np.array(runtime.getchannel('A'));interior=cv2.distanceTransform((alpha>160).astype('uint8'),cv2.DIST_L2,5)
        yy,xx=np.where(interior>=min(5,float(interior.max())*.7));best=int(np.argmin((xx+.5-runtime.width/2)**2+(yy+.5-runtime.height/2)**2));px,py=int(xx[best]),int(yy[best])
        grip=[1-(px+.5)/runtime.width,1-(py+.5)/runtime.height];grips.append(grip)
        icon=547+n-1;aid=icon//64;x=(1+icon%8*33)*8;y=(1+(icon%64)//8*33)*8
        old=atlases[aid].crop((x,y,x+256,y+256));bbox=old.getbbox();limit=min(224,max(bbox[2]-bbox[0],bbox[3]-bbox[1]));z=limit/max(art.size)
        glyph=art.resize((max(1,round(art.width*z)),max(1,round(art.height*z))),Image.Resampling.NEAREST).transpose(Image.Transpose.ROTATE_180)
        tile=Image.new('RGBA',(256,256));tile.alpha_composite(glyph,((256-glyph.width)//2,(256-glyph.height)//2));tile.save(WORK/'runtime'/f'item{icon}.png');atlases[aid].paste(tile,(x,y))
        records.append(dict(v,id=n,type=2,grid_id=69+n,native_star=stars[69+n],occupied_cells=COUNTS[stars[69+n]],source_row=(n-1)//7+1,grip=grip,grip_pixel=[px,py],runtime=f'runtime/grid{69+n}.png',icon=icon,atlas=f'res/i{aid}.png',icon_rect=[x,y,256,256],icon_bbox=list(tile.getbbox())))
    for aid,im in atlases.items():im.save(WORK/'runtime'/f'i{aid}.png')
    header='// Open boomerangs; user-approved star cell counts.\n#pragma once\nstruct InventoryBoomerangShape { int cols, rows; unsigned short cells; };\nstatic const InventoryBoomerangShape kInventoryBoomerangShapes[35] = {\n'+''.join(f'    {{{v["cols"]}, {v["rows"]}, 0x{v["cells"]:X}}}, // w2_{v["id"]}\n' for v in records)+'};\n'
    (WORK/'InventoryBoomerangShapes.h').write_text(header)
    old=(WORK/'before/Classes/Data/RangedWeaponGrowth.h').read_text(encoding='utf-8-sig');replacement='static const float BoomerangGrips[35][2]={\n'+''.join(f'{{{x:.9f}f,{y:.9f}f}},\n' for x,y in grips)+'};'
    updated=re.sub(r'static const float BoomerangGrips\[35\]\[2\]=\{.*?\};',lambda m:replacement,old,flags=re.S);assert updated!=old
    (WORK/'RangedWeaponGrowth.h').write_text(updated)
    icons=(WORK/'before/Classes/ItemSeriesArt.h').read_text();idx=0;selected={v['icon']:v['icon_bbox'] for v in records}
    def iconbounds(m):
        nonlocal idx
        item=idx;idx+=1
        if item not in selected:return m[0]
        x,y,r,b=selected[item];return '{'+f'{x},{y},{r-x},{b-y},true'+'}'
    icons=re.sub(r'\{\d+,\d+,\d+,\d+,(?:true|false)\}',iconbounds,icons);assert idx==608
    (WORK/'ItemSeriesArt.h').write_text(icons)
    (WORK/'manifest.json').write_text(json.dumps(records,indent=2))
    if apply:
        sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
        from optimize_images import encode
        data=runtime_assets.load();active={a['target']:a for a in data['assets']};proof=[];targets=[];DEST.mkdir(parents=True,exist_ok=True)
        for name in [f'grid{69+n}.png' for n in range(1,36)]+['i8.png','i9.png']:
            dest=DEST/name;shutil.copy2(WORK/'runtime'/name,dest);target='res/'+('grid_items-'+name if name.startswith('grid') else name)
            entry,p=encode(dict(target=target,source=dest.relative_to(ROOT).as_posix()));active[target]=entry;proof.append(p);targets.append(target)
        data['assets']=list(active.values());runtime_assets.save(data)
        for name in ['InventoryBoomerangShapes.h','RangedWeaponGrowth.h']:shutil.copy2(WORK/name,ROOT/'Classes/Data'/name)
        shutil.copy2(WORK/'ItemSeriesArt.h',ROOT/'Classes/ItemSeriesArt.h')
        runtime_assets.stage(ROOT/'Resources')
        sys.path.insert(0,str(ROOT/'tools/items'));from build_weapon_card_bounds import main as bounds;bounds()
        (OUT/'install.json').write_text(json.dumps(dict(applied=True,items=35,selected_targets=targets,user_star_counts=COUNTS,open_two_arm_art=True),indent=2));(OUT/'encoding-proof.json').write_text(json.dumps(proof,indent=2))
    print(f'PREPARED35 open volumetric boomerangs;exact star counts;35 shared icons;applied={apply}',flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--apply',action='store_true');main(p.parse_args().apply)
