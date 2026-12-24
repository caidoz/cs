"""Native six-tier warehouse headers, footer and actual scrollbar input."""
from pathlib import Path
import argparse,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--height',type=int,default=850);p.add_argument('--exe',default='cs.exe');p.add_argument('--compact',action='store_true');a=p.parse_args()
out=ROOT/'output/warehouse-footer-20261221'/f'{a.height}-{time.time_ns()}';account=out/'account';account.mkdir(parents=True)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env.update(CS_BATTLE_SUPPLY_REVIEW='1',CS_WAREHOUSE_FOOTER_CAPTURE='1',CS_WAREHOUSE_SCENE_CAPTURE='1',CS_TUTORIAL_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),ALSOFT_DRIVERS='null')
if a.compact:
 env['CS_SMALL_BODY_LAYOUT_REVIEW']='1'
 env.pop('CS_TUTORIAL_REVIEW',None) # Unobscured gallery; the full tutorial is tested separately.
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
with (out/'stdout.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,stdout=log,stderr=log,startupinfo=si)
 try:
  deadline=time.monotonic()+120
  while time.monotonic()<deadline:
   path=out/'phases.log';trace=path.read_text(encoding='utf-8') if path.exists() else ''
   if 'FAIL ' in trace:raise RuntimeError(trace)
   if 'DONE warehouse footer review' in trace:
    shots=list(out.glob('warehouse-star-*.png'));assert len(shots)==6
    (out/'summary.json').write_text(json.dumps(dict(passed=True,height=a.height,captures=6,source='isolated native fixture; no natural account modification'),indent=2));print(out);print('PASS native six chest tiers, single-line guide and draggable scrollbar');break
   if proc.poll() is not None:raise RuntimeError('Native exit '+str(proc.returncode))
   time.sleep(.2)
  else:raise TimeoutError(trace)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(10)
