"""Final source-matched checks; append independent results and preserve failures."""
from pathlib import Path
import json,os,subprocess,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207';env=os.environ.copy();env['PYTHONIOENCODING']='utf-8'
jobs=[('early-native',[sys.executable,'tools/balance/verify_early_progression.py','--exe','cs.exe']),
 ('siege-native',[sys.executable,'tools/merge_roulette/verify_siege_opponent.py','--exe','cs.exe']),
 ('reward-contract',[sys.executable,'tools/ui/check_reward_contract.py']),
 ('aab-digests',[sys.executable,'tools/assets/check_aab.py','proj.android/app/build/outputs/bundle/debug/cs-debug.aab'])]
results=[]
for name,cmd in jobs:
 start=time.monotonic()
 with (out/('final-'+name+'.log')).open('w',encoding='utf8') as log:
  try:r=subprocess.run(cmd,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=900);code=r.returncode
  except subprocess.TimeoutExpired:code='timeout'
 results.append(dict(name=name,exit_code=code,seconds=round(time.monotonic()-start,2)))
 (out/'final-checks.json').write_text(json.dumps(results,indent=2));print(name,code,flush=True)
assert all(r['exit_code']==0 for r in results)
