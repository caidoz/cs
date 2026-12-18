"""Exercise journal UI through Core pointer input on an isolated funded fixture."""
from pathlib import Path
import json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
dest=ROOT/'output'/('monster-journal-native-'+str(time.time_ns()));dest.mkdir();(dest/'account').mkdir()
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/',CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850',CS_MONSTER_JOURNAL_REVIEW='1',CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
with (dest/'stdout.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs.exe')],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+180
  while True:
   path=dest/'phases.log';trace=path.read_text(encoding='utf-8') if path.exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace)
   if 'DONE monster journal native review' in trace:break
   if proc.poll() is not None:raise RuntimeError(f'Unexpected exit {proc.returncode}: {dest}')
   if time.monotonic()>deadline:raise TimeoutError(str(dest))
   time.sleep(.25)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=20)
result=dict(status='passed',evidence=str(dest),scope='Native desktop UI and actual Core pointer claim/selection; isolated funded fixture, not device certification or natural acquisition.')
(dest/'summary.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(result,ensure_ascii=False),flush=True)
