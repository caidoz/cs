"""Actual native header: level1/51/99/100, long amounts and existing touch commands."""
from pathlib import Path
import sys,os,time,argparse
from PIL import Image
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root/'tools/items'));import verify_runtime as runtime
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');p.add_argument('--smooth-font',action='store_true');args=p.parse_args()
runtime.EXE=root/'proj.win32/Debug.win32'/args.exe
for height in (850,1408):
 account=root/'output'/('readable-header-account-'+str(time.time_ns()));account.mkdir()
 os.environ['CS_DEBUG_LOCAL_SAVE']='1';os.environ['CS_QA_ACCOUNT_PATH']=account.as_posix()+'/'
 runtime.run(height,{'CS_ORIGINAL_TOPBAR_REVIEW':'1'},'readable-header-'+str(height),'DONE original topbar review',4)
 out=root/'output/item-series/runtime'/('readable-header-'+str(height))
 for sample in range(4):
  im=Image.open(out/f'original-topbar-{sample}.png').convert('RGB')
  strip=[y for y in range(12,65) if im.getpixel((64,y))==(0x49,0x3F,0x24)]
  assert strip and abs((min(strip)+max(strip))/2-38)<=1,(height,sample,strip)
  ink=[(x,y) for y in range(25,52) for x in range(17,56) if sum(abs(a-b) for a,b in zip(im.getpixel((x,y)),(0x33,0x33,0x33)))<8]
  if args.smooth_font:
   # Thin antialiased stems need not have fully opaque 0x333333 pixels.
   ink=[(x,y) for y in range(25,52) for x in range(17,56)
        if max(im.getpixel((x,y)))-min(im.getpixel((x,y)))<30
        and 40<=min(im.getpixel((x,y))) and max(im.getpixel((x,y)))<150]
  assert ink,(height,sample,'missing level inside star')
  assert abs((min(x for x,y in ink)+max(x for x,y in ink))/2-36)<=2.5,(height,sample,'level horizontal alignment')
  assert abs((min(y for x,y in ink)+max(y for x,y in ink))/2-38)<=2.5,(height,sample,'level vertical alignment')
  for left,width in [(178,58),(294,58),(410,74)]:
   yy=[y for y in range(21,55) for x in range(left,left+width) if min(im.getpixel((x,y)))>225]
   assert yy and max(yy)-min(yy)+1>=14,(height,sample,left,'resource number too small')
 print('PASS',height,'four level/amount samples, profile and currency shortcuts; actual star/meter rendered',flush=True)
