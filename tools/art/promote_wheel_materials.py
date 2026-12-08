"""Reuse the already authored material ladder in the existing 19 wheel slots."""
from pathlib import Path
import argparse, hashlib, json, shutil
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
SHEET=Path(r'C:/Users/polyp/.codex/generated_images/01a0ad19-e9c6-79c3-9634-d83b8c4e5d36/exec-fc47a3cb-0bf1-44ab-b8f3-761257b91698.png')
TIERS=[0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9]

def material_wheel(index,size,sheet_path=SHEET):
    sheet=Image.open(sheet_path).convert('RGBA');tier=TIERS[index]
    w,h=sheet.width/5,sheet.height/2;x,y=tier%5,tier//5
    art=sheet.crop((round(x*w),round(y*h),round((x+1)*w),round((y+1)*h)))
    bounds=art.getchannel('A').getbbox();assert bounds
    art=art.crop(bounds);side=max(art.size);square=Image.new('RGBA',(side,side))
    square.alpha_composite(art,((side-art.width)//2,(side-art.height)//2))
    # The existing matte castle wheel fixes contrast; source hues remain authored.
    reference=Image.open(ROOT/'asset_library/production/portrait-wheel-01.png').convert('RGBA')
    def highlight(image):
        values=sorted(max(r,g,b) for r,g,b,a in image.getdata() if a>200)
        return values[int((len(values)-1)*.95)]
    gain=min(1.,highlight(reference)/max(1,highlight(square)))
    channels=list(square.split())
    for i in range(3):channels[i]=channels[i].point(lambda v:round(v*gain))
    return Image.merge('RGBA',channels).resize(size,Image.Resampling.LANCZOS)

def promote(sheet_path=SHEET):
    catalog_path=ROOT/'content/runtime-assets.json';catalog=json.loads(catalog_path.read_text(encoding='utf-8'))
    before_targets={a['target'] for a in catalog['assets']}
    backup=ROOT/'output/castle-effects-audit/previous-wheels';backup.mkdir(parents=True,exist_ok=True)
    report=[]
    for index in range(1,19): # Preserve the starter's exact authored wooden wheel.
        target=f'res/portrait-wheel-{index+1:02}.png';entry=next(a for a in catalog['assets'] if a['target']==target)
        master=ROOT/entry.get('original_source',entry['source']);size=Image.open(master).size
        if not (backup/master.name).exists():shutil.copy2(master,backup/master.name)
        material_wheel(index,size,sheet_path).save(master,optimize=True)
        entry.clear();entry.update(source=master.relative_to(ROOT).as_posix(),target=target)
        report.append(dict(stage=index+1,tier=TIERS[index],path=str(master.relative_to(ROOT)),size=list(size),sha256=hashlib.sha256(master.read_bytes()).hexdigest()))
    assert before_targets=={a['target'] for a in catalog['assets']}
    catalog_path.write_text(json.dumps(catalog,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
    (backup.parent/'wheel-materials.json').write_text(json.dumps(report,indent=2))
    print('Replaced 18 existing wheel masters; target names, count, starter, canvas sizes unchanged')

if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--sheet',type=Path,default=SHEET);a=p.parse_args();promote(a.sheet)
