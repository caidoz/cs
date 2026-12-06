"""Native off-board hero balance check from an isolated wooden-club account."""
from pathlib import Path
import argparse,os,subprocess,time
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');p.add_argument('--height',type=int,default=850);a=p.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/rail-story'/f'hero-grid-{a.height}'/f'run-{time.time_ns()}'
account=out/'debug-party-grid-account';account.mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_HERO_GRID='1',CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+180
  while time.monotonic()<deadline:
   trace=out/'phases.log';text=trace.read_text() if trace.exists() else ''
   if 'FAIL' in text:raise RuntimeError(text)
   if 'DONE rail story review' in text:
    assert 'PASS hero grid balance review' in text,text
    for name in ['qa-party-shared-grid-preparation','qa-party-shared-grid','qa-party-shared-grid-result']:
     with Image.open(out/(name+'.png')) as im:assert im.size==(640,a.height);im.verify()
    print(text,flush=True);print('PASS native hero grid balance',out,flush=True);break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
   time.sleep(.15)
  else:raise TimeoutError(text)
 finally:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=5)
  except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=10)
