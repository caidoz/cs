"""Authored fixed sword stages, with largest-member calibration per stage.

Latest footprint directions supersede the previous automatic-alpha footprint
proposal and its universal height monotonicity across differently shaped stages.
"""
from pathlib import Path
import csv,hashlib,json,math
import numpy as np
from PIL import Image,ImageDraw,ImageFont
from prepare_fixed_sword_stages import ROOT,WORK,OLD,FONT,shape,TARGETS
from review_natural_source_growth import extract
from build_dual_growth_swords import measure,resized

OUT=ROOT/'output/sword-fixed-stages-20261220'
CELL=64

def permitted(n,art):
    c,r,active=shape(n);allowed=np.zeros((r*CELL,c*CELL),dtype=bool)
    for x,y in active:allowed[y*CELL:(y+1)*CELL,x*CELL:(x+1)*CELL]=True
    if art.width>c*CELL-4 or art.height>r*CELL-4:return None
    # Fixed authored geometry, same baseline for rectangles. A T uses a crown
    # anchored at the top so it does not drift into the usable lower side holes.
    left=(c*CELL-art.width)//2;top=2 if n==21 else r*CELL-art.height-2
    alpha=np.array(art.getchannel('A'))>0
    if not np.all(allowed[top:top+art.height,left:left+art.width][alpha]):return None
    return left,top

