"""Explicit giant-target fixtures; actual native hits and exact model HP, not acquisition."""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor,as_completed
import json,os,subprocess,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207';env=os.environ.copy();env['PYTHONIOENCODING']='utf-8'
source='output/rail-story/qa-max-fit-1408/debug-account-marathon-1796411218741644900'
def run(case):
 npc,height=case;start=time.monotonic();label='auto5h-rail-body-'+str(npc)
 with (out/f'rail-body-{npc}-{height}.log').open('w',encoding='utf8') as log:
  r=subprocess.run([sys.executable,'tools/lobby/verify_rail_story.py','--exe','cs.qa5h.contact.exe','--resume-account',source,'--height',str(height),'--normal','--party-probe','--party-target-npc',str(npc),'--label',label,'--timeout','300'],cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=360)
 return dict(npc=npc,height=height,exit_code=r.returncode,seconds=round(time.monotonic()-start,2),authored_bounds_default=True,synthetic_target_hp=True,inherited_funded_source=True,natural_acquisition=False)
results=[]
with ThreadPoolExecutor(max_workers=2) as pool:
 for future in as_completed([pool.submit(run,(npc,height)) for npc in (91,148,35) for height in (850,1408)]):
  row=future.result();results.append(row);(out/'rail-body-contact-results.json').write_text(json.dumps(results,indent=2));print(row,flush=True)
assert all(row['exit_code']==0 for row in results)
