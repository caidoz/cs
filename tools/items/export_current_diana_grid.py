"""Read-only sheet of current published Diana weapons, native masks and stars."""
from pathlib import Path
import csv,json,re,hashlib
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/diana-current-grid-20261220'
ASSET_DIR=None
SHAPE_HEADER=ROOT/'Classes/Data/InventoryGunShapes.h'
TITLE='디아나 · 현재 적용 총기 전체 35종'
def main():
    OUT.mkdir(parents=True,exist_ok=True)
    fontpath=ROOT/'Resources/fonts/Pretendard-Medium.otf'
    title=ImageFont.truetype(str(fontpath),36);font=ImageFont.truetype(str(fontpath),22);small=ImageFont.truetype(str(fontpath),17)
    shapes=[tuple(int(v,0) for v in m) for m in re.findall(r'\{(\d+),\s*(\d+),\s*(0x[0-9a-fA-F]+)\}',SHAPE_HEADER.read_text())]
    assert len(shapes)==35
    with (ROOT/'content/item_star.tsv').open(encoding='utf-8-sig') as f:
        stars={int(r['id']):int(r['star'])//100 for r in csv.DictReader((line for line in f if not line.startswith('#')),delimiter='\t')}
    scales=(ROOT/'Classes/Data/NativeArtworkScaleReference.h').read_text(encoding='utf-8-sig')
    zoom=float(re.search(r'GearZoom=([\d.]+)',scales)[1])
    density=[float(v.replace('f','')) for v in re.search(r'GearDensity\[225\]=\{(.*?)\}',scales,re.S)[1].split(',')]
    slot=220;rowheight=355;header=132
    sheet=Image.new('RGBA',(7*slot,header+rowheight*5+20),'#202d38');draw=ImageDraw.Draw(sheet)
    draw.text((24,18),TITLE,font=title,fill='#ffdf9b')
    draw.text((24,67),'ID 순서 · 별 = 장비 등급 · 1칸 = 64px · 게임과 같은 공통 배율',font=font,fill='#d6e5ec')
    draw.text((24,102),'밝은 테두리 = 점유 칸 / 빗금 = 빈칸 · 현재 중앙 정렬 적용',font=small,fill='#b2c5d0')
    records=[]
    for i,(cols,rows,mask) in enumerate(shapes):
        gid=35+i;path=ASSET_DIR/f'grid{gid}.png' if ASSET_DIR else ROOT/f'Resources/res/grid_items-grid{gid}.png'
        image=Image.open(path).convert('RGBA');bounds=image.getchannel('A').point(lambda a:255 if a>32 else 0).getbbox()
        z=zoom*density[gid];art=image.resize((round(image.width*z),round(image.height*z)),Image.Resampling.NEAREST)
        w,h=cols*64,rows*64;card=Image.new('RGBA',(w,h));cd=ImageDraw.Draw(card)
        occupied=[]
        for y in range(rows):
            for x in range(cols):
                active=not mask or bool(mask&(1<<((rows-1-y)*4+x)))
                rect=(x*64,y*64,x*64+63,y*64+63)
                cd.rectangle(rect,fill='#152a36' if active else '#2d3640')
                if active:occupied.append(rect)
                else:
                    for q in range(-64,64,12):
                        cd.line((x*64+max(0,q),y*64+max(0,-q),x*64+min(64,q+64),y*64+min(64,64-q)),fill='#4b535b')
        # Mirror boardGearArtwork's .96 interior and shared alpha-centre pivot.
        iw=int((w-4)*.96);ih=int((h-4)*.96)
        inset=max(0,min(21,ih-(bounds[3]-bounds[1])*z))
        cx=(w-iw)//2+iw//2;cy=(h-ih)//2+ih//2-inset/2
        inner=Image.new('RGBA',(iw,ih))
        inner.alpha_composite(art,(round(iw/2-(bounds[0]+bounds[2])/2*z),round(ih/2-inset/2-(bounds[1]+bounds[3])/2*z)))
        card.alpha_composite(inner,((w-iw)//2,(h-ih)//2))
        overlay=Image.new('RGBA',card.size);od=ImageDraw.Draw(overlay)
        for rect in occupied:od.rectangle(rect,outline=(202,222,234,165),width=1)
        card.alpha_composite(overlay)
        ox=i%7*slot;oy=header+i//7*rowheight
        draw.text((ox+14,oy),f'ID {i+1:02d}  ·  {len(occupied)}칸  ({cols}×{rows})',font=font,fill='#f4e8d4')
        star=stars[gid];draw.text((ox+14,oy+30),'★'*star+f'  {star}성',font=small,fill='#ffd467')
        sheet.alpha_composite(card,(ox+(slot-w)//2,oy+74+(256-h)//2))
        draw=ImageDraw.Draw(sheet)
        records.append(dict(id=i+1,grid_id=gid,star=star,cols=cols,rows=rows,mask=mask,cells=len(occupied),source=path.relative_to(ROOT).as_posix(),sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
    sheet.convert('RGB').save(OUT/'diana-all35-grid-stars.png')
    (OUT/'manifest.json').write_text(json.dumps(records,indent=2))
    (OUT/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>디아나 총기 35종</title><style>body{margin:0;background:#202d38}img{display:block;width:100%;height:auto;image-rendering:pixelated}</style><a href="diana-all35-grid-stars.png"><img src="diana-all35-grid-stars.png"></a>',encoding='utf-8')
    print('PASS35 published Diana textures, current masks and native stars; ID1..35; shared scale; presentation only')
if __name__=='__main__':main()
