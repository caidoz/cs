"""Extend the iPhone native review with cover/unfolded Fold and open Flip."""
from pathlib import Path
import argparse,hashlib,html,json,os,subprocess,time,zipfile
from PIL import Image,ImageDraw,ImageFont
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'content/iphone-layout-review-20261214'
p=argparse.ArgumentParser();p.add_argument('--profile');p.add_argument('--grid-input-review',action='store_true');p.add_argument('--all-titles',action='store_true');p.add_argument('--large-only',action='store_true');p.add_argument('--max-castle',action='store_true');p.add_argument('--package-only',action='store_true');p.add_argument('--title-only',action='store_true');p.add_argument('--splash-only',action='store_true');p.add_argument('--battle-only',action='store_true');args=p.parse_args()
fold6='https://samsungmobilepress.com/media-assets/galaxy-z-fold6?tab=specs'
fold7='https://www.samsungmobilepress.com/articles/samsung-galaxy-z-fold7-raising-the-bar-for-smartphones'
flip6='https://samsungmobilepress.com/media-assets/galaxy-z-flip6?tab=specs'
PROFILES=[
 ('fold6-cover','Z Fold6 커버',968,2376,False,fold6),
 ('fold6-open','Z Fold6 펼침·세로',1856,2160,True,fold6),
 ('fold6-landscape','Z Fold6 펼침·가로',2160,1856,True,fold6),
 ('fold7-cover','Z Fold7 커버',1080,2520,False,fold7),
 ('fold7-open','Z Fold7 펼침·세로',1968,2184,True,fold7),
 ('fold7-landscape','Z Fold7 펼침·가로',2184,1968,True,fold7),
 ('flip6-open','Z Flip6 펼침',1080,2640,False,flip6),
]
SCENES={'title':'타이틀','lobby':'로비','battle':'일반 전투'}
manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'))
prior={r['id']:r for r in manifest['profiles']}
if args.all_titles:
 args.title_only=True
 existing={entry[0] for entry in PROFILES}
 for r in manifest['profiles']:
  if r['id'] not in existing:PROFILES.append((r['id'],r['name'],r['width'],r['height'],r.get('largeWindow',False),r['source']))

