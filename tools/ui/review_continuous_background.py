"""Pixel checks and native before/after evidence for the split battle view."""
from pathlib import Path
import json
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'content/iphone-layout-review-20261214'
manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'));checks=[]
for profile in manifest['profiles']:
 if not profile.get('largeWindow'):continue
 im=Image.open(OUT/profile['id']/'battle-native.png').convert('RGB');samples=[]
 # The maximum castle now fills the old sample rows; sample clear sky above it.
 for fraction in (.18,.24):
  y=round(im.height*fraction);left=im.getpixel((round(im.width*.45),y));right=im.getpixel((round(im.width*.55),y))
  delta=max(abs(a-b) for a,b in zip(left,right));assert delta<=3,(profile['name'],fraction,left,right)
  samples.append(dict(row=y,left=left,right=right,maxChannelDelta=delta))
 checks.append(dict(profile=profile['name'],status='passed',samples=samples))
assert len(checks)==4
(OUT/'continuous-background-checks.json').write_text(json.dumps(dict(scope='Desktop native screenshots: unobstructed sky samples across the world/control division. Rail continuity additionally visually inspected. Not device certification.',checks=checks),ensure_ascii=False,indent=2),encoding='utf-8')
before=Image.open(ROOT/'output/fold-background-review/before.png').convert('RGB')
after=Image.open(OUT/'fold7-open/battle-native.png').convert('RGB')
w=440;h=round(w*after.height/after.width);canvas=Image.new('RGB',(w*2+54,h+120),'#0c1521');d=ImageDraw.Draw(canvas)
font=ImageFont.truetype(str(ROOT/'Resources/fonts/neodgm.ttf'),22);small=ImageFont.truetype(str(ROOT/'Resources/fonts/neodgm.ttf'),16)
d.text((18,14),'Fold 전투 · 배경 연결 / 조작부 간격 조정',font=font,fill='white')
d.text((18,48),'이전: 단색으로 분리',font=small,fill='#acbac8');d.text((w+36,48),'수정: 하나의 배경',font=small,fill='#ffda85')
for im,x in [(before,18),(after,w+36)]:canvas.paste(im.resize((w,h),Image.Resampling.LANCZOS),(x,76))
d.text((18,h+92),'Windows 네이티브 실행 캡처 · 실제 기기 검증 별도',font=small,fill='#acbac8')
canvas.save(OUT/'fold-background-before-after.jpg',quality=95)
print('PASS continuous background in 4 native Fold views; before/after comparison saved')
