"""Actual Core explanation -> row focus -> separate unpaid quote, on isolated accounts."""
from pathlib import Path
import argparse,os,subprocess,time,json
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--mode',choices=('before','guide','catalog'),required=True);p.add_argument('--label',required=True);a=p.parse_args()
for height in (850,1408):
 folder=ROOT/'output/castle-named-rooms-20261224'/f'{a.label}-{height}';folder.mkdir()
 account=folder/'account';account.mkdir();(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_CASTLE_REVIEW_PATH=folder.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
 if a.mode=='catalog':env['CS_CASTLE_INTERIOR_PARTS_REVIEW']='1';done='DONE castle interior parts review';captures=37
 else:
  env['CS_RAIL_STORY_REVIEW']='1'
  env['CS_QA_LARGE_GUIDE_ACTION' if a.mode=='before' else 'CS_QA_NAMED_ROOM_GUIDE']='1'
  done='DONE large guide action review' if a.mode=='before' else 'DONE named room guide review';captures=1 if a.mode=='before' else 3
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (folder/'stdout.log').open('w') as log:
  process=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   end=time.monotonic()+240
   while time.monotonic()<end:
    file=folder/'phases.log';text=file.read_text(encoding='utf-8') if file.exists() else ''
    if 'FAIL' in text:raise RuntimeError(str(folder)+'\n'+text[-4000:])
    if done in text:
     assert len(list(folder.glob('*.png')))==captures,(height,len(list(folder.glob('*.png'))))
     print('PASS',a.mode,height,captures,'native captures',flush=True);break
    if process.poll() is not None:raise RuntimeError(f'Native exit {process.returncode}: {folder}')
    time.sleep(.25)
   else:raise TimeoutError(str(folder))
  finally:
   if process.poll() is None:process.terminate()
   process.wait(timeout=20)