if args.splash_only:PROFILES.append(('16pro','iPhone 16 Pro',1206,2622,False,'https://support.apple.com/en-us/121031'))
records=[r for r in manifest['profiles'] if r['id'] not in {p[0] for p in PROFILES}]
exe=ROOT/'proj.win32/Debug.win32/cs.iphone-capture.exe'
for key,name,w,h,split,source in PROFILES:
 dest=OUT/key;dest.mkdir(exist_ok=True)
 if (args.profile and key!=args.profile) or args.package_only or (((args.title_only and not args.all_titles) or args.battle_only or args.large_only) and not split):
  records.append(json.loads((dest/'capture-info.json').read_text(encoding='utf-8')));continue
 raw=ROOT/f'output/foldable-viewport-capture/{key}-{time.time_ns()}';raw.mkdir(parents=True);(raw/'account').mkdir()
 rw=(1024 if w>h else 884) if split else 640;rh=round(rw*h/w)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(rh),CS_HIDE_DEBUG='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(raw/'account').as_posix()+'/',CS_PHONE_CAPTURE_PATH=raw.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
 if args.max_castle:env.update(CS_PHONE_MAX_CASTLE='1',CS_PORTRAIT_LOBBY='1',CS_PORTRAIT_STAGE='18')
 if split:env.update(CS_PREVIEW_ADAPTIVE='1',CS_ADAPTIVE_WIDTH=str(rw),CS_ADAPTIVE_HEIGHT=str(rh))
 if split and args.grid_input_review:env['CS_GRID_PROJECTION_REVIEW']='1'
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (raw/'native.log').open('w',encoding='utf-8') as log:
  proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
  try:
   deadline=time.monotonic()+120
   while time.monotonic()<deadline:
    trace=raw/'capture.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    if 'FAIL' in text:raise RuntimeError(text)
    gridlog=raw/'grid-input.log'
    if gridlog.exists() and 'FAIL' in gridlog.read_text():raise RuntimeError(gridlog.read_text())
    if 'DONE phone viewport captures' in text or (args.title_only and '/title.png' in text) or (args.splash_only and '/bigpixel.png' in text):break
    if proc.poll() is not None:raise RuntimeError(f'{name}: exit {proc.returncode}: {raw}')
    time.sleep(.2)
   else:raise TimeoutError(str(raw))
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=10)
 if args.max_castle and (raw/'battle-4x4.png').exists():
  Image.open(raw/'battle-4x4.png').save(dest/'battle-4x4-native.png')
 for scene in (['bigpixel'] if args.splash_only else ['battle'] if args.battle_only else ['title'] if args.title_only else SCENES):
  im=Image.open(raw/(scene+'.png')).convert('RGB');assert im.size==(rw,rh),(name,im.size)
  im.save(dest/(scene+'-native.png'));im.resize((w,h),Image.Resampling.NEAREST).save(dest/(scene+'.png'))
 if (raw/'grid-input.log').exists():(dest/'grid-input.log').write_bytes((raw/'grid-input.log').read_bytes())
 for audit_file in raw.glob('*-touch.json'):(dest/audit_file.name).write_bytes(audit_file.read_bytes())
 record=dict(id=key,name=name,width=w,height=h,nativeWidth=rw,nativeHeight=rh,source=source,raw=str(raw.relative_to(ROOT)),group='Flip' if key.startswith('flip') else 'Fold',largeWindow=split,exeSha256=hashlib.sha256(exe.read_bytes()).hexdigest())
 if args.title_only:
  previous=json.loads((dest/'capture-info.json').read_text(encoding='utf-8')) if (dest/'capture-info.json').exists() else dict(prior[key]);previous.update(titleRaw=record['raw'],titleExeSha256=record['exeSha256']);record=previous
 if args.splash_only:
  previous=prior[key];previous.update(splashRaw=record['raw'],splashExeSha256=record['exeSha256']);record=previous
 if args.battle_only:
  previous=prior[key];previous.update(battleRaw=record['raw'],battleExeSha256=record['exeSha256'],battleControls='left',battlePresentation='continuous background; centred 4-column by 4-to-8-row display projection; canonical formation unchanged');record=previous
 if args.max_castle and args.title_only:record['titleFixture']='Isolated local maximum castle stage 18; layout review, not natural acquisition proof.'
 elif args.max_castle:record.update(battleFixture='Isolated local maximum castle stage 18; 32-cell layout fixture, not naturally acquired or paid entitlement proof; 4x4 comparison uses identical cell size.')
 (dest/'capture-info.json').write_text(json.dumps(record,ensure_ascii=False,indent=2),encoding='utf-8');records.append(record)
 print(f'Captured {name}: native {rw}x{rh}; export {w}x{h}',flush=True)

fontpath=str(ROOT/'Resources/fonts/neodgm.ttf');font=ImageFont.truetype(fontpath,20);small=ImageFont.truetype(fontpath,16);large=ImageFont.truetype(fontpath,27)
lookup={r['id']:r for r in records}
representatives=[lookup[k] for k in ['16pro','fold7-cover','fold7-open','fold7-landscape','flip6-open']]
def comparison(scene,rows,name):
 height=480;gap=18;head=106;footer=66;widths=[round(height*r['width']/r['height']) for r in rows]
 canvas=Image.new('RGB',(gap+sum(w+gap for w in widths),head+height+footer),'#0c1521');d=ImageDraw.Draw(canvas)
 d.text((18,12),SCENES.get(scene,'BIGPIXEL 시작 로고')+' · iPhone / Fold / Flip',font=large,fill='white')
 d.text((18,49),'Windows 네이티브 캡처 · 실제 접힘/OS 안전 영역 검증 전',font=small,fill='#bdcbd8')
 x=gap
 for r,w in zip(rows,widths):
  d.text((x,80),r['name'],font=small,fill='#ffda85')
  im=Image.open(OUT/r['id']/(scene+'-native.png')).convert('RGB');canvas.paste(im.resize((w,height),Image.Resampling.LANCZOS),(x,head))
  d.text((x,head+height+10),f"{r['width']} x {r['height']}",font=small,fill='white')
  d.text((x,head+height+33),'전체 화면 중앙' if scene=='bigpixel' else '왼쪽 조작 / 오른쪽 전장' if scene=='battle' and r.get('largeWindow') else '전체 장면 / 세로 구성',font=small,fill='#a9c4ce');x+=w+gap
 canvas.save(OUT/(name+'.jpg'),quality=94)
