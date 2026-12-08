"""Export native-resource launch art and exact-screenshot store layouts.

No generated illustration is consumed. Native sprites retain hard pixels;
screenshots are placed as complete, unretouched images by Chromium.
Run from any directory: python tools/store/build_pixel_launch.py [--install]
"""
from pathlib import Path
import argparse
import hashlib
import html
import json
import shutil
from PIL import Image, ImageDraw
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/pixel-launch-v1'
NAVY = '#0b1428'
SOURCES = {
    'hero': 'asset_library/production/promo-robin-illustration.png',
    'slime': 'Resources/res/c33.png',
    'castle': 'asset_library/production/portrait-castle-19.png',
    'turret': 'asset_library/production/portrait-turret-19.png',
    'wheel': 'asset_library/production/portrait-wheel-19.png',
    'font': 'Resources/fonts/neodgm.ttf',
    'dragon': 'output/item-series/runtime/store-pixel-20261207/raid-dragon/cannon-4-impact.png',
    'volley': 'output/item-series/runtime/store-pixel-20261207/raid-dragon/cannon-3-fire.png',
    'lion': 'output/item-series/runtime/store-pixel-20261207/raid-lion/cannon-3-fire.png',
    'formation': 'output/rail-story/settings-followup-normal-850/qa-normal-current.png',
}


def write(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text, encoding='utf-8')


