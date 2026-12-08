"""Promote the closed facades paired with the selected 19 interiors."""
from pathlib import Path
import hashlib
import json
import re
import shutil
import subprocess
import sys
from PIL import Image
from promote_wheel_materials import material_wheel

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'asset_library/work/castle-exterior-runtime-20261128'


def main():
    for n in range(1,20):
        with Image.open(WORK/f'exterior-{n:02d}-original.png') as check:
            check.verify()
    out = WORK / 'runtime-exports'
    backup = WORK / 'previous-production'
    out.mkdir(exist_ok=True)
    backup.mkdir(exist_ok=True)
    catalog = json.loads((ROOT / 'content/runtime-assets.json').read_text())
    entries = {a['target']:a for a in catalog['assets']}
    header = ROOT / 'Classes/Data/PortraitCastleArt.h'
    text = header.read_text(encoding='utf-8')
    sizes = re.search(r'Sizes\[Count\]=\{(.*?)\};',text)
    widths = [int(w) for w,h in re.findall(r'\{(\d+),(\d+)\}',sizes.group(1))]
    assert len(widths)==19
    # Four late-stage wooden wheels must remain distinct, not intersect each other.
    wheel_sizes = [50 if n == 0 else round(w*.20) for n,w in enumerate(widths)]
    # Initial deck-top estimates for the compact chassis; confirm in native captures.
    deck_ratios = [.13,.14,.10,.085,.095,.085,.09,.08,.08,.08,.08,.08,.08,.08,.08,.08,.08,.08,.08]
    deck_pixels = [round(w*r) for w,r in zip(widths,deck_ratios)]
    wheel_source = ROOT / entries['res/portrait-wheel-01.png'].get('original_source', entries['res/portrait-wheel-01.png']['source'])
    wheel = Image.open(wheel_source).convert('RGBA')
    wheel.crop(wheel.getchannel('A').getbbox()).save(WORK/'selected-wooden-wheel-source.png')
    wheel = Image.open(WORK/'selected-wooden-wheel-source.png').convert('RGBA')
    report = []
    new_sizes = []
    def promote(dest):
        name = dest.name
        entry = entries.get('res/'+name)
        if entry:
            master = ROOT / entry.get('original_source',entry['source'])
            old = backup/name
            if not old.exists():shutil.copy2(master,old)
            shutil.copy2(dest,master)
        else:
            subprocess.run([sys.executable,str(ROOT/'tools/assets/runtime_assets.py'),'add',str(dest),'--name',name],check=True,cwd=ROOT)
            master = ROOT/'asset_library/production'/name
        return {'master':master.relative_to(ROOT).as_posix(),'master_sha256':hashlib.sha256(master.read_bytes()).hexdigest()}
    for n,width in enumerate(widths,1):
        src=WORK/f'exterior-{n:02d}-original.png'
        original=Image.open(src).convert('RGBA')
        bbox=original.getchannel('A').point(lambda a:255 if a>=100 else 0).getbbox()
        assert bbox and original.getchannel('A').getextrema()[0]==0
        im=original.crop(bbox)
        # One scale factor; display height follows native body aspect ratio.
        display_h=round(im.height*width/im.width)
        target=(width*2,round(im.height*width*2/im.width))
        dest=out/f'portrait-castle-{n:02d}.png'
        im.resize(target,Image.Resampling.LANCZOS).save(dest)
        item={'stage':n,'runtime_name':'res/'+dest.name,'source':src.relative_to(ROOT).as_posix(),
              'source_sha256':hashlib.sha256(src.read_bytes()).hexdigest(),'alpha_trim':bbox,
              'export_size':target,'display_size':[width,display_h],**promote(dest)}
        item['deck_contact_pixels']=deck_pixels[n-1]
        wheel_dest=out/f'portrait-wheel-{n:02d}.png'
        diameter=wheel_sizes[n-1]
        if n==1:wheel.resize((round(wheel.width*diameter/wheel.height),diameter),Image.Resampling.LANCZOS).save(wheel_dest)
        else:material_wheel(n-1,(round(wheel.width*diameter/wheel.height),diameter)).save(wheel_dest)
        item['wheel']={'runtime_name':'res/'+wheel_dest.name,**promote(wheel_dest)}
        report.append(item)
        new_sizes.append('{'+str(width)+','+str(display_h)+'}')
    text=text[:sizes.start(1)]+','.join(new_sizes)+text[sizes.end(1):]
    wheel_block=re.search(r'WheelPixels\[Count\]=\{(.*?)\}',text)
    text=text[:wheel_block.start(1)]+','.join(map(str,wheel_sizes))+text[wheel_block.end(1):]
    deck_block=re.search(r'DeckPixels\[Count\]=\{(.*?)\}',text)
    text=text[:deck_block.start(1)]+','.join(map(str,deck_pixels))+text[deck_block.end(1):]
    # Names follow the selected architectural series rather than retired motifs.
    names=['새싹 마차','돌문 성채','청동 돔 성','장인의 성','용광로 성','파수탑 성','증기기관 성','강철 성채','서고 성','불꽃 요새','아치 성채','방패 성','자수정 동력성','청동 독수리 성','왕실 극장성','청동 왕궁','별보기 성','왕관 성채','사자왕의 성']
    literals=','.join('u8'+json.dumps(name,ensure_ascii=True) for name in names)
    start=re.search(r'Names\[Count\]=\{(.*?)\};',text)
    text=text[:start.start(1)]+literals+text[start.end(1):]
    header.write_text(text,encoding='utf-8')
    (WORK/'runtime-export-report.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print('Promoted all19 exterior bodies and wooden wheels; updated native aspect ratios and series names.')


if __name__=='__main__':main()
