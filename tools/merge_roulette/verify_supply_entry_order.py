"""Native supply confirmation precedes enemy reveal; isolated accounts only."""
from pathlib import Path
import argparse,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--height',type=int,default=1408);p.add_argument('--output',type=Path);a=p.parse_args()
out=a.output.resolve() if a.output else ROOT/'output/supply-before-enemy-20261229'/('native-'+str(a.height));account=out/('account-'+str(time.time_ns()));account.mkdir(parents=True)
(account/'terms.txt').write_text('#terms'+chr(9)+'1'+chr(10)+'#age_ok'+chr(9)+'1'+chr(10),encoding='utf-8')
trace=out/'phases.log';trace.write_text('',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env.update(CS_SUPPLY_TRANSITION_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_ADAPTIVE_WIDTH='640',CS_ADAPTIVE_HEIGHT=str(a.height),CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1')
with (out/'native.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,stdout=log,stderr=log)
 try:
  end=time.monotonic()+150
  while time.monotonic()<end:
   text=trace.read_text(encoding='utf-8',errors='replace')
   if 'FAIL ' in text:raise RuntimeError(text)
   if 'DONE supply transition native review' in text and (out/'07-combat-ready.png').exists():
    from PIL import Image
    try:
     with Image.open(out/'07-combat-ready.png') as im:im.verify()
    except (OSError,SyntaxError):
     time.sleep(.2);continue # Native capture writes asynchronously after the DONE marker.
    break
   if proc.poll() is not None:raise RuntimeError('native exit '+str(proc.returncode))
   time.sleep(.2)
  else:raise TimeoutError(text)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=15)
assert 'PASS enemy appears after completed setup and normal materialization' in text
(out/'results.json').write_text(json.dumps({'passed':True,'height':a.height,'checks':text.splitlines()},indent=2));print('PASS native supply-before-enemy',a.height,flush=True)
