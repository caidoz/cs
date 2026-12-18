"""Native idle renderer audit in a fresh isolated local fixture account."""
from pathlib import Path
import os,subprocess,time
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'output'/('neutral-motion-'+str(time.time_ns()));account=out/'account';account.mkdir(parents=True)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_NEUTRAL_MOTION_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='850',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'run.log').open('w') as log:
 p=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs.exe')],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+120
  while time.monotonic()<deadline:
   trace=out/'checks.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
   assert 'FAIL' not in text,text
   frames=sorted(out.glob('neutral-pose-*.png'))
   if 'DONE neutral motion review' in text and len(frames)==16 and sum('PASS capture ' in line and '/neutral-pose-' in line for line in text.splitlines())==16:break
   assert p.poll() is None,p.returncode
   time.sleep(.2)
  else:raise TimeoutError(text)
 finally:
  if p.poll() is None:p.terminate()
  p.wait(timeout=10)
assert 'PASS three heroes' in text and 'PASS native NPC' in text,text
images=[Image.open(f).convert('RGB') for f in frames]
images[0].save(out/'three-heroes-idle.gif',save_all=True,append_images=images[1:],duration=[30,30,40]*5+[30],loop=0)
print(text,flush=True)
print('PASS '+str(out),flush=True)
