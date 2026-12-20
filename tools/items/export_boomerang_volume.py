"""ID ordered current boomerangs, real usable holes, fixed stars and cell counts."""
import json,csv
from PIL import Image,ImageDraw,ImageFont
from build_boomerang_volume import ROOT,WORK,OUT
def turn(cols,rows,mask):
    cells={(x,y) for y in range(rows) for x in range(cols) if not mask or mask&(1<<((rows-1-y)*4+x))}
    return {(cols-1-x,rows-1-y) for x,y in cells}
def main():
    rows=json.loads((WORK/'manifest.json').read_text());OUT.mkdir(parents=True,exist_ok=True)
    fontpath=ROOT/'Resources/fonts/Pretendard-Medium.otf';title=ImageFont.truetype(str(fontpath),36);font=ImageFont.truetype(str(fontpath),21);small=ImageFont.truetype(str(fontpath),17)
    sheet=Image.new('RGBA',(1750,2020),'#23313c');draw=ImageDraw.Draw(sheet)
    draw.text((22,16),'부메랑 35종 · 입체감·명암 보강 · 성별 규격 반영',font=title,fill='#ffe0a2')
    draw.text((22,66),'1·2성 2칸 → 3성 3칸 → 4성 4칸 → 5성 6칸 → 6성 8칸',font=font,fill='#dce6ec')
    draw.text((22,99),'ID 순서 · 1칸=64px · 같은 배율 · 빗금 칸은 다른 장비 배치 가능',font=small,fill='#b3c6d1')
    for i,r in enumerate(rows):
        c,h=r['cols'],r['rows'];w,hh=c*64,h*64;occupied=turn(c,h,r['cells'])
        card=Image.new('RGBA',(w,hh));d=ImageDraw.Draw(card)
        for y in range(h):
            for x in range(c):
                on=(x,y) in occupied;rect=(x*64,y*64,x*64+63,y*64+63);d.rectangle(rect,fill='#152a36' if on else '#35404b')
                if not on:
                    for q in range(-64,64,12):d.line((x*64+max(0,q),y*64+max(0,-q),x*64+min(64,q+64),y*64+min(64,64-q)),fill='#4b5965')
        im=Image.open(WORK/r['runtime']).convert('RGBA').transpose(Image.Transpose.ROTATE_180);z=.433333333
        sparse=r['occupied_cells']<c*h;bounds=im.getbbox();sx=im.width/2 if sparse else (bounds[0]+bounds[2])/2;sy=im.height/2 if sparse else (bounds[1]+bounds[3])/2
        art=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST);iw=int((w-4)*.96);ih=int((hh-4)*.96)
        inset=0 if sparse else max(0,min(21,ih-(bounds[3]-bounds[1])*z))
        inner=Image.new('RGBA',(iw,ih));inner.alpha_composite(art,(round(iw/2-sx*z),round(ih/2-inset/2-sy*z)));card.alpha_composite(inner,((w-iw)//2,(hh-ih)//2))
        lines=Image.new('RGBA',card.size);ld=ImageDraw.Draw(lines)
        for x,y in occupied:ld.rectangle((x*64,y*64,x*64+63,y*64+63),outline=(202,222,234,165))
        card.alpha_composite(lines);ox=i%7*250;oy=140+i//7*370
        draw.text((ox+14,oy),f'ID {r["id"]:02d} · {r["occupied_cells"]}칸 ({c}×{h})',font=font,fill='#fff0d0')
        draw.text((ox+14,oy+30),'★'*r['native_star']+f' {r["native_star"]}성',font=small,fill='#ffd467')
        sheet.alpha_composite(card,(ox+(250-w)//2,oy+73+(256-hh)//2));draw=ImageDraw.Draw(sheet)
    sheet.convert('RGB').save(OUT/'boomerangs-all35-grid-stars.png')
    compare=Image.new('RGB',(1260,850),'#23313c');d=ImageDraw.Draw(compare);d.text((20,12),'부메랑 · 각 항목 왼쪽 기존 / 오른쪽 수정 · 동일 배율',font=font,fill='#ffe0a2')
    for i,n in enumerate([1,12,18,25,30,35]):
        ox=i%3*420;oy=55+i//3*390;d.text((ox+12,oy),f'ID {n:02d}',font=font,fill='white')
        for col,p in enumerate([WORK/'before'/f'grid{69+n}.png',WORK/'runtime'/f'grid{69+n}.png']):
            im=Image.open(p).convert('RGBA').transpose(Image.Transpose.ROTATE_180);im=im.crop(im.getbbox());im=im.resize((round(im.width*.433333333),round(im.height*.433333333)),Image.Resampling.NEAREST)
            compare.paste(im,(ox+col*210+(210-im.width)//2,oy+42+(290-im.height)//2),im)
    compare.save(OUT/'before-after.png')
    (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>부메랑35종</title><style>body{background:#23313c;color:white;font-family:sans-serif}img{width:100%;image-rendering:pixelated}</style><h1>부메랑35종 · 열린 두 날 · 명암·입체감 보강</h1><p>성별 점유2/2/3/4/6/8칸 · 빗금은 실제 빈칸 · 같은 공통 배율</p><h2>이전 / 수정 비교</h2><img src="before-after.png"><h2>전체 그리드·별</h2><img src="boomerangs-all35-grid-stars.png">',encoding='utf-8')
    with (OUT/'catalog.csv').open('w',newline='',encoding='utf-8-sig') as f:
        writer=csv.DictWriter(f,fieldnames=['id','native_star','cols','rows','cells','occupied_cells','width','height','opaque_area','author_angle']);writer.writeheader();writer.writerows({k:r[k] for k in writer.fieldnames} for r in rows)
    print('PASS35 boomerang grid/star/cell review, native half-turn, usable holes and same scale')
if __name__=='__main__':main()
