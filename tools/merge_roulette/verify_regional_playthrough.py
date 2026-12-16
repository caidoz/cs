"""One uninterrupted regional run, native actions and native chest confirmations."""
from pathlib import Path
import argparse,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='proj.win32/Debug.win32/cs.regional-complete-qa.exe');a=p.parse_args()
out=ROOT/'output'/('regional-playthrough-'+str(time.time_ns()));(out/'account').mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='850',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',
 CS_CREW_SKILL_SAMPLE='hero',CS_REGIONAL_PLAYTHROUGH='1',CS_DEBUG_LOCAL_SAVE='1',
 CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str((ROOT/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 (out/'process.json').write_text(json.dumps(dict(pid=proc.pid)))
 try:
  until=time.monotonic()+1200;reported=0
  while time.monotonic()<until:
   f=out/'checks.log';text=f.read_text(encoding='utf-8') if f.exists() else ''
   assert 'FAIL' not in text,text[-5000:]
   count=text.count('PLAYTHROUGH_WAVE ')
   if count!=reported:print(f'Actual continuous encounters: {count}/15',flush=True);reported=count
   if 'DONE continuous regional playthrough' in text:
    assert count==15 and 'PASS continuous playthrough reached all fifteen' in text
    (out/'summary.json').write_text(json.dumps(dict(passed=15,scope='Prepared weapon power/vitals/boots, actual uninterrupted Windows Core actions and reward confirmation; not natural acquisition or physical device certification'),indent=2))
    print('PASS '+str(out),flush=True);break
   assert proc.poll() is None,f'native exit {proc.returncode}'
   time.sleep(.25)
  else:raise TimeoutError(text[-2000:])
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
