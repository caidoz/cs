"""Isolated Core navigation: recruitment -> crew inspection -> equipment detail."""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);a=p.parse_args()
results=[]
for height in (850,1408):
 out=ROOT/'output/crew-equipment-guide-20261222'/f'native-{height}-{time.time_ns()}'
 account=out/'account';account.mkdir(parents=True)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_QA_CREW_EQUIPMENT_GUIDE='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
 si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
 with (out/'native.log').open('w') as log:
  proc=subprocess.Popen([str((ROOT/'proj.win32/Debug.win32'/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+210
   while time.monotonic()<deadline:
    check=out/'phases.log';text=check.read_text(encoding='utf-8') if check.exists() else ''
    assert 'FAIL' not in text,text
    if 'DONE crew equipment guide review' in text:break
    assert proc.poll() is None,str(out)
    time.sleep(.1)
   else:raise TimeoutError(str(out))
   assert 'PASS concise confirmation keeps the existing guide action' in text,text
   for check in ('real Core input selects the first unlocked companion slot','real Core card input registers the acquired companion','assignment changes only the saved companion preset','assigned companion becomes the next sortie default'):
    assert 'PASS '+check in text,text
   for name in ('guide-01-crew-entry','guide-02-crew-menu','guide-02b-crew-slot-selected','guide-02c-crew-assigned','guide-03-equipment-entry','guide-04-equipment-menu','guide-05-confirmation'):
    with Image.open(out/(name+'.png')) as im:im.load();assert im.size==(640,height)
   results.append({'height':height,'captures':str(out.relative_to(ROOT)),'passed':True})
   print(f'PASS {height}: actual crew menu, back, separate equipment guide/detail; ownership unchanged',flush=True)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=15)
(ROOT/'output/crew-equipment-guide-20261222/captures.json').write_text(json.dumps({'exe':a.exe,'sha256':hashlib.sha256((ROOT/'proj.win32/Debug.win32'/a.exe).read_bytes()).hexdigest(),'results':results},indent=2))
