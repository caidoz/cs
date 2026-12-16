"""Portable store image exports using approved art and intact native captures."""
from pathlib import Path
import hashlib
import json
import shutil
import zipfile
from PIL import Image, ImageDraw
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / 'content/store/ko-KR/service-launch-v2'
OUT = ROOT / 'content/store/ko-KR/apple-onestore-v1'
COPY = [
    ('굴리고 · 합치고 · 생존', '멈추면 끝이다.<br>성을 굴려 살아남아라', '룰렛으로 장비를 얻고 나만의 진형을 완성하라.'),
    ('전투 중 장비 합성', '같은 장비를 합쳐<br>더 강한 한 수를', '한 칸의 선택이 전투의 흐름을 바꾼다.'),
    ('영웅과 동료', '함께 싸워라.<br>끝까지 버텨라', '동료의 스킬로 몰려오는 적을 돌파하라.'),
    ('성의 화력', '묵직한 포격 한 방', '거대한 대포로 적의 진격을 멈춰라.'),
    ('최고 단계 합성', '작은 검에서<br>최강의 한 자루로', '합칠수록 강해지는 장비. 더 높은 단계에 도전하라.'),
    ('이동 요새의 성장', '작은 성을 넘어<br>거대한 이동 요새로', '성을 증축하고 더 먼 전장으로 나아가라.'),
    ('공성전', '또 다른 성이<br>길을 막는다', '진형과 화력으로 맞서는 성 대 성 전투.'),
    ('보스 레이드', '거대한 적 앞에서도<br>멈추지 마라', '영웅과 동료를 모아 보스에 맞서라.'),
    ('생존의 시작', '작은 성 하나.<br>끝없는 위협', '첫 출정에서 시작되는 이동 요새의 여정.'),
    ('마지막 단계 요새', '마침내 완성되는<br>나만의 거대한 성', '성장의 끝에서도 생존은 계속된다.'),
]
VARIANTS = [
    ('apple/iphone-medium', (1206, 2622), 'iphone-large', 10),
    ('apple/iphone-large', (1320, 2868), 'iphone-large', 10),
    ('apple/ipad-13', (2064, 2752), 'ipad-13', 10),
    ('onestore/phone', (720, 1280), 'android-phone', 8),
]

