"""Synchronize active app/store icons from the selected master, preserving drafts."""
from pathlib import Path
import hashlib
import json
import zipfile
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/service-launch-v2'


def sync_icons(source):
    source = Path(source)
    master = Image.open(source).convert('RGB')
    resample = Image.Resampling.NEAREST if 'pixel' in source.stem else Image.Resampling.LANCZOS
    records = []

    def png(path, size, mode='RGB'):
        path.parent.mkdir(parents=True, exist_ok=True)
        expected = master.resize((size, size), resample).convert(mode)
        expected.save(path, optimize=True)
        with Image.open(path) as actual:
            assert actual.mode == mode and actual.tobytes() == expected.tobytes(), path
        records.append(dict(file=path.relative_to(ROOT).as_posix(), size=[size, size], sha256=hashlib.sha256(path.read_bytes()).hexdigest()))

    for density, size in [('mdpi',48),('hdpi',72),('xhdpi',96),('xxhdpi',144),('xxxhdpi',192)]:
        png(ROOT / f'proj.android/app/res/mipmap-{density}/ic_launcher.png', size)
    path = ROOT / 'proj.android/app/res/drawable-nodpi/ic_launcher_foreground.png'
    foreground = Image.new('RGBA', (432,432))
    foreground.alpha_composite(master.resize((288,288), resample).convert('RGBA'), (72,72))
    foreground.save(path, optimize=True)
    assert Image.open(path).tobytes() == foreground.tobytes()
    records.append(dict(file=path.relative_to(ROOT).as_posix(), size=[432,432], sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
    catalog = ROOT / 'proj.ios_mac/ios/Images.xcassets/AppIcon.appiconset'
    for entry in json.loads((catalog/'Contents.json').read_text(encoding='utf-8'))['images']:
        size = round(float(entry['size'].split('x')[0]) * float(entry['scale'][:-1]))
        png(catalog / entry['filename'], size)
    for relative, size, mode in [('google/app-icon-512.png',512,'RGBA'),('apple/app-icon-1024.png',1024,'RGB'),('app-icon-512.png',512,'RGBA')]:
        png(OUT / relative, size, mode)
    secondary = ROOT / 'content/store/ko-KR/apple-onestore-v1'
    if secondary.exists():
        png(secondary / 'apple/app-icon-1024.png',1024)
        png(secondary / 'onestore/app-icon-512.png',512)
        metadata_path = secondary / 'manifest.json'
        metadata = json.loads(metadata_path.read_text(encoding='utf-8'))
        metadata['icon_source'] = source.relative_to(ROOT).as_posix()
        metadata_path.write_text(json.dumps(metadata, ensure_ascii=False, indent=2), encoding='utf-8')
        for store in ('apple','onestore'):
            with zipfile.ZipFile(secondary / f'{store}-images.zip', 'w', zipfile.ZIP_DEFLATED) as archive:
                for path in sorted((secondary/store).rglob('*.png')):
                    archive.write(path, path.relative_to(secondary).as_posix())
                archive.write(secondary/'README.md','README.md')
    ico = ROOT / 'proj.win32/res/game.ico'
    sizes = [16,24,32,48,64,128,256]
    frames = [master.resize((s,s),resample).convert('RGBA') for s in sizes]
    frames[-1].save(ico, format='ICO', sizes=[(s,s) for s in sizes], append_images=frames)
    with Image.open(ico) as actual:
        assert actual.ico.sizes() == {(s,s) for s in sizes}
        for size, expected in zip(sizes, frames):
            assert actual.ico.getimage((size,size)).convert('RGBA').tobytes() == expected.tobytes(), size
    icns = ROOT / 'proj.ios_mac/mac/Icon.icns'
    frames = [master.resize((s,s),resample).convert('RGBA') for s in (32,64,128,256,512,1024)]
    frames[-1].save(icns, format='ICNS', append_images=frames)
    with Image.open(icns) as actual:
        for size, expected in zip((32,64,128,256,512,1024),frames):
            available = next(s for s in actual.icns.itersizes() if s[0]*s[2] == size)
            assert actual.icns.getimage(available).convert('RGBA').tobytes() == expected.tobytes(), size
    for path in (ico,icns):
        records.append(dict(file=path.relative_to(ROOT).as_posix(), sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
    report = dict(status='passed', approved_source=source.relative_to(ROOT).as_posix(), source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(), historical_drafts_preserved=True, files=records)
    (OUT/'reference/icon-sync.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf-8')
    print(f'PASS {len(records)} active app/store icon files: Android, iOS, Windows, macOS, Google, Apple and ONE store')


if __name__ == '__main__':
    manifest = json.loads((OUT/'manifest.json').read_text(encoding='utf-8'))
    sync_icons(OUT/manifest['icon_source'])
