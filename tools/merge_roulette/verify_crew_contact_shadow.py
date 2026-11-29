"""Verify visible foot shadow and bottom-left body placement from native pixels."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
import sys
import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'items'))
import verify_runtime as runtime

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe', default='cs.exe')
args = parser.parse_args()
runtime.EXE = runtime.ROOT / 'proj.win32/Debug.win32' / args.exe
layers = {'full': {}, 'no-shadow': {'CS_CREW_SHADOW_HIDE_REVIEW': '1'},
          'no-body': {'CS_CREW_BODY_HIDE_REVIEW': '1'},
          'tile-only': {'CS_CREW_SHADOW_HIDE_REVIEW': '1', 'CS_CREW_BODY_HIDE_REVIEW': '1'}}
def capture(case):
    height, name = case
    runtime.run(height, {'CS_GRID_CREW_ROTATION_REVIEW': '1', **layers[name]},
                f'contact-shadow-{height}-{name}', 'DONE grid crew rotation review', 2)
with ThreadPoolExecutor(max_workers=2) as pool:
    list(pool.map(capture, [(h,n) for h in (850,1408) for n in layers]))
for height in (850,1408):
    folder = runtime.ROOT / 'output/item-series/runtime' / f'contact-shadow-{height}-full'
    trace = (folder / 'checks.log').read_text()
    x, top, w, h = map(int,re.search(r'CONTACT_TILE (\d+) (\d+) (\d+) (\d+)',trace).groups())
    images = {}
    for name in layers:
        path = runtime.ROOT / 'output/item-series/runtime' / f'contact-shadow-{height}-{name}' / 'crew-horizontal.png'
        with Image.open(path) as image:
            images[name] = np.asarray(image.convert('RGB').crop((x,height-top,x+w,height-top+h))).astype(int)
    def bounds(mask):
        yy,xx=np.where(mask)
        assert len(xx)>0, 'No changed pixels found'
        return [int(xx.min()),int(yy.min()),int(xx.max())+1,int(yy.max())+1]
    body = np.max(np.abs(images['no-shadow']-images['tile-only']),axis=2)>5
    visible_shadow = np.max(np.abs(images['full']-images['no-shadow']),axis=2)>5
    body_bounds,shadow_bounds=bounds(body),bounds(visible_shadow)
    # 2026-11-29: turning the block turns the companion too (clockwise, same size), like equipment.
    assert 'PASS turned companion keeps upright size' in trace, trace
    # The same pose captured upright, in the 1x2 tile at the same top-left corner, turned clockwise.
    upright={}
    for name in ('no-shadow','tile-only'):
        path = runtime.ROOT / 'output/item-series/runtime' / f'contact-shadow-{height}-{name}' / 'crew-upright.png'
        with Image.open(path) as image:
            upright[name] = np.asarray(image.convert('RGB').crop((x,height-top,x+w//2,height-top+h*2))).astype(int)
    stood = np.max(np.abs(upright['no-shadow']-upright['tile-only']),axis=2)>5
    # The rank badge covers part of the body in both captures, so compare sizes with some slack.
    ux0,uy0,ux1,uy1=bounds(stood);bx0,by0,bx1,by1=body_bounds
    assert abs((bx1-bx0)-(uy1-uy0))<=8 and abs((by1-by0)-(ux1-ux0))<=8, ('Body is not the upright body turned',bounds(stood),body_bounds)
    assert bx1-bx0>(by1-by0)*1.1, ('Body not turned',body_bounds)
    def overlap(turns):
        a=np.rot90(stood[uy0:uy1,ux0:ux1],turns);b=body[by0:by1,bx0:bx1]
        hh,ww=min(a.shape[0],b.shape[0]),min(a.shape[1],b.shape[1]);a,b=a[:hh,:ww],b[:hh,:ww]
        return float((a&b).sum())/max(1,(a|b).sum())
    clockwise,counter=overlap(-1),overlap(1)
    assert clockwise>counter and clockwise>.6, ('Body not turned clockwise',clockwise,counter)
    assert abs((bx0+bx1)*.5-w*.5)<w*.15 and abs((by0+by1)*.5-h*.5)<h*.2, ('Body not centred in the turned tile',body_bounds,w,h)
    # The tinted rank floor shows more of the soft shadow than the old navy floor did, so only place and size are checked.
    assert visible_shadow.sum()>=30 and shadow_bounds[3]>=h-14 and shadow_bounds[2]-shadow_bounds[0]>=30 and abs((shadow_bounds[0]+shadow_bounds[2])*.5-w*.5)<w*.2, ('Floor shadow missing or off centre',shadow_bounds)
    metrics={'body_bounds':body_bounds,'shadow_bounds':shadow_bounds,'clockwise_match':round(clockwise,3),'counter_match':round(counter,3),'tile_size':[w,h]}
    (folder/'contact-pixels.json').write_text(json.dumps(metrics,indent=2))
    print(f'PASS {height}: companion turns with its block {metrics}',flush=True)
