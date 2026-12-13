"""Export approved icon, native feature composition and intact gameplay layouts."""
from pathlib import Path
import argparse
import hashlib
import html
import json
import re
import shutil
from PIL import Image
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/service-launch-v2'
parser = argparse.ArgumentParser()
parser.add_argument('--install-icons', action='store_true')
parser.add_argument('--ios-captures', type=Path)
parser.add_argument('--ipad-captures', type=Path)
parser.add_argument('--android-captures', type=Path)
args = parser.parse_args()
for folder in ('google/phone', 'apple/iphone-large', 'apple/ipad-13', 'sources', 'layouts', 'reference'):
    (OUT / folder).mkdir(parents=True, exist_ok=True)
master = Image.open(OUT / 'castle-icon-lion-relief-v24-source.png').convert('RGB')
master.resize((1024, 1024), Image.Resampling.LANCZOS).save(OUT / 'apple/app-icon-1024.png', optimize=True)
master.resize((512, 512), Image.Resampling.LANCZOS).convert('RGBA').save(OUT / 'google/app-icon-512.png', optimize=True)
for name in ('neodgm.ttf', 'neodgm-LICENSE.txt'):
    shutil.copy2(ROOT / 'Resources/fonts' / name, OUT / 'sources' / name)

# Re-layout an existing editable native-resource composition. No illustration is
# generated; this feature graphic is never classified as a gameplay screenshot.
feature = (OUT / 'crowd-feature-all-monsters-v5.html').read_text(encoding='utf-8')
feature = feature.replace('left:175px;bottom:45px', 'left:24px;bottom:45px')
feature = feature.replace('left:400px;bottom:65px', 'left:249px;bottom:65px')
feature = feature.replace("url('../pixel-launch-v1/inputs/font.ttf')", "url('../sources/neodgm.ttf')")
feature = feature.replace('src="crowd-inputs/', 'src="../crowd-inputs/')
feature = feature.replace('src="../pixel-launch-v1/', 'src="../../pixel-launch-v1/')

def shift(match):
    tag = match[0]
    position = re.search(r'left:([0-9.]+)px', tag)
    if not position:
        return tag
    old = float(position[1])
    cls = re.search(r'class="([^"]+)"', tag)[1]
    if cls in ('wheel', 'unit'):
        new = old - 151
    elif cls == 'unit hero':
        new = old - 100
    elif cls == 'unit enemy':
        new = 560 + round((old - 622) / 5.3) * 6.4
    else:
        return tag
    return re.sub(r'left:[0-9.]+px', f'left:{new:.1f}px', tag)

feature = re.sub(r'<img[^>]+>', shift, feature)
feature = re.sub(r'<header>.*?</header>', '<header><p>CASTLE SURVIVOR</p><h1>캐슬 서바이버</h1><p class="tagline">굴리고, 합치고, 끝까지 생존.</p><p class="sub">수많은 동료와 함께하는 이동 요새</p></header>', feature, flags=re.S)
feature = feature.replace('</style>', 'header{left:432px;top:40px;width:570px}header p{font-size:20px}header h1{font-size:58px;line-height:1.2;margin-top:18px;white-space:nowrap}header .tagline{font-size:25px;margin-top:22px;color:#ffd277}header .sub{font-size:19px;margin-top:17px;color:#9db5c1}</style>')
(OUT / 'layouts/feature-final.html').write_text(feature, encoding='utf-8')

