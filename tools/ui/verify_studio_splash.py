"""Capture the native startup, using isolated local accounts and unchanged logo pixels."""
from pathlib import Path
import argparse
import json
import os
import subprocess
import time
from PIL import Image, ImageChops, ImageStat
import numpy as np

ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe')
args=parser.parse_args()
out=ROOT/'output/studio-splash-20261221'
out.mkdir(parents=True,exist_ok=True)
results=[]
for width,height in ((640,850),(640,1408),(1280,720)):
 dest=out/f'{width}x{height}-{time.time_ns()}'
 account=dest/'account';account.mkdir(parents=True)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
            CS_SOCIAL_REVIEW_URL='',CS_STUDIO_SPLASH_REVIEW_PATH=dest.as_posix()+'/',
            CS_WINDOW_HEIGHT=str(height),CS_HIDE_DEBUG='1')
 if width!=640:env.update(CS_PREVIEW_ADAPTIVE='1',CS_ADAPTIVE_WIDTH=str(width),CS_ADAPTIVE_HEIGHT=str(height))
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (dest/'native.log').open('w') as log:
  proc=subprocess.Popen([str((ROOT/args.exe).resolve())],cwd=ROOT/'Resources',env=env,
                        stdout=log,stderr=log,startupinfo=startup)
  try:
   deadline=time.monotonic()+120
   while time.monotonic()<deadline:
    checks=dest/'checks.log';text=checks.read_text(encoding='utf-8') if checks.exists() else ''
    if 'FAIL' in text:raise RuntimeError(text)
    if 'DONE studio splash review' in text:break
    if proc.poll() is not None:raise RuntimeError(f'Native startup exited: {dest}')
    time.sleep(.1)
   else:raise TimeoutError(str(dest))
   assert text.count('PASS capture ')==22,text
   assert 'PASS splash hands off to title after loading' in text
   images=[Image.open(dest/f'studio-{i:02}.png').convert('RGB') for i in range(22)]
   assert all(im.size==(width,height) for im in images)
   # Full opacity, no sweep: the assembled mark must preserve its native pixels.
   original=Image.open(ROOT/'Resources/res/logo.png').convert('RGB')
   # Independent actual-pixel assertions: both 640-wide phone shapes show
   # a 96px mark AND a 96px wordmark, including its native pixel shadow.
   pixels=np.asarray(images[14]).astype(int)
   colored=(pixels.max(axis=2)-pixels.min(axis=2)>45)&(pixels.min(axis=2)<230)
   ys,xs=np.where(colored);visibleWidth=int(xs.max()-xs.min()+1)
   assert abs(visibleWidth-(96 if width==640 else 192))<=2,(dest,visibleWidth)
   # Measure the complete centered logo, excluding unrelated corner helper pixels.
   ink=pixels.min(axis=2)<245
   ink[:height//4,:]=False;ink[height*3//4:,:]=False
   gy,gx=np.where(ink)
   groupWidth=int(gx.max()-gx.min()+1)
   assert abs(groupWidth-(96 if width==640 else 192))<=2,(dest,groupWidth)
   assert abs(int(gy.max()-gy.min()+1)-(156 if width==640 else 312))<=2,(dest,'group height')
   assert abs((gx.max()+gx.min()+1)*.5-width*.5)<=2,(dest,'horizontal center')
   assert abs((gy.max()+gy.min()+1)*.5-height*.5)<=2,(dest,'vertical center')
   z=(96 if width==640 else 192)/original.width
   markW=round(original.width*z);markH=round(original.height*z)
   groupHeight=156 if width==640 else 312
   left=(width-markW)//2;top=height-int(height*.5+groupHeight*.5)
   wordTop=top+markH+(12 if width==640 else 24)
   wordPixels=pixels[wordTop:wordTop+(16 if width==640 else 32)]
   wy,wx=np.where(wordPixels.min(axis=2)<245)
   assert int(wx.min())==left and int(wx.max()+1)==left+markW,(dest,'wordmark edges',int(wx.min()),int(wx.max()+1),left,markW)
   _,darkX=np.where(wordPixels.max(axis=2)<130)
   assert int(darkX.min())==left and int(darkX.max()+1)==left+markW,(dest,'letter edges must match the mark independently of shadow')
   settled=images[14].crop((left,top,left+markW,top+markH))
   expected=original.resize((markW,markH),Image.Resampling.NEAREST)
   error=sum(ImageStat.Stat(ImageChops.difference(expected,settled)).mean)/3
   assert error<4.5,(dest,error)
   caption=images[14].crop((width//2-110,top+markH+10,width//2+110,top+markH+65))
   assert sum(max(pixel)<160 for pixel in caption.getdata())>80,'Studio wordmark is invisible'
   # Early assembly differs; completion and delayed loading keep the final pose.
   assert images[2].tobytes()!=images[14].tobytes()
   assert all(im.tobytes()==images[14].tobytes() for im in images[19:])
   assert all(min(ImageStat.Stat(im.crop((0,0,250,70))).mean)>254 for im in images),'Metadata appeared before title'
   handoff=Image.open(dest/'handoff.png').convert('RGB')
   assert handoff.tobytes()==images[-1].tobytes(),'Handoff lost logo or showed metadata early'
   title=Image.open(dest/'title.png').convert('RGB')
   info=title.crop((12,12,242,66))
   assert sum(min(p)>140 for p in info.getdata())>50,'Title metadata is missing'
   results.append({'width':width,'height':height,'path':str(dest.relative_to(ROOT)),
                   'captures':24,'native_logo_mean_error':error,'visible_mark_width':visibleWidth,'visible_group_width':groupWidth})
   print(f'PASS {width}x{height}: 24 native captures, final pose held, no early metadata, title info visible',flush=True)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=15)
(out/'summary.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
