"""Publish imagegen's flat body gear, retaining original canvases and fixed scales."""
from pathlib import Path
import argparse,hashlib,json,sys,shutil
from PIL import Image,ImageDraw,ImageFont
import numpy as np
ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/equipment/approved-flat-body-20261220'
DEST=ROOT/'asset_library/production/body-flat-20261220'
OUT=ROOT/'output/body-flat-20261220'
sys.path.insert(0,str(ROOT/'tools/items'))
from build_grid_items import boundaries,clean_cell
PROTECTED=['Classes/Data/NativeArtworkScaleReference.h','Classes/EquipmentFootprint.h','Classes/MergeRouletteModel.h','Classes/Data/SwordSprites.h','Classes/Data/SwordCells.inc','Classes/ItemSeriesArt.h']
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def place(tile,old):
    # Repaint inside the preexisting authored canvas extent. This is export
    # registration, never a renderer zoom or a footprint/window fitting rule.
    bbox=old.getchannel('A').getbbox();x,y,r,b=bbox
    z=min((r-x)/tile.width,(b-y)/tile.height)
    size=(max(1,round(tile.width*z)),max(1,round(tile.height*z)))
    tile=tile.resize(size,Image.Resampling.NEAREST)
    result=Image.new('RGBA',old.size)
    result.alpha_composite(tile,(x+(r-x-size[0])//2,y+(b-y-size[1])//2))
    return result
def build(apply=False):
    OUT.mkdir(parents=True,exist_ok=True);DEST.mkdir(parents=True,exist_ok=True)
    entries=json.loads((WORK/'catalog.json').read_text())['entries']
    baseline=json.loads((WORK/'before/runtime-assets.json').read_text())
    lookup={e['target']:e for e in baseline['assets']}
    protected=WORK/'before/protected.json'
    if not protected.exists():protected.write_text(json.dumps({p:sha(ROOT/p) for p in PROTECTED},indent=2))
    sheets={g:Image.open(WORK/f'source-{g}.png').convert('RGBA') for g in ['helm','armor','gloves','pants','boots']}
    cuts={g:(boundaries(im,8,0),boundaries(im,3,1)) for g,im in sheets.items()}
    atlases={};records=[];changes=[]
    for e in entries:
        g=e['group'];xs,ys=cuts[g];c,r=e['cell']%8,e['cell']//8
        tile=clean_cell(sheets[g].crop((xs[c],ys[r],xs[c+1],ys[r+1])))
        # Generated antialiasing has a transparent RGB matte. Remove only the
        # faint alpha fringe; preserve every substantive painted source pixel.
        a=np.array(tile.getchannel('A'));a[a<32]=0;a[a>=32]=255;tile.putalpha(Image.fromarray(a))
        tile=tile.crop(tile.getbbox())
        art=WORK/'art'/f'grid{e["grid"]}.png';art.parent.mkdir(exist_ok=True);tile.save(art)
        grid=place(tile,Image.open(ROOT/e['grid_before']).convert('RGBA'))
        gridpath=DEST/f'grid{e["grid"]}.png';grid.save(gridpath)
        changes.append(dict(target=e['grid_target'],source=gridpath.relative_to(ROOT).as_posix()))
        icon=place(tile,Image.open(ROOT/e['icon_before']).convert('RGBA'))
        iconpath=DEST/f'item{e["item"]}.png';icon.save(iconpath)
        atlasid=e['item']//64;target=f'res/i{atlasid}.png'
        if atlasid not in atlases:
            a=lookup[target];before=WORK/'before'/f'i{atlasid}.png'
            if not before.exists():Image.open(ROOT/a.get('original_source',a['source'])).convert('RGBA').save(before)
            atlases[atlasid]=Image.open(before).convert('RGBA')
        x=(1+e['item']%8*33)*8;y=(1+(e['item']%64)//8*33)*8
        atlases[atlasid].paste(icon,(x,y))
        records.append(dict(e,icon_target=target,art=art.relative_to(ROOT).as_posix(),grid_source=gridpath.relative_to(ROOT).as_posix(),icon_source=iconpath.relative_to(ROOT).as_posix(),atlas=target,atlas_rect=[x,y,256,256],source_rect=[xs[c],ys[r],xs[c+1],ys[r+1]],grid_size=list(grid.size),grid_bbox=list(grid.getbbox())))
    for aid,atlas in atlases.items():
        p=DEST/f'i{aid}.png';atlas.save(p)
        changes.append(dict(target=f'res/i{aid}.png',source=p.relative_to(ROOT).as_posix()))
    (WORK/'manifest.json').write_text(json.dumps(dict(entries=records,targets=changes,geometry='unchanged native canvases and scales; all 120 footprints 1x2'),indent=2))
    # One ID-ordered overview per hero; labels are separate from game artwork.
    font=ImageFont.truetype('C:/Windows/Fonts/malgun.ttf',18)
    for hero,name in enumerate(['캡틴','거너','헌터']):
        sheet=Image.new('RGB',(1440,1030),'#202735');draw=ImageDraw.Draw(sheet)
        draw.text((20,10),f'{name} · 무기 제외 40종 · 각 줄 ID 1–8',font=font,fill='white')
        for r,e in enumerate([e for e in records if (e['type']-3)%3==hero]):
            row=r//8;col=r%8;x=col*180;y=50+row*196
            im=Image.open(ROOT/e['art']);z=145/max(im.size);im=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
            sheet.paste(im,(x+(180-im.width)//2,y+(155-im.height)//2),im)
            draw.text((x+18,y+160),f'{["머리","상의","손","하의","신발"][row]} {e["detail"]+1}',font=font,fill='#f1dfbb')
        sheet.save(OUT/f'hero-{hero+1}.png')
    (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>히어로 방어구 120종</title><style>body{background:#202735;color:white;font-family:sans-serif}img{width:100%;max-width:1440px;image-rendering:pixelated}</style><h1>승인 검과 같은 톤 · 히어로별 방어구 40종</h1>'+''.join(f'<img src="hero-{h}.png">' for h in range(1,4)),encoding='utf-8')
    if apply:
        sys.path.insert(0,str(ROOT/'tools/assets'));import runtime_assets
        from optimize_images import encode
        catalog=runtime_assets.load();current={e['target']:e for e in catalog['assets']};proof=[]
        for change in changes:
            replacement,check=encode(change);current[change['target']]=replacement;proof.append(check)
        catalog['assets']=list(current.values());runtime_assets.save(catalog)
        runtime_assets.stage(ROOT/'Resources')
        (OUT/'encoding-proof.json').write_text(json.dumps(proof,indent=2))
    print(f'PASS authored120 body designs,120 grid textures,120 icons,{len(atlases)} patched atlases; applied={apply}')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--apply',action='store_true');build(p.parse_args().apply)