variants = [
    ('google/phone', (1080, 1920), 'android-phone', args.android_captures),
    ('apple/iphone-large', (1320, 2868), 'iphone-large', args.ios_captures),
    ('apple/ipad-13', (2064, 2752), 'ipad-13', args.ipad_captures),
]
copy = [
    ('룰렛 · 합성 · 생존', '멈추면 끝이다.', '굴리고, 합치고, 살아남아라.'),
    ('나만의 진형', '같은 장비를 합쳐', '더 강한 한 수를 준비하라.'),
    ('영웅과 동료', '함께 싸우고, 끝까지 버텨라.', '동료의 스킬로 위기를 돌파하라.'),
    ('성의 화력', '거대한 포격 한 방.', '밀려오는 적을 막아라.'),
    ('최고 단계 합성', '작은 검에서, 최강의 한 자루로.', '같은 장비를 합쳐 전력을 키워라.'),
    ('이동 요새의 성장', '작은 성으로는 버틸 수 없다.', '성을 키우고, 더 먼 곳으로.'),
    ('공성전', '또 다른 성이, 길을 막는다.', '진형과 포격으로 맞서는 성 대 성 전투.'),
    ('보스 레이드', '거대한 적 앞에서도, 멈추지 마라.', '영웅과 함께 보스에 맞서라.'),
    ('생존의 시작', '작은 성 하나. 끝없는 위협.', '첫걸음부터 시작되는 요새의 여정.'),
    ('최종 단계 요새', '마침내, 거대한 이동 요새로.', '성장한 성과 함께 끝까지 살아남아라.'),
]
records = []
with sync_playwright() as playwright:
    browser = playwright.chromium.launch()

    def render(source, destination, size):
        page = browser.new_page(viewport={'width': size[0], 'height': size[1]}, device_scale_factor=1)
        page.goto(source.as_uri())
        page.evaluate('document.fonts.ready')
        page.locator('img').evaluate_all('(els)=>Promise.all(els.map(i=>i.decode()))')
        page.screenshot(path=str(destination))
        page.close()
        Image.open(destination).convert('RGB').save(destination, optimize=True)

    render(OUT / 'layouts/feature-final.html', OUT / 'google/feature-1024x500.png', (1024, 500))
    for folder, size, variant, replacements in variants:
        count = 8 if variant == 'android-phone' else 10
        if replacements:
            replacements = replacements.resolve()
            imported = OUT / 'sources/captures' / ('platform-' + variant)
            imported.mkdir(parents=True, exist_ok=True)
            for index in range(1, count + 1):
                source = replacements / f'{index:02d}.png'
                if not source.exists():
                    raise FileNotFoundError(source)
                Image.open(source).convert('RGB').save(imported / source.name, optimize=True)
            capture_folder = imported
            capture_kind = 'platform capture supplied for final visual review'
        elif all((OUT / 'sources/captures' / ('platform-' + variant) / f'{index:02d}.png').exists() for index in range(1, count + 1)):
            capture_folder = OUT / 'sources/captures' / ('platform-' + variant)
            capture_kind = 'retained platform captures supplied for final visual review'
        else:
            capture_folder = OUT / 'sources/captures' / variant
            capture_kind = 'Windows native renderer fixture; platform review pending'
        tablet = variant == 'ipad-13'
        for index, (tag, title, sub) in enumerate(copy[:count], 1):
            source = capture_folder / f'{index:02d}.png'
            if not source.exists():
                raise FileNotFoundError(source)
            shot_ref = '../' + source.relative_to(OUT).as_posix()
            document = f'''<!doctype html><html lang="ko"><meta charset="utf-8"><style>
@font-face{{font-family:pixel;src:url('../sources/neodgm.ttf')}}
*{{box-sizing:border-box}}body{{margin:0;background:#0b1428;color:#fff;font-family:pixel}}
main{{position:relative;width:100vw;height:100vh;overflow:hidden}}
header{{position:absolute;left:5.5%;right:5.5%;top:3.2%;z-index:2}}
p,h1{{margin:0;font-weight:normal}}.tag{{font-size:{'2.1' if tablet else '2.6'}vw;color:#ffd277;letter-spacing:.06em}}
h1{{font-size:{'4.1' if tablet else '4.6'}vw;line-height:1.3;margin-top:1.2vw;white-space:normal}}
.sub{{font-size:{'2.1' if tablet else '2.7'}vw;color:#b5c6d3;margin-top:1.3vw;line-height:1.4}}
.screen{{position:absolute;left:4.3%;right:4.3%;top:{'14' if tablet else '16'}%;bottom:2.4%;display:flex;justify-content:center;align-items:center}}
.screen img{{display:block;width:100%;height:100%;object-fit:contain;image-rendering:pixelated}}
.dot{{position:absolute;bottom:1.0%;left:0;right:0;text-align:center;font-size:1.3vw;color:#73879e}}
</style><main><header><p class="tag">캐슬 서바이버 / {tag}</p><h1>{title}</h1><p class="sub">{sub}</p></header><div class="screen"><img src="{shot_ref}"></div><div class="dot">{index:02d} / {count:02d}</div></main></html>'''
            layout = OUT / f'layouts/{variant}-{index:02d}.html'
            layout.write_text(document, encoding='utf-8')
            target = OUT / f'{folder}/{index:02d}.png'
            render(layout, target, size)
            records.append(dict(file=target.relative_to(OUT).as_posix(), size=list(size), mode='RGB', capture=source.relative_to(OUT).as_posix(), capture_kind=capture_kind, platform_capture_replaced=capture_folder.name.startswith('platform-'), upload_review='review platform rendering and safe areas before upload', sha256=hashlib.sha256(target.read_bytes()).hexdigest()))
    previews = ''.join(f'<figure><img src="../apple/iphone-large/{index:02d}.png"><figcaption>{index:02d}</figcaption></figure>' for index in range(1, 11))
    review = '<!doctype html><meta charset="utf-8"><style>body{margin:20px;background:#151c2c;color:white;font:18px sans-serif}header{display:flex;align-items:center;gap:22px}header img{width:130px}section{display:flex;gap:12px}figure{margin:0}figure img{width:250px}figcaption{text-align:center;padding:8px}</style><header><img src="../google/app-icon-512.png"><h2>Castle Survivor / Store export review</h2></header><section>' + previews + '</section>'
    (OUT / 'layouts/contact-sheet.html').write_text(review, encoding='utf-8')
    (OUT / 'layouts/contact-sheet.html').write_text(review.replace('section{display:flex;gap:12px}', 'section{display:grid;grid-template-columns:repeat(5,1fr);gap:12px}figure img{max-width:100%}'), encoding='utf-8')
    render(OUT / 'layouts/contact-sheet.html', OUT / 'reference/contact-sheet.png', (1360, 1320))
    browser.close()

