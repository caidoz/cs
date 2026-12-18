"""Native enemy projectile spawn/movement/contact audit in isolated accounts."""
from pathlib import Path
import os,sys,time,subprocess
ROOT=Path(__file__).resolve().parents[2]
height=850
out=ROOT/'output/enemy-projectiles'/str(time.time_ns());account=out/'isolated-account';account.mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_MERGE_REVIEW='1',CS_ENEMY_PROJECTILE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_MERGE_REVIEW_PATH=out.as_posix()+'/')
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
with (out/'stdout.log').open('w') as log:
 p=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs.exe')],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
 try:
  end=time.monotonic()+240
  while time.monotonic()<end:
   text=(out/'checks.log').read_text(encoding='utf-8') if (out/'checks.log').exists() else ''
   if 'FAIL ' in text:raise RuntimeError(str(out)+'\n'+text[-2500:])
   if 'DONE enemy projectile review' in text and text.count('PASS capture ')==3:print('PASS native enemy projectiles',out,flush=True);break
   if p.poll() is not None:raise RuntimeError('native exit '+str(p.returncode)+' '+text[-1000:])
   time.sleep(.2)
  else:raise TimeoutError(str(out)+' '+text[-1000:])
 finally:
  if p.poll() is None:p.terminate()
  p.wait(timeout=10)
