"""Register imagegen material colors inside exact existing weapon alpha masks."""
from pathlib import Path
import argparse,json,re,sys,shutil,hashlib
import numpy as np
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/weapons/material-volume-v2-20261220'
OUT=ROOT/'output/weapon-volume-v2-20261220'
DEST=ROOT/'asset_library/production/weapon-volume-v2-20261220'
sys.path.insert(0,str(ROOT/'tools/swords'))
from review_natural_source_growth import extract
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def paint(old,source,author_density):
    bounds=old.getchannel('A').point(lambda a:255 if a>32 else 0).getbbox();x,y,r,b=bounds
    # This pass changes colors only. Register generated color pixels uniformly,
    # retain original alpha exactly, and retain original pixels where the new
    # atlas has no paint. No procedural highlights/shadows are drawn here.
    scale=min((r-x)/source.width,(b-y)/source.height)
    w,h=max(1,round(source.width*scale)),max(1,round(source.height*scale))
    logical=source.resize((max(1,round(w/author_density)),max(1,round(h/author_density))),Image.Resampling.NEAREST)
    patch=logical.resize((w,h),Image.Resampling.NEAREST)
    layer=Image.new('RGBA',old.size);layer.alpha_composite(patch,(x+(r-x-w)//2,y+(b-y-h)//2))
    base=np.array(old);new=np.array(layer);mask=(base[:,:,3]>0)&(new[:,:,3]>160)
    base[:,:,:3][mask]=new[:,:,:3][mask]
    result=Image.fromarray(base);assert result.getchannel('A').tobytes()==old.getchannel('A').tobytes()
    return result
def main(apply=False):
    OUT.mkdir(parents=True,exist_ok=True);DEST.mkdir(parents=True,exist_ok=True)
    (WORK/'runtime').mkdir(exist_ok=True)
    jobs=json.loads((WORK/'jobs.json').read_text());catalog=json.loads((WORK/'before/runtime-assets.json').read_text());lookup={a['target']:a for a in catalog['assets']}
    data=(ROOT/'Classes/Data/ItemData.cpp').read_text(encoding='utf-8-sig').split('itemIconTable_builtin[] = {')[1].split('//ITEM_GUN')[0]
    swordicons=[]
    for line in data.splitlines():
        value=line.split('//')[0].strip().rstrip(',')
        if re.fullmatch(r'[0-9 +*()-]+',value):swordicons.append(eval(value,{'__builtins__':{}},{}))
    assert len(swordicons)==35
    records=[];targets=[];atlases={}
    for job in jobs:
        source_path=WORK/f'source-{job["name"]}.png';tiles,_=extract(source_path,len(job['ids']),job['cols'])
        for n,tile in zip(job['ids'],tiles):
            gid=job['type']*35+n-1;old=Image.open(WORK/'before'/f'grid{gid}.png').convert('RGBA')
            im=paint(old,tile,148/64);path=WORK/'runtime'/f'grid{gid}.png';im.save(path)
            records.append(dict(id=n,type=job['type'],grid_id=gid,source=source_path.relative_to(ROOT).as_posix(),runtime=path.relative_to(ROOT).as_posix(),before=f'before/grid{gid}.png',alpha_sha256=hashlib.sha256(old.getchannel('A').tobytes()).hexdigest(),opaque_color_changed=int(np.count_nonzero(np.any(np.array(old)[:,:,:3]!=np.array(im)[:,:,:3],axis=2)&(np.array(old)[:,:,3]>0)))))
            targets.append(dict(target=f'res/grid_items-grid{gid}.png',source=path.relative_to(ROOT).as_posix()))
            icon=512+n-1 if job['type']==1 else swordicons[n-1];aid=icon//64
            if aid not in atlases:
                a=lookup[f'res/i{aid}.png'];backup=WORK/'before'/f'i{aid}.png'
                if not backup.exists():Image.open(ROOT/a.get('original_source',a['source'])).convert('RGBA').save(backup)
                atlases[aid]=Image.open(backup).convert('RGBA')
            x=(1+icon%8*33)*8;y=(1+(icon%64)//8*33)*8
            oldicon=atlases[aid].crop((x,y,x+256,y+256))
            # Differently angled sword references must never repaint the fixed icon mask.
            newicon=oldicon if job['type']==0 else paint(oldicon,tile,4)
            atlases[aid].paste(newicon,(x,y));records[-1].update(icon=icon,atlas=f'res/i{aid}.png',icon_rect=[x,y,256,256])
    assert len(records)==48 and len({r['grid_id'] for r in records})==48
    for aid,im in atlases.items():
        path=WORK/'runtime'/f'i{aid}.png';im.save(path);targets.append(dict(target=f'res/i{aid}.png',source=path.relative_to(ROOT).as_posix()))
    (WORK/'manifest.json').write_text(json.dumps(dict(records=records,targets=targets,scope='material colors only; exact existing alpha, grips and geometry'),indent=2))
    # Explicit before/after evidence at equal magnification, no per-window fit.
    font=ImageFont.truetype(str(ROOT/'Resources/fonts/Pretendard-Medium.otf'),24)
    chosen=[(1,n) for n in [11,17,22,27,32,35]]+[(0,n) for n in [16,23,25,32,34,35]]
    sheet=Image.new('RGB',(2160,1180),'#23313c');draw=ImageDraw.Draw(sheet)
    draw.text((20,12),'채색·입체감 보완 · 각 항목 왼쪽 이전 / 오른쪽 수정 · 크기 동일',font=font,fill='#ffe0a2')
    for i,(kind,n) in enumerate(chosen):
        gid=kind*35+n-1;ox=i%6*360;oy=58+i//6*550
        draw.text((ox+12,oy),f'{"총" if kind else "검"} ID {n:02d}',font=font,fill='white')
        for col,base in enumerate([WORK/'before',WORK/'runtime']):
            im=Image.open(base/f'grid{gid}.png').convert('RGBA');im=im.crop(im.getbbox())
            im=im.resize((round(im.width*64/148*1.65),round(im.height*64/148*1.65)),Image.Resampling.NEAREST)
            sheet.paste(im,(ox+col*180+(180-im.width)//2,oy+50+(440-im.height)//2),im)
    sheet.save(OUT/'before-after.png')
    (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>무기 채색·입체감 보완</title><style>body{background:#23313c;color:white;font-family:sans-serif}img{width:100%;image-rendering:pixelated}</style><h1>총25종 · 검23종 채색 보완</h1><p>크기·그리드·실루엣 유지 / 각 항목 왼쪽 이전, 오른쪽 수정</p><img src="before-after.png">',encoding='utf-8')
    if apply:
        sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
        from optimize_images import encode
        current=runtime_assets.load();active={a['target']:a for a in current['assets']};proof=[]
        for t in targets:
            src=ROOT/t['source'];dest=DEST/src.name;shutil.copy2(src,dest)
            a,p=encode(dict(target=t['target'],source=dest.relative_to(ROOT).as_posix()));active[t['target']]=a;proof.append(p)
        current['assets']=list(active.values());runtime_assets.save(current);runtime_assets.stage(ROOT/'Resources')
        (OUT/'install.json').write_text(json.dumps(dict(applied=True,targets=[t['target'] for t in targets],gun_count=25,sword_count=23,alpha_unchanged=True),indent=2))
        (OUT/'encoding-proof.json').write_text(json.dumps(proof,indent=2))
    print(f'PASS48 material passes, exact original alpha;{len(targets)} selected resources;applied={apply}')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--apply',action='store_true');main(p.parse_args().apply)
