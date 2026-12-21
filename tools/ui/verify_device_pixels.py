"""Real framebuffer sizes, explicit device density; no resized evidence images."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import argparse,json,os,subprocess,time
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs-auth-review-20261221.exe');p.add_argument('--group',choices=['phone','large','all'],default='all');p.add_argument('--profile');a=p.parse_args()
OUT=ROOT/'output/device-pixel-review-20261221';OUT.mkdir(exist_ok=True)
# Explicit simulated density, not a claim of testing these physical devices.
profiles=[('phone-640',640,850,1,False,False),('phone-960',960,1275,1,False,False),('phone-1280',1280,1700,1,False,False),
 ('tablet-2560',2560,1600,2,True,True),('fold-open',1856,2160,2.5,True,True),('fold-cover',968,2376,2.75,True,False),('flip-open',1080,2640,3,True,False)]
if a.group!='all':profiles=[r for r in profiles if (r[4] if a.group=='large' else not r[4])]
if a.profile:profiles=[r for r in profiles if r[0]==a.profile]
assert profiles
def run(profile):
 name,w,h,density,adaptive,split=profile;dest=OUT/f'{name}-{time.time_ns()}';(dest/'account').mkdir(parents=True)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_MERGE_REVIEW='1',CS_HIDE_DEBUG='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/',CS_PHONE_CAPTURE_PATH=dest.as_posix()+'/',CS_QA_EXACT_FRAME='1',CS_SOCIAL_REVIEW_URL='',CS_ADAPTIVE_WIDTH=str(w),CS_ADAPTIVE_HEIGHT=str(h),CS_PREVIEW_DENSITY=str(density))
 if adaptive:env['CS_PREVIEW_ADAPTIVE']='1'
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (dest/'native.log').open('w') as log:
  proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+180
   while time.monotonic()<deadline:
    trace=dest/'capture.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    if 'FAIL' in text:raise RuntimeError(text)
    if 'DONE phone viewport captures' in text:break
    if proc.poll() is not None:raise RuntimeError(f'{name} exited {proc.returncode}: {dest}')
    time.sleep(.15)
   else:raise TimeoutError(str(dest))
   for scene in ('title','lobby','battle'):
    assert Image.open(dest/f'{scene}.png').size==(w,h),(name,scene,'framebuffer size')
    audit=json.loads((dest/f'{scene}-touch.json').read_text())
    virtual=w/density/audit['dpPerLogical']
    assert abs(virtual-(1280 if split else 640))<2,(name,scene,virtual)
   audit=json.loads((dest/'lobby-touch.json').read_text())
   controls={r['name']:{k:r[k] for k in ('x','top','w','h')} for r in audit['targets'] if r['name'] in ('battle-start','castle-supply','supply-expedition')}
   result=dict(name=name,width=w,height=h,density=density,adaptive=adaptive,split=split,path=str(dest.relative_to(ROOT)),logicalLobbyControls=controls)
   print(f'PASS actual {name}: {w}x{h}, virtual {1280 if split else 640}, title/lobby/battle',flush=True)
   return result
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=15)
with ThreadPoolExecutor(max_workers=2) as executor:results=list(executor.map(run,profiles))
phones=[r for r in results if not r['adaptive']]
if len(phones)>1:assert all(r['logicalLobbyControls']==phones[0]['logicalLobbyControls'] for r in phones),'Phone resize changed logical controls'
(OUT/f'summary-{a.profile or a.group}.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
