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
from store_image_design import PANELS, screenshot_html, prepare_design_assets

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/service-launch-v2'
parser = argparse.ArgumentParser()
parser.add_argument('--install-icons', action='store_true')
parser.add_argument('--ios-captures', type=Path)
parser.add_argument('--ipad-captures', type=Path)
parser.add_argument('--android-captures', type=Path)
parser.add_argument('--icon-source', type=Path)
args = parser.parse_args()
for folder in ('google/phone', 'apple/iphone-large', 'apple/ipad-13', 'sources', 'layouts', 'reference'):
    (OUT / folder).mkdir(parents=True, exist_ok=True)
previous = json.loads((OUT / 'manifest.json').read_text(encoding='utf-8')) if (OUT / 'manifest.json').exists() else {}
icon_source = args.icon_source.resolve() if args.icon_source else OUT / previous.get('icon_source', 'castle-icon-gray-pixel-sd-v29-source.png')
assert icon_source.is_relative_to(OUT), 'Keep icon master inside the store package'
master = Image.open(icon_source).convert('RGB')
icon_resampling = 'nearest' if 'pixel' in icon_source.stem else 'lanczos'
icon_filter = Image.Resampling.NEAREST if icon_resampling == 'nearest' else Image.Resampling.LANCZOS
master.resize((1024, 1024), icon_filter).save(OUT / 'apple/app-icon-1024.png', optimize=True)
master.resize((512, 512), icon_filter).convert('RGBA').save(OUT / 'google/app-icon-512.png', optimize=True)
for name in ('neodgm.ttf', 'neodgm-LICENSE.txt', 'Pretendard-Bold.otf', 'Pretendard-LICENSE.txt'):
    font_root = ROOT / ('content/fonts/promotion' if name.startswith('Pretendard') else 'Resources/fonts')
    shutil.copy2(font_root / name, OUT / 'sources' / name)
design_assets = prepare_design_assets(ROOT, OUT)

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
feature = re.sub(r'<img class="unit hero"[^>]*>', '', feature)
feature = re.sub(r'<header>.*?</header>', '<header><p>MERGE · RECRUIT · BUILD</p><h1>캐슬 서바이버</h1><p class="tagline">머지하고, 영입하고,<br>거대한 성을 세워라.</p></header>', feature, flags=re.S)
feature = feature.replace('</style>', 'header{left:432px;top:40px;width:570px}header p{font-size:20px}header h1{font-size:58px;line-height:1.2;margin-top:18px;white-space:nowrap}header .tagline{font-size:25px;margin-top:22px;color:#ffd277}header .sub{font-size:19px;margin-top:17px;color:#9db5c1}</style>')
feature = feature.replace('</style>', "@font-face{font-family:promo;src:url('../sources/Pretendard-Bold.otf')}body{background:#09121f}main{background:radial-gradient(ellipse at 68% 5%,#49364488,transparent 60%),linear-gradient(135deg,#172437,#09121f 65%)}header{top:55px;font-family:promo}header p{font-size:16px;letter-spacing:.12em;color:#f6c56b}header h1{font-size:65px;letter-spacing:-.065em;margin-top:16px;color:#fff6e7}header .tagline{font-size:29px;letter-spacing:-.035em;margin-top:17px}header .sub{font-size:20px;letter-spacing:-.02em;margin-top:12px}.ground{background:#b9976070}</style>")
(OUT / 'layouts/feature-final.html').write_text(feature, encoding='utf-8')

variants = [
    ('google/phone', (1080, 1920), 'android-phone', args.android_captures),
    ('apple/iphone-large', (1320, 2868), 'iphone-large', args.ios_captures),
    ('apple/ipad-13', (2064, 2752), 'ipad-13', args.ipad_captures),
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
        for index, panel in enumerate(PANELS[:count], 1):
            source_index = index if capture_folder.name.startswith('platform-') else panel['source']
            source = capture_folder / f'{source_index:02d}.png'
            if not source.exists():
                raise FileNotFoundError(source)
            shot_ref = '../' + source.relative_to(OUT).as_posix()
            document = screenshot_html(panel, shot_ref, size, Image.open(source).size, index, count)
            layout = OUT / f'layouts/{variant}-{index:02d}.html'
            layout.write_text(document, encoding='utf-8')
            target = OUT / f'{folder}/{index:02d}.png'
            render(layout, target, size)
            composition = 'Uniformly enlarged actual native battle, lower controls cropped, no duplicate boss illustration, HP and damage unedited' if panel['art'] == 'boss' else 'Whole uniformly scaled native screenshot plus separate native equipment/castle/monster promotional foreground; no hero illustration; foreground may overlap lower UI'
            records.append(dict(file=target.relative_to(OUT).as_posix(), size=list(size), mode='RGB', capture=source.relative_to(OUT).as_posix(), capture_kind=capture_kind, platform_capture_replaced=capture_folder.name.startswith('platform-'), headline=' / '.join(panel['lines']), subheading=panel['sub'], scene_evidence=panel['proof'], composition=composition, upload_review='review platform rendering and safe areas before upload', sha256=hashlib.sha256(target.read_bytes()).hexdigest()))
    previews = ''.join(f'<figure><img src="../apple/iphone-large/{index:02d}.png"><figcaption>{index:02d}</figcaption></figure>' for index in range(1, 11))
    review = '<!doctype html><meta charset="utf-8"><style>body{margin:20px;background:#151c2c;color:white;font:18px sans-serif}header{display:flex;align-items:center;gap:22px}header img{width:130px}section{display:flex;gap:12px}figure{margin:0}figure img{width:250px}figcaption{text-align:center;padding:8px}</style><header><img src="../google/app-icon-512.png"><h2>Castle Survivor / Store export review</h2></header><section>' + previews + '</section>'
    (OUT / 'layouts/contact-sheet.html').write_text(review, encoding='utf-8')
    (OUT / 'layouts/contact-sheet.html').write_text(review.replace('section{display:flex;gap:12px}', 'section{display:grid;grid-template-columns:repeat(5,1fr);gap:12px}figure img{max-width:100%}'), encoding='utf-8')
    render(OUT / 'layouts/contact-sheet.html', OUT / 'reference/contact-sheet.png', (1360, 1320))
    browser.close()

if args.install_icons:
    from sync_app_icons import sync_icons
    sync_icons(icon_source)

manifest = dict(version=3, locale='ko-KR', campaign='머지로 강해져라 / 히어로와 동료를 영입하라 / 거대한 성을 세워라', hero_illustrations=False, design_assets=design_assets, icon='golden crowned lion, purple moving castle and cannon; V24 original retained', icon_source=icon_source.relative_to(OUT).as_posix(), feature=dict(file='google/feature-1024x500.png', kind='staged native-asset promotional composition, not gameplay screenshot', monster_families=51, heroes=0), screenshots=records, spec_sources=['https://support.google.com/googleplay/android-developer/answer/9866151?hl=en', 'https://developer.apple.com/help/app-store-connect/reference/app-information/screenshot-specifications', 'https://developer.apple.com/app-store/review/guidelines/#accurate-metadata'], platform_submission_verified=False, external_uploads=False)
manifest['icon_resampling'] = icon_resampling
manifest['icon'] = 'gray stone SD moving castle, emphasized dark gunmetal cannon and golden lion statue mounted above barrel, no central lion medallion; pixel-art, actual in-game architectural references; previous originals retained' if 'gray-pixel' in icon_source.stem else manifest['icon']
(OUT / 'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2), encoding='utf-8')
print('Built ' + str(OUT))
