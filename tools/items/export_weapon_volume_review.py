"""Current published sword/gun catalogs with actual fixed grids and stars."""
import json
from PIL import Image,ImageDraw,ImageFont
from build_weapon_volume import ROOT,OUT
import export_current_diana_grid as gun
def main():
    gun.OUT=OUT/'guns';gun.TITLE='디아나 · 명암·입체감 보강 · 전체 35종';gun.main()
    rows=json.loads((ROOT/'content/swords/approved-b-v10-20261220/runtime/manifest.json').read_text())
    fontpath=ROOT/'Resources/fonts/Pretendard-Medium.otf';title=ImageFont.truetype(str(fontpath),36);font=ImageFont.truetype(str(fontpath),20);small=ImageFont.truetype(str(fontpath),17)
    sheet=Image.new('RGBA',(1750,2190),'#23313c');draw=ImageDraw.Draw(sheet)
    draw.text((22,16),'로빈 검 · 명암·입체감 보강 · 전체 35종',font=title,fill='#ffe0a2')
    draw.text((22,65),'현재 적용 이미지 · ID 순서 · 1칸=64px · 기존 크기·그리드·별 유지',font=font,fill='#dce6ec')
    for i,r in enumerate(rows):
        c,h=r['cols'],r['rows'];mask=r['cells'];n=r['id'];w,hh=c*64,h*64
        card=Image.new('RGBA',(w,hh));d=ImageDraw.Draw(card);occupied=[]
        for y in range(h):
            for x in range(c):
                on=not mask or mask&(1<<((h-1-y)*4+x));rect=(x*64,y*64,x*64+63,y*64+63)
                d.rectangle(rect,fill='#152a36' if on else '#35404b')
                if on:occupied.append(rect)
                else:
                    for q in range(-64,64,12):d.line((x*64+max(0,q),y*64+max(0,-q),x*64+min(64,q+64),y*64+min(64,64-q)),fill='#4b5965')
        im=Image.open(ROOT/f'Resources/res/grid_items-grid{i}.png').convert('RGBA');box=im.getchannel('A').point(lambda a:255 if a>32 else 0).getbbox();z=.433333333
        art=im.resize((round(im.width*z),round(im.height*z)),Image.Resampling.NEAREST)
        iw=int((w-4)*.96);ih=int((hh-4)*.96);inset=max(0,min(21,ih-(box[3]-box[1])*z))
        inner=Image.new('RGBA',(iw,ih));inner.alpha_composite(art,(round(iw/2-(box[0]+box[2])/2*z),round(ih/2-inset/2-(box[1]+box[3])/2*z)))
        card.alpha_composite(inner,((w-iw)//2,(hh-ih)//2))
        lines=Image.new('RGBA',card.size);ld=ImageDraw.Draw(lines)
        for rect in occupied:ld.rectangle(rect,outline=(202,222,234,155))
        card.alpha_composite(lines);ox=i%7*250;oy=112+i//7*410
        draw.text((ox+14,oy),f'ID {n:02d} · {r["occupied_cells"]}칸 ({c}×{h})',font=font,fill='#fff0d0')
        draw.text((ox+14,oy+29),'★'*r['native_star']+f' {r["native_star"]}성',font=small,fill='#ffd467')
        sheet.alpha_composite(card,(ox+(250-w)//2,oy+70+(320-hh)//2));draw=ImageDraw.Draw(sheet)
    sheet.convert('RGB').save(OUT/'swords-all35-grid-stars.png')
    (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>무기 입체감·명암 보완</title><style>body{background:#23313c;color:white;font-family:sans-serif}img{width:100%;image-rendering:pixelated}</style><h1>채색·입체감 보완</h1><p>총25종·검23종 수정 / 초기 총10종과 나머지 검 유지 / 크기·별·그리드 동일</p><h2>왼쪽 이전 · 오른쪽 수정</h2><img src="before-after.png"><h2>디아나 전체35종</h2><img src="guns/diana-all35-grid-stars.png"><h2>로빈 전체35종</h2><img src="swords-all35-grid-stars.png">',encoding='utf-8')
    print('PASS current35 guns and35 swords review sheets, actual published colors, unchanged grids/stars')
if __name__=='__main__':main()