for scene in SCENES:comparison(scene,representatives,scene+'-phone-foldable-comparison')
if all((OUT/r['id']/'bigpixel-native.png').exists() for r in representatives):comparison('bigpixel',representatives,'bigpixel-phone-foldable-comparison')
strips=[Image.open(OUT/(s+'-phone-foldable-comparison.jpg')).convert('RGB') for s in SCENES]
allim=Image.new('RGB',(max(im.width for im in strips),sum(im.height for im in strips)),'#0c1521');y=0
for im in strips:allim.paste(im,(0,y));y+=im.height
allim.save(OUT/'phone-foldable-all-scenes.jpg',quality=93)
sections=[]
splashes=[r for r in records if (OUT/r['id']/'bigpixel-native.png').exists()]
if splashes:
 cards=''.join(f'<article style="width:{460 if r.get("largeWindow") else 250}px"><h3>{html.escape(r["name"])}</h3><a href="{r["id"]}/bigpixel.png"><img src="{r["id"]}/bigpixel-native.png"></a></article>' for r in splashes)
 sections.append('<section id="bigpixel"><h2>BIGPIXEL 제작사 시작 로고 · 전체 화면 중앙</h2><a href="bigpixel-phone-foldable-comparison.jpg"><img class="comparison" src="bigpixel-phone-foldable-comparison.jpg"></a><details><summary>시작 로고 개별 이미지</summary><div class="row">'+cards+'</div></details></section>')
ordered=representatives+[r for r in records if r not in representatives]
for scene,title in SCENES.items():
 cards=''.join(f'<article style="width:{460 if r.get("largeWindow") else 250}px"><h3>{html.escape(r["name"])}</h3><p>{r["width"]} × {r["height"]}</p><a href="{r["id"]}/{scene}.png"><img src="{r["id"]}/{scene}-native.png"></a><p><a href="{r["id"]}/{scene}.png">해상도 파일</a> · <a href="{r["id"]}/{scene}-native.png">캡처 원본</a></p></article>' for r in ordered)
 sections.append(f'<section id="{scene}"><h2>{title}</h2><a href="{scene}-phone-foldable-comparison.jpg"><img class="comparison" src="{scene}-phone-foldable-comparison.jpg"></a><details><summary>전체 14개 화면 크기 개별 비교</summary><div class="row">{cards}</div></details></section>')
