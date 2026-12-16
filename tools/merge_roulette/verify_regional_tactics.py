"""Native Core actions against authored regional bosses; isolated funded fixture."""
from pathlib import Path
import argparse, json, os, subprocess, time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser()
p.add_argument('--exe',default='proj.win32/Debug.win32/cs.regional-native-qa.exe')
p.add_argument('--height',type=int,default=850)
p.add_argument('--limit',type=int,default=61)
p.add_argument('--start',type=int,default=0)
a=p.parse_args()
out=ROOT/'output'/('regional-native-'+str(time.time_ns()));(out/'account').mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(a.height),CS_MERGE_REVIEW_PATH=out.as_posix()+'/',
 CS_CREW_SKILL_SAMPLE='hero',CS_REGIONAL_TACTICS_REVIEW='1',CS_REGIONAL_REVIEW_LIMIT=str(a.limit),CS_REGIONAL_REVIEW_START=str(a.start),
 CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str((ROOT/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  until=time.monotonic()+1200;reported=-1
  while time.monotonic()<until:
   trace=out/'checks.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
   assert 'FAIL' not in text,text[-4000:]
   count=text.count('PASS regional actual Core')
   if count!=reported:print(f'Native cases passed: {count}/{a.limit}',flush=True);reported=count
   if 'DONE regional tactics native review' in text:
    assert count==a.limit-a.start
    (out/'summary.json').write_text(json.dumps(dict(passed=count,height=a.height,scope='Actual Windows native Core input; funded isolated fixtures, not natural acquisition or device certification'),indent=2))
    print('PASS '+str(out),flush=True);break
   assert proc.poll() is None,f'native exit {proc.returncode}'
   time.sleep(.25)
  else:raise TimeoutError(out)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
