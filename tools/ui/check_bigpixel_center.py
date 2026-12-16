"""Measure the actual colored BIGPIXEL mark in native screenshot pixels."""
from pathlib import Path
import json
from PIL import Image,ImageChops
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'content/iphone-layout-review-20261214'
manifest=json.loads((OUT/'manifest.json').read_text(encoding='utf-8'));checks=[]
for r in manifest['profiles']:
 path=OUT/r['id']/'bigpixel-native.png'
 if not path.exists():continue
 im=Image.open(path).convert('RGB');red,green,blue=im.split()
 high=ImageChops.lighter(ImageChops.lighter(red,green),blue)
 low=ImageChops.darker(ImageChops.darker(red,green),blue)
 mask=ImageChops.subtract(high,low).point(lambda x:255 if x>50 else 0)
 box=mask.getbbox();assert box,r['name']
 center=((box[0]+box[2])/2,(box[1]+box[3])/2)
 delta=(round(center[0]-im.width/2,3),round(center[1]-im.height/2,3))
 assert abs(delta[0])<=2 and abs(delta[1])<=2,(r['name'],delta)
 checks.append(dict(profile=r['name'],nativeSize=list(im.size),markBounds=list(box),centerDeltaPx=delta,status='passed'))
assert len(checks)==8,len(checks)
(OUT/'bigpixel-centering.json').write_text(json.dumps(dict(scope='Native desktop screenshot colored mark bounds, excludes the black wordmark. Not OS/device certification.',checks=checks),ensure_ascii=False,indent=2),encoding='utf-8')
print('PASS 8 BIGPIXEL marks centred within 2 native screenshot pixels')
