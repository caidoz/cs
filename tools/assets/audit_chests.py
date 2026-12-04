"""Audit saved chest identities, final artwork and the three runtime ranges."""
from pathlib import Path
import json
import hashlib
from PIL import Image, ImageDraw, ImageFont

root=Path(__file__).resolve().parents[2]
assets=json.loads((root/'content/runtime-assets.json').read_text(encoding='utf-8'))['assets']
by_name={a['target']:a for a in assets}
shop=['브론즈','실버','크리스탈','아케인','로열','레전드']
entries=[];pixels=set();size=0
work=root/'asset_library/work/chest-catalog';work.mkdir(parents=True,exist_ok=True)
sheet=Image.new('RGB',(1080,960),'#17212c');draw=ImageDraw.Draw(sheet)
font=ImageFont.truetype('C:/Windows/Fonts/malgun.ttf',16)
for index in range(33):
    name=f'res/box{index}.png';asset=by_name[name]
    source=root/asset['source'];size+=source.stat().st_size
    with Image.open(source) as art:
        art=art.convert('RGBA');assert art.size==(1024,512),(name,art.size)
        fingerprint=hashlib.sha256(art.tobytes()).hexdigest()
        assert fingerprint not in pixels,('duplicate artwork',name)
        pixels.add(fingerprint)
        if index<19:
            group='castle';detail=f'BOX_CASTLE{index}';label=f'성별 상자 {index+1}';usage='기존 맵의 성별 상자'
        elif index<27:
            group='battle';detail=f'BOX_REWARD{index-19}';label=f'전투 보상 {index-18}';usage='전투 승리·지역 진행 보상'
        else:
            group='shop';detail=f'BOX_PAID{index-27}';label=f'{shop[index-27]} 보물상자';usage='보물상자 상점·패스 상자 보상'
            if index==27:usage+='·일일 무료 상자'
        entries.append(dict(file=name,index=index,item_detail=index+1,constant=detail,group=group,name=label,usage=usage))
        seam={19:499,21:500,22:489,27:488}.get(index,512)
        thumb=art.crop((0,0,seam,512));thumb.thumbnail((132,118))
        x=(index%6)*180;y=(index//6)*160
        sheet.paste(thumb,(x+(180-thumb.width)//2,y+4),thumb)
        draw.text((x+12,y+121),f'box{index}.png',fill='white',font=font)
        draw.text((x+12,y+140),label,fill='#b5c8d0',font=font)
report=dict(total=33,groups=dict(castle=19,battle=8,shop=6),unique_artwork=len(pixels),runtime_bytes=size,entries=entries)
(root/'content/chest-resources.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
sheet.save(work/'contact-sheet.png')
assert len([a for a in assets if a['target'].startswith('res/box') and a['target'][7:-4].isdigit()])==33
print(f'PASS 33 unique chest atlases: 19 castle + 8 battle + 6 shop; {size/2**20:.2f} MiB')
