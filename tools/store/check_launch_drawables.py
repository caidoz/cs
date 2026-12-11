"""Reject XML/adaptive resources used as BitmapDrawable sources on older Android."""
from pathlib import Path
import argparse,json,xml.etree.ElementTree as ET
root=Path(__file__).resolve().parents[2]
def inspect(res):
 checked=[];errors=[]
 for xml in res.rglob('*.xml'):
  for bitmap in ET.parse(xml).getroot().iter('bitmap'):
   ref=bitmap.get('{http://schemas.android.com/apk/res/android}src','')
   if not ref.startswith(('@drawable/','@mipmap/')):
    errors.append(f'{xml.name}: bitmap source must name an app raster resource');continue
   kind,name=ref[1:].split('/',1)
   candidates=list(res.glob(kind+'*/'+name+'.*'))
   if not candidates or any(p.suffix=='.xml' for p in candidates):
    errors.append(f'{xml.name}: {ref} can resolve to XML/adaptive artwork; BitmapDrawable needs a raster source')
   else:checked.append(ref)
 return dict(checked=checked,errors=errors)
if __name__=='__main__':
 p=argparse.ArgumentParser();p.add_argument('--res-root',type=Path,default=root/'proj.android/app/res');a=p.parse_args()
 result=inspect(a.res_root);print(json.dumps(result,ensure_ascii=False))
 raise SystemExit(bool(result['errors']))
