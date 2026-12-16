"""Seven Apple resolution classes, actual native desktop renderer, three scenes."""
from pathlib import Path
import hashlib,html,json,os,subprocess,time,zipfile
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/iphone-layout-review-20261214'
PROFILES=[
 ('se3','iPhone SE 3',750,1334,'111866'),
 ('13mini','iPhone 13 mini',1080,2340,'111873'),
 ('13','iPhone 13 / 14',1170,2532,'111872'),
 ('15','iPhone 15 / 16',1179,2556,'111831'),
 ('14plus','iPhone 14 Plus',1284,2778,'111854'),
 ('16pro','iPhone 16 Pro',1206,2622,'121031'),
 ('16promax','iPhone 16 Pro Max',1320,2868,'121032'),
]
SCENES={'title':'타이틀','lobby':'로비','battle':'일반 전투'}
OUT.mkdir(parents=True,exist_ok=True)
exe=ROOT/'proj.win32/Debug.win32/cs.iphone-capture.exe'
records=[]
for key,name,w,h,source in PROFILES:
 dest=OUT/key;dest.mkdir(exist_ok=True)
 raw=ROOT/f'output/iphone-viewport-capture/{key}-{time.time_ns()}';raw.mkdir(parents=True)
 (raw/'account').mkdir()
 logical_h=round(640*h/w)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(logical_h),CS_HIDE_DEBUG='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(raw/'account').as_posix()+'/',CS_PHONE_CAPTURE_PATH=raw.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (raw/'native.log').open('w',encoding='utf-8') as log:
  proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
  try:
   deadline=time.monotonic()+90
   while time.monotonic()<deadline:
    trace=raw/'capture.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    if 'FAIL' in text:raise RuntimeError(text)
    if 'DONE phone viewport captures' in text:break
    if proc.poll() is not None:raise RuntimeError(f'{name}: native exit {proc.returncode}: {raw}')
    time.sleep(.2)
   else:raise TimeoutError(str(raw))
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=10)
 for scene in SCENES:
  im=Image.open(raw/(scene+'.png')).convert('RGB')
  assert im.size==(640,logical_h),(name,im.size,logical_h)
  im.save(dest/(scene+'-native.png'))
  im.resize((w,h),Image.Resampling.NEAREST).save(dest/(scene+'.png'))
 record=dict(id=key,name=name,width=w,height=h,nativeWidth=640,nativeHeight=logical_h,source='https://support.apple.com/en-us/'+source,raw=str(raw.relative_to(ROOT)))
 records.append(record);print(f'Captured {name}: {w} x {h}; native 640 x {logical_h}',flush=True)

font_path=str(ROOT/'Resources/fonts/neodgm.ttf')
font=ImageFont.truetype(font_path,19);small=ImageFont.truetype(font_path,15);large=ImageFont.truetype(font_path,25)
def sheet(scene):
 tw=230;gap=18;head=108;bottom=44;maxh=max(round(tw*r['height']/r['width']) for r in records)
 canvas=Image.new('RGB',(gap+(tw+gap)*len(records),head+maxh+bottom),'#0c1521');d=ImageDraw.Draw(canvas)
 d.text((18,15),SCENES[scene]+' · iPhone 해상도별 네이티브 비교',font=large,fill='white')
 d.text((18,49),'Windows 실행 캡처 · 같은 시작 성/계정 · iOS 실기기/안전 영역 검증 전',font=small,fill='#b6c4d2')
 for i,r in enumerate(records):
  x=gap+i*(tw+gap);d.text((x,78),r['name'],font=small,fill='#ffda85')
  im=Image.open(OUT/r['id']/(scene+'-native.png')).convert('RGB');th=round(tw*im.height/im.width)
  canvas.paste(im.resize((tw,th),Image.Resampling.LANCZOS),(x,head))
  d.text((x,head+maxh+12),f"{r['width']} x {r['height']}",font=small,fill='white')
 canvas.save(OUT/(scene+'-comparison.jpg'),quality=94)
