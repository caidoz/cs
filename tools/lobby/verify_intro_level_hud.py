"""Capture only the real prologue, before any gameplay preparation input."""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
import numpy as np
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--height',type=int,default=850)
p.add_argument('--expect',choices=('hidden','present'),default='hidden');a=p.parse_args()
out=ROOT/'output/intro-level-hide-20261222'/f'{a.expect}-{a.height}-{time.time_ns()}'
account=out/'account';account.mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
           CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='')
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
# Initial resource loading can consume the short first narration; require the
# reported Rails scene plus the following narration and both arrival boundaries.
names=['story-02.png','story-03.png','opening-parked.png','opening-disembark.png']
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str((ROOT/'proj.win32/Debug.win32'/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+90
  while time.monotonic()<deadline:
   trace=out/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
   assert 'FAIL' not in text,text
   if all((out/n).exists() for n in names):
    try:
     for n in names:
      with Image.open(out/n) as ready:ready.load()
    except OSError:pass  # captureScreen writes asynchronously.
    else:break
   assert proc.poll() is None
   time.sleep(.1)
  else:raise TimeoutError(str(out))
  counts=[]
  for name in names:
   im=Image.open(out/name).convert('RGB');assert im.size==(640,a.height)
   crop=np.asarray(im)[12:66,:144].astype(int)
   count=int(((crop[:,:,0]>140)&(crop[:,:,1]>90)&(crop[:,:,2]<100)).sum());counts.append(count)
   assert (count>30 if a.expect=='present' else count==0),(name,count)
  (out/'summary.json').write_text(json.dumps({'passed':True,'height':a.height,'expect':a.expect,'gold_star_pixels':counts,'exe_sha256':hashlib.sha256((ROOT/'proj.win32/Debug.win32'/a.exe).read_bytes()).hexdigest()},indent=2))
  print(f'PASS {a.expect} prologue level HUD at {a.height}: {out}',flush=True)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=15)
