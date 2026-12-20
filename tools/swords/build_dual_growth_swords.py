"""Author each sword with strictly increasing painted area AND visible height.

No card dimensions enter the size calculation. Grids are inferred afterwards.
"""
from pathlib import Path
import csv,json,math,hashlib
from PIL import Image,ImageDraw,ImageFont
import numpy as np
import build_original_natural_swords as presentation
from review_natural_source_growth import extract

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/swords/guided-dual-growth-v8-20261220'
OUT=ROOT/'output/sword-guided-dual-growth-20261220'

def measure(image):
    alpha=np.array(image.getchannel('A'))
    return int(np.count_nonzero(alpha>160)),float(alpha.sum(dtype=np.uint64)/255)

def resized(source,height):
    image=source.resize((max(1,round(source.width*height/source.height)),height),Image.Resampling.NEAREST)
    return image.crop(image.getchannel('A').getbbox())

def focus_review(records):
    groups=[[14,15,16],[23,24,25],[33,34,35]]
    font=ImageFont.truetype(str(ROOT/'Resources/fonts/Pretendard-Medium.otf'),17)
    small=ImageFont.truetype(str(ROOT/'Resources/fonts/Pretendard-Medium.otf'),14)
    slot=max(240,max(records[n-1]['width']+30 for group in groups for n in group))
    heights=[max(records[n-1]['height'] for n in group)+90 for group in groups]
    image=Image.new('RGBA',(slot*3,70+sum(heights)),'#314551');draw=ImageDraw.Draw(image)
    draw.text((16,14),'같은 배율 · 실제 높이(H)와 불투명 픽셀 수(면적)',font=font,fill='#ffe5a1');top=70
    for group,height in zip(groups,heights):
        for i,n in enumerate(group):
            r=records[n-1];art=Image.open(WORK/'art'/f'w0_{n}.png').convert('RGBA')
            baseline=top+height-60
            image.alpha_composite(art,(i*slot+(slot-art.width)//2,baseline-art.height))
            draw=ImageDraw.Draw(image)
            draw.text((i*slot+10,baseline+7),f'ID{n:02d} '+('★'*r['native_star'])+f' H={r["height"]}',font=font,fill='#ffe5a1')
            draw.text((i*slot+10,baseline+31),f'면적={r["opaque_pixels"]:,}px',font=small,fill='#dae6ed')
        top+=height
    image.convert('RGB').save(OUT/'focused-body-proof.png')

def main():
    tiles,originals=extract(WORK/'source-atlas.png')
    override=WORK/'corrections'
    for i in range(35):
        path=override/f'w0_{i+1}.png'
        if path.exists():tiles[i]=Image.open(path).convert('RGBA')
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((line for line in f if not line.startswith('#')),delimiter='\t')}
    common_base=96/tiles[0].height
    arts=[];audit=[];previous_height=0;previous_opaque=previous_coverage=0
    for i,source in enumerate(tiles):
        star=stars[i];transition=i>0 and star>stars[i-1]
        height_floor=96 if not i else math.ceil(previous_height*(1.03 if transition else 1))+ (0 if transition else 1)
        growth=1.06 if transition else 1.002
        # Explicitly strengthen the weak neighboring bodies called out by the user.
        # A one-pixel numeric increase alone is insufficient for these comparisons.
        if i+1 in (24,25,34):
            height_floor=max(height_floor,math.ceil(previous_height*1.03));growth=max(growth,1.12)
        if i+1==16:
            height_floor=max(height_floor,math.ceil(previous_height*1.08));growth=max(growth,1.12)
        if i+1==15:growth=max(growth,1.06)
        if i+1==33:
            # The smaller wings must be offset by a genuinely larger blade body,
            # not merely a one-pixel numerical win over the preceding frame sword.
            height_floor=max(height_floor,math.ceil(previous_height*1.09));growth=max(growth,1.10)
        if i+1==35:
            height_floor=max(height_floor,math.ceil(previous_height*1.03));growth=max(growth,1.08)
        source_opaque,source_coverage=measure(source)
        target_opaque=previous_opaque*growth;target_coverage=previous_coverage*growth
        estimate=source.height*max(common_base,(target_opaque/source_opaque)**.5,(target_coverage/source_coverage)**.5)
        height=max(height_floor,int(estimate)-6)
        while True:
            image=resized(source,height);opaque,coverage=measure(image)
            if image.height>=height_floor and opaque>=target_opaque and coverage>=target_coverage:break
            height+=1
        if not i:image=resized(source,96);opaque,coverage=measure(image)
        assert not i or image.height>previous_height and opaque>previous_opaque and coverage>previous_coverage
        assert abs((image.width/image.height)/(source.width/source.height)-1)<.04
        arts.append(image)
        audit.append(dict(id=i+1,native_star=star,star_transition=transition,
            height=image.height,width=image.width,bounding_rectangle_area=image.width*image.height,
            opaque_pixels=opaque,alpha_coverage_area=coverage,
            height_step=image.height/previous_height if i else 1,
            area_step=coverage/previous_coverage if i else 1,
            source_aspect=source.width/source.height,
            source_sha256=hashlib.sha256(source.tobytes()).hexdigest(),
            corrected_original_design=(override/f'w0_{i+1}.png').exists()))
        previous_height=image.height;previous_opaque=opaque;previous_coverage=coverage
    presentation.WORK=WORK;presentation.OUT=OUT
    presentation.main(arts,keep_relative_sizes=True,background='#314551')
    records=json.loads((WORK/'manifest.json').read_text())
    for row,m in zip(records,audit):
        row.update(m)
        assert Image.open(WORK/'art'/f'w0_{row["id"]}.png').convert('RGBA').tobytes()==arts[row['id']-1].tobytes()
    (WORK/'manifest.json').write_text(json.dumps(records,indent=2))
    checks=json.loads((OUT/'checks.json').read_text())
    checks.update(passed=True,criterion='Both painted area and actual height increase at every adjacent ID',
        opaque_pixel_counts=[r['opaque_pixels'] for r in audit],
        alpha_coverage_areas=[r['alpha_coverage_area'] for r in audit],
        height_increases_at_all_34_transitions=True,area_increases_at_all_34_transitions=True,
        first_last_height_ratio=audit[-1]['height']/audit[0]['height'],
        first_last_area_ratio=audit[-1]['alpha_coverage_area']/audit[0]['alpha_coverage_area'],
        asset_size_authoring='Uniform source resampling to satisfy area plus height; native aspect retained',
        individual_size_normalization=True,per_card_fitting=False,per_window_fitting=False,
        common_display_scale=1.0)
    # Bound numeric compounding against the very old source catalog, not a card.
    # Source rectangles rotate 90 degrees: old rectangle width is upright height.
    legacy=json.loads((ROOT/'content/swords/sprites.json').read_text())
    first_rect,last_rect=legacy[0]['sourceRect'],legacy[-1]['sourceRect']
    fw,fh=first_rect[2]-first_rect[0],first_rect[3]-first_rect[1]
    lw,lh=last_rect[2]-last_rect[0],last_rect[3]-last_rect[1]
    checks['old_source_height_ratio']=lw/fw
    checks['old_source_rectangle_area_ratio']=lw*lh/(fw*fh)
    checks['natural_scale_guard']=(checks['first_last_height_ratio']<=lw/fw and
                                   checks['first_last_area_ratio']<=lw*lh/(fw*fh))
    checks['passed']=checks['natural_scale_guard']
    (OUT/'checks.json').write_text(json.dumps(checks,indent=2))
    (WORK/'dual-measurements.json').write_text(json.dumps(audit,indent=2))
    focus_review(records)
    with (OUT/'measurements.csv').open('w',encoding='utf-8-sig',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=['id','native_star','height','width','opaque_pixels','alpha_coverage_area','bounding_rectangle_area','height_step','area_step'])
        writer.writeheader();writer.writerows({key:r[key] for key in writer.fieldnames} for r in records)
    html=(OUT/'index.html').read_text(encoding='utf-8')
    html=html.replace('실제 높이가 계속 증가합니다.','실제 그림 면적과 높이가 모두 증가합니다. 성급 경계에는 추가 증가 폭을 두었습니다.')
    html=html.replace('<nav>','<nav><a href="#focus">지적한 구간 비교</a>')
    html=html.replace('<section id="art">','<section id="focus"><h2>지적한 구간: 높이와 그림 면적 비교</h2><p>각 그림의 H와 실제 불투명 픽셀 면적입니다. <a href="measurements.csv">35종 측정표</a></p><img src="focused-body-proof.png"></section><section id="art">')
    (OUT/'index.html').write_text(html,encoding='utf-8')
    print(json.dumps(dict(height_ratio=checks['first_last_height_ratio'],area_ratio=checks['first_last_area_ratio'],
        heights=[r['height'] for r in audit],areas=[r['opaque_pixels'] for r in audit]),indent=2))
    print(OUT/'index.html')
    assert checks['natural_scale_guard'],'Rejected: numeric monotonicity alone must not cause runaway physical sizes'

if __name__=='__main__':main()
