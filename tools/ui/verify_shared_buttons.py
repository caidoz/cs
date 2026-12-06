"""Capture the real shared renderer and verify disabled artwork pixels and input."""
import argparse
import os
from pathlib import Path
import subprocess
import time
import csv
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs_complex_monsters.exe')
parser.add_argument('--label',default='')
args = parser.parse_args()
assert not args.label or all(c.isalnum() or c=='-' for c in args.label)
for height in (850, 1408):
    dest = ROOT / 'output/shared-buttons' / args.label / str(height)
    dest.mkdir(parents=True, exist_ok=True)
    account=dest/('debug-shared-buttons-account-'+str(time.time_ns()));account.mkdir()
    trace = dest / 'checks.log'
    trace.unlink(missing_ok=True)
    env = {key: value for key, value in os.environ.items() if not key.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1', CS_UI_BUTTON_REVIEW='1', CS_MERGE_REVIEW_HEIGHT=str(height),
               CS_MERGE_REVIEW_PATH=dest.as_posix() + '/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest / 'run.log').open('w') as log:
        game = subprocess.Popen([str(ROOT / 'proj.win32/Debug.win32' / args.exe)],
                                cwd=ROOT / 'Resources', env=env, stdout=log, stderr=log, startupinfo=startup)
        try:
            deadline = time.monotonic() + 90
            while time.monotonic() < deadline:
                result = trace.read_text() if trace.exists() else ''
                if 'FAIL' in result:
                    raise RuntimeError(result)
                if 'DONE shared button review' in result:
                    for name in ('buttons-enabled-disabled', 'buttons-pressed', 'buttons-compact', 'buttons-currency-limits', 'buttons-text-centers'):
                        shot = dest / f'{name}.png'
                        if not shot.exists():
                            break
                        with Image.open(shot) as img:
                            img.load()
                            if name == 'buttons-text-centers':
                                for box in csv.DictReader((dest/'centers.csv').open()):
                                    x, top, w, h, down = (int(box[k]) for k in ('x','top','w','h','down'))
                                    region = img.convert('RGB').crop((x+4, height-top+3, x+w-4, height-top+h-3))
                                    # These enabled blue action rows use the authored
                                    # 0x333333 plain pixel caption, not retired white ink.
                                    ink = [(xx+x+4, yy+height-top+3) for yy in range(region.height) for xx in range(region.width) if all(abs(c-0x33)<=2 for c in region.getpixel((xx,yy)))]
                                    assert ink, (height, box, 'no text ink')
                                    cx = (min(p[0] for p in ink)+max(p[0] for p in ink))/2
                                    cy = (min(p[1] for p in ink)+max(p[1] for p in ink))/2
                                    assert abs(cx-(x+(w-1)/2)) <= 2, (height, box, 'horizontal center', cx)
                                    assert abs(cy-(height-top+(h-1)/2+down)) <= 2, (height, box, 'vertical center', cy)
                                continue
                            if name == 'buttons-currency-limits':
                                continue
                            for row in (1, 3, 5, 7):
                                for col in range(3):
                                    x, top = 16 + col * 208, 62 + row * 94
                                    h = (28 if row < 4 else 40) if name == 'buttons-compact' else 54
                                    crop = img.convert('RGB').crop((x+8, top+8, x+184, top+h-6))
                                    pixels = (crop.getpixel((x,y)) for y in range(crop.height) for x in range(crop.width))
                                    assert all(max(p)-min(p) <= 2 for p in pixels), (height, name, row, col, 'colored disabled pixels')
                    else:
                        print(f'PASS {height}: layouts, colors, grayscale, currency limits, exact input and text ink centers', flush=True)
                        break
                if game.poll() is not None:
                    raise RuntimeError(f'game exited {game.returncode}')
                time.sleep(.2)
            else:
                raise TimeoutError('shared button review did not finish')
        finally:
            if game.poll() is None:
                game.terminate()
            game.wait(timeout=10)
