"""Wait for the real four-hour soak, then cold-load and pay actual admission."""
from pathlib import Path
import datetime,hashlib,json,os,re,shutil,struct,subprocess,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
clock=out/'clock-four-hours/1796582489510687700';deadline=datetime.datetime(2026,12,6,23,20,tzinfo=datetime.timezone.utc).timestamp()
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def state(account):
 _,tables=parse(account/'serverdb.dat');flags={};wallet={}
 for name,cols,rows in tables:
  if name=='player':wallet=dict(zip(cols,rows[0].split('\t')))
  if name=='player_flag':
   for row in rows:
    d=dict(zip(cols,row.split('\t')));flags[int(d['flag_kind']),int(d['flag_idx'])]=int(d['value'])
 return wallet,struct.unpack('<5i',bytes(flags[20,i] for i in range(20)))
(out/'boundary-state.json').write_text(json.dumps(dict(status='waiting-for-real-four-hours',clock=str(clock)),indent=2))
while not (clock/'summary.json').exists():
 if time.time()>deadline:raise TimeoutError('Four-hour native clock did not finish within the authorized QA window')
 time.sleep(10)
time.sleep(2)
source=out/'clock-capped-source';assert not source.exists();shutil.copytree(clock/'account',source)
wallet,before=state(source);assert before[0]==1 and before[1]==14400 and before[2]==0,before
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
env=os.environ.copy();env['PYTHONIOENCODING']='utf-8'
with (out/'boundary-cold.log').open('w',encoding='utf-8') as log:
 subprocess.run([sys.executable,'tools/lobby/verify_early_clock.py','--source',str(source),'--cold-probe','--exe','cs.qa5h.boundary.exe','--timeout','90'],cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,check=True)
paid=root/'output/rail-story/auto5h-paid-boundary/account-session';assert not paid.exists();shutil.copytree(source,paid)
with (out/'boundary-paid.log').open('w',encoding='utf-8') as log:
 subprocess.run([sys.executable,'tools/lobby/verify_rail_story.py','--exe','cs.qa5h.boundary.exe','--resume-account',str(paid),'--normal','--checkpoint-combat','--label','auto5h-paid-boundary','--height','850','--timeout','600'],cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,check=True)
trace=(root/'output/rail-story/auto5h-paid-boundary-850/phases.log').read_text()
entry=int(re.search(r'OBS normal start .*?energy=(\d+)',trace)[1]);after_wallet,after=state(paid)
assert int(wallet['heart'])-entry==5,(wallet['heart'],entry)
assert after[1]==14400 and after[2]==0 and after[4]==5,after
assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
summary=dict(status='passed',source=str(source),source_sha256=digest,cold_exact_cap=True,paid_account=str(paid),heart_before=int(wallet['heart']),heart_after_actual_departure=entry,paid_exactly_once=5,saved_early_state=after,completed_utc=datetime.datetime.now(datetime.timezone.utc).isoformat())
(out/'boundary-state.json').write_text(json.dumps(summary,indent=2));print('PASS real four-hour boundary, cold load and actual paid Core departure',flush=True)
