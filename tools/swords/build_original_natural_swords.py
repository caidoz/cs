"""Artwork first; propose cells afterwards without changing a single artwork pixel.

Draft-only exports. Never updates runtime assets, board rules, saves or clocks.
"""
from pathlib import Path
import csv,json,math,hashlib
import numpy as np
from PIL import Image,ImageDraw,ImageFont
from build_sword_grandeur import extract_atlas

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/swords/original-natural-v4-20261220'
OUT=ROOT/'output/sword-original-natural-20261220'
CELL=64

def authored_height(n):
    # Polearm length is carried forward: the following sword never shrinks back.
    return 96+(n-1)*6+(32 if n>=18 else 0)+(32 if n>=26 else 0)

def suggest_grid(art):
    # Called only after the complete artwork has been authored and saved.
    cols=math.ceil((art.width+4)/CELL);rows=math.ceil((art.height+4)/CELL)
    ys,xs=np.where(np.array(art.getchannel('A'))>0)
    top=rows*CELL-art.height-2
    candidates=[]
    for left in range(2,cols*CELL-art.width-1):
        encoded=np.unique(((ys+top)//CELL)*cols+(xs+left)//CELL)
        occupied={(int(k%cols),int(k//cols)) for k in encoded}
        candidates.append((len(occupied),abs(left+art.width/2-cols*CELL/2),left,occupied))
    _,_,left,occupied=min(candidates,key=lambda v:v[:3])
    minx=min(p[0] for p in occupied);miny=min(p[1] for p in occupied)
    cols=max(p[0] for p in occupied)-minx+1
    rows=max(p[1] for p in occupied)-miny+1
    occupied={(x-minx,y-miny) for x,y in occupied}
    left-=minx*CELL;top-=miny*CELL
    return dict(cols=cols,rows=rows,occupied_cells=len(occupied),
                occupied=sorted(occupied,key=lambda p:(p[1],p[0])),left=left,top=top)

def main(source_tiles=None,keep_relative_sizes=False,background='#192730'):
    OUT.mkdir(parents=True,exist_ok=True)
    for name in ('art','grid'):(WORK/name).mkdir(exist_ok=True)
    tiles=source_tiles if source_tiles is not None else extract_atlas(Image.open(WORK/'source-atlas.png').convert('RGBA'))
    assert len(tiles)==35
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((line for line in f if not line.startswith('#')),delimiter='\t')}
    records=[];arts=[]
    # Pass one authors all art without reading or consulting any grid.
    common_scale=96/tiles[0].crop(tiles[0].getchannel('A').getbbox()).height if keep_relative_sizes else None
    for n,tile in enumerate(tiles,1):
        tile=tile.crop(tile.getchannel('A').getbbox())
        height=round(tile.height*common_scale) if keep_relative_sizes else authored_height(n)
        width=round(tile.width*common_scale) if keep_relative_sizes else round(tile.width*height/tile.height)
        art=tile.resize((width,height),Image.Resampling.NEAREST)
        art=art.crop(art.getchannel('A').getbbox())
        art.save(WORK/'art'/f'w0_{n}.png');arts.append(art)
        records.append(dict(id=n,native_star=stars[n-1],width=art.width,height=art.height,
            source_aspect=tile.width/tile.height,art_sha256=hashlib.sha256(art.tobytes()).hexdigest()))
    if not keep_relative_sizes:assert all(a['height']<b['height'] for a,b in zip(records,records[1:]))
    # Pass two adds only transparent padding and derives occupied cells from alpha.
    for r,art in zip(records,arts):
        proposed=suggest_grid(art)
        canvas=Image.new('RGBA',(proposed['cols']*CELL,proposed['rows']*CELL))
        canvas.paste(art,(proposed['left'],proposed['top']))
        assert canvas.crop((proposed['left'],proposed['top'],proposed['left']+art.width,proposed['top']+art.height)).tobytes()==art.tobytes()
        canvas.save(WORK/'grid'/f'w0_{r["id"]}.png');r.update(proposed)
    assert (records[0]['cols'],records[0]['rows'])==(1,2)
    (WORK/'manifest.json').write_text(json.dumps(records,indent=2))
    fontpath=ROOT/'Resources/fonts/Pretendard-Medium.otf'
    title=ImageFont.truetype(str(fontpath),27);font=ImageFont.truetype(str(fontpath),17)
    slotw=max(220,max(r['cols'] for r in records)*CELL+28)
    width=slotw*7
    for grid in (False,True):
        group_heights=[max((r['rows']*CELL if grid else r['height']) for r in records[start:start+7])+82 for start in range(0,35,7)]
        height=100+sum(group_heights)
        sheet=Image.new('RGBA',(width,height),background);draw=ImageDraw.Draw(sheet)
        draw.text((20,14),'옛 원본 기준 · ID 01 → 35 · 실제 크기 증가',font=title,fill='#ffe5a1')
        draw.text((20,55),'완성된 그림 그대로 / 첫 검 1×2칸 기준으로 그리드 제안' if grid else '그리드 없이 먼저 완성한 검 / 같은 배율 · 바닥 정렬',font=font,fill='#cedde4')
        for i,(r,art) in enumerate(zip(records,arts)):
            row=i//7
            ox=(i%7)*slotw;baseline=100+sum(group_heights[:row+1])-64
            if grid:
                left=ox+(slotw-r['cols']*CELL)//2;top=baseline-r['rows']*CELL
                active={tuple(p) for p in r['occupied']}
                for cy in range(r['rows']):
                    for cx in range(r['cols']):
                        if (cx,cy) in active:
                            draw.rectangle((left+cx*CELL,top+cy*CELL,left+(cx+1)*CELL-1,top+(cy+1)*CELL-1),fill='#263e4a',outline='#8dabb8')
                image=Image.open(WORK/'grid'/f'w0_{r["id"]}.png').convert('RGBA')
                sheet.alpha_composite(image,(left,top))
            else:sheet.alpha_composite(art,(ox+(slotw-art.width)//2,baseline-art.height-2))
            draw=ImageDraw.Draw(sheet)
            draw.text((ox+12,baseline+8),f'ID {r["id"]:02d}  '+('★'*r['native_star']),font=font,fill='#ffe5a1')
            detail=f'{r["occupied_cells"]}칸 / 외곽 {r["cols"]}×{r["rows"]}' if grid else f'{r["width"]}×{r["height"]}px'
            draw.text((ox+12,baseline+31),detail,font=font,fill='#c0d7e3')
        sheet.convert('RGB').save(OUT/('swords-35-proposed-grid.png' if grid else 'swords-35-natural.png'))
    stripw=sum(art.width+28 for art in arts)+12
    strip=Image.new('RGBA',(stripw,max(art.height for art in arts)+68),background)
    draw=ImageDraw.Draw(strip);x=12;baseline=strip.height-40
    for r,art in zip(records,arts):
        strip.alpha_composite(art,(x,baseline-art.height))
        draw=ImageDraw.Draw(strip);draw.text((x,baseline+8),f'{r["id"]:02d}',font=font,fill='#ffe5a1');x+=art.width+28
    strip.convert('RGB').save(OUT/'swords-35-one-baseline.png')
    (OUT/'index.html').write_text('''<!doctype html><html lang="ko"><meta charset="utf-8"><title>옛 원본 검 · 자연스러운 크기 증가</title><style>
body{margin:0;background:#13212a;color:#e9dfc8;font:16px sans-serif}nav{padding:14px;position:sticky;top:0;background:#13212aee;display:flex;gap:20px}a{color:#ffe5a1}img{max-width:100%;height:auto;display:block;margin:auto}section{scroll-margin-top:64px}.strip{overflow:auto}.strip img{max-width:none}h2,p{padding:0 20px}
</style><nav><a href="#art">① 검 이미지 먼저</a><a href="#strip">한 줄 크기 비교</a><a href="#grid">② 그 결과에 맞춘 그리드</a></nav>
<section id="art"><h2>① 검 이미지</h2><p>ID 순서 · 공통 표시 배율 · 실제 높이가 계속 증가합니다.</p><img src="swords-35-natural.png"></section>
<section id="strip"><h2>한 줄로 놓은 검 35종</h2><p>좌우로 스크롤해서 같은 바닥선에서 비교할 수 있습니다.</p><div class="strip"><img src="swords-35-one-baseline.png"></div></section>
<section id="grid"><h2>② 완성된 그림에 맞춘 그리드 제안</h2><p>첫 검은 1×2칸. 위 그림의 픽셀과 크기를 그대로 두고 점유 칸만 잡았습니다.</p><img src="swords-35-proposed-grid.png"></section>
''',encoding='utf-8')
    (OUT/'checks.json').write_text(json.dumps(dict(passed=True,items=35,id_order=list(range(1,36)),
        actual_heights=[r['height'] for r in records],starter_grid=[1,2],
        common_source_scale=common_scale,individual_size_normalization=not keep_relative_sizes,
        artwork_pixels_preserved_when_adding_grid=True,runtime_modified=False),indent=2))
    print(OUT/'index.html')

if __name__=='__main__':main()
