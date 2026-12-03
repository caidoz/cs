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
    assert len(samples)==12 and all(int(row[5])==1 for row in samples), samples
    frames, cores, bases = [], [], []
    for index, x, y, scale, time, frame in samples:
        x, y, z = float(x), float(y), float(scale)*63/64
        with Image.open(dest/f'fire-motion-{int(index):02}.png') as img:
            img = img.convert('RGB')
            frames.append(list(img.crop((int(x-24*z), int(height-y-64*z), int(x+24*z), int(height-y-23*z))).getdata()))
            # Embers start above this region, so particles alone cannot pass the motion check.
            cores.append(list(img.crop((int(x-24*z), int(height-y-43*z), int(x+24*z), int(height-y-25*z))).getdata()))
            bases.append(list(img.crop((int(x-12*z), int(height-y-16*z), int(x+12*z), int(height-y-8*z))).getdata()))
    lighting = re.findall(r'CAMPFIRE_OBJECT sample=(\d+) title=(\d+) lit=(\d+) ownerTime=([\d.]+)', trace)
    assert len(lighting)==12 and all(int(row[2])>0 for row in lighting), lighting
    assert [int(row[1]) for row in lighting] == [1]*6+[0]*6, lighting
    assert all(float(b[3])>float(a[3]) for a,b in zip(lighting,lighting[1:])), lighting
    for start, mode in ((0,'title'), (6,'lobby')):
        group, core, base = frames[start:start+6], cores[start:start+6], bases[start:start+6]
        changed = {i for image in core[1:] for i, (a,b) in enumerate(zip(core[0], image)) if max(abs(a[c]-b[c]) for c in range(3))>3}
        movement = [sum(abs(a[c]-b[c]) for a,b in zip(before,after) for c in range(3))/(len(before)*3)
                    for before,after in zip(group,group[1:])]
        base_delta = max(abs(a[c]-b[c]) for image in base[1:] for a,b in zip(base[0],image) for c in range(3))
        assert len(changed)>20, ('flame remained static', height, mode, len(changed))
        assert max(movement)<5, ('flame silhouette snapped', height, mode, movement)
        assert base_delta<=1, ('logs or stones moved', height, mode, base_delta)
        print(f'PASS {height} {mode}: {len(changed)} moving flame pixels, frame delta {max(movement):.2f}, fixed base {base_delta}, nearby actors lit', flush=True)