document='''<!doctype html><html lang="ko"><meta charset="utf-8"><title>iPhone·폴더블 화면 비교</title><style>body{margin:24px;background:#0c1521;color:#edf2f7;font-family:system-ui}nav{position:sticky;top:0;background:#152536;padding:16px;z-index:1}a{color:#8edcfd;margin-right:12px}.row{display:flex;gap:18px;overflow-x:auto}article{flex:none}article img{width:100%;display:block}.comparison{max-width:100%;display:block}p{color:#b8c8d8;font-size:14px}section{scroll-margin-top:80px}summary{cursor:pointer;padding:18px;background:#1a2b3d}</style><h1>iPhone + Fold + Flip · 타이틀 / 로비 / 일반 전투</h1><p>14개 화면 크기 × 3장 = 42장. 앞쪽 비교표에는 iPhone, Fold 커버·펼침 세로·가로, Flip을 함께 놓았습니다.</p><p>타이틀과 로비는 넓은 장면을 유지하고, Fold의 넓은 화면에서 전투만 장면·조작을 분리합니다. Fold 커버와 Flip은 세로 구성입니다.</p><p>실제 Windows 게임 렌더러를 각 화면 비율로 실행한 배치 자료입니다. Android/iOS 실기기, 접힘 센서·힌지·카메라 가림·safe area 검증은 포함하지 않습니다. Flip 커버에서 게임을 실행한다고 가정하지 않습니다.</p><nav><a href="#title">타이틀</a><a href="#lobby">로비</a><a href="#battle">일반 전투</a><a href="phone-foldable-screenshots.zip">전체 ZIP</a><a href="manifest.json">캡처 정보</a></nav>'''+''.join(sections)+'</html>'
if splashes:document=document.replace('<nav>','<p>BIGPIXEL 제작사 시작 로고는 전체 화면 기준 중앙입니다. 게임 타이틀 로고의 세로 배치는 유지했습니다.</p><nav><a href="#bigpixel">BIGPIXEL 시작 로고</a>')
document=document.replace('<nav>','<p>펼친 Fold의 전투는 기본 조작부가 왼쪽, 전장이 오른쪽입니다. 그리드는 조작부 정중앙에 두고, 상태바는 위쪽, 룰렛·게이지·행동 버튼은 아래쪽으로 분산합니다.</p><nav>')
if (OUT/'fold-grid-before-after.jpg').exists():document=document.replace('<nav>','<nav><a href="fold-grid-before-after.jpg">그리드 수정 전후</a>')
if (OUT/'fold-background-before-after.jpg').exists():document=document.replace('<nav>','<nav><a href="fold-background-before-after.jpg">배경 연결 수정 전후</a>')
if (OUT/'fold7-open/battle-4x4-native.png').exists():
 fixture='<section id="lobby-maximum"><h2>로비 · 최대 성 중앙 정렬</h2><p>상단 유저·재화 띠는 중앙, 우편함·환경설정은 오른쪽에 배치했습니다. 최대 성과 모닥불 위치는 유지했습니다. Windows 네이티브 검토 화면입니다.</p><div class="row">'
 for key,name in [('fold7-open','Fold7 세로'),('fold7-landscape','Fold7 가로')]:fixture+=f'<article style="width:440px"><h3>{name}</h3><a href="{key}/lobby-native.png"><img src="{key}/lobby-native.png"></a></article>'
 fixture+='</div></section><section id="maximum-castle"><h2>전투 · 16칸·32칸 비교</h2><p>동일한 칸 크기입니다. 최대 성과 32칸은 검토용 배치이며 실제 획득·결제 검증이 아닙니다.</p><div class="row">'
 for key,name in [('fold7-open','Fold7 세로'),('fold7-landscape','Fold7 가로')]:
  for file,label in [('battle-4x4-native.png','4×4 / 16칸'),('battle-native.png','4×8 / 32칸')]:fixture+=f'<article style="width:440px"><h3>{name} · {label}</h3><a href="{key}/{file}"><img src="{key}/{file}"></a></article>'
 document=document.replace('<nav>', '<nav><a href="#lobby-maximum">로비 최대 성</a><a href="#maximum-castle">전투 그리드 비교</a>')
 document=document.replace('</nav>','</nav>'+fixture+'</div></section>',1)
if (OUT/'menus/menu-0.png').exists():
 menu_names=['장비','동료','상점','성 관리','설정']
 menu_section='<section id="menus"><h2>일반 메뉴 · 절반 배치</h2><p>일반 메뉴와 전투 조작부 모두 화면 절반을 사용합니다. Windows 네이티브 캡처입니다.</p><div class="row">'
 for i,name in enumerate(menu_names):menu_section+=f'<article style="width:440px"><h3>{name}</h3><a href="menus/menu-{i}.png"><img src="menus/menu-{i}.png"></a></article>'
 document=document.replace('</html>',menu_section+'</div></section></html>')
