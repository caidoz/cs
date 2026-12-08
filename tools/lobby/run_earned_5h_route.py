"""Continue actual free-player progress; no wallet/equipment/deadline injection."""
from pathlib import Path
import argparse,datetime,hashlib,json,os,re,shutil,subprocess,sys,time
p=argparse.ArgumentParser();p.add_argument('--resume',action='store_true');p.add_argument('--exe',default='cs.qa5h.fixed.exe');a=p.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
source=out/'difficulty-fixed-source';base=root/'output/rail-story/auto5h-earned-route';account=base/'account-session'
if a.resume:account=Path(json.loads((out/'earned-route-state.json').read_text())['account'])
assert account.resolve().is_relative_to(root/'output/rail-story')
base.mkdir(exist_ok=True)
assert account.exists() if a.resume else not account.exists(),'Explicit resume required for an existing route'
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
if not a.resume:shutil.copytree(source,account)
results=json.loads((out/'earned-route-state.json').read_text())['completed'] if a.resume else []
prefix='resume-'+str(time.time_ns())+'-' if a.resume else ''
deadline=datetime.datetime(2026,12,6,23,10,tzinfo=datetime.timezone.utc).timestamp()
def run(label,*flags):
 global account
 label=prefix+label
 previous_account=account
 began=time.time();cmd=[sys.executable,'tools/lobby/verify_rail_story.py','--exe',a.exe,'--resume-account',str(account),'--height','1408','--timeout','2100','--label','auto5h-earned-'+label,*flags]
 with (out/('earned-'+label+'.log')).open('w',encoding='utf-8') as f:
  env=os.environ.copy();env['PYTHONIOENCODING']='utf-8';r=subprocess.run(cmd,cwd=root,env=env,stdout=f,stderr=subprocess.STDOUT)
 if r.returncode==0 and '--free-claims' in flags:
  text=(out/('earned-'+label+'.log')).read_text(encoding='utf-8')
  account=Path(re.search(r'^FREE CLAIM TEST fork: (.+)$',text,re.M)[1])
  assert account.resolve().is_relative_to(root/'output/rail-story') and (account/'serverdb.dat').is_file()
 record=dict(label=label,exit_code=r.returncode,seconds=round(time.time()-began,2),log=str(out/('earned-'+label+'.log')),account_before=str(previous_account),account_after=str(account))
 results.append(record);(out/'earned-route-state.json').write_text(json.dumps(dict(source=str(source),source_sha256=digest,account=str(account),completed=results),indent=2))
 print(label,r.returncode,record['seconds'],flush=True)
 assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
 return r.returncode==0
if run('initial-loadout','--loadout'):
 for cycle in range(1,35):
  if time.time()>=deadline:break
  if not run(f'{cycle:02d}-growth','--growth','--earned-expansion'):break
  if not run(f'{cycle:02d}-battle','--normal','--difficulty-audit','--region-fragment-audit','--encounters','15','--play-policy','growth'):break
  if not run(f'{cycle:02d}-loadout','--loadout'):break
  if cycle==1 and not run('free-claims','--free-claims'):break
(out/'earned-route-completed.json').write_text(json.dumps(dict(finished_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),phases=len(results),passed=sum(r['exit_code']==0 for r in results)),indent=2))