def build():
    (OUT / 'sources').mkdir(parents=True, exist_ok=True)
    (OUT / 'layouts').mkdir(exist_ok=True)
    (OUT / 'reference').mkdir(exist_ok=True)
    for name in ('neodgm.ttf', 'neodgm-LICENSE.txt'):
        shutil.copy2(ROOT / 'Resources/fonts' / name, OUT / 'sources' / name)
    selected = json.loads((SOURCE / 'manifest.json').read_text(encoding='utf-8'))
    icon = Image.open(SOURCE / selected['icon_source']).convert('RGB')
    icon_filter = Image.Resampling.NEAREST if selected.get('icon_resampling') == 'nearest' else Image.Resampling.LANCZOS
    records = []
    with sync_playwright() as pw:
        browser = pw.chromium.launch()
        for folder, size, variant, count in VARIANTS:
            target_dir = OUT / folder
            target_dir.mkdir(parents=True, exist_ok=True)
            capture_dir = OUT / 'sources' / variant
            capture_dir.mkdir(exist_ok=True)
            supplied = SOURCE / 'sources/captures' / ('platform-' + variant)
            supplied = supplied if (supplied / '01.png').exists() else SOURCE / 'sources/captures' / variant
            for i, (tag, title, subtitle) in enumerate(COPY[:count], 1):
                capture = capture_dir / f'{i:02d}.png'
                # A capture deliberately replaced in this package is retained on rebuild.
                if not capture.exists():
                    shutil.copy2(supplied / capture.name, capture)
                tablet = variant == 'ipad-13'
                doc = f'''<!doctype html><html lang="ko"><meta charset="utf-8"><style>
@font-face{{font-family:pixel;src:url('../sources/neodgm.ttf')}}
*{{box-sizing:border-box}}body{{margin:0;background:#0b1428;color:white;font-family:pixel}}
main{{position:relative;width:100vw;height:100vh;overflow:hidden}}
header{{position:absolute;left:5%;right:5%;top:3.5%;z-index:2}}
p,h1{{margin:0;font-weight:normal}}.brand{{font-size:2.5vw;color:#c4d1df;letter-spacing:.1em}}
.tag{{font-size:3vw;color:#ffd277;margin-top:2vw}}
h1{{font-size:{'6.4' if tablet else '7.3'}vw;line-height:1.18;margin-top:2vw;letter-spacing:-.04em}}
.sub{{font-size:2.65vw;color:#c4d1df;margin-top:2vw;line-height:1.5}}
.screen{{position:absolute;left:3%;right:3%;top:{'27' if tablet else '24'}%;bottom:2%;display:flex;align-items:center;justify-content:center}}
.screen img{{width:100%;height:100%;object-fit:contain;image-rendering:pixelated}}
</style><main><header><p class="brand">CASTLE SURVIVOR</p><p class="tag">{tag}</p><h1>{title}</h1><p class="sub">{subtitle}</p></header>
<div class="screen"><img src="../sources/{variant}/{i:02d}.png"></div></main></html>'''
                layout = OUT / 'layouts' / (folder.replace('/', '-') + f'-{i:02d}.html')
                layout.write_text(doc, encoding='utf-8')
                page = browser.new_page(viewport=dict(width=size[0], height=size[1]), device_scale_factor=1)
                page.goto(layout.as_uri())
                page.evaluate('document.fonts.ready')
                page.locator('img').evaluate_all('(els)=>Promise.all(els.map(i=>i.decode()))')
                assert page.locator('header').bounding_box()['height'] + size[1]*.035 < size[1]*(.27 if tablet else .24)
                target = target_dir / f'{i:02d}.png'
                page.screenshot(path=str(target))
                page.close()
                Image.open(target).convert('RGB').save(target, optimize=True)
                records.append(dict(file=target.relative_to(OUT).as_posix(), size=size,
                    capture=capture.relative_to(OUT).as_posix(), platform_verified=False,
                    provenance='Native Windows diagnostic capture; replace with platform capture before submission',
                    sha256=hashlib.sha256(target.read_bytes()).hexdigest()))
        browser.close()
    for store, px in [('apple', 1024), ('onestore', 512)]:
        icon.resize((px, px), icon_filter).save(OUT / store / f'app-icon-{px}.png', optimize=True)
    for folder, size, _, count in VARIANTS:
        sheet = Image.new('RGB', (1200, 1130 if count == 10 else 1000), '#151c2c')
        draw = ImageDraw.Draw(sheet)
        for i in range(1, count+1):
            im = Image.open(OUT / folder / f'{i:02d}.png')
            im.thumbnail((224, 510 if count == 10 else 450))
            x, y = ((i-1)%5)*240+8, ((i-1)//5)*(560 if count == 10 else 490)+8
            sheet.paste(im, (x, y))
            draw.text((x, y+im.height+6), f'{i:02d}', fill='white')
        sheet.save(OUT / 'reference' / (folder.replace('/', '-') + '.jpg'), quality=92)
    (OUT / 'manifest.json').write_text(json.dumps(dict(platform_submission_verified=False, images=records), ensure_ascii=False, indent=2), encoding='utf-8')
    for store in ('apple', 'onestore'):
        with zipfile.ZipFile(OUT / f'{store}-images.zip', 'w', zipfile.ZIP_DEFLATED) as z:
            for f in sorted((OUT/store).rglob('*.png')):
                z.write(f, f.relative_to(OUT).as_posix())
            z.write(OUT/'README.md', 'README.md')
    print(f'PASS {len(records)} RGB screenshots, 2 icons, 4 review sheets and 2 ZIPs: {OUT}')

if __name__ == '__main__':
    build()
