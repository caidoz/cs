"""Check real rendered flame continuity and the fixed stone/log anchor."""
import argparse
import re
import sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools/items'))
import verify_runtime as runtime

parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs_complex_monsters.exe')
args = parser.parse_args()
runtime.EXE = ROOT/'proj.win32/Debug.win32'/args.exe
for height, stage in ((850, 0), (1408, 9)):
    folder = f'fire-motion-{height}'
    runtime.run(height, {'CS_PORTRAIT_REVIEW':'1', 'CS_PORTRAIT_LOBBY':'1', 'CS_PORTRAIT_CAMP_REVIEW':'1',
                        'CS_PORTRAIT_STAGE':str(stage), 'CS_FIRE_MOTION_REVIEW':'1'},
                folder, 'DONE fire motion review', 12)
    dest = ROOT/'output/item-series/runtime'/folder
    trace = (dest/'checks.log').read_text(encoding='utf-8')
    samples = re.findall(r'FIRE_MOTION sample=(\d+) x=([\d.]+) y=([\d.]+) scale=([\d.]+) time=([\d.]+) frame=(\d+)', trace)
    assert len(samples)==12 and len({int(row[5]) for row in samples})>1, samples
    frames, cores, bases = [], [], []
    for index, x, y, scale, time, frame in samples:
        x, y, z = float(x), float(y), float(scale)*63/64
        with Image.open(dest/f'fire-motion-{int(index):02}.png') as img:
            img = img.convert('RGB')
            frames.append(list(img.crop((int(x-24*z), int(height-y-64*z), int(x+24*z), int(height-y-23*z))).getdata()))
            # Embers start above this region, so particles alone cannot pass the motion check.
            cores.append(list(img.crop((int(x-24*z), int(height-y-43*z), int(x+24*z), int(height-y-25*z))).getdata()))
            bases.append(list(img.crop((int(x-12*z), int(height-y-16*z), int(x+12*z), int(height-y-8*z))).getdata()))
    changed = {i for image in cores[1:] for i, (a,b) in enumerate(zip(cores[0], image)) if max(abs(a[c]-b[c]) for c in range(3))>3}
    movement = [sum(abs(a[c]-b[c]) for a,b in zip(before,after) for c in range(3))/(len(before)*3)
                for before,after in zip(frames,frames[1:])]
    base_delta = max(abs(a[c]-b[c]) for image in bases[1:] for a,b in zip(bases[0],image) for c in range(3))
    assert len(changed)>20, ('flame remained static', height, len(changed))
    assert max(movement)<5, ('flame silhouette snapped', height, movement)
    assert base_delta<=1, ('logs or stones moved', height, base_delta)
    print(f'PASS {height}: {len(changed)} moving flame pixels, max frame delta {max(movement):.2f}, fixed base delta {base_delta}', flush=True)
