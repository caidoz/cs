from pathlib import Path
import json
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'content/iphone-layout-review-20261214'
profile=json.loads((OUT/'fold7-open/capture-info.json').read_text(encoding='utf-8'))
before=Image.open(ROOT/profile['raw']/'battle.png').convert('RGB')
after=Image.open(OUT/'fold7-open/battle-native.png').convert('RGB')
w=430;h=round(w*after.height/after.width)
canvas=Image.new('RGB',(w*2+54,h+120),'#0c1521');d=ImageDraw.Draw(canvas)
font=ImageFont.truetype(str(ROOT/'Resources/fonts/neodgm.ttf'),22)
small=ImageFont.truetype(str(ROOT/'Resources/fonts/neodgm.ttf'),16)
d.text((18,14),'Fold 전투 · 그리드 세로 중앙 정렬',font=font,fill='white')
d.text((18,48),'이전: 위쪽 배치',font=small,fill='#acbac8');d.text((w+36,48),'수정: 패널 중앙',font=small,fill='#ffda85')
for im,x in [(before,18),(after,w+36)]:canvas.paste(im.resize((w,h),Image.Resampling.LANCZOS),(x,76))
d.text((18,h+92),'각기 격리된 Windows 실행 캡처 · 실기기 검증 별도',font=small,fill='#acbac8')
canvas.save(OUT/'fold-grid-before-after.jpg',quality=95)
print('Created native before/after grid comparison')
