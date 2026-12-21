"""Existing merge/settings fixtures in fresh isolated accounts; no physical-motor claim."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import json,os,subprocess,time,argparse
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/haptics-review-20261221';OUT.mkdir(exist_ok=True)
EXE=ROOT/'proj.win32/Debug.win32/cs-auth-review-20261221.exe'
p=argparse.ArgumentParser();p.add_argument('--kind',choices=['all','settings','deck','automatic','inventory'],default='all');args=p.parse_args()
def run(task):
 kind,height=task;dest=OUT/f'menu-qa-{kind}-{height}-{time.time_ns()}';(dest/'account').mkdir(parents=True)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/',CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='',CS_MERGE_REVIEW_HEIGHT=str(height))
 if kind=='inventory':
  env.update(CS_EQUIPMENT_MERGE_REVIEW='1',CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height));file='phases.log';done='DONE equipment merge review'
 else:
  env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_PATH=dest.as_posix()+'/');file='checks.log'
  if kind=='settings':
   env.update(CS_ALL_MENU_REVIEW='1',CS_ALL_MENU_ONLY_SETTINGS='1',CS_ALL_MENU_ONCE='1',CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_CASTLE_INTERIOR_PARTS_REVIEW='1');file='phases.log';done='DONE all-menu native review'
  elif kind=='automatic':env['CS_AUTO_MERGE_REVIEW']='1';done='DONE automatic merge review'
  else:env['CS_MERGE_DECK_MERGE_REVIEW']='1';done='DONE deck merge review'
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (dest/'native.log').open('w') as log:
  process=subprocess.Popen([str(EXE)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+150
   while time.monotonic()<deadline:
    trace=dest/file;text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    if 'FAIL' in text:raise RuntimeError(text)
    if done in text:break
    if process.poll() is not None:raise RuntimeError(f'{kind} exited {process.returncode}: {dest}')
    time.sleep(.15)
   else:raise TimeoutError(str(dest))
   if kind=='settings':
    old=json.loads((ROOT/'output/menu-qa-20261214-1797821090554639200/cycle-000-26-settings.json').read_text(encoding='utf-8'))
    vibration=next(b['command'] for b in old['buttons'] if b['label']=='OFF')
    draw=json.loads((dest/'cycle-000-26-settings.json').read_text(encoding='utf-8'))
    assert all(t[4]!=vibration for t in draw['targets']),'Unsupported desktop vibration still has input'
   print(f'PASS isolated {kind} {height}',flush=True)
   return dict(kind=kind,height=height,path=str(dest.relative_to(ROOT)),status='passed')
  finally:
   if process.poll() is None:process.terminate()
   process.wait(timeout=15)
with ThreadPoolExecutor(max_workers=2) as executor:results=list(executor.map(run,[(kind,h) for kind in (('settings','deck','automatic','inventory') if args.kind=='all' else (args.kind,)) for h in (850,1408)]))
(OUT/f'native-summary-{args.kind}.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