if args.install_icons:
    for density, size in [('mdpi', 48), ('hdpi', 72), ('xhdpi', 96), ('xxhdpi', 144), ('xxxhdpi', 192)]:
        master.resize((size, size), Image.Resampling.LANCZOS).save(ROOT / f'proj.android/app/res/mipmap-{density}/ic_launcher.png', optimize=True)
    foreground = Image.new('RGBA', (432, 432), (0, 0, 0, 0))
    foreground.alpha_composite(master.resize((288, 288), Image.Resampling.LANCZOS).convert('RGBA'), (72, 72))
    foreground.save(ROOT / 'proj.android/app/res/drawable-nodpi/ic_launcher_foreground.png', optimize=True)
    catalog = ROOT / 'proj.ios_mac/ios/Images.xcassets/AppIcon.appiconset'
    data = json.loads((catalog / 'Contents.json').read_text(encoding='utf-8'))
    for entry in data['images']:
        size = round(float(entry['size'].split('x')[0]) * float(entry['scale'][:-1]))
        master.resize((size, size), Image.Resampling.LANCZOS).save(catalog / entry['filename'], optimize=True)

manifest = dict(version=2, locale='ko-KR', icon='approved V24 golden lion relief; immutable original master retained', feature=dict(file='google/feature-1024x500.png', kind='staged native-asset promotional composition, not gameplay screenshot', monster_families=51, heroes=3), screenshots=records, spec_sources=['https://support.google.com/googleplay/android-developer/answer/9866151?hl=en', 'https://developer.apple.com/help/app-store-connect/reference/app-information/screenshot-specifications', 'https://developer.apple.com/app-store/review/guidelines/#accurate-metadata'], platform_submission_verified=False, external_uploads=False)
(OUT / 'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding='utf-8')
print('Built ' + str(OUT))
