"""Compare the two ordinary four-star sword studies with explicit grid/stars."""
from pathlib import Path
import json
from PIL import Image,ImageDraw,ImageFont
from prepare_fixed_sword_stages import ROOT,WORK,FONT
from review_natural_source_growth import extract
from build_dual_growth_swords import resized,measure

OUT=ROOT/'output/sword-fixed-stages-20261220'

def main():
    ids=[16,17,19,20,22]
    rows={r['id']:r for r in json.loads((WORK/'manifest.json').read_text())}
    broad,_=extract(WORK/'compact-five-broad-source.png',5,5)
    zoom=2;cell=64*zoom;slot=440;header=190;rowheight=390
    image=Image.new('RGBA',(slot*2,header+rowheight*5+22),'#2b414e')
    title=ImageFont.truetype(str(FONT),30);font=ImageFont.truetype(str(FONT),23);small=ImageFont.truetype(str(FONT),19)
    draw=ImageDraw.Draw(image)
    draw.text((20,16),'4성 일반 검 · 두 원화안 비교',font=title,fill='#ffe4a1')
    draw.text((20,61),'각 쌍은 같은 높이 · 같은 그리드 · 공통 2배 확대',font=font,fill='#d9e7ee')
    draw.text((20,100),'안 A: 기존 특징 유지 (이전안)',font=font,fill='#ffe4a1')
    draw.text((slot+20,100),'안 B: 넓은 날 · 단순화 (승인안)',font=font,fill='#ffe4a1')
    records=[]
    for index,(n,alternative) in enumerate(zip(ids,broad)):
        r=rows[n];assert r['native_star']==4 and (r['cols'],r['rows'],r['occupied_cells'])==(2,2,4)
        original=Image.open(WORK/'art'/f'w0_{n}.png').convert('RGBA')
        other=resized(alternative,original.height)
        assert original.height==other.height and max(original.width,other.width)<=124
        top=header+index*rowheight
        draw.text((20,top-25),f'ID {n:02} · 4성 ★★★★ · 2×2 · 점유 4칸',font=font,fill='#ffe4a1')
        for col,art in enumerate([original,other]):
            x=col*slot+(slot-2*cell)//2;y=top+16
            for cy in range(2):
                for cx in range(2):draw.rectangle((x+cx*cell,y+cy*cell,x+(cx+1)*cell-1,y+(cy+1)*cell-1),fill='#152c39',outline='#a2bfcb',width=2)
            rendered=art.resize((art.width*zoom,art.height*zoom),Image.Resampling.NEAREST)
            image.alpha_composite(rendered,(x+(2*cell-rendered.width)//2,y+2*cell-rendered.height-4))
            draw=ImageDraw.Draw(image);area=measure(art)[0]
            draw.text((col*slot+24,y+2*cell+12),f'그림 {art.width}×{art.height}px · 면적 {area:,}px',font=small,fill='#c3dce7')
            records.append(dict(id=n,variant='A' if col==0 else 'B',star=4,cols=2,rows=2,occupied_cells=4,
                                width=art.width,height=art.height,opaque_pixels=area))
        draw.line((20,top+rowheight-43,slot*2-20,top+rowheight-43),fill='#4b6573',width=1)
    image.convert('RGB').save(OUT/'two-designs-grid-comparison.png')
    (OUT/'two-designs-grid-comparison.json').write_text(json.dumps(dict(common_zoom=zoom,cell_source_pixels=64,
        comparison='same physical height for each A/B pair; native aspects preserved',records=records),indent=2),encoding='utf-8')
    page=OUT/'index.html';html=page.read_text(encoding='utf-8')
    if 'two-designs-grid-comparison.png' not in html:
        html=html.replace('<nav>','<nav><a href="#two-designs">두 원화안 비교</a>',1)
        html=html.replace('<section id="stars">','<section id="two-designs"><h2>두 원화안 · 그리드와 성급 비교</h2><p>다르게 그렸던 4성 일반 검 5종입니다. 각 A/B 쌍은 높이를 동일하게 두고 형태를 비교합니다.</p><a href="two-designs-grid-comparison.png">원본 열기</a><img src="two-designs-grid-comparison.png" style="max-width:880px;margin:auto"></section><section id="stars">',1)
        page.write_text(html,encoding='utf-8')
    print(OUT/'two-designs-grid-comparison.png')

if __name__=='__main__':main()
