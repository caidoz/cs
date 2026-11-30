"""Prove barrel pixels rotate over a fixed carriage and all 12 contacts pay exact damage."""
import argparse
from pathlib import Path
import re
import sys
from PIL import Image, ImageChops

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime as runtime

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs_gatling_verified.exe')
args = p.parse_args()
runtime.EXE = ROOT / 'proj.win32/Debug.win32' / args.exe
for height in (850, 1408):
    folder = f'gatling-rotor-{height}'
    runtime.run(height, {'CS_GATLING_ROTOR_REVIEW': '1'}, folder, 'DONE gatling rotor review', 2)
    out = ROOT / 'output/item-series/runtime' / folder
    trace = (out / 'checks.log').read_text(encoding='utf-8')
    x, y, w, h = map(int, re.search(r'ROTOR_RECT (-?\d+) (-?\d+) (\d+) (\d+)', trace).groups())
    a = Image.open(out / 'rotor-a.png').convert('RGB')
    b = Image.open(out / 'rotor-b.png').convert('RGB')
    diff = ImageChops.difference(a, b)
    top = height-y
    upper = diff.crop((max(0,x),max(0,top),min(640,x+w),min(height,top+int(h*.70))))
    lower = diff.crop((max(0,x),max(0,top+int(h*.75)),min(640,x+w),min(height,top+h)))
    changed = sum(max(pixel)>15 for pixel in upper.get_flattened_data())
    assert changed>=30, f'No visible barrel rotation: {changed} pixels'
    base_changes=sum(max(pixel)>15 for pixel in lower.get_flattened_data())
    assert base_changes<=max(6,lower.width*lower.height*.002), f'Carriage changes visibly: {base_changes}'
    diff.save(out / 'rotor-difference.png')
    print(f'PASS {height}: {changed} barrel pixels rotate; carriage remains fixed',flush=True)
    folder = f'gatling-contacts-{height}'
    runtime.run(height, {'CS_GATLING_REVIEW': '1'}, folder, 'DONE turret attack review', 6)
    trace = (ROOT / 'output/item-series/runtime' / folder / 'checks.log').read_text(encoding='utf-8')
    rows = [tuple(map(int,m)) for m in re.findall(r'GATLING_HIT hit=(\d+) count=(\d+) frame=(\d+) damage=(\d+) total=(\d+) hp=(\d+) stop=(\d+)',trace)]
    assert len(rows)==12, rows
    total = rows[0][4]
    paid = 0
    for i,(hit,count,frame,damage,planned,hp,stop) in enumerate(rows):
        assert (hit,count,planned)==(i+1,12,total)
        assert damage==total//12+(i<total%12)
        paid += damage
        assert hp==1000000-paid
        assert stop==(3 if i==11 else 0)
        if i: assert frame-rows[i-1][2] in (2,3)
    assert paid==total
    assert 'PASS turret damage commits exactly once after final projectile arrival' in trace
    print(f'PASS {height}: 12 timed hits sum to {total}, no intermediate hitstop',flush=True)
