"""Assemble the original CMF 43 body, three necks and head as native side art."""
from pathlib import Path
import json,sys
from PIL import Image,ImageOps
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/swords'))
from build_sword_poses import array
text=(ROOT/'Classes/Data/CmfBlob.cpp').read_text(encoding='utf-8-sig')
mi,cnt,off,ms,cs,oslots=[array(text,n) for n in ('cmfMotionImgBlob','cmfMotionImgCntBlob','cmfOffBlob','cmfMotionImgSlot','cmfMotionImgCntSlot','cmfOffSlot')]
atlas=Image.open(ROOT/'Resources/res/c43.png').convert('RGBA')
out=ROOT/'content/store/ko-KR/service-launch-v2/videos/layout-v3';out.mkdir(exist_ok=True)
canvas=Image.new('RGBA',(1600,1600))
parts=[(0,0,0)];hx,hy=-90,196
for k in range(1,4):
    t=k/4
    parts.append((29,-54+(hx-20+54)*t+(40 if k==2 else 60 if k==3 else 0),-(66+(hy-66)*t+(6 if k==2 else 20 if k==3 else 0))))
parts.append((25,hx,-hy))
for motion,dx,dy in parts:
    start,count=cnt[cs[43]+motion*2:cs[43]+motion*2+2]
    for n in range(count):
        part,x,y,flags=mi[ms[43]+(start+n)*4:ms[43]+(start+n+1)*4]
        sx,sy,w,h=off[oslots[43]+part*4:oslots[43]+part*4+4]
        art=atlas.crop((sx,sy,sx+w,sy+h))
        if flags&1:art=ImageOps.mirror(art)
        angle=((flags&6)>>1)*90*(-1 if flags&1 else 1)
        art=art.rotate(-angle,expand=True,resample=Image.Resampling.NEAREST)
        scale=(flags>>6)+1
        if scale>1:art=art.resize((art.width*scale,art.height*scale),Image.Resampling.NEAREST)
        canvas.alpha_composite(art,(round(800+x+dx),round(900+y+dy)))
canvas.crop(canvas.getbbox()).save(out/'dragon-base-native.png')
(out/'dragon-base-native.json').write_text(json.dumps(dict(cmf=43,palette='unchanged original atlas',motions=[p[0] for p in parts],neck_count=3,head_count=1,kind='staged native CMF side illustration; not gameplay capture'),indent=2))
print('Exported native base dragon, 3 neck parts and 1 head')
