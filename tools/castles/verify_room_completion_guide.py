"""Real paid-clock upgrade, applied room row, Back and completion camera on isolated fixtures."""
from pathlib import Path
import argparse,os,subprocess,time,json
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--label',required=True);p.add_argument('--before',action='store_true');a=p.parse_args()
results=[]
for height in (850,1408):
 folder=ROOT/'output/room-completion-highlight-20261224'/f'{a.label}-{height}';folder.mkdir()
 account=folder/'account';account.mkdir();(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_CASTLE_REVIEW_PATH=folder.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_RAIL_STORY_REVIEW='1',CS_QA_NAMED_ROOM_GUIDE='1',CS_QA_ROOM_COMPLETION_HIGHLIGHT='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
 if a.before:env['CS_QA_COMPLETION_BEFORE']='1'
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (folder/'stdout.log').open('w') as log:
  process=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   end=time.monotonic()+180
   while time.monotonic()<end:
    f=folder/'phases.log';text=f.read_text(encoding='utf-8') if f.exists() else ''
    if 'FAIL' in text:raise RuntimeError(str(folder)+'\n'+text[-4500:])
    if 'DONE room completion highlight review' in text:
     assert len(list(folder.glob('*.png')))==6
     x,top,w,h=map(int,(folder/'completion-row-bounds.txt').read_text().split())
     image=Image.open(folder/'named-room-05-completed.png').convert('RGB')
     # Empty interior panel background, above the room thumbnail and left of its name.
     pixel=image.getpixel((x+24,height-top+12))
     results.append({'height':height,'row':[x,top,w,h],'row_background_rgb':pixel,'before':a.before,'captures':6})
     print('PASS real-clock room completion',height,'panel RGB',pixel,flush=True);break
    if process.poll() is not None:raise RuntimeError(f'Native exit {process.returncode}: {folder}')
    time.sleep(.25)
   else:raise TimeoutError(str(folder))
  finally:
   if process.poll() is None:process.terminate()
   process.wait(timeout=20)
(ROOT/'output/room-completion-highlight-20261224'/f'{a.label}-results.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
