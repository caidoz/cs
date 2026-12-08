"""Use Core hero inspection and PVP entry on an immutable-source account fork."""
from pathlib import Path
import argparse,hashlib,os,shutil,subprocess,time
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa6h.exe');p.add_argument('--source',type=Path,required=True);p.add_argument('--hero',type=int,choices=[1,2],default=1);p.add_argument('--height',type=int,default=850);a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
out=root/'output/rail-story'/f'pvp-captain-{a.hero}-{a.height}'/f'run-{time.time_ns()}'
account=out/'debug-pvp-inspection-account';shutil.copytree(source,account)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8') # Isolated QA consent fixture.
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env['CS_SOCIAL_REVIEW_URL']='' # Copied practice account stays local.
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_PVP_CAPTAIN=str(a.hero),CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+120
  while time.monotonic()<deadline:
   trace=out/'phases.log';text=trace.read_text() if trace.exists() else ''
   if 'FAIL' in text:raise RuntimeError(str(out)+'\n'+text)
   if 'DONE rail story review' in text:
    assert 'PASS PVP keeps protagonist captain' in text,text
    print(text,flush=True);print('PASS inspected hero never replaces PVP captain',out,flush=True);break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
   time.sleep(.1)
  else:raise TimeoutError(text)
 finally:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=5)
  except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=10)
  assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Source account changed'
