"""A compact desk comparing actual rejected and revised native screens."""
from pathlib import Path
import html

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/menu-refinement-20261224'
def shot(path,label):
 p=html.escape(path,quote=True);label=html.escape(label)
 return f'<figure><a href="{p}"><img loading="lazy" src="{p}" alt="{label}"></a><figcaption>{label}</figcaption></figure>'
parts=['''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>하단 메뉴 수정본</title><style>
*{box-sizing:border-box}body{margin:0;background:#17232c;color:#f4ecd9;font:16px/1.6 system-ui,sans-serif}main{max-width:1180px;padding:32px 20px;margin:auto}h1{font-size:30px}h2{font-size:23px;margin-top:40px}p{color:#bac8cc;max-width:780px}a{color:#92c7d4}.screens{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:20px}.pair{display:grid;grid-template-columns:repeat(2,minmax(0,340px));gap:24px}figure{margin:0;min-width:0}img{display:block;width:100%;height:auto}figcaption{padding:10px 0;color:#c6d2d5}details{margin:28px 0}summary{cursor:pointer;padding:16px;background:#22363d}video{display:block;width:100%;max-width:400px}nav{display:flex;gap:24px;flex-wrap:wrap}@media(max-width:740px){main{padding:24px 12px}.screens{grid-template-columns:repeat(2,minmax(0,1fr))}.pair{gap:12px}}
</style><main><h1>하단 메뉴 수정본</h1><p>큰 배경과 전시실 장식을 걷어내고, 상품·동료·장비를 중심으로 다시 정리했습니다. 아래는 실제 게임 실행 화면입니다.</p><nav><a href="#comparison">직전 버전과 비교</a><a href="#playback">실제 화면 전환</a><a href="tested-build-final.json">빌드 기록</a></nav><h2>수정한 화면</h2><div class="screens">''']
for folder,file,label in [
 ('shop','04-package-category','패스 상품 · 종류와 보상, 가격'),
 ('menus','cycle-000-01-equipment','장비 · 실제 착용 모습'),
 ('gallery','crew-12','동료 상세 · 캐릭터와 기술'),
 ('gallery','gear-family-01','장비 상세 · 장비와 성능'),
 ('shop','05-pass-detail','패스 상세 · 진행과 보상'),
 ('menus','cycle-000-08-crew','동료 · 진형과 목록')]:parts.append(shot(f'final-native/{folder}-1408/{file}.png',label))
parts.append('</div><h2 id="comparison">직전 버전과 비교</h2>')
for title,before,after in [
 ('패스 상품','verified/shop-1408/04-package-category.png','shop-1408/04-package-category.png'),
 ('동료 상세','release/gallery-1408/crew-12.png','gallery-1408/crew-12.png'),
 ('장비 상세','release/gallery-1408/gear-family-01.png','gallery-1408/gear-family-01.png'),
 ('장비 화면','verified/menus-1408/cycle-000-01-equipment.png','menus-1408/cycle-000-01-equipment.png')]:
 parts.append(f'<h3>{title}</h3><div class="pair">'+shot('../menu-redesign-20261224/'+before,'직전 검토본')+shot('final-native/'+after,'이번 수정본')+'</div>')
parts.append('<h2 id="playback">실제 화면 전환</h2><video controls preload="metadata" src="recorded-final/native-playback.mp4"></video><details><summary>짧은 화면 · 640 × 850</summary><div class="screens">')
for folder,file in [('shop','04-package-category'),('equipment','stats'),('details','retro-12')]:parts.append(shot(f'final-small/{folder}-850/{file}.png',folder))
parts.append('</div></details><details><summary>동료 64종 · 장비 18종 상세보기 전체</summary><div class="screens">')
for n in range(64):parts.append(shot(f'final-native/gallery-1408/crew-{n:02}.png',f'동료 {n:02}'))
for n in range(18):parts.append(shot(f'final-native/gallery-1408/gear-family-{n:02}.png',f'장비 {n:02}'))
parts.append('</div></details><p>기존 계정과 분리된 UI REVIEW 계정에서 촬영했습니다.</p></main></html>')
(OUT/'index.html').write_text(''.join(parts),encoding='utf-8')
print(OUT/'index.html')