def main(source_override=None,authored_heights=None):
    OUT.mkdir(parents=True,exist_ok=True)
    if source_override is None:
        sources={n:Image.open(OLD/'art'/f'w0_{n}.png').convert('RGBA') for n in range(1,16)}
        for star,ids in [(4,list(range(16,23))),(5,list(range(23,30))),(6,list(range(30,36)))]:
            tiles,_=extract(WORK/f'source-stage-{star}.png',len(ids),len(ids))
            for n,im in zip(ids,tiles):sources[n]=im;im.save(WORK/'extracted'/f'w0_{n}.png')
        compact,_=extract(WORK/'compact-five-source.png',5,5)
        for n,im in zip([16,17,19,20,22],compact):sources[n]=im;im.save(WORK/'extracted'/f'w0_{n}.png')
    else:
        assert set(source_override)==set(range(1,36))
        sources=dict(source_override)
        for n,im in sources.items():im.save(WORK/'extracted'/f'w0_{n}.png')
    for n in range(1,36):
        correction=WORK/'corrections'/f'w0_{n}.png'
        if correction.exists():sources[n]=Image.open(correction).convert('RGBA')
    # Physical authoring precedes the single largest-member calibration for a
    # stage. The uniform scalar for that stage is then frozen across its members.
    authored={n:(resized(sources[n],authored_heights[n]) if authored_heights else sources[n] if n<=15 else resized(sources[n],TARGETS[n][1])) for n in range(1,36)}
    groups=[list(range(1,11)),list(range(11,16)),[16,17,19,20,22],[18],[21],[23,24,25,27,28,29],[26],list(range(30,36))]
    arts={};calibrations=[]
    for ids in groups:
        # Within an ordinary stage, physical body authoring still increases
        # height and painted area. The final whole-stage calibration preserves
        # that progression instead of making every member fill its whole card.
        if len(ids)>1:
            previous_h=previous_a=previous_c=0
            for n in ids:
                h=max(authored[n].height,previous_h+3)
                while True:
                    im=resized(sources[n],h);a,coverage=measure(im)
                    if a>previous_a*1.03 and coverage>previous_c*1.03:break
                    h+=1
                authored[n]=im;previous_h,previous_a,previous_c=im.height,a,coverage
        c,r,_=shape(ids[0]);factor=min((c*CELL-4)/max(authored[n].width for n in ids),(r*CELL-4)/max(authored[n].height for n in ids))
        # Author the stage's largest member at its agreed maximum. One common
        # physical multiplier applies to every ordinary member of that stage.
        while True:
            trial={n:resized(authored[n],max(1,math.floor(authored[n].height*factor))) for n in ids}
            if all(permitted(n,im) is not None for n,im in trial.items()):break
            factor*=.995
        arts.update(trial);calibrations.append(dict(ids=ids,common_stage_scale=factor,reference='largest member within authored stage',maximum=[c,r]))
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        stars={int(row['id']):int(row['star'])//100 for row in csv.DictReader((ln for ln in f if not ln.startswith('#')),delimiter='\t')}
    rows=[]
    for n in range(1,36):
        art=arts[n];c,r,occupied=shape(n);left,top=permitted(n,art);a,coverage=measure(art)
        grid=Image.new('RGBA',(c*CELL,r*CELL));grid.paste(art,(left,top))
        art.save(WORK/'art'/f'w0_{n}.png');grid.save(WORK/'grid'/f'w0_{n}.png')
        row=dict(id=n,native_star=stars[n-1],width=art.width,height=art.height,opaque_pixels=a,alpha_coverage_area=coverage,
                 cols=c,rows=r,occupied=occupied,occupied_cells=len(occupied),empty_cells=c*r-len(occupied),left=left,top=top,
                 art_sha256=hashlib.sha256(art.tobytes()).hexdigest(),source_aspect=sources[n].width/sources[n].height,
                 authored_footprint=True)
        assert abs(art.width/art.height/(sources[n].width/sources[n].height)-1)<.05
        assert grid.crop((left,top,left+art.width,top+art.height)).tobytes()==art.tobytes()
        rows.append(row)
    assert [r['occupied_cells'] for r in rows]==[2]*10+[3]*5+[4,4,4,4,4,5,4]+[6,6,6,5,6,6,6]+[8]*6
    for ids in groups:
        for a,b in zip(ids,ids[1:]):
            assert rows[b-1]['height']>rows[a-1]['height'] and rows[b-1]['opaque_pixels']>rows[a-1]['opaque_pixels'],(a,b)
    (WORK/'manifest.json').write_text(json.dumps(rows,indent=2),encoding='utf-8')
    (WORK/'stage-calibrations.json').write_text(json.dumps(calibrations,indent=2),encoding='utf-8')
    render(rows,[list(range(i,min(i+7,35))) for i in range(0,35,7)],'swords-grid.png',False)
    render(rows,[[i for i,r in enumerate(rows) if r['native_star']==s] for s in range(1,7)],'swords-by-star.png',True)
    with (OUT/'measurements.csv').open('w',encoding='utf-8-sig',newline='') as f:
        keys=['id','native_star','cols','rows','occupied_cells','width','height','opaque_pixels']
        writer=csv.DictWriter(f,fieldnames=keys,extrasaction='ignore');writer.writeheader();writer.writerows(rows)
    table=''.join(f'<tr><td>{r["id"]:02}</td><td>{r["native_star"]}성</td><td>{r["cols"]}×{r["rows"]}</td><td>{r["occupied_cells"]}</td><td>{r["width"]}×{r["height"]}</td><td>{r["opaque_pixels"]:,}</td></tr>' for r in rows)
    (OUT/'index.html').write_text('''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>검 35종 · 성급별 규격 수정</title><style>body{background:#20343f;color:#e9e1cc;margin:0;font:17px sans-serif}nav{position:sticky;top:0;background:#20343ff2;padding:17px;display:flex;gap:24px}a{color:#ffe4a1}h1,h2,p{margin:20px}p{line-height:1.6}img{width:100%;height:auto;display:block}table{border-collapse:collapse;margin:20px}td,th{padding:8px 18px;border-bottom:1px solid #587482}section{scroll-margin-top:64px}</style><nav><a href="#stars">성급별 비교</a><a href="#ids">ID 순서</a><a href="#counts">칸 수 표</a><a href="../../content/swords/fixed-stages-v9-20261220/README.md">원화·프롬프트</a></nav><h1>검 35종 · 지정 규격 반영</h1><p>1·2성 1×2 / 3성 1×3 / 4성 일반 2×2 / 5성 일반 2×3 / 6성 2×4<br>ID18: 1×4 · ID21: 상단 3칸 + 중앙 손잡이 2칸, 총 5칸 · ID26: 1×5</p><p>규격은 각 성급에서 가장 큰 검을 기준으로 정했습니다. 모든 그림은 같은 표시 배율이며, 성급 안에서도 그림을 매번 같은 크기로 확대하지 않았습니다. 특수한 긴 검과 T자 검은 지정된 별도 규격입니다.</p><p>현재는 검 이미지·그리드 비교안입니다. 게임 보드·실행 리소스는 변경하지 않았습니다.</p><section id="stars"><h2>성급별 한 줄 비교</h2><a href="swords-by-star.png">원본 열기</a><img src="swords-by-star.png"></section><section id="ids"><h2>ID 01→35</h2><a href="swords-grid.png">원본 열기</a><img src="swords-grid.png"></section><section id="counts"><h2>점유 규격과 실제 그림 측정값</h2><a href="measurements.csv">CSV</a><table><tr><th>ID</th><th>성급</th><th>그리드</th><th>점유 칸</th><th>그림 크기(px)</th><th>불투명 면적</th></tr>'''+table+'</table></section>',encoding='utf-8')
    checks=dict(passed=True,items=35,authored_footprints=True,exact_requested_shapes=True,no_art_outside_mask=True,native_aspects_preserved=True,
                calibration='one shared physical scale per stage, anchored to largest member; explicit special shapes separate',runtime_modified=False,
                universal_height_growth_superseded_by_explicit_stage_shapes=True,footprints=[dict(id=r['id'],cols=r['cols'],rows=r['rows'],cells=r['occupied_cells']) for r in rows])
    (OUT/'checks.json').write_text(json.dumps(checks,indent=2),encoding='utf-8')
    print(json.dumps(dict(output=str(OUT),sizes=[(r['id'],r['width'],r['height'],r['opaque_pixels']) for r in rows],calibrations=calibrations),indent=2))

def render(rows,groups,filename,by_star):
    slot=280;head=150;gap=130
    heights=[max(rows[i]['rows']*CELL for i in group)+gap for group in groups]
    image=Image.new('RGBA',(slot*7,head+sum(heights)+16),'#2b414e');d=ImageDraw.Draw(image)
    title=ImageFont.truetype(str(FONT),35);label=ImageFont.truetype(str(FONT),23);small=ImageFont.truetype(str(FONT),20)
    d.text((20,18),'검 35종 · 성급별 최대 규격 반영',font=title,fill='#ffe4a1')
    d.text((20,68),'1칸=64px · 그림은 동일 배율 · 지정한 점유 칸 수와 성급 표시',font=label,fill='#d3e3ea')
    d.text((20,105),'ID18 1×4 / ID21 T자 5칸 / ID26 1×5 · 빗금은 비어 있는 칸',font=small,fill='#adc9d5')
    for row,group in enumerate(groups):
        baseline=head+sum(heights[:row+1])-114
        for col,i in enumerate(group):
            r=rows[i];ox=col*slot;left=ox+(slot-r['cols']*CELL)//2;top=baseline-r['rows']*CELL;active={tuple(p) for p in r['occupied']}
            for y in range(r['rows']):
                for x in range(r['cols']):
                    xx=left+x*CELL;yy=top+y*CELL
                    if (x,y) in active:d.rectangle((xx,yy,xx+CELL-1,yy+CELL-1),fill='#152c39',outline='#9ab7c5',width=2)
                    else:
                        d.rectangle((xx,yy,xx+CELL-1,yy+CELL-1),fill='#2d4552',outline='#3e5968')
                        for k in range(-CELL,CELL,12):d.line((xx+max(0,k),yy+max(0,-k),xx+min(CELL,k+CELL),yy+min(CELL,CELL-k)),fill='#4b6472')
            image.alpha_composite(Image.open(WORK/'grid'/f'w0_{r["id"]}.png').convert('RGBA'),(left,top));d=ImageDraw.Draw(image)
            d.text((ox+12,baseline+8),f'ID{r["id"]:02} · {r["native_star"]}성 '+('★'*r['native_star']),font=label,fill='#ffe4a1')
            d.text((ox+12,baseline+39),f'{r["cols"]}×{r["rows"]} · 점유 {r["occupied_cells"]}칸',font=label,fill='#ffffff')
            d.text((ox+12,baseline+71),f'그림 {r["width"]}×{r["height"]}px',font=small,fill='#bcd5e1')
    image.convert('RGB').save(OUT/filename)

if __name__=='__main__':main()
