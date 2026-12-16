"""Check exact upload formats and distinguish platform-capture handoff gaps."""
from pathlib import Path
import argparse
import hashlib
import json
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/service-launch-v2'
parser = argparse.ArgumentParser()
parser.add_argument('--submission', choices=('google', 'apple'))
args = parser.parse_args()
manifest = json.loads((OUT / 'manifest.json').read_text(encoding='utf-8'))

def check(relative, size, mode):
    path = OUT / relative
    with Image.open(path) as image:
        assert image.format == 'PNG', path
        assert image.size == size, (path, image.size)
        assert image.mode == mode, (path, image.mode)
        image.verify()
    return path

icon = check('google/app-icon-512.png', (512, 512), 'RGBA')
assert icon.stat().st_size <= 1024 * 1024
check('apple/app-icon-1024.png', (1024, 1024), 'RGB')
check('google/feature-1024x500.png', (1024, 500), 'RGB')
master = Image.open(OUT / manifest.get('icon_source', 'castle-icon-lion-relief-v24-source.png')).convert('RGB')
icon_filter = Image.Resampling.NEAREST if manifest.get('icon_resampling') == 'nearest' else Image.Resampling.LANCZOS
for relative, size in [('google/app-icon-512.png', 512), ('apple/app-icon-1024.png', 1024)]:
    assert Image.open(OUT / relative).convert('RGB').tobytes() == master.resize((size, size), icon_filter).tobytes(), relative
crowd = json.loads((OUT / 'crowd-sources.json').read_text(encoding='utf-8'))
assert len(crowd['monster_cmf_slots']) == len(set(crowd['monster_cmf_slots'])) == 51
assert len(manifest['screenshots']) == 28
for folder, count in [('google/phone/',8),('apple/iphone-large/',10),('apple/ipad-13/',10)]:
    assert sum(row['file'].startswith(folder) for row in manifest['screenshots']) == count
for row in manifest['screenshots']:
    path = check(row['file'], tuple(row['size']), 'RGB')
    assert hashlib.sha256(path.read_bytes()).hexdigest() == row['sha256'], path
    assert (OUT / row['capture']).is_file(), row
    if args.submission and row['file'].startswith(args.submission + '/'):
        assert row['platform_capture_replaced'], 'Replace native-desktop fixture with platform capture before submission: ' + row['file']
catalog = ROOT / 'proj.ios_mac/ios/Images.xcassets/AppIcon.appiconset'
for entry in json.loads((catalog / 'Contents.json').read_text(encoding='utf-8'))['images']:
    size = round(float(entry['size'].split('x')[0]) * float(entry['scale'][:-1]))
    with Image.open(catalog / entry['filename']) as image:
        assert image.mode == 'RGB' and image.size == (size, size), entry
        assert image.tobytes() == master.resize((size, size), icon_filter).tobytes(), entry
for density, size in [('mdpi', 48), ('hdpi', 72), ('xhdpi', 96), ('xxhdpi', 144), ('xxxhdpi', 192)]:
    with Image.open(ROOT / f'proj.android/app/res/mipmap-{density}/ic_launcher.png') as image:
        assert image.size == (size, size)
        assert image.convert('RGB').tobytes() == master.resize((size, size), icon_filter).tobytes(), density
print('PASS store image dimensions, PNG modes, checksums, source captures and installed Android/iOS icons')
pending = [row['file'] for row in manifest['screenshots'] if not row['platform_capture_replaced']]
if pending:
    print('HANDOFF: platform captures and visual safe-area review still required for ' + str(len(pending)) + ' screenshot exports')
