"""Replay earned hero equipment using an isolated COPY of the ongoing account."""
from pathlib import Path
import os,json,shutil,time,subprocess
root=Path(__file__).resolve().parents[2];out=root/'output/rail-story'/('f2p-native-loadout-probe-'+str(time.time_ns()));out.mkdir()
source=root/'output/rail-story/f2p-native-full-20261215'
shutil.copytree(source/'account',out/'account')
state=json.loads((source/'state.json').read_text());seconds,remainder=divmod(round(state['clock']*60),60)
(out/'clock.txt').write_text(f'{seconds} {remainder}')
build=json.loads((root/'output/f2p-native-build-20261215/build.json').read_text())
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_SOCIAL_REVIEW_URL='',CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_QA_RESUME='1',CS_QA_NET_POINTER_BOOT='1',ALSOFT_DRIVERS='null',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_NATIVE_CLOCK=(out/'clock.txt').as_posix(),CS_QA_NATIVE_CLOCK_PROGRESS=(out/'clock-progress.txt').as_posix(),CS_QA_MENUS='1',CS_QA_EXECUTE_MERGE='1')
env.pop('CS_QA_MENUS');env.pop('CS_QA_EXECUTE_MERGE');env['CS_QA_EARNED_LOADOUT']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'stdout.log').open('w') as log:
 proc=subprocess.Popen([str(root/build['exe'])],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
 try:
  deadline=time.monotonic()+360
  while time.monotonic()<deadline:
   text=(out/'phases.log').read_text(encoding='utf-8') if (out/'phases.log').exists() else ''
   assert 'FAIL' not in text,text[-2000:]
   if 'DONE rail story review' in text:
    assert 'PASS actual earned full loadout completes' in text
    assert 'PASS all owned heroes inspected with original hero and assets preserved' in text
    assert text.count('PASS selected equipment hero and assets match')==3
    (out/'summary.json').write_text(json.dumps(dict(passed=True,heroes=3,scope='Isolated copy of earned account; actual Core pointer input; no source save changes',exe=build['exe']),indent=2))
    print('PASS three owned heroes inspected and restored through actual Core input; wallet and owned assets preserved on isolated COPY',flush=True);break
   assert proc.poll() is None,proc.returncode
   time.sleep(.25)
  else:raise TimeoutError(out)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=15)
