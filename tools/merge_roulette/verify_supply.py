"""Actual Core preparation/entry checks on a separate explicitly funded fixture."""
from pathlib import Path
import argparse,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--height',type=int,default=850);p.add_argument('--exe',default='cs.supply-20261220.exe');a=p.parse_args()
out=ROOT/'output/battle-supply-20261220'/('native-'+str(a.height)+'-'+str(time.time_ns()));account=out/'account';account.mkdir(parents=True)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env.update(CS_BATTLE_SUPPLY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),ALSOFT_DRIVERS='null')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'stdout.log').open('w') as log:
 proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+180
  while time.monotonic()<deadline:
   f=out/'phases.log';text=f.read_text(encoding='utf-8') if f.exists() else ''
   if 'FAIL ' in text:raise RuntimeError(text)
   if 'DONE battle supply native review' in text:
    shots=list(out.glob('*.png'));assert len(shots)==5,len(shots)
    (out/'summary.json').write_text(json.dumps(dict(passed=True,height=a.height,captures=len(shots),scope='funded isolated native fixture; Core input, star costs, cancellation, exact battle entry, save journal'),indent=2))
    print('PASS native supply preparation '+str(a.height),flush=True);break
   if proc.poll() is not None:raise RuntimeError('native exited '+str(proc.returncode))
   time.sleep(.15)
  else:raise TimeoutError(text)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=15)
