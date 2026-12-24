"""Matched real native calls, including noncaptain Diana/Maxx; isolated accounts."""
from pathlib import Path
import argparse,csv,hashlib,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--before',action='store_true');a=p.parse_args()
dest=(ROOT/a.output).resolve();assert dest.is_relative_to(ROOT/'output');dest.mkdir(parents=True,exist_ok=True)
children=[]
try:
 for hero in range(3):
  folder=dest/f'hero-{hero}';folder.mkdir();(folder/'account').mkdir()
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
  env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='1408',CS_MERGE_REVIEW_PATH=folder.as_posix()+'/',CS_CREW_SKILL_MATRIX='1',CS_CREW_SKILL_MATRIX_HERO=str(hero),CS_HERO_SKILL_STRENGTH_AUDIT='1',CS_HERO_SKILL_LOADOUT_AUDIT='1',CS_HERO_SKILL_CAPTAIN_AUDIT='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(folder/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
  log=(folder/'stdout.log').open('w');proc=subprocess.Popen([str((ROOT/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log);children.append((folder,proc,log))
 deadline=time.monotonic()+900
 while True:
  done=0
  for folder,proc,_ in children:
   trace=(folder/'checks.log').read_text(encoding='utf-8') if (folder/'checks.log').exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace[-4000:])
   if 'DONE hero skill strength audit' in trace:done+=1
   elif proc.poll() is not None:raise RuntimeError(f'Unexpected exit {folder}')
  if done==3:break
  if time.monotonic()>deadline:raise TimeoutError('native strength audit')
  time.sleep(.4)
 rows=[]
 for folder,_,_ in children:rows.extend({k:int(v) for k,v in r.items()} for r in csv.DictReader((folder/'strength.tsv').open(),delimiter='\t'))
 assert len(rows)==19
 assert all(r['contacts']>0 and r['damage']==r['single_quote']>0 and r['four_target_quote']>=r['single_quote'] for r in rows)
 if not a.before:
  policy={int(r['skill']):int(r['total_pct']) for r in csv.DictReader((ROOT/'content/hero-skill-strength.tsv').open(encoding='utf-8'),delimiter='\t')}
  traits={int(r['crew']):r['trait'] for r in csv.DictReader((line for line in (ROOT/'content/merge_tree.tsv').read_text(encoding='utf-8-sig').splitlines() if not line.startswith('#')),delimiter='\t')}
  for r in rows:
   # Attack 100, no facilities, fixed snail's 1% armor. Independent from runtime quote.
   pierce=r['skill'] in (23,49) or traits[r['crew']]=='표식'
   expected=policy[r['skill']] if pierce else policy[r['skill']]*99//100
   assert r['damage']==expected,(r,expected)
   assert r['damage']>99,(r,'skill weaker than matched basic')
 result=dict(height=1408,aspect='1:2.2',exe_sha256=hashlib.sha256((ROOT/a.exe).read_bytes()).hexdigest(),before=a.before,rows=rows)
 (dest/'results.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(f'PASS 19 actual loadout calls, captain and party heroes; before={a.before}',flush=True)
finally:
 for _,proc,log in children:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=10)
  except subprocess.TimeoutExpired:
   proc.kill();proc.wait(timeout=10)
  log.close()
