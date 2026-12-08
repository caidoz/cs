"""Compare real encounters from identical earned accounts, with verified combat seeds.

Only roulette/model Run RNG is fixed; loot/cosmetic RNG remains live.
No money, equipment, hero, timer or grid grant is injected.
Shared-host seconds are observations, not player completion times or retention data.
"""
from pathlib import Path
import argparse,hashlib,json,os,re,shutil,subprocess,sys,time
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',required=True);p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,default=850);p.add_argument('--seeds',type=int,nargs='+',default=[101,271,1009]);p.add_argument('--policies',nargs='+',choices=('budget','growth','attack-only'),default=['budget','growth','attack-only']);p.add_argument('--timeout',type=int,default=900);p.add_argument('--encounters',type=int,default=1);a=p.parse_args()
assert 1<=a.encounters<=15 and all(0<=seed<=0xffffffff for seed in a.seeds)
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
tag=str(time.time_ns());out=root/'output/qa10h-20261208'/f'native-policy-{tag}';out.mkdir();results=[]
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env['PYTHONIOENCODING']='utf-8'
for seed in a.seeds:
 for policy in a.policies:
  # The native Debug hook deliberately accepts only this exact fixture root.
  account=root/'output/rail-story'/f'cannon-comparison-{tag}-{seed}-{policy}';shutil.copytree(source,account)
  label=f'qa10h-policy-{tag}-{seed}-{policy}';trace=root/'output/rail-story'/f'{label}-{a.height}'/'phases.log'
  assert not trace.exists(),f'Use distinct seeds or archive the earlier labeled experiment: {trace}'
  args=[sys.executable,'tools/lobby/verify_rail_story.py','--exe',a.exe,'--height',str(a.height),'--label',label,'--pointer-boot','--qa-consent','--resume-account',str(account),'--normal','--encounters',str(a.encounters),'--play-policy',policy,'--combat-seed',str(seed),'--difficulty-audit','--timeout',str(a.timeout)]
  began=time.monotonic()
  with (out/f'{seed}-{policy}.log').open('w',encoding='utf-8') as log:
   run=subprocess.run(args,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=a.timeout+90)
  text=trace.read_text(encoding='utf-8') if trace.exists() else ''
  victory=re.search(r'OBS normal victory wave=(\d+) spins=(\d+) merges=(\d+) attacks=(\d+) cannon=(\d+) seconds=([\d.]+) cards=(\d+) hp=(\d+)/(\d+)',text)
  row=dict(seed=seed,policy=policy,height=a.height,exit_code=run.returncode,observed_wall_seconds=round(time.monotonic()-began,2),trace=str(trace.relative_to(root)),victory=bool(victory),defeat='PASS defeat returns to lobby' in text,failures=[s for s in text.splitlines() if s.startswith('FAIL')])
  row['fixed_rng_verified']=f'OBS QA applied combat RNG seed={seed|1}\n' in text
  row['encounter_victories']=text.count('PASS first normal encounter completes through real actions and reward confirmation')
  row['completed_region']='PASS sortie completes and returns to lobby after reward' in text
  row['requested_encounters']=a.encounters
  if victory:row['battle']=dict(zip(['wave','spins','merges','attacks','cannons','seconds','cards','hp','max_hp'],victory.groups()))
  results.append(row);print(json.dumps(row),flush=True)
  (out/'summary.json').write_text(json.dumps(dict(source=str(source.relative_to(root)),source_sha256=digest,ownership_grants=False,fixed_combat_rng=all(r['fixed_rng_verified']for r in results),scope=__doc__,results=results),indent=2)+'\n',encoding='utf-8')
  assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen original changed'
  assert run.returncode==0 and not row['failures'] and row['fixed_rng_verified'],row
print(out/'summary.json',flush=True)
