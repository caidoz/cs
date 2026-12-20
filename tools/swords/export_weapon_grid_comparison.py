"""Read-only comparison of all published weapons at the common board scale."""
from pathlib import Path
import hashlib,json,re,csv
from PIL import Image,ImageDraw,ImageFont

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/weapon-grid-comparison-20261220'
CELL=64
ZOOM=.433333333
FONT=ROOT/'Resources/fonts/Pretendard-Medium.otf'

def main():
    OUT.mkdir(parents=True,exist_ok=True)
    sword=json.loads((ROOT/'content/swords/grandeur-v3-20261219/manifest.json').read_text())
    order=list(range(1,36))
    ranged=json.loads((ROOT/'content/weapons/ranged-refine-v2-20261219/manifest.json').read_text())
    titlefont=ImageFont.truetype(str(FONT),28)
    font=ImageFont.truetype(str(FONT),18)
    small=ImageFont.truetype(str(FONT),15)
    sheets=[];proof=[]
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((line for line in f if not line.startswith('#')),delimiter='\t')}
    for kind,name,slug in [(0,'검','swords'),(1,'총','guns'),(2,'부메랑','boomerangs')]:
        records=[sword[n-1] for n in order] if kind==0 else [v for v in ranged if v['type']==kind]
        if kind:
            header=ROOT/f'Classes/Data/Inventory{"Gun" if kind==1 else "Boomerang"}Shapes.h'
            shapes=[tuple(int(v,0) for v in m) for m in re.findall(r'\{(\d+), (\d+), (0x[0-9A-Fa-f]+)\}',header.read_text())]
            assert len(shapes)==35
            assert all((v['cols'],v['rows'],v['cells'])==shapes[v['id']-1] for v in records)
        canvas=Image.new('RGBA',(1540,1700),'#15232d')
        draw=ImageDraw.Draw(canvas)
        draw.text((20,15),f'{name} 전체 35종 · 실제 점유 그리드 비교',font=titlefont,fill='#fff0bd')
        draw.text((20,53),'세 무기 공통: 1칸 = 64px / 공통 배율 유지 / 개별 확대·축소 없음',font=font,fill='#ccdce4')
        draw.text((20,80),'번호 = 기존 디자인 ID · 밝은 칸 = 점유 · 사선 칸 = 비점유',font=small,fill='#a3bac7')
        for i,v in enumerate(records):
            n=v['id'];cols,rows,mask=v['cols'],v['rows'],v['cells']
            count=mask.bit_count() if mask else cols*rows
            x=(i%7)*220;y=118+(i//7)*316
            star=stars[kind*35+n-1]
            draw.text((x+12,y+22),'★'*star+f'  {star}성',font=small,fill='#ffd564')
            draw.text((x+12,y),f'ID {n:02d}   {count}칸 · {cols}×{rows}',font=font,fill='#ffe8a4')
            left=x+(220-cols*CELL)//2;top=y+42+(4-rows)*CELL//2
            occupied=[]
            for cy in range(rows):
                for cx in range(cols):
                    active=not mask or bool(mask&(1<<((rows-1-cy)*4+cx)))
                    bx,by=left+cx*CELL,top+cy*CELL
                    box=(bx,by,bx+CELL-1,by+CELL-1)
                    draw.rectangle(box,fill='#243c4b' if active else '#17232c')
                    if active:occupied.append(box)
                    else:
                        for t in range(0,CELL*2,12):
                            sx=max(0,t-CELL);sy=min(CELL,t)
                            ex=min(CELL,t);ey=max(0,t-CELL)
                            draw.line((bx+sx,by+sy,bx+ex,by+ey),fill='#31404a',width=1)
                        draw.rectangle(box,outline='#354651')
            gid=kind*35+n-1
            path=ROOT/f'Resources/res/grid_items-grid{gid}.png'
            art=Image.open(path).convert('RGBA')
            art=art.resize((round(art.width*ZOOM),round(art.height*ZOOM)),Image.Resampling.NEAREST)
            if kind==2:art=art.transpose(Image.Transpose.ROTATE_180)
            canvas.alpha_composite(art,(left+(cols*CELL-art.width)//2,top+(rows*CELL-art.height)//2))
            # Grid lines remain visible above the artwork so cells can be counted.
            overlay=Image.new('RGBA',canvas.size)
            od=ImageDraw.Draw(overlay)
            for box in occupied:od.rectangle(box,outline=(210,228,239,145),width=1)
            canvas.alpha_composite(overlay)
            draw=ImageDraw.Draw(canvas)
            proof.append(dict(type=kind,id=n,cells=count,cols=cols,rows=rows,mask=mask,
                              native_star=star,source=str(path.relative_to(ROOT)),sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
        sheet=canvas.convert('RGB');sheet.save(OUT/f'{slug}-35-grid.png');sheets.append(sheet)
    all_sheet=Image.new('RGB',(1540,5100))
    for i,sheet in enumerate(sheets):all_sheet.paste(sheet,(0,i*1700))
    all_sheet.save(OUT/'all-105-grid.png')
    (OUT/'sources.json').write_text(json.dumps(dict(cell_px=CELL,source_pixel_zoom=ZOOM,
        scope='Published source pixels in a comparison sheet, not a gameplay screenshot; no asset or game changes',items=proof),indent=2))
    (OUT/'index.html').write_text('''<!doctype html><html lang="ko"><meta charset="utf-8">
<title>검·총·부메랑 전체 그리드 비교</title><style>
body{margin:0;background:#101a22;color:#eee;font-family:sans-serif}nav{position:sticky;top:0;background:#101a22ee;padding:14px;display:flex;gap:20px;align-items:center}a{color:#ffe8a4}img{display:block;max-width:100%;height:auto;margin:0 auto 24px}body.actual img{max-width:none}section{scroll-margin-top:60px}button{padding:8px 16px}
</style><nav><a href="#swords">검 35종</a><a href="#guns">총 35종</a><a href="#boomerangs">부메랑 35종</a><a href="all-105-grid.png">105종 통합 이미지</a><button onclick="document.body.classList.toggle('actual')">화면 맞춤 / 원본 크기</button></nav>
'''+''.join(f'<section id="{slug}"><img src="{slug}-35-grid.png" alt="{name} 35종 점유 그리드"></section>' for slug,name in [('swords','검'),('guns','총'),('boomerangs','부메랑')]),encoding='utf-8')
    assert len(proof)==105
    print(OUT/'index.html')

if __name__=='__main__':main()
