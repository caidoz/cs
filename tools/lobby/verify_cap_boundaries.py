"""Run cap checks in an isolated native Debug account; never touch a live game."""
import os,subprocess,time,json,argparse
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--hero-growth',action='store_true');parser.add_argument('--height',type=int,choices=(850,1067,1408),default=850);args=parser.parse_args()
suffix='' if args.height==850 else '-'+str(args.height)
out=ROOT/(('output/hero-fragment-growth/native' if args.hero_growth else 'output/cap-audit/native')+suffix);out.mkdir(parents=True,exist_ok=True)
account=out/'account';account.mkdir(exist_ok=True)
trace=out/'phases.log';trace.write_text('')
env=dict(os.environ,CS_ACCOUNT_LEVEL_REVIEW='1',CS_FINAL_BOSS_REWARD_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
env['CS_BATTLE_MENU_HEIGHT']=str(args.height)
exe='cs_hero_fragments.exe' if args.hero_growth else 'cs_cap_audit.exe'
if args.hero_growth:env['CS_HERO_GROWTH_REVIEW']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'run.log').open('w') as log:
 p=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+100
  while time.monotonic()<deadline:
   text=trace.read_text(encoding='utf8',errors='replace')
   if 'FAIL' in text:raise RuntimeError(text)
   if ('DONE hero growth review' if args.hero_growth else 'DONE account level review') in text:
    for marker in ['repeated native hero loads','native hero level cap','all 64 companions','equipment enhancement rejects','Lv100 terminates safely','closing rewards returns']:
     assert marker in text,marker
    if args.hero_growth:
     for marker in ['fragment hero upgrades','Core pointer opens hero growth','Core release upgrades exactly once']:
      assert marker in text,marker
    (out/'proof.json').write_text(json.dumps(dict(native_executable=exe,isolated_account=True,passed=True,trace=text),ensure_ascii=False,indent=2),encoding='utf8')
    print(text);break
   if p.poll() is not None:raise RuntimeError(f'Exited {p.returncode}: {text}')
   time.sleep(.2)
  else:raise RuntimeError('Timeout: '+trace.read_text())
 finally:
  if p.poll() is None:p.terminate()
  p.wait(timeout=5)
if args.hero_growth:
 env['CS_HERO_GROWTH_COLD_REVIEW']='1'
 with (out/'cold-run.log').open('w') as log:
  p=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+40
   while time.monotonic()<deadline:
    text=trace.read_text(encoding='utf8',errors='replace')
    if 'FAIL' in text:raise RuntimeError(text)
    if 'DONE hero growth cold restart' in text:
     proof=json.loads((out/'proof.json').read_text(encoding='utf8'));proof.update(cold_restart_after_suspend=True,trace=text)
     (out/'proof.json').write_text(json.dumps(proof,ensure_ascii=False,indent=2),encoding='utf8');print('PASS separate process cold restart after NetSuspend');break
    if p.poll() is not None:raise RuntimeError(f'Cold process exited {p.returncode}')
    time.sleep(.2)
   else:raise RuntimeError('Cold restart timeout')
  finally:
   if p.poll() is None:p.terminate()
   p.wait(timeout=5)
