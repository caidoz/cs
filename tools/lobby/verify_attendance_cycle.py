"""Real Core pointer-release attendance checks in disposable offline accounts."""
import argparse,json,os,subprocess,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.attendance-cycle.exe');a=p.parse_args()
base=ROOT/'output'/('attendance-cycle-'+str(time.time_ns()));base.mkdir(parents=True)
for height in (850,1408):
 out=base/str(height);out.mkdir();account=out/'account';account.mkdir()
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_SOCIAL_REVIEW_URL='',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_PROGRESSION_REVIEW='1',CS_ATTENDANCE_CYCLE_REVIEW='1')
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (out/'native.log').open('w',encoding='utf-8') as log:
  proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+90
   while time.monotonic()<deadline:
    trace=out/'phases.log';checks=trace.read_text(encoding='utf-8') if trace.exists() else ''
    assert 'FAIL' not in checks,checks
    if 'DONE attendance cycle review' in checks:
     assert checks.count('PASS attendance cycle capture')==3
     assert 'PASS Core attendance release grants once and stamps' in checks
     assert 'PASS only next sequential day enabled' in checks
     print('PASS native attendance',height,flush=True);break
    assert proc.poll() is None,proc.returncode
    time.sleep(.2)
   else:raise TimeoutError(checks)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=10)
(base/'result.json').write_text(json.dumps({'passed':True,'heights':[850,1408],'kind':'isolated offline reward fixtures; actual Core pointer callbacks'},indent=2),encoding='utf-8')
print(base,flush=True)
