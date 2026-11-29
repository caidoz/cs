"""Export the selected 19 interiors at uniform scale and update library masters."""
from pathlib import Path
import hashlib
import json
import re
import shutil
import subprocess
import sys
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'asset_library/work/castle-interior-series-20261128'
EXPORT = WORK / 'runtime-exports'
BACKUP = WORK / 'previous-production'


def main():
    EXPORT.mkdir(exist_ok=True)
    BACKUP.mkdir(exist_ok=True)
    catalog = json.loads((ROOT / 'content/runtime-assets.json').read_text(encoding='utf-8'))
    assets = {a['target']: a for a in catalog['assets']}
    text = (ROOT / 'Classes/Data/PortraitCastleArt.h').read_text(encoding='utf-8')
    block = re.search(r'Sizes\[Count\]=\{(.*?)\};', text).group(1)
    widths = [int(w) for w, h in re.findall(r'\{(\d+),(\d+)\}', block)]
    assert len(widths) == 19
    report = []
    for stage, width in enumerate(widths, 1):
        source = WORK / f'interior-{stage:02d}-original.png'
        original = Image.open(source).convert('RGBA')
        bbox = original.getchannel('A').point(lambda a:255 if a>=100 else 0).getbbox()
        assert bbox and original.getchannel('A').getextrema()[0] == 0
        cropped = original.crop(bbox)
        target_width = width * 2
        size = (target_width, round(cropped.height * target_width / cropped.width))
        exported = cropped.resize(size, Image.Resampling.LANCZOS)
        name = 'portrait-starter-interior.png' if stage == 1 else f'portrait-castle-interior-{stage:02d}.png'
        dest = EXPORT / name
        exported.save(dest)
        entry = assets.get('res/' + name)
        if entry:
            master = ROOT / entry.get('original_source', entry['source'])
            backup = BACKUP / name
            if not backup.exists():
                shutil.copy2(master, backup)
            shutil.copy2(dest, master)
        else:
            subprocess.run([sys.executable, str(ROOT / 'tools/assets/runtime_assets.py'),
                            'add', str(dest), '--name', name], cwd=ROOT, check=True)
            master = ROOT / 'asset_library/production' / name
        report.append({'stage': stage, 'source': source.relative_to(ROOT).as_posix(),
                       'source_sha256': hashlib.sha256(source.read_bytes()).hexdigest(),
                       'alpha_trim': bbox, 'export_size': size, 'uniform_scale': target_width / cropped.width,
                       'display_width': width, 'runtime_name': 'res/' + name,
                       'master': master.relative_to(ROOT).as_posix(),
                       'master_sha256': hashlib.sha256(master.read_bytes()).hexdigest()})
    (WORK / 'runtime-export-report.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
    print('Exported/promoted all 19 selected interiors; uniform scale, native originals retained.')
    print('Run optimize_images.py --apply, then runtime_assets.py stage/check before building.')


if __name__ == '__main__':
    main()
