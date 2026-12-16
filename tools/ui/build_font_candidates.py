"""Compare real OFL font files at identical logical text sizes; no synthetic glyphs."""
import hashlib,json,shutil,urllib.request
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'content/font-review-20261216';FONTS=OUT/'fonts';FONTS.mkdir(parents=True,exist_ok=True)
assets={
 'Galmuri11.ttf':'https://raw.githubusercontent.com/quiple/galmuri/main/dist/Galmuri11.ttf',
 'Galmuri9.ttf':'https://raw.githubusercontent.com/quiple/galmuri/main/dist/Galmuri9.ttf',
 'Galmuri14.ttf':'https://raw.githubusercontent.com/quiple/galmuri/main/dist/Galmuri14.ttf',
 'Galmuri-LICENSE.txt':'https://raw.githubusercontent.com/quiple/galmuri/main/dist/LICENSE.txt',
 'NotoSansKR.ttf':'https://raw.githubusercontent.com/google/fonts/main/ofl/notosanskr/NotoSansKR%5Bwght%5D.ttf',
 'NotoSansKR-OFL.txt':'https://raw.githubusercontent.com/google/fonts/main/ofl/notosanskr/OFL.txt'}
manifest=[]
for name,url in assets.items():
 p=FONTS/name
 if not p.exists():
  with urllib.request.urlopen(url,timeout=45) as response:p.write_bytes(response.read())
 manifest.append(dict(file=name,url=url,sha256=hashlib.sha256(p.read_bytes()).hexdigest()))
shutil.copy2(ROOT/'Resources/fonts/neodgm.ttf',FONTS/'neodgm.ttf');shutil.copy2(ROOT/'Resources/fonts/neodgm-LICENSE.txt',FONTS/'neodgm-LICENSE.txt')
for p in FONTS.glob('*LICENSE*'):assert 'OPEN FONT LICENSE' in p.read_text(encoding='utf-8-sig').upper()
assert 'OPEN FONT LICENSE' in (FONTS/'NotoSansKR-OFL.txt').read_text().upper()
choices=[('현재 Neo둥근모 + 기존 버튼 외곽선','neodgm.ttf',2),('현재 Neo둥근모 · 외곽선 제거','neodgm.ttf',0),('후보 A · 갈무리11','Galmuri11.ttf',0),('후보 B · 갈무리9','Galmuri9.ttf',0),('후보 C · 갈무리14','Galmuri14.ttf',0),('후보 D · Noto Sans KR Regular','NotoSansKR.ttf',0)]
def font(file,size):
 f=ImageFont.truetype(str(FONTS/file),size)
 if file=='NotoSansKR.ttf':f.set_variation_by_axes([400])
 return f
label=font('NotoSansKR.ttf',22);small=font('NotoSansKR.ttf',15)
canvas=Image.new('RGB',(1200,170+len(choices)*250),'#0c1420');d=ImageDraw.Draw(canvas)
d.text((30,24),'게임 UI 무료 폰트 비교 — 같은 문장 · 같은 크기',font=font('NotoSansKR.ttf',32),fill='#fff2d0')
d.text((30,82),'실제 TTF를 22 / 24 / 28px로 렌더. 후보 모두 SIL OFL. 이미지 생성 모델로 글꼴을 재현하지 않았습니다.',font=small,fill='#a9bfd0')
d.text((30,110),'현재 엔진/실물 기기 캡처가 아닌 파일 렌더 비교입니다. 폰트 교체 전 글리프·기기별 렌더 검증이 필요합니다.',font=small,fill='#a9bfd0')
for i,(name,file,stroke) in enumerate(choices):
 y=160+i*250;d.rectangle((20,y,1180,y+232),fill='#142331',outline='#365165',width=1);d.text((38,y+12),name,font=label,fill='#ffdc89')
 for j,size in enumerate((22,24,28)):
  yy=y+57+j*51;f=font(file,size)
  d.text((40,yy+3),f'{size}px',font=small,fill='#8babbf')
  d.rectangle((110,yy-4,575,yy+38),fill='#303f4d')
  d.text((123,yy),'공격  합성  보상 받기  장비 강화',font=f,fill='#fff6dc',stroke_width=stroke,stroke_fill='#172330')
  d.text((600,yy),'체력 11,911 / 11,911   3 / 5',font=f,fill='#ecf2f6',stroke_width=stroke,stroke_fill='#172330')
 d.text((40,y+214),'SIL OFL 1.1 · 실제 파일 해시/다운로드 출처는 manifest.json 참조',font=small,fill='#8babbf')
canvas.save(OUT/'font-comparison.png')
(OUT/'manifest.json').write_text(json.dumps(dict(assets=manifest,scope='Real font files, PIL FreeType comparison. Not physical-device/game-engine capture; not a selection or in-game font replacement.'),ensure_ascii=False,indent=2),encoding='utf-8')
(OUT/'index.html').write_text('<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>폰트 비교</title><style>body{margin:0;background:#0c1420;color:#eee}img{display:block;width:100%;max-width:1200px;margin:auto}</style><img src="font-comparison.png" alt="현재 글꼴과 갈무리11, 갈무리9, 갈무리14, Noto Sans KR 비교">',encoding='utf-8')
print(OUT/'font-comparison.png')
