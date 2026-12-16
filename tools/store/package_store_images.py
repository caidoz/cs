"""Create a local review gallery and separate image-only store handoff ZIPs."""
from pathlib import Path
import html
import json
import zipfile
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/service-launch-v2'
manifest = json.loads((OUT / 'manifest.json').read_text(encoding='utf-8'))
preview = '''<!doctype html><html lang="ko"><meta charset="utf-8"><style>
@font-face{font-family:promo;src:url('../sources/Pretendard-Bold.otf')}*{box-sizing:border-box}body{margin:0;background:#101727;color:#fff4dc;font-family:promo}header{padding:28px 40px;display:flex;align-items:center;gap:24px}header img{width:72px;height:72px;border-radius:12px}h1{font-size:27px;margin:0}p{margin:8px 0 0;color:#c6b99e;font-size:18px}section{display:grid;grid-template-columns:repeat(3,1fr);gap:22px;padding:0 40px}section img{width:100%;border-radius:12px;box-shadow:0 10px 30px #0006}</style>
<header><img src="../google/app-icon-512.png"><div><h1>캐슬 서바이버 · 머지 / 영입 / 건설</h1><p>히어로 일러스트 없이, 실제 게임 화면과 장비·성 원화로 구성한 첫 세 장</p></div></header><section>'''
preview += ''.join(f'<img src="../google/phone/{i:02d}.png">' for i in range(1, 4)) + '</section></html>'
(OUT / 'layouts/three-beat.html').write_text(preview, encoding='utf-8')
with sync_playwright() as pw:
    browser = pw.chromium.launch()
    page = browser.new_page(viewport={'width': 1440, 'height': 940}, device_scale_factor=1)
    page.goto((OUT / 'layouts/three-beat.html').as_uri())
    page.evaluate('document.fonts.ready')
    page.locator('img').evaluate_all('(els)=>Promise.all(els.map(i=>i.decode()))')
    page.screenshot(path=str(OUT / 'reference/three-beat.png'))
    browser.close()
sections = []
for platform, title in [('google', 'Google Play'), ('apple', 'App Store')]:
    files = sorted((OUT / platform).rglob('*.png'))
    with zipfile.ZipFile(OUT / f'{platform}-images.zip', 'w', zipfile.ZIP_DEFLATED) as archive:
        for path in files:
            archive.write(path, path.relative_to(OUT))
        archive.writestr('READ-ME.txt', '2026-12-15 campaign: MERGE / RECRUIT / BUILD. No hero illustrations; characters inside actual gameplay remain. Native Windows fixture screenshots with separate native equipment/castle/monster promotional foreground; platform capture and safe-area review pending. Prepared heroes, equipment, castle progression and sample wallets are not natural acquisition evidence. Icon: ' + manifest['icon'] + '. No store upload performed. See README.md and sources/captures/provenance.json in the source package.')
    cards = ''.join(f'<a href="{p.relative_to(OUT).as_posix()}"><img loading="lazy" src="{p.relative_to(OUT).as_posix()}"><span>{html.escape(p.relative_to(OUT).as_posix())}</span></a>' for p in files)
    sections.append(f'<h2>{title}</h2><p><a href="{platform}-images.zip">PNG 묶음 ZIP 다운로드</a></p><section>{cards}</section>')
document = '''<!doctype html><html lang="ko"><meta charset="utf-8"><title>캐슬 서바이버 · 스토어 이미지</title><style>
body{margin:32px;background:#0b1428;color:#edf3fa;font:16px/1.6 system-ui}a{color:#a9dfff}section{display:grid;grid-template-columns:repeat(auto-fill,minmax(210px,1fr));gap:20px}section a{background:#152338;padding:12px;border-radius:12px;text-decoration:none}img{width:100%;height:380px;object-fit:contain}span{display:block;overflow-wrap:anywhere;font-size:13px}h2{margin-top:40px}p{max-width:1000px}</style>
<h1>캐슬 서바이버 · 스토어 홍보 이미지</h1><p>2026-12-15 · 머지로 강해져라 → 히어로와 동료를 영입하라 → 거대한 성을 세워라. 첫 세 장에 게임의 세 가지 핵심 재미를 배치했습니다. Google 8장, iPhone 10장, iPad 10장.</p>
<p>실제 게임 화면 + 성·대포·장비·보스 원화 + 하단 홍보 문구로 구성했습니다. 히어로 일러스트는 사용하지 않았습니다. 게임 화면 속 영웅은 실제 플레이 모습입니다. 아이콘은 회색 석재 성벽·금빛 사자 부조·짙은 금속 대포의 V26 픽셀아트 디자인입니다.</p>
<p>현재 게임 화면은 Windows 네이티브 검토본입니다. 실제 Android/iOS 촬영 및 안전 영역 검토 후 제출하세요. 영웅·장비·성 단계·재화는 촬영용으로 준비한 격리 계정이며 자연 획득 증거가 아닙니다. 공성전은 AI 연습 화면입니다. V24 아이콘 원본도 보관했습니다.</p>
<p><a href="README.md">제작·교체 안내</a> · <a href="manifest.json">규격·해시</a> · <a href="sources/captures/provenance.json">촬영 출처</a> · <a href="reference/design-review.json">디자인 검증 결과</a></p><a href="reference/three-beat.png"><img style="width:min(100%,1440px);height:auto" src="reference/three-beat.png"></a>'''
document = document.replace('V26 픽셀아트 디자인', '중앙 문양을 빼고 대포와 포 위 사자상을 강조한 V29 SD 픽셀아트 디자인')
(OUT / 'index.html').write_text(document + ''.join(sections) + '</html>', encoding='utf-8')
print('Created index.html, google-images.zip and apple-images.zip')
