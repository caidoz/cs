"""Capture actual native deck links and six equipment detail screens in isolated accounts."""
from pathlib import Path
import argparse, hashlib, json, os, subprocess, time

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='proj.win32/Debug.win32/cs-deck-links-complete-20261226.exe');p.add_argument('--kind',choices=('links','details','companions'),default='links');a=p.parse_args()
out=ROOT/'output/deck-links-rebalance-20261226'/('native-'+a.kind);out.mkdir(parents=True,exist_ok=True);(out/'account').mkdir(exist_ok=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_WINDOW_HEIGHT='1408',CS_MERGE_REVIEW_HEIGHT='1408',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
if a.kind=='links':
 env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_CREW_SKILL_TURNS_REVIEW='1',CS_DECK_LINKS_REVIEW='1',CS_COMBAT_FX_REVIEW='1');trace=out/'checks.log';done='DONE deck equipment links native review'
else:
 env.update(CS_RETRO_UI_REVIEW='1',CS_DETAIL_SHEET_REVIEW='1');trace=out/'phases.log';done='DONE retro UI review'
 if a.kind=='details':env['CS_DECK_LINK_DETAILS']='1'
trace.unlink(missing_ok=True)
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
exe=ROOT/a.exe
print(out,flush=True)
with (out/'stdout.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+360
  while time.monotonic()<deadline:
   text=trace.read_text(encoding='utf-8') if trace.exists() else ''
   assert 'FAIL' not in text,text[-4000:]
   if done in text:
    names=sorted(out.glob('deck-links-*.png' if a.kind=='links' else 'retro-*.png'))
    if len(names)<(13 if a.kind=='links' else 24 if a.kind=='companions' else 6):time.sleep(.1);continue
    if not all(f.read_bytes().endswith(bytes.fromhex('0000000049454e44ae426082')) for f in names):time.sleep(.1);continue
    (out/'result.json').write_text(json.dumps(dict(passed=True,exe=str(exe),sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),kind=a.kind,captures=[f.name for f in names],scope='Prepared isolated native fixture; actual actions and resources, not natural progression'),indent=2),encoding='utf-8')
    print('PASS '+str(out),flush=True);break
   assert proc.poll() is None,f'Native exit {proc.returncode}'
   time.sleep(.2)
  else:raise TimeoutError(str(out))
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=15)
