"""Check opaque wheel artwork and actual sprite bounds in lobby and battle."""
from pathlib import Path
import argparse
import json
import re
import sys
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', default='cs.wheel-contact.exe')
p.add_argument('--height', type=int, nargs='+', default=[850, 1408])
a = p.parse_args()
verify_runtime.EXE = ROOT / 'proj.win32/Debug.win32' / a.exe
header = (ROOT / 'Classes/Data/PortraitCastleArt.h').read_text(encoding='utf-8-sig')
table = header.split('WheelCrops[Count]=', 1)[1].split(';', 1)[0]
crops = [tuple(map(int, match)) for match in re.findall(r'\{(\d+),(\d+),(\d+),(\d+)\}', table)]
assert len(crops) == 19
for c, (x, y, w, h) in enumerate(crops):
    with Image.open(ROOT / f'Resources/res/portrait-wheel-{c+1:02}.png') as im:
        assert im.getchannel('A').point(lambda alpha: 255 if alpha >= 128 else 0).getbbox() == (x, y, x+w, y+h), c

results = []
for height in a.height:
    folder = f'wheel-contact/{height}'
    dest = ROOT / 'output/item-series/runtime' / folder
    account = dest / 'debug-wheel-contact-account'
    account.mkdir(parents=True, exist_ok=True)
    verify_runtime.run(height, {
        'CS_PORTRAIT_REVIEW': '1', 'CS_PORTRAIT_LOBBY': '1',
        'CS_MOTIF_SERIES_REVIEW': '1', 'CS_WHEEL_CONTACT_REVIEW': '1',
        'CS_QA_ACCOUNT_PATH': account.as_posix() + '/',
    }, folder, 'DONE motif series review', 38)
    trace = (dest / 'checks.log').read_text(encoding='utf-8')
    assert trace.count('PASS opaque lobby wheels contact both rail surfaces') == 19
    assert trace.count('PASS opaque battle wheels contact both rail surfaces') == 19
    results.append(dict(height=height, stages=19, scenes=['lobby', 'battle'],
                        captures=38, passed=True, alpha_crops_verified=True))
out = ROOT / 'output/wheel-contact-results.json'
out.write_text(json.dumps(results, indent=2), encoding='utf-8')
print(out, flush=True)
