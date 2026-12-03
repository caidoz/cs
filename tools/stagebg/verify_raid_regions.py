"""Capture every castle's real far/near backdrop at both native aspect ratios and times."""
import argparse
import sys
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime

p=argparse.ArgumentParser()
p.add_argument('--exe',default='cs.raid-regions.exe')
p.add_argument('--heights',type=int,nargs='+',default=[850,1408])
a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in a.heights:
    for hour in (12,0):
        folder=f'raid-scenery/{height}-{hour:02}'
        runtime.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1',
                    'CS_RAID_SCENERY_REVIEW':'1','CS_RAID_SCENERY_HOUR':str(hour)},
                    folder,'DONE raid scenery review',19)
        dest=ROOT/'output/item-series/runtime'/folder
        trace=(dest/'checks.log').read_text(encoding='utf-8')
        assert trace.count('PASS two authored scenery layers use uniform scale')==19,trace
        for image in dest.glob('scenery-*.png'):
            with Image.open(image) as frame:
                # An accidentally unprocessed ivory mask would overwhelm the exposed sky.
                sky=frame.convert('RGB').crop((350,110,540,220))
                assert sum(min(c)>230 for c in sky.getdata())<sky.width*sky.height//10,image
        if height==850:
            with Image.open(dest/'scenery-01.png') as frame:
                empty=frame.convert('RGB').crop((380,240,540,320))
                rows=[sum(sum(empty.getpixel((x,y))) for x in range(empty.width))/(3*empty.width) for y in range(empty.height)]
                assert max(abs(a-b) for a,b in zip(rows,rows[1:]))<8,'Atlas divider leaked into empty swamp sky'
        print(f'PASS {height} hour {hour}: all 19 far/near pairs rendered; no raw ivory atlas',flush=True)
