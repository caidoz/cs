"""Publish imagegen material colors with exact body silhouettes and shared scale."""
from pathlib import Path
import argparse,json,re,sys,shutil
import numpy as np
from PIL import Image,ImageDraw,ImageFont
from build_weapon_volume import paint
from review_natural_source_growth import extract
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/equipment/body-volume-v2-20261220'
OUT=ROOT/'output/body-volume-v2-20261220'
DEST=ROOT/'asset_library/production/body-volume-v2-20261220'

def density():
    text=(ROOT/'Classes/Data/NativeArtworkScaleReference.h').read_text(encoding='utf-8-sig')
    return [float(v) for v in re.findall(r'([0-9.]+)f',text.split('GearDensity[225]={')[1].split('};')[0])]

def main(apply=False):
    OUT.mkdir(parents=True,exist_ok=True);DEST.mkdir(parents=True,exist_ok=True)
    (WORK/'runtime').mkdir(exist_ok=True);(WORK/'art').mkdir(exist_ok=True)
    entries=json.loads((WORK/'catalog.json').read_text());dens=density()
    tiles={g:extract(WORK/f'source-{g}.png',24,8)[0] for g in ['helm','armor','gloves','pants','boots']}
    atlases={aid:Image.open(WORK/'before'/f'i{aid}.png').convert('RGBA') for aid in [3,4,5,9]}
    records=[];targets=[]
    for e in entries:
        gid=e['grid'];tile=tiles[e['group']][e['cell']];tile.save(WORK/'art'/f'grid{gid}.png')
        old=Image.open(WORK/'before'/f'grid{gid}.png').convert('RGBA');im=paint(old,tile,1/(.433333333*.59*dens[gid]))
        path=WORK/'runtime'/f'grid{gid}.png';im.save(path)
        target=e['grid_target'];targets.append(dict(target=target,source=path.relative_to(ROOT).as_posix()))
        aid=e['item']//64;x=(1+e['item']%8*33)*8;y=(1+(e['item']%64)//8*33)*8
        icon=atlases[aid].crop((x,y,x+256,y+256));newicon=paint(icon,tile,4);atlases[aid].paste(newicon,(x,y))
        before=np.array(old);after=np.array(im);opaque=before[:,:,3]>0
        fraction=float(np.count_nonzero(np.any(before[:,:,:3]!=after[:,:,:3],axis=2)&opaque)/np.count_nonzero(opaque))
        records.append(dict(e,source=path.relative_to(ROOT).as_posix(),atlas=f'res/i{aid}.png',icon_rect=[x,y,256,256],changed_fraction=fraction))
    for aid,im in atlases.items():
        path=WORK/'runtime'/f'i{aid}.png';im.save(path);targets.append(dict(target=f'res/i{aid}.png',source=path.relative_to(ROOT).as_posix()))
    assert len(records)==120 and len(targets)==124
    (WORK/'manifest.json').write_text(json.dumps(dict(records=records,targets=targets,scope='generated material colors only; exact alpha and dimensions'),indent=2))
    preview(records,dens)
    if apply:
        sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
        from optimize_images import encode
        catalog=runtime_assets.load();active={e['target']:e for e in catalog['assets']};proof=[]
        for t in targets:
            src=ROOT/t['source'];dest=DEST/src.name;shutil.copy2(src,dest)
            entry,check=encode(dict(target=t['target'],source=dest.relative_to(ROOT).as_posix()));active[t['target']]=entry;proof.append(check)
        catalog['assets']=list(active.values());runtime_assets.save(catalog);runtime_assets.stage(ROOT/'Resources')
        (OUT/'encoding-proof.json').write_text(json.dumps(proof,indent=2))
        (OUT/'install.json').write_text(json.dumps(dict(targets=[t['target'] for t in targets],items=120,exact_alpha=True),indent=2))
    print(f'PASS120 body color passes;124 targets;minimum color coverage={min(r["changed_fraction"] for r in records):.3f};applied={apply}')

def preview(records,dens):
    font=ImageFont.truetype(str(ROOT/'Resources/fonts/Pretendard-Medium.otf'),22)
    names=['로빈','디아나','맥스'];slots=['머리','상의','장갑·반지','하의','신발']
    def drawgear(sheet,e,x,y,before=False,zoom=1.5):
        im=Image.open(WORK/('before' if before else 'runtime')/f'grid{e["grid"]}.png').convert('RGBA')
        box=im.getbbox();im=im.crop(box);z=.433333333*.59*dens[e['grid']]*zoom
        im=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
        sheet.paste(im,(x+(160-im.width)//2,y+(185-im.height)//2),im)
    for hero,name in enumerate(names):
        sheet=Image.new('RGB',(1440,1230),'#23313c');d=ImageDraw.Draw(sheet)
        d.text((20,12),f'{name} · 무기 제외 40종 · 기존 1×2 유지',font=font,fill='#ffe0a2')
        for i,e in enumerate(r for r in records if (r['type']-3)%3==hero):
            x=i%8*180+10;y=i//8*230+60
            d.rectangle((x+31,y+4,x+127,y+196),outline='#668489',width=2);d.line((x+31,y+100,x+127,y+100),fill='#40535e')
            drawgear(sheet,e,x,y+8)
            d.text((x+4,y+200),f'{slots[i//8]} {e["detail"]+1:02d}',font=font,fill='white')
        sheet.save(OUT/f'hero-{hero+1}.png')
    sheet=Image.new('RGB',(1920,1100),'#23313c');d=ImageDraw.Draw(sheet)
    d.text((20,12),'재질·입체감 보강 · 각 쌍 왼쪽 이전 / 오른쪽 수정 · 동일 배율',font=font,fill='#ffe0a2')
    selected=[next(e for e in records if e['type']==t and e['detail']==n) for t,n in [(3,5),(4,5),(5,4),(6,4),(7,7),(8,2),(9,6),(10,3),(11,7),(12,0),(13,5),(14,6),(15,7),(16,6),(17,3)]]
    for i,e in enumerate(selected):
        x=i%5*384;y=i//5*340+55
        d.text((x+10,y),f'{names[(e["type"]-3)%3]} · {slots[(e["type"]-3)//3]} {e["detail"]+1}',font=font,fill='white')
        drawgear(sheet,e,x+20,y+60,True,2.5);drawgear(sheet,e,x+204,y+60,False,2.5)
    sheet.save(OUT/'before-after.png')
    (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>장비 120종 채색 보강</title><style>body{background:#23313c;color:white;font-family:sans-serif;margin:24px}img{width:100%;max-width:1920px;image-rendering:pixelated}</style><h1>무기와 같은 재질·입체감 · 장비 120종</h1><p>각 쌍 왼쪽 이전 / 오른쪽 수정. 크기·외곽선·1×2 점유 유지.</p><img src="before-after.png">'+''.join(f'<h2>{n} 40종</h2><img src="hero-{i+1}.png">' for i,n in enumerate(names)),encoding='utf-8')

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--apply',action='store_true');main(p.parse_args().apply)
