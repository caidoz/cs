"""Run cap checks in an isolated native Debug account; never touch a live game."""
import os,subprocess,time,json
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'output/cap-audit/native';out.mkdir(parents=True,exist_ok=True)
account=out/'account';account.mkdir(exist_ok=True)
trace=out/'phases.log';trace.write_text('')
env=dict(os.environ,CS_ACCOUNT_LEVEL_REVIEW='1',CS_FINAL_BOSS_REWARD_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'run.log').open('w') as log:
 p=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs_cap_audit.exe')],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+100
  while time.monotonic()<deadline:
   text=trace.read_text(encoding='utf8',errors='replace')
   if 'FAIL' in text:raise RuntimeError(text)
   if 'DONE account level review' in text:
    for marker in ['repeated native hero loads','native hero level cap','all 64 companions','equipment enhancement rejects','Lv100 terminates safely','closing rewards returns']:
     assert marker in text,marker
    (out/'proof.json').write_text(json.dumps(dict(native_executable='cs_cap_audit.exe',isolated_account=True,passed=True,trace=text),ensure_ascii=False,indent=2),encoding='utf8')
    print(text);break
   if p.poll() is not None:raise RuntimeError(f'Exited {p.returncode}: {text}')
   time.sleep(.2)
  else:raise RuntimeError('Timeout: '+trace.read_text())
 finally:
  if p.poll() is None:p.terminate()
  p.wait(timeout=5)
