"""Real Core departure fixture, isolated from normal accounts and save authority."""
from pathlib import Path
import argparse
import os
import subprocess
import time
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--heights',type=int,nargs='+',default=[850,1408])
parser.add_argument('--exe',default='cs.exe')
parser.add_argument('--language',type=int,choices=range(12),default=0)
args=parser.parse_args()
for height in args.heights:
 dest=ROOT/'output/early-progression-native'/f'{height}-{time.strftime("%Y%m%d-%H%M%S")}'
 dest.mkdir(parents=True);account=dest/'account';account.mkdir()
 env=os.environ.copy()
 for key in list(env):
  if key.startswith('CS_') and ('REVIEW' in key or key.startswith('CS_QA_')):env.pop(key)
 env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_EARLY_PROGRESSION_REVIEW='1',
            CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/')
 env['CS_EARLY_REVIEW_LANGUAGE']=str(args.language)
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (dest/'stdout.log').open('w') as log:
  process=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],cwd=ROOT/'Resources',env=env,stdout=log,stderr=log,startupinfo=startup)
  try:
   deadline=time.monotonic()+100
   while time.monotonic()<deadline:
    checks=(dest/'checks.log').read_text(encoding='utf8',errors='replace') if (dest/'checks.log').exists() else ''
    stdout=(dest/'stdout.log').read_text(encoding='utf8',errors='replace')
    if 'FAIL ' in checks or 'Assert failed:' in stdout:raise RuntimeError(f'{dest}\n{checks}\n{stdout[-500:]}')
    if 'DONE early progression review' in checks:
     captures=list(dest.glob('*.png'));assert len(captures)==4,(dest,len(captures))
     for path in captures:
      with Image.open(path) as image:assert image.size==(640,height),(path,image.size)
     print(f'PASS {height}: real Core five-energy first/repeated departures, zero-wallet guard, dump transport and mode gates; {dest}',flush=True)
     break
    if process.poll() is not None:raise RuntimeError(f'Exit {process.returncode}: {dest}\n{checks}')
    time.sleep(.15)
   else:raise RuntimeError(f'Timeout {dest}\n{checks}')
  finally:
   if process.poll() is None:process.terminate()
   process.wait(timeout=20)