def save(image, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    image.save(path, optimize=True)


def native_assets():
    inputs = OUT / 'inputs'
    inputs.mkdir(parents=True, exist_ok=True)
    records = []
    for name, source in SOURCES.items():
        original = ROOT / source
        target = inputs / (name + ('.ttf' if name == 'font' else '.png'))
        if name == 'font':
            shutil.copy2(original, target)
        else:
            # Some runtime .png IDs contain WebP. Export genuine PNG, no pixel edits.
            save(Image.open(original).convert('RGBA'), target)
        records.append(dict(name=name, source=source,
                            sha256=hashlib.sha256(original.read_bytes()).hexdigest(),
                            desktop_capture=name in ('dragon', 'volley', 'lion', 'formation')))
    shutil.copy2(ROOT / 'Resources/fonts/neodgm-LICENSE.txt', inputs / 'font-LICENSE.txt')
    # A single idle frame from the actual slime atlas, not a new monster design.
    slime = Image.open(inputs / 'slime.png').convert('RGBA').crop((0, 0, 64, 49))
    save(slime, inputs / 'slime-idle.png')
    # An explicitly cropped excerpt of the actual battlefield, no retouching.
    save(Image.open(inputs / 'dragon.png').crop((0, 110, 640, 810)), inputs / 'battle-detail.png')
    # Same 19th-castle dimensions, front axle, wheel locations and turret foot
    # as PortraitCastleArt and drawPortraitCastlePreview (screen Y inverted).
    assembly = Image.new('RGBA', (500, 630))
    hull = Image.open(inputs / 'castle.png').resize((431, 576), Image.Resampling.NEAREST)
    assembly.alpha_composite(hull, (20, 0))
    wheel = Image.open(inputs / 'wheel.png').resize((86, 86), Image.Resampling.NEAREST)
    for i in range(4):
        axle = int(431 * (.15 + (.84 - .15) * i / 3))
        assembly.alpha_composite(wheel, (20 + axle - 43, 576 - int(86 * .42)))
    gun = Image.open(inputs / 'turret.png').convert('RGBA')
    assembly.alpha_composite(gun, (20 + int(431 * .84) - 152, 576 - 34 - gun.height))
    save(assembly, inputs / 'lion-castle-assembly.png')
    write(OUT / 'sources.json', json.dumps(records, ensure_ascii=False, indent=2))


def paste_fit(canvas, art, box):
    x, y, w, h = box
    art = art.copy()
    art.thumbnail((w, h), Image.Resampling.NEAREST)
    canvas.alpha_composite(art, (x + (w-art.width)//2, y + (h-art.height)//2))


def icons():
    inputs = OUT / 'inputs'
    gun = Image.open(inputs / 'turret.png').convert('RGBA')
    castle = Image.open(inputs / 'lion-castle-assembly.png').convert('RGBA')
    hero = Image.open(inputs / 'hero.png').convert('RGBA')
    slime = Image.open(inputs / 'slime-idle.png').convert('RGBA')
    for concept in ('a-lion-cannon', 'b-rolling-castle', 'c-captain-slime'):
        tile = Image.new('RGBA', (128, 128), NAVY)
        if concept.startswith('a'):
            # A bold native lion-cannon emblem; 84px silhouette in 128px canvas.
            paste_fit(tile, gun, (22, 25, 84, 74))
            d = ImageDraw.Draw(tile)
            for x, y in ((28, 29), (98, 88)):
                d.rectangle((x-2, y, x+2, y), fill='#ffd877')
                d.rectangle((x, y-2, x, y+2), fill='#ffd877')
        elif concept.startswith('b'):
            paste_fit(tile, castle, (24, 18, 80, 92))
        else:
            paste_fit(tile, hero, (36, 24, 55, 78))
            paste_fit(tile, slime, (22, 77, 36, 28))
        # Limited palette at the authored 128px working grid, no dithering.
        # The selected silhouette and all source geometry remain unchanged.
        tile = tile.convert('RGB').quantize(colors=48, dither=Image.Dither.NONE).convert('RGBA')
        for size in (48, 64, 128, 192, 512, 1024):
            exported = tile.resize((size, size), Image.Resampling.NEAREST)
            save(exported.convert('RGB'), OUT / f'icons/{concept}-{size}.png')
        if concept.startswith('a'):
            foreground = tile.copy()
            # Keep the icon's background separate for Android adaptive launchers.
            px = foreground.load()
            bg = (11, 20, 40, 255)
            for y in range(128):
                for x in range(128):
                    if px[x, y] == bg:
                        px[x, y] = (0, 0, 0, 0)
            save(foreground.resize((432, 432), Image.Resampling.NEAREST),
                 OUT / 'device/android/ic_launcher_foreground.png')
    selected = Image.open(OUT / 'icons/a-lion-cannon-1024.png')
    save(selected, OUT / 'apple/app-icon-1024.png')
    # Play requests a 32-bit PNG; all pixels remain opaque.
    save(selected.resize((512, 512), Image.Resampling.NEAREST).convert('RGBA'),
         OUT / 'google/app-icon-512.png')
    save(selected.resize((512, 512), Image.Resampling.NEAREST), OUT / 'onestore/app-icon-512.png')


CSS = '''@font-face{font-family:pixel;src:url("../inputs/font.ttf")}
*{box-sizing:border-box}html,body{margin:0;background:#0b1428;color:#fff;font-family:pixel,sans-serif}
img{image-rendering:pixelated}h1,p{margin:0}h1{font-weight:normal;line-height:1.25;letter-spacing:-.025em}
.gold{color:#ffd277}.muted{color:#9db5c1}.art{position:absolute;object-fit:contain}
'''


def document(body, css=''):
    return '<!doctype html><meta charset="utf-8"><style>' + CSS + css + '</style>' + body


def layouts():
    for index, (title, sub, shot, tag) in enumerate([
        ('덩치는 네가 크고,<br>화력은 우리가 세다.', '거대 보스에 맞서는 스킬과 공성 포격', 'dragon', '보스 레이드'),
        ('성째로,<br>털러 갑니다.', '사자왕의 성과 함께하는 약탈 원정', 'lion', '이동하는 성'),
        ('돌리고. 합치고.<br>한 방에 쓸어 담고.', '룰렛 장비를 합쳐 나만의 진형으로', 'formation', '룰렛 · 합성 · 전투'),
        ('우리가…<br>나쁜 놈들이었어?', '몬스터 입장에선 수상한 우리 원정대', 'volley', '픽셀 약탈 코미디'),
    ], 1):
        # Whole source screenshot, no cropping, UI replacement or stretched axes.
        body = f'''<main class="page"><header><p class="gold tag">캐슬 서바이버 / {tag}</p>
        <h1>{title}</h1><p class="muted sub">{sub}</p></header>
        <div class="screen"><img src="../inputs/{shot}.png"></div>
        <footer>실제 게임 화면 · 연출 이미지는 게임 내 리소스 사용</footer></main>'''
        css = '''.page{width:100vw;height:100vh;position:relative;overflow:hidden}
        header{height:17%;padding:4.5vw 6vw 0}.tag{font-size:2.4vw;margin-bottom:1.9vw}
        h1{font-size:5.6vw}.sub{font-size:2.45vw;margin-top:1.7vw}
        .screen{position:absolute;top:19%;bottom:5%;left:4%;right:4%;display:flex;justify-content:center;align-items:center}
        .screen img{max-width:100%;max-height:100%;width:auto;height:auto;outline:2px solid #496171}
        footer{position:absolute;bottom:1.8%;width:100%;text-align:center;font-size:1.65vw;color:#9db5c1}'''
        write(OUT / f'layouts/screenshot-{index:02d}.html', document(body, css))
    for key, headline, sub in (
        ('a', '우리가…<br>나쁜 놈들이었어?', '몬스터 입장에선 수상한 원정대'),
        ('b', '성째로,<br>털러 갑니다.', '사자왕의 성을 타고 떠나는 원정'),
        ('c', '덩치는 네가 크고,<br>화력은 우리가 세다.', '거대 보스 × 스킬 × 공성 포격'),
    ):
        body = f'''<main class="concept-{key}"><section><p class="gold">캐슬 서바이버</p><h1>{headline}</h1><p class="muted sub">{sub}</p></section>
        <img class="castle art" src="../inputs/lion-castle-assembly.png">
        <img class="hero art" src="../inputs/hero.png"><img class="slime art" src="../inputs/slime-idle.png">
        <div class="shot"><img src="../inputs/battle-detail.png"></div><div class="rail"></div></main>'''
        css = '''main{width:100vw;height:100vh;position:relative;overflow:hidden}
        section{position:absolute;left:5%;top:13%;z-index:3;width:50%}section>p{font-size:2.7vw}
        h1{font-size:4.2vw;margin-top:2vw}.sub{font-size:1.8vw;margin-top:2.2vw}
        .castle{height:82%;left:50%;bottom:5%}.hero{height:24%;left:43%;bottom:9%;z-index:4}
        .slime{width:9%;left:34%;bottom:9%;z-index:4}.shot{display:none;position:absolute;right:2%;top:8%;height:84%;width:46%;overflow:hidden}
        .shot img{height:100%;width:100%;object-fit:contain;object-position:right center}
        .concept-b .castle{height:90%;left:56%}.concept-b .hero{left:49%}.concept-b .slime{display:none}
        .concept-c .shot{display:block}.concept-c .castle,.concept-c .hero,.concept-c .slime{display:none}
        .rail{position:absolute;bottom:7%;left:0;right:0;height:3px;background:#5e7488}'''
        write(OUT / f'layouts/feature-{key}.html', document(body, css))
    # Clean launch image: no marketing claim or loading progress in OS splash.
    body = '''<main><p class="brand">캐슬<br>서바이버</p>
    <img class="castle art" src="../inputs/lion-castle-assembly.png">
    <img class="hero art" src="../inputs/hero.png"><div class="rail"></div></main>'''
    css = '''main{width:100vw;height:100vh;position:relative;overflow:hidden}
    .brand{position:absolute;top:20%;left:0;width:100%;text-align:center;color:#ffd277;font-size:9vw;line-height:1.3}
    .castle{width:50%;height:39%;left:25%;top:40%}.hero{width:10%;height:12%;left:68%;top:68%}
    .rail{position:absolute;left:13%;right:13%;top:80%;height:3px;background:#5e7488}'''
    write(OUT / 'layouts/splash.html', document(body, css))
    body = '<h1>캐슬 서바이버 / 픽셀 런칭 키트</h1><p>사자왕의 성 · 실제 거대 보스 전투 · 인게임 리소스</p><section class="icons">'
    for name, label in [('a-lion-cannon','A / 사자왕 복합포'),('b-rolling-castle','B / 사자왕의 성'),('c-captain-slime','C / 검사와 슬라임')]:
        body += f'<div><img src="../icons/{name}-512.png"><p>{label}</p><img class="small" src="../icons/{name}-48.png"><img class="small circle" src="../icons/{name}-48.png"></div>'
    body += '</section><section class="shots">'
    for i in range(1,5):
        body += f'<img src="../google/screenshot-candidates/{i:02d}.png">'
    body += '</section>'
    css = '''body{padding:40px}h1{font-size:38px;color:#ffd277}body>p{font-size:22px;margin-top:18px;color:#9db5c1}
    .icons{display:flex;gap:45px;margin-top:32px}.icons>div{width:250px}.icons img{width:150px}.icons p{font-size:20px;margin:14px 0}
    .icons img.small{width:48px;height:48px;margin-right:12px}.circle{border-radius:50%}
    .shots{display:flex;gap:28px;margin-top:30px}.shots img{width:233px;height:auto;align-self:start}'''
    write(OUT / 'layouts/contact-sheet.html', document(body, css))


def render():
    with sync_playwright() as p:
        browser = p.chromium.launch(headless=True)
        def shot(layout, target, w, h):
            page = browser.new_page(viewport={'width': w, 'height': h}, device_scale_factor=1)
            page.goto((OUT / 'layouts' / layout).as_uri())
            page.evaluate('document.fonts.ready')
            page.locator('img').evaluate_all('(els)=>Promise.all(els.map(i=>i.decode()))')
            target.parent.mkdir(parents=True, exist_ok=True)
            page.screenshot(path=str(target), animations='disabled')
            page.close()
            # App Store rejects alpha even when every alpha value is 255.
            save(Image.open(target).convert('RGB'), target)
        for i in range(1, 5):
            for store, size in [('google', (1080, 1920)), ('onestore', (720, 1280)), ('apple', (1290, 2796))]:
                shot(f'screenshot-{i:02d}.html', OUT / f'{store}/screenshot-candidates/{i:02d}.png', *size)
        for key in 'abc':
            shot(f'feature-{key}.html', OUT / f'google/feature-{key}-1024x500.png', 1024, 500)
        shot('splash.html', OUT / 'device/splash-1080x2340.png', 1080, 2340)
        shot('contact-sheet.html', OUT / 'preview.png', 1120, 980)
        browser.close()


def install():
    backup = OUT / 'previous-device-assets'
    def replace(source, relative):
        target = ROOT / relative
        old = backup / relative
        if target.exists() and not old.exists():
            old.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(target, old)
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, target)
    icon = Image.open(OUT / 'icons/a-lion-cannon-1024.png')
    for density, size in [('mdpi',48),('hdpi',72),('xhdpi',96),('xxhdpi',144),('xxxhdpi',192)]:
        exported = OUT / f'device/android/{density}.png'
        save(icon.resize((size,size), Image.Resampling.NEAREST), exported)
        replace(exported, f'proj.android/app/res/mipmap-{density}/ic_launcher.png')
    replace(OUT / 'device/android/ic_launcher_foreground.png', 'proj.android/app/res/drawable-nodpi/ic_launcher_foreground.png')
    catalog = ROOT / 'proj.ios_mac/ios/Images.xcassets/AppIcon.appiconset/Contents.json'
    data = json.loads(catalog.read_text(encoding='utf-8'))
    old = backup / catalog.relative_to(ROOT)
    if not old.exists():
        old.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(catalog, old)
    for entry in data['images']:
        size = round(float(entry['size'].split('x')[0]) * float(entry['scale'][:-1]))
        filename = entry.setdefault('filename', 'AppIcon-1024.png')
        exported = OUT / 'device/ios' / filename
        save(icon.resize((size,size), Image.Resampling.NEAREST).convert('RGB'), exported)
        replace(exported, (catalog.parent / filename).relative_to(ROOT).as_posix())
    write(catalog, json.dumps(data, indent=2) + '\n')
    replace(OUT / 'device/splash-1080x2340.png', 'proj.ios_mac/ios/LaunchScreenBackground.png')


def gallery():
    cards = ''.join(f'<figure><img src="icons/{c}-512.png"><figcaption>{label}</figcaption></figure>' for c,label in [
        ('a-lion-cannon','A · 사자왕 복합포 / 적용안'),('b-rolling-castle','B · 사자왕의 성'),('c-captain-slime','C · 검사와 슬라임')])
    cards += ''.join(f'<figure class="wide"><img src="google/feature-{c}-1024x500.png"><figcaption>콘셉트 {c.upper()}</figcaption></figure>' for c in 'abc')
    cards += ''.join(f'<figure><img src="google/screenshot-candidates/{i:02d}.png"><figcaption>플레이 화면 {i}</figcaption></figure>' for i in range(1,5))
    guide = '''<h1>캐슬 서바이버 · 한국어 등록 이미지</h1><p>2026-12-07 · 인게임 리소스 기반 픽셀 버전 v1</p>
    <p>우선안: 사자왕 복합포 아이콘 + 거대 보스/포격 스크린샷. 홍보 핵심 문구: “우리가… 나쁜 놈들이었어?”<br>
    세계관 연출은 밝은 약탈 코미디. GTA 명칭·로고·공식 모바일판 주장은 사용하지 않음.</p>
    <p><b>현재 상태:</b> Android/iOS 아이콘과 실행 이미지 프로젝트 적용. 외부 콘솔 등록 0건.<br>
    콘솔 연결을 검색했으나 해당 서비스 도구가 없음. 계정 인증 자료는 읽거나 업로드하지 않음.</p>
    <table><tr><th>대상</th><th>파일</th><th>등록 위치</th></tr>
    <tr><td>Google Play</td><td>google/app-icon-512.png<br>google/feature-a/b/c-1024x500.png (1개 선택)<br>google/screenshot-candidates/01~04.png</td><td>Play Console → 앱 → 사용자 늘리기 → 스토어 등록정보 → 기본 스토어 등록정보 → 한국어 → 그래픽</td></tr>
    <tr><td>Apple</td><td>apple/app-icon-1024.png (Xcode에도 적용)<br>apple/screenshot-candidates/01~04.png</td><td>아이콘: Xcode AppIcon → Archive/업로드<br>스크린샷: App Store Connect → 나의 앱 → iOS 앱 버전 → 한국어 → 앱 미리보기 및 스크린샷 (1290×2796)</td></tr>
    <tr><td>ONE store</td><td>onestore/app-icon-512.png<br>onestore/screenshot-candidates/01~04.png</td><td>ONEconsole → 상품 → 해당 게임 → 상세정보/상품정보 → 대표 아이콘·스크린샷 (최소 2장, 최대 8장)</td></tr>
    <tr><td>폰 실행 이미지</td><td>device/splash-1080x2340.png<br>device/android, device/ios</td><td>스토어 업로드 칸이 아니라 앱 빌드에 포함. Android 12+는 OS 중앙 아이콘 스플래시, iOS는 LaunchScreen.</td></tr></table>
    <p><b>스크린샷 후보의 범위:</b> Windows 네이티브 앱에서 캡처한 실제 렌더링이다. 01·02·04는 최신 cs.exe의 격리된 사자왕의 성 레이드 연출 검사에서 촬영했다.
    해당 검사에는 획득 절차를 생략한 성/동료 배치가 포함되며 정상 획득·성장 시간의 증거가 아니다. 03은 기존 일반 전투 QA 캡처다.
    UI를 다시 그리거나 몬스터·스킬을 합성하지 않았고, 전체 원본을 비율 유지해 배치했다.
    iPhone/Android 실기기 캡처 또는 인증으로 표시하지 않는다. 특히 Apple 업로드 전 iOS 릴리스 빌드의 동일 장면으로 inputs를 교체하고 재출력해야 한다.
    현재 레이드 상품 글자 겹침이 원본에 보여 스크린샷은 검토 후보로 분류했다. 이 문제와 기기 캡처 확인 전 최종 심사 이미지로 간주하지 말 것.</p>
    <p>사자왕의 성은 PortraitCastleArt의 19번째 일반 성, 사자왕 복합포는 CastleTurrets의 19번째 무기다. 마왕성·마왕의 심장은 홍보 자산에 사용하지 않았다.
    성 전체안은 게임과 같은 차축/포탑 기준으로 실제 부품을 배치했다. 작은 아이콘은 과밀을 피하기 위해 사자왕 복합포만 강조했다.</p>
    <p>재출력: <code>python tools/store/build_pixel_launch.py --install</code>. 기존 단말 자산은 previous-device-assets에 보존한다.
    원본/폰트/프롬프트/홍보물은 Resources 런타임 팩에 추가하지 않는다. 최종 선택에 생성형 원화는 사용하지 않았다.
    초기 imagegen 원화는 drafts/rejected-illustration에 별도 보존한다.</p>
    <p>규격 출처:
    <a href="https://support.google.com/googleplay/android-developer/answer/9866151">Google 이미지 규격</a> ·
    <a href="https://developer.apple.com/help/app-store-connect/reference/app-information/screenshot-specifications">Apple 스크린샷 규격</a> ·
    <a href="https://developer.apple.com/help/app-review/guideline-reference/2-3-3-screenshots/">Apple 실제 앱 화면 원칙</a> ·
    <a href="https://onestore-dev.gitbook.io/dev/help/faq/apps">ONE store 스크린샷 수</a> ·
    <a href="https://onestore-dev.gitbook.io/dev/docs/apps">ONEconsole 등록 안내</a> ·
    <a href="https://developer.android.com/develop/ui/views/launch/splash-screen">Android 스플래시</a>.
    ONE store 512 아이콘/720×1280 후보는 공통 호환용 출력이며 콘솔 입력칸의 현재 규격을 최종 확인할 것.</p>'''
    write(OUT / 'index.html', '<!doctype html><meta charset="utf-8"><title>캐슬 서바이버 등록 이미지</title><style>body{background:#0b1428;color:#e7eef2;font:16px/1.7 Malgun Gothic,sans-serif;max-width:1400px;margin:36px auto;padding:24px}h1{color:#ffd277}a{color:#80d9e1}table{border-collapse:collapse;width:100%}td,th{border:1px solid #496171;padding:14px;text-align:left}.gallery{display:flex;flex-wrap:wrap}figure{width:240px;margin:18px}figure.wide{width:600px}figure img{width:100%;image-rendering:pixelated}figcaption{padding:10px 0}</style>' + guide + '<div class="gallery">' + cards + '</div>')
    write(OUT / 'copy-ko.json', json.dumps({
        'name':'캐슬 서바이버', 'hero_headline':'우리가… 나쁜 놈들이었어?',
        'castle_headline':'성째로, 털러 갑니다.',
        'battle_headline':'덩치는 네가 크고, 화력은 우리가 세다.',
        'short_description':'룰렛 장비를 합쳐 진형을 만들고, 거대 보스에 맞서 성을 키우는 픽셀 약탈 RPG',
        'subtitle':'돌리고 합치고 성째로 떠나는 원정',
        'status':'Local assets installed. External console uploads: none. Screenshots require mobile release capture and UI review.'
    }, ensure_ascii=False, indent=2))


def validate():
    rows = []
    for folder in ('apple','google','onestore','icons','device'):
        for path in sorted((OUT/folder).rglob('*.png')):
            im = Image.open(path)
            assert im.format == 'PNG'
            if folder == 'apple': assert im.mode == 'RGB'
            if path.name == 'app-icon-512.png' and folder == 'google':
                assert im.mode == 'RGBA' and path.stat().st_size <= 1024*1024
            rows.append({'file':path.relative_to(OUT).as_posix(), 'size':list(im.size),
                         'mode':im.mode,'bytes':path.stat().st_size,
                         'sha256':hashlib.sha256(path.read_bytes()).hexdigest()})
    write(OUT/'exports.json', json.dumps(rows, indent=2))
    print(f'PASS {len(rows)} genuine PNG exports; Apple RGB, Play 32-bit icon under 1 MiB', flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--install', action='store_true')
    args = parser.parse_args()
    native_assets()
    icons()
    layouts()
    render()
    if args.install: install()
    gallery()
    validate()
    print(OUT / 'index.html', flush=True)
