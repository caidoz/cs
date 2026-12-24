"""Publish a local review desk made exclusively from native captures and cited references."""
from pathlib import Path
import html, json

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/menu-redesign-20261224'
def esc(x):return html.escape(str(x),quote=True)
def shot(path,title):
 return f'<figure><a href="{esc(path)}"><img loading="lazy" src="{esc(path)}" alt="{esc(title)}"></a><figcaption>{esc(title)}</figcaption></figure>'
def native(case,name,title):return shot(f'{"verified" if case in ("shop","menus") else "release"}/{case}-1408/{name}.png',title)
parts=['''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>여행하는 성 · 실제 게임 UI</title><style>
:root{color-scheme:dark}*{box-sizing:border-box}body{margin:0;background:#101923;color:#f4ecd9;font:16px/1.65 system-ui,sans-serif}main{max-width:1360px;margin:auto;padding:40px 24px}h1{font-size:36px}h2{margin-top:48px}p{max-width:840px;color:#b9cbda}a{color:#8cd9ed}nav{display:flex;flex-wrap:wrap;gap:20px}figure{margin:0;min-width:0}figure img{display:block;width:100%;height:auto;border:1px solid #416181}figcaption{padding:12px 0;color:#c2d1dd}.screens{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:18px}.pair{display:grid;grid-template-columns:repeat(2,minmax(0,320px));gap:20px}.reference{border-top:1px solid #416181;padding:24px 0}.reference .images{display:flex;align-items:flex-start;gap:14px;overflow:auto}.reference img{width:auto;max-width:48vw;max-height:400px}video{max-width:480px;width:100%;background:#070d13}summary{cursor:pointer;padding:20px;background:#1b3049}details{margin:20px 0}.badge{color:#e7bc63}code{overflow-wrap:anywhere}@media(max-width:850px){.screens{grid-template-columns:repeat(2,minmax(0,1fr))}main{padding:24px 14px}h1{font-size:28px}}
</style><main><span class="badge">640 × 1408 · Windows 네이티브 실행 화면</span><h1>여행하는 성의 수집 전시실</h1><p>상품마다 갖고 싶은 장면을 만들고, 상세보기에서는 실제 소유하게 될 동료와 장비를 보여줍니다. 이 페이지의 게임 화면은 구현된 빌드에서 촬영했습니다.</p><nav><a href="#screens">하단 메뉴</a><a href="#compare">변경 전후</a><a href="#playback">실제 화면 전환</a><a href="#references">10개 게임 살펴보기</a><a href="tested-build-final.json">검증 빌드 해시</a></nav><h2 id="screens">메뉴와 상세보기</h2><div class="screens">''']
for case,name,title in [
 ('shop','01-merchant-recommendations','상점 · 추천'),('shop','04-package-category','상점 · 시즌 패스'),
 ('menus','cycle-000-01-equipment','장비 · 착용 영웅과 보관함'),('menus','cycle-000-08-crew','동료 · 진형과 수집 목록'),
 ('menus','cycle-000-23-castle','성 · 시설'),('menus','cycle-000-00-lobby','모험 · 공통 하단 메뉴'),
 ('gallery','crew-43','동료 상세 · 실제 캐릭터'),('gallery','gear-family-01','장비 상세 · 실제 원화'),
 ('shop','05-pass-detail','패스 상세 · 기존 보상 트랙'),('menus','cycle-000-04-hero-growth','히어로 강화'),
 ('menus','cycle-000-25-castle-expansion-preview','성 확장 미리보기'),('shop','07-currency-category','재화 상품')]:
 parts.append(native(case,name,title))
parts.append('</div><h2 id="compare">변경 전후</h2><p>동일한 네이티브 QA 계정 조건에서 촬영했습니다. 보상·가격·강화 규칙을 유지하고 표시 방식과 리소스를 바꿨습니다.</p>')
for title,before,after in [
 ('상점 패스','before/shop-1408/04-package-category.png','verified/shop-1408/04-package-category.png'),
 ('동료 상세','before/details-1408/retro-12.png','release/details-1408/retro-12.png'),
 ('장비 상세','before/equipment-1408/stats.png','release/equipment-1408/stats.png')]:
 parts.append(f'<h3>{title}</h3><div class="pair">'+shot(before,'변경 전')+shot(after,'실제 구현')+'</div>')
parts.append('''<h2 id="playback">실제 화면 전환</h2><p>독립된 준비 계정으로 네이티브 터치 입력·스크롤·상세보기·하단 탭 전환을 재생했습니다. 무음 영상입니다.</p><video controls preload="metadata" src="recorded-tour-final/native-playback.mp4"></video><h2 id="references">10개 게임에서 살펴본 것</h2><p>공개된 서로 다른 버전의 실제 화면과 설명을 비교했습니다. 참고 이미지는 비교 자료로만 사용했습니다. 게임에 들어간 다섯 장의 신규 배경은 별도로 제작했습니다.</p><details><summary>게임별 화면 · 관찰 · 구현에 반영한 선택</summary>''')
refs=json.loads((ROOT/'content/menu-redesign-v2-20261224/reference-decisions.json').read_text(encoding='utf-8'))
for r in refs:
 parts.append('<article class="reference"><h3>'+esc(r['game'])+'</h3><div class="images">')
 for pic in r['images']:parts.append(shot('references/'+pic,r['game']+' 공개 화면'))
 parts.append('</div><p>'+esc(r['observed'])+'</p><p>'+esc(r['applied'])+'</p><a href="'+esc(r['source'])+'">원문 · 화면 출처</a>')
 if r.get('secondary'):parts.append(' · <a href="'+esc(r['secondary'])+'">추가 설명</a>')
 parts.append('</article>')
parts.append('</details><details><summary>동료 64종 · 장비 18종 실제 상세보기 전체</summary><div class="screens">')
for n in range(64):parts.append(native('gallery',f'crew-{n:02}',f'동료 {n:02}'))
for n in range(18):parts.append(native('gallery',f'gear-family-{n:02}',f'장비 {n:02}'))
parts.append('</div></details><details><summary>짧은 화면 640 × 850 확인</summary><div class="screens">')
for case,name in [('equipment','equipment-main'),('shop','04-package-category'),('details','retro-12')]:parts.append(shot(f'release-small/{case}-850/{name}.png',f'{case} · 640 × 850'))
parts.append('</div></details><p>실행: 저장소 루트의 <code>preview-menu-redesign.cmd</code>. UI REVIEW 전용 계정이 열립니다. 기존 계정과 연속 플레이 QA는 사용하지 않습니다.</p></main></html>')
(OUT/'index.html').write_text(''.join(parts),encoding='utf-8')
print(OUT/'index.html')
