"""Render the authored three weapon catalogs as three comparable grid sheets.

Presentation only: no artwork resizing, runtime geometry or game data writes.
"""
from pathlib import Path
import csv,hashlib,json
import numpy as np
from PIL import Image,ImageDraw,ImageFont

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/weapon-grid-sheets-20261220'
CELL=64
FONT=ROOT/'Resources/fonts/Pretendard-Medium.otf'
FAMILIES=[('swords','검',0,ROOT/'content/swords/guided-dual-growth-v8-20261220'),
          ('guns','총',1,ROOT/'content/weapons/dual-growth-v3-20261220/guns'),
          ('boomerangs','부메랑',2,ROOT/'content/weapons/dual-growth-v3-20261220/boomerangs')]

def main():
    OUT.mkdir(parents=True,exist_ok=True)
    catalogs={family:json.loads((base/'manifest.json').read_text(encoding='utf-8')) for family,_,_,base in FAMILIES}
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        native_stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((ln for ln in f if not ln.startswith('#')),delimiter='\t')}
    # Same cell, column slots, baselines and export extent across all three.
    slot=max(288,max(r['cols']*CELL for rows in catalogs.values() for r in rows)+40)
    row_heights=[max(r['rows']*CELL for rows in catalogs.values() for r in rows[start:start+7])+150 for start in range(0,35,7)]
    header=174;size=(slot*7,header+sum(row_heights)+22)
    title=ImageFont.truetype(str(FONT),43);subtitle=ImageFont.truetype(str(FONT),27)
    label=ImageFont.truetype(str(FONT),28);countfont=ImageFont.truetype(str(FONT),34)
    starsfont=ImageFont.truetype(str(FONT),24);detail=ImageFont.truetype(str(FONT),23)
    summary=[]
    for family,name,t,base in FAMILIES:
        rows=catalogs[family];assert [r['id'] for r in rows]==list(range(1,36))
        image=Image.new('RGBA',size,'#263b47');draw=ImageDraw.Draw(image)
        draw.text((24,20),f'{name} 35종 · 그리드 · 점유 칸 수 · 성급',font=title,fill='#ffe4a1')
        draw.text((24,81),'ID 01 → 35 / 세 종류 모두 동일 배율 · 1칸 = 64px',font=subtitle,fill='#dce7ec')
        draw.text((24,122),'테두리 칸 = 점유 / 빗금 칸 = 비어 있음 · 이미지에 맞춰 산정한 그리드 비교안',font=detail,fill='#afc9d5')
        for i,r in enumerate(rows):
            assert r['native_star']==native_stars[t*35+r['id']-1]
            occupied={tuple(p) for p in r['occupied']};assert len(occupied)==r['occupied_cells']
            grid=Image.open(base/'grid'/f'w{t}_{r["id"]}.png').convert('RGBA')
            art=Image.open(base/'art'/f'w{t}_{r["id"]}.png').convert('RGBA')
            assert grid.size==(r['cols']*CELL,r['rows']*CELL)
            assert art.size==(r['width'],r['height'])
            assert hashlib.sha256(art.tobytes()).hexdigest()==r['art_sha256']
            assert grid.crop((r['left'],r['top'],r['left']+art.width,r['top']+art.height)).tobytes()==art.tobytes()
            ys,xs=np.where(np.array(grid.getchannel('A'))>0)
            assert {(int(x//CELL),int(y//CELL)) for x,y in zip(xs,ys)}==occupied
            ox=i%7*slot;row=i//7;baseline=header+sum(row_heights[:row+1])-136
            left=ox+(slot-grid.width)//2;top=baseline-grid.height
            for y in range(r['rows']):
                for x in range(r['cols']):
                    xx=left+x*CELL;yy=top+y*CELL
                    if (x,y) in occupied:
                        draw.rectangle((xx,yy,xx+CELL-1,yy+CELL-1),fill='#172d3a',outline='#9dbac7',width=2)
                    else:
                        draw.rectangle((xx,yy,xx+CELL-1,yy+CELL-1),fill='#2a404b',outline='#405966')
                        for shift in range(-CELL,CELL,12):
                            x1=max(0,shift);y1=max(0,-shift);x2=min(CELL,shift+CELL);y2=min(CELL,CELL-shift)
                            draw.line((xx+x1,yy+y1,xx+x2,yy+y2),fill='#405661')
            image.alpha_composite(grid,(left,top));draw=ImageDraw.Draw(image)
            draw.text((ox+15,baseline+10),f'ID {r["id"]:02} · {r["native_star"]}성',font=label,fill='#ffe4a1')
            draw.text((ox+15,baseline+45),f'점유 {r["occupied_cells"]}칸',font=countfont,fill='#ffffff')
            badge='★'*r['native_star'];bbox=draw.textbbox((0,0),badge,font=starsfont)
            draw.text((ox+slot-15-(bbox[2]-bbox[0]),baseline+50),badge,font=starsfont,fill='#ffd56b')
            empty=r['cols']*r['rows']-len(occupied)
            draw.text((ox+15,baseline+89),f'외곽 {r["cols"]}×{r["rows"]} / 빈칸 {empty}',font=detail,fill='#bbd3df')
            summary.append(dict(family=family,id=r['id'],star=r['native_star'],occupied_cells=len(occupied),cols=r['cols'],rows=r['rows'],empty_cells=empty))
        image.convert('RGB').save(OUT/f'{family}-grid.png')
    with (OUT/'grid-counts.csv').open('w',newline='',encoding='utf-8-sig') as f:
        writer=csv.DictWriter(f,fieldnames=list(summary[0]));writer.writeheader();writer.writerows(summary)
    sections=''.join(f'<section id="{family}"><h2>{name} 35종</h2><a href="{family}-grid.png" target="_blank">원본 이미지 열기</a><img src="{family}-grid.png" alt="{name} 35종 ID순 그리드, 칸 수, 성급"></section>' for family,name,_,_ in FAMILIES)
    (OUT/'index.html').write_text('''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>검·총·부메랑 그리드 3장</title><style>
@font-face{font-family:P;src:url('../../Resources/fonts/Pretendard-Medium.otf')}body{margin:0;background:#192b35;color:#e9dfce;font:17px P,sans-serif}nav{position:sticky;top:0;background:#192b35f5;padding:16px;display:flex;gap:28px}a{color:#ffe4a1}header,h2,section>a{margin:20px}p{line-height:1.6}img{display:block;width:100%;height:auto;margin:18px auto 50px}section{scroll-margin-top:70px}
</style><nav><a href="#swords">검</a><a href="#guns">총</a><a href="#boomerangs">부메랑</a><a href="grid-counts.csv">칸 수·성급 CSV</a><a href="../ranged-dual-growth-20261220/index.html">개별 확대 비교</a></nav><header><h1>무기 종류별 그리드 비교 · 총 3장</h1><p>각 35종을 ID 순으로 정렬했습니다. 각 무기에 성급과 점유 칸 수를 표시했습니다.<br>세 장은 같은 배율·칸 크기·이미지 크기를 사용합니다. 빗금 칸은 점유하지 않는 빈칸입니다.</p><p>현재 완성된 이미지에 맞춘 그리드 비교안이며, 게임의 전투 보드와 실행 리소스는 변경하지 않았습니다.</p></header>'''+sections,encoding='utf-8')
    (OUT/'checks.json').write_text(json.dumps(dict(passed=True,items=105,sheets=3,columns=7,rows=5,cell_pixels=CELL,
        common_sheet_size=list(size),artwork_scale=1,all_stars_match_native=True,all_counts_match_visible_cells=True,
        art_pixels_unchanged=True,runtime_modified=False,records=summary),ensure_ascii=False,indent=2),encoding='utf-8')
    print(json.dumps(dict(output=str(OUT),sheet_size=size,items=len(summary),passed=True)))

if __name__=='__main__':main()