for scene in SCENES:sheet(scene)
strips=[Image.open(OUT/(scene+'-comparison.jpg')).convert('RGB') for scene in SCENES]
combined=Image.new('RGB',(max(im.width for im in strips),sum(im.height for im in strips)),'#0c1521')
at=0
for im in strips:combined.paste(im,(0,at));at+=im.height
combined.save(OUT/'all-scenes.jpg',quality=93)
pages=[]
for scene,title in SCENES.items():
 cards=''.join(f'<article><h3>{html.escape(r["name"])}</h3><p>{r["width"]} × {r["height"]}</p><a href="{r["id"]}/{scene}.png"><img src="{r["id"]}/{scene}-native.png"></a><p><a href="{r["id"]}/{scene}.png">해상도 크기로 보기</a> · <a href="{r["id"]}/{scene}-native.png">네이티브 원본</a></p></article>' for r in records)
 pages.append(f'<section id="{scene}"><h2>{title}</h2><div class="row">{cards}</div></section>')
document='''<!doctype html><html lang="ko"><meta charset="utf-8"><title>iPhone 화면 비교</title><style>body{margin:24px;background:#0c1521;color:#e8eef4;font-family:system-ui}nav{position:sticky;top:0;background:#152536;padding:16px;z-index:1}a{color:#8edcfd;margin-right:12px}.row{display:flex;gap:18px;overflow-x:auto}article{min-width:260px;width:260px}img{width:260px;display:block}h3{margin-bottom:4px}section{scroll-margin-top:80px}p{color:#b8c8d8;font-size:14px}</style><h1>iPhone · 타이틀 / 로비 / 일반 전투</h1><p>Windows 네이티브 실행 화면입니다. iOS 실기기·노치·Dynamic Island·safe area 인증 자료가 아닙니다. 배치 확인용으로 화면의 전체 직사각형 비율을 비교합니다.</p><p>기본 성, 동일한 샘플 재화. 전투에는 배치 확인용 동료 카드 2장을 준비했습니다. 로그인 제공자 활성 여부는 Windows 실행 환경 기준입니다.</p><nav><a href="#title">타이틀</a><a href="#lobby">로비</a><a href="#battle">일반 전투</a><a href="manifest.json">캡처 정보</a></nav>'''+''.join(pages)+'</html>'
(OUT/'index.html').write_text(document,encoding='utf-8')
manifest=dict(scope='Actual Windows native renderer at Apple full-rectangle aspect ratios. Not iOS, device, notch, safe-area or provider certification. Full-resolution PNGs are nearest-neighbor resizes of the retained 640-wide native captures.',fixture='Same starter castle, sample wallet, protagonist, prepared two companion cards for layout. Isolated local accounts; no production account or economic API requests. Ordinary native content-version/CDN reads may still occur.',exeSha256=hashlib.sha256(exe.read_bytes()).hexdigest(),profiles=records)
(OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf-8')
lines=['# iPhone 화면 비율 비교','', '7개 해상도 × 타이틀·로비·일반 전투 = 21장. index.html을 열어 비교한다.','',manifest['scope'],'','기본 성과 동일한 샘플 재화, 전투에는 동료 카드 2장을 준비한 배치 검토 픽스처다. 게임 화면을 직접 다시 그리거나 개별 UI를 이미지 편집으로 옮기지 않았다.','', '| 대표 기기 | 해상도 | Apple 규격 |','|---|---|---|']
for r in records:lines.append(f'| {r["name"]} | {r["width"]} × {r["height"]} | [규격]({r["source"]}) |')
lines+=['','각 폴더의 `*-native.png`가 실행 캡처 원본이다. `title.png/lobby.png/battle.png`는 지정 해상도로 크기를 맞춘 파일이다. 네이티브 논리 높이 반올림에 따른 1픽셀 이내 비율 오차가 있다.','', '재생성: `python tools/ui/capture_iphone_viewports.py`. 먼저 별도 Debug 실행 파일 `cs.iphone-capture.exe`를 빌드한다.','']
(OUT/'README.md').write_text('\n'.join(lines),encoding='utf-8')
with zipfile.ZipFile(OUT/'iphone-screenshots.zip','w',zipfile.ZIP_DEFLATED) as z:
 for f in OUT.rglob('*'):
  if f.is_file() and f.suffix!='.zip':z.write(f,f.relative_to(OUT))
print(OUT,flush=True)
