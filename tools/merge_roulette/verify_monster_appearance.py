"""Measure actual rendered origins, scale and opacity for all 51 monster fades."""
from pathlib import Path
import argparse,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--height',type=int,default=850);args=p.parse_args()
dest=ROOT/'output'/('monster-appearance-'+str(time.time_ns()));(dest/'account').mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(args.height),CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_MONSTER_APPEARANCE_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
with (dest/'stdout.log').open('w') as log:
 proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs.exe')],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+240
  while True:
   trace=(dest/'checks.log').read_text(encoding='utf-8') if (dest/'checks.log').exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace[-3000:])
   if 'DONE 51 species stationary fade native review' in trace:
    assert trace.count('PASS stationary fade npc=')==51
    assert 'PASS native enemy and summoned monster regeneration has no hop' in trace
    if trace.count('PASS capture ')>=4:break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}: {dest}')
   if time.monotonic()>deadline:raise TimeoutError(str(dest))
   time.sleep(.25)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=20)
result=dict(passed=True,species=51,frames_per_species=47,height=args.height,evidence=str(dest),scope='Actual native renderer: fixed origin, motion and scale with monotonic opacity. Original monster regeneration also checked. Isolated fixture, not physical-device certification.')
(dest/'summary.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result),flush=True)
