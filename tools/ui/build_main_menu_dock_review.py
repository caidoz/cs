"""Show the five main-menu buttons themselves, using actual native captures."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/main-menu-dock-20261224'
def image(path,label):return f'<figure><a href="{path}"><div class="dock"><img src="{path}" alt="{label}"></div></a><figcaption>{label}</figcaption></figure>'
parts=['''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>하단 메인 메뉴 다섯 버튼</title><style>body{margin:0;background:#14212b;color:#f3eddf;font:16px/1.6 system-ui,sans-serif}main{max-width:1280px;margin:auto;padding:32px 20px}h1{font-size:29px}.pair{display:grid;grid-template-columns:1fr 1fr;gap:20px;margin-bottom:32px}figure{margin:0}.dock{aspect-ratio:640/180;position:relative;overflow:hidden;background:#101e2a}.dock img{position:absolute;width:100%;bottom:0;left:0}figcaption{padding:8px 0;color:#bfd0d5}a{color:#91d2df}video{width:100%;max-width:420px}details img{max-width:420px;width:100%}@media(max-width:760px){.pair{grid-template-columns:1fr}}</style><main><h1>상점 · 장비 · 모험 · 동료 · 성</h1><p>이번 수정 대상은 화면 맨 아래 다섯 개 메인 메뉴 버튼입니다. 아래 비교는 실제 게임 화면의 하단 부분입니다.</p>''']
for index,name in [(0,'lobby'),(1,'equipment'),(8,'crew'),(11,'shop-treasure'),(23,'castle')]:
 file=f'cycle-000-{index:02}-{name}.png'
 parts.append('<div class="pair">'+image('../menu-refinement-20261224/final-native/menus-1408/'+file,'이전')+image('native/menus-1408/'+file,'수정')+'</div>')
parts.append('<h2>잠긴 동료 메뉴</h2>')
parts.append(image('native/dock-locked-1408/cycle-000-00-lobby.png','아이콘을 남기고 작은 잠금 표시 · 탭해도 해금되거나 이동하지 않음'))
parts.append('<details><summary>짧은 화면 640 × 850</summary>')
parts.append(image('small/menus-850/cycle-000-00-lobby.png','640 × 850'))
parts.append('</details><h2>실제 화면 전환</h2><video controls preload="metadata" src="recorded-main-menu/native-playback.mp4"></video></main></html>')
(OUT/'index.html').write_text(''.join(parts),encoding='utf-8');print(OUT/'index.html')
