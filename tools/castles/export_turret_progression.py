"""Export the selected 19-stage turret lineup from its single C++ contract.

All source art, immutable previous masters, prompts and review sheets stay in
the external library. Only used final masters are promoted; runtime copies are
published by optimize_images.py --apply followed by runtime_assets.py stage.
"""
from pathlib import Path
import argparse
import hashlib
import json
import re
import shutil
from PIL import Image, ImageDraw, ImageFont

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'asset_library/work/turret-progression-20261129'


def profiles():
    text=(ROOT/'Classes/Data/CastleTurretProgression.h').read_text(encoding='utf-8-sig')
    starter=re.search(r'^MERGE_STARTER_CANNON_PCT\t(\d+)\t',(ROOT/'content/balance.tsv').read_text(encoding='utf-8-sig'),re.M).group(1)
    text=text.replace('MERGE_STARTER_CANNON_PCT',starter)
    pattern=r'\{u8"([^"]+)",TurretAttack::(\w+),(\d+),(\d+),(\d+),(\d+),(\d+),(\d+),'
    rows=[]
    for i,values in enumerate(re.findall(pattern,text),1):
        name,kind,*numbers=values
        rows.append(dict(stage=i,name=name,kind=kind,**dict(zip(
            ('width','foot','shots','entry_percent','max_percent','ports'),map(int,numbers)))))
    assert len(rows)==19
    return rows


def export(promote=False):
    rows=profiles()
    reference_height=int(re.search(r'PreviewReferenceHeight=(\d+)',(ROOT/'Classes/Data/CastleTurretProgression.h').read_text(encoding='utf-8-sig')).group(1))
    catalog={a['target']:a for a in json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf-8'))['assets']}
    generated={a['stage']:a for a in json.loads((WORK/'generation.json').read_text(encoding='utf-8'))['images']}
    for name in ('source','previous','final'):
        (WORK/name).mkdir(parents=True,exist_ok=True)
    for row in rows:
        stage=row['stage'];name=f'portrait-turret-{stage:02}.png'
        entry=catalog['res/'+name];master=ROOT/entry.get('original_source',entry['source'])
        previous=WORK/'previous'/name
        if not previous.exists():shutil.copy2(master,previous)
        if stage in generated:
            source=WORK/'source'/f'{stage:02}-original.png'
            shutil.copy2(generated[stage]['source'],source)
            im=Image.open(source).convert('RGBA')
            box=im.getchannel('A').point(lambda a:255 if a>=100 else 0).getbbox()
            assert box and im.getchannel('A').getextrema()[0]==0
            im=im.crop(box);row['alpha_trim']=box
        else:
            source=previous;im=Image.open(source).convert('RGBA')
        if stage!=1:
            im=im.resize((row['width'],round(im.height*row['width']/im.width)),Image.Resampling.NEAREST)
        else:
            assert im.size==(336,96), 'Keep the articulated starter atlas intact'
        assert im.height<=reference_height, 'Update the common preview reference height with the selected lineup'
        final=WORK/'final'/name;im.save(final)
        row.update(source=source.relative_to(ROOT).as_posix(),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),
                   exported_size=im.size,final=final.relative_to(ROOT).as_posix(),master=master.relative_to(ROOT).as_posix(),
                   runtime='res/'+name)
        if promote:shutil.copy2(final,master)
    (WORK/'export.json').write_text(json.dumps(rows,ensure_ascii=False,indent=2),encoding='utf-8')
    gallery(rows)
    print(f'Exported 19 selected turrets; source aspect ratios preserved; promoted={promote}',flush=True)


def gallery(rows):
    font=ImageFont.truetype('C:/Windows/Fonts/malgun.ttf',21)
    small=ImageFont.truetype('C:/Windows/Fonts/malgun.ttf',17)
    sheet=Image.new('RGB',(2900,1800),'#101e29');draw=ImageDraw.Draw(sheet)
    for row in rows:
        i=row['stage']-1;x=i%5*580;y=i//5*450
        art=Image.open(ROOT/row['final']).convert('RGBA')
        if i==0:
            atlas=art;art=atlas.crop((0,0,112,96));art.alpha_composite(atlas.crop((112,0,224,96)))
            art.alpha_composite(atlas.crop((225,1,239,14)).resize((25,23),Image.Resampling.NEAREST),(10,19))
        draw.text((x+12,y+8),f'{i+1:02} {row["name"]}',font=font,fill='#fff4d6')
        draw.text((x+12,y+39),f'{row["width"]} x {art.height} / {row["shots"]} shots / {row["entry_percent"]}% > {row["max_percent"]}%',font=small,fill='#a0bed0')
        scaled=art.resize((art.width*2,art.height*2),Image.Resampling.NEAREST)
        sheet.paste(scaled,(x+(580-scaled.width)//2,y+435-scaled.height),scaled)
        draw.line((x+10,y+436,x+570,y+436),fill='#486477')
    sheet.save(WORK/'all-19-final.jpg',quality=94)


if __name__=='__main__':
    parser=argparse.ArgumentParser();parser.add_argument('--promote',action='store_true')
    export(parser.parse_args().promote)
