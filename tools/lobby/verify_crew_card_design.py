"""Native companion collection card gallery and real detail input, isolated saves."""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,time
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);a=p.parse_args();results=[]
for height in (850,1408):
 out=ROOT/'output/crew-card-redesign-20261222'/f'native-{height}-{time.time_ns()}'
 account=out/'account';account.mkdir(parents=True)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_CREW_DETAIL_REVIEW='1',CS_CREW_ROOM_REVIEW='1',CS_CREW_CARD_REDESIGN_REVIEW='1',
            CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
            CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
 si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
 with (out/'native.log').open('w') as log:
  proc=subprocess.Popen([str((ROOT/'proj.win32/Debug.win32'/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+150
   while time.monotonic()<deadline:
    check=out/'phases.log';text=check.read_text(encoding='utf-8') if check.exists() else ''
    assert 'FAIL' not in text,text
    if 'DONE crew card redesign review' in text:break
    assert proc.poll() is None,str(out);time.sleep(.1)
   else:raise TimeoutError(str(out))
   assert text.count('PASS crew card capture')==4,text
   for name in ('crew-cards-top','crew-cards-middle','crew-cards-last','crew-card-detail'):
    with Image.open(out/(name+'.png')) as im:im.load();assert im.size==(640,height)
   results.append({'height':height,'captures':str(out.relative_to(ROOT)),'passed':True})
   print(f'PASS {height}: 64 readable names, full card input, rarity/locked/ready gallery and Core detail tap',flush=True)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=15)
(ROOT/'output/crew-card-redesign-20261222/captures.json').write_text(json.dumps({'exe':a.exe,'sha256':hashlib.sha256((ROOT/'proj.win32/Debug.win32'/a.exe).read_bytes()).hexdigest(),'results':results},indent=2))