if (OUT/'grid-projection-checks.json').exists():document=document.replace('<nav>','<nav><a href="grid-projection-checks.json">Grid input checks</a>')
if (OUT/'touch-target-checks.json').exists():document=document.replace('<nav>','<nav><a href="touch-target-checks.json">Touch targets</a>')
if (OUT/'title-responsive/checks.json').exists():
 responsive=json.loads((OUT/'title-responsive/checks.json').read_text(encoding='utf-8'))
 section='<section id="title-responsive"><h2>일반 화면 · 해상도가 달라도 같은 구성</h2><p>일반 화면은 동일한 버튼 비율을 유지합니다. 태블릿·펼친 폴더블의 대형 분할 모드에서만 별도 배율을 적용합니다. 아래는 실제 Windows 창 캡처입니다.</p><div class="row">'
 for r in responsive['profiles']:
  section+=f'<article style="width:320px"><h3>{r["width"]} × {r["height"]}</h3><a href="title-responsive/{r["file"]}"><img src="title-responsive/{r["file"]}"></a></article>'
 document=document.replace('<nav>','<nav><a href="#title-responsive">일반 화면 비율 비교</a>')
 document=document.replace('</nav>','</nav>'+section+'</div></section>',1)
(OUT/'index.html').write_text(document,encoding='utf-8')
manifest.update(profiles=records,scope='Actual Windows native renderer at manufacturer full-rectangle aspect ratios. Not iOS/Android device, notch, safe-area or provider certification. Resolution exports resize the retained native captures; per-profile native sizes are listed.',validation=dict(scenes=42,nativeCaptures=42,exportDimensions='passed'),foldableScope='Manufacturer rectangle resolutions, normalized native desktop windows. No hinge sensor, physical dp, rotation lifecycle or device inset certification.')
manifest['validation']['bigpixelSplashCaptures']=len(splashes)
(OUT/'manifest.json').write_text(json.dumps(manifest,ensure_ascii=False,indent=2),encoding='utf-8')
readme=(OUT/'README.md').read_text(encoding='utf-8').split('\n## 폴더블 추가')[0]
readme+='\n## 폴더블 추가\n\nFold6·Fold7 각각 커버/펼침 세로/펼침 가로, Flip6 펼침을 추가했다. 총 14개 크기 × 3장 = 42장. index.html에서 아이폰과 함께 비교한다.\n\n'
for r in records:
 if r.get('group'):readme+=f'- {r["name"]}: {r["width"]} × {r["height"]} · [삼성 규격]({r["source"]})\n'
readme+='\n펼침 화면의 캡처 창은 비율 검토용으로 정규화한 크기이며 기기의 실제 dp 값이나 OS inset 측정값이 아니다. 기존 아이폰 ZIP은 앞선 21장, phone-foldable-screenshots.zip은 추가 화면을 포함한다.\n'
readme+='\n전투 조작 분리 화면은 그리드 중심을 패널 세로 중앙에 둔다. 룰렛·보급력·행동 버튼은 그 아래에 일정 간격으로 이어지며, 낮은 창에서는 버튼이 화면 밖으로 나가지 않도록 셀 크기를 제한한다. 일반폰 배치와 전장 바닥/충돌 좌표는 유지한다.\n'
readme+='\n전투 배경·선로는 전체 화면에 이어지고 조작 UI가 그 위에 놓인다. 수치 바는 그리드 위로, 룰렛과 행동 버튼은 아래로 간격을 벌린다. 배경 범위와 배우·충돌 좌표는 서로 독립적이다.\n'
readme+='\n기본 전투 배치는 왼쪽 조작부 / 오른쪽 전장이다. 몬스터와 공격 방향을 반전하지 않는다. 그리드는 가로·세로 정중앙, 상태바는 상단, 룰렛·게이지·세 행동 버튼은 하단에 분산하고 전투 진행 표시는 기존보다 내려 배치한다.\n'
(OUT/'README.md').write_text(readme,encoding='utf-8')
with zipfile.ZipFile(OUT/'phone-foldable-screenshots.zip','w',zipfile.ZIP_DEFLATED) as z:
 for f in OUT.rglob('*'):
  if f.is_file() and f.suffix!='.zip':z.write(f,f.relative_to(OUT))
print('PASS 42 screens including Fold cover/unfolded portrait/landscape and Flip',flush=True)
