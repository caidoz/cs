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
parser.add_argument('--exe', default='cs.exe')
parser.add_argument('--label',default='')
parser.add_argument('--smooth-font', action='store_true', help='Measure antialiased ink, including partial-coverage edge pixels')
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
               CS_MERGE_REVIEW_PATH=dest.as_posix() + '/',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/')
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
                                    if args.smooth_font:
                                        # Smooth narrow stems can contain no fully opaque
                                        # pixels. Include their blended edges and exclude
                                        # the separate notification dot in the corner.
                                        ink = [(xx, yy) for yy in range(height-top+8, height-top+h-10)
                                               for xx in range(x+24, x+w-24)
                                               if max(img.getpixel((xx, yy))[:3])-min(img.getpixel((xx, yy))[:3]) < 50
                                               and max(img.getpixel((xx, yy))[:3]) < 150]
                                    assert ink, (height, box, 'no text ink')
                                    cx = (min(p[0] for p in ink)+max(p[0] for p in ink))/2
                                    cy = (min(p[1] for p in ink)+max(p[1] for p in ink))/2
                                    assert abs(cx-(x+(w-1)/2)) <= 2, (height, box, 'horizontal center', cx)
                                    assert abs(cy-(height-top+(h-1)/2+down)) <= 2, (height, box, 'vertical center', cy)
                                continue
                            if name == 'buttons-currency-limits':
                                continue
                            stage={'buttons-enabled-disabled':0,'buttons-pressed':1,'buttons-compact':2}[name]
                            for face in csv.DictReader((dest/f'bounds-{stage}.csv').open()):
                                if int(face['enabled']):continue
                                x,top,w,h=(int(face[k]) for k in ('x','top','w','h'))
                                crop=img.convert('RGB').crop((x+5,height-top+5,x+w-5,height-top+h-5))
                                assert all(max(p)-min(p)<=2 for p in crop.getdata()),(height,name,face,'colored disabled pixels')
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
