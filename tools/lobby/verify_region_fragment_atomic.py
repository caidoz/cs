"""Actual third regional reward checkpoint: kill/suspend, cold load and reveal."""
from pathlib import Path
import argparse,datetime,json,os,shutil,struct,subprocess,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
p=argparse.ArgumentParser();p.add_argument('--prepared',type=Path);a=p.parse_args()
source=out/'region-third-boss-source';deadline=datetime.datetime(2026,12,6,23,10,tzinfo=datetime.timezone.utc).timestamp()
while not (source/'snapshot.json').exists():
 if time.time()>deadline:raise TimeoutError('Actual second clear snapshot unavailable')
 time.sleep(5)
prepared=a.prepared.resolve() if a.prepared else root/'output/rail-story/auto5h-region-third-boss'/('account-session-'+str(time.time_ns()))
if not a.prepared:assert not prepared.exists();shutil.copytree(source,prepared)
env=os.environ.copy();env['PYTHONIOENCODING']='utf-8';results=[]
def run(name,args):
 with (out/('region-atomic-'+name+'.log')).open('w',encoding='utf-8') as log:r=subprocess.run([sys.executable,*args],cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT)
 assert r.returncode==0,name
if not a.prepared:run('prepare',['tools/lobby/verify_rail_story.py','--exe','cs.qa5h.boundary.exe','--resume-account',str(prepared),'--normal','--encounters','15','--checkpoint-combat','--checkpoint-wave','14','--label','auto5h-region-third-prepare','--timeout','1500'])
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def region_receipt(account):
 _,ts=parse(account/'serverdb.dat')
 for name,cols,rows in ts:
  if name=='player_flag':
   f={(int(d['flag_kind']),int(d['flag_idx'])):int(d['value']) for row in rows for d in [dict(zip(cols,row.split('\t')))]}
   return struct.unpack('<i',bytes(f[20,i] for i in range(12,16)))[0]
before=region_receipt(prepared);assert before%4==2
for height,suspend in ((850,False),(1408,True)):
 label='auto5h-region-third-final-'+('suspend' if suspend else 'crash')
 args=['tools/lobby/verify_battle_reward_crash.py','--exe','cs.qa5h.boundary.exe','--account',str(prepared),'--height',str(height),'--label',label,'--boundary','card','--completed-region']
 if suspend:args+=['--suspend-hook']
 run(str(height),args)
 summary=json.loads((root/f'output/rail-story/{label}-{height}/summary.json').read_text());after=region_receipt(Path(summary['account']))
 assert after==before+1,(before,after)
 results.append(dict(height=height,production_suspend=suspend,receipt_before=before,receipt_after_cold_reveal=after,summary=summary))
(out/'region-fragment-atomic-summary.json').write_text(json.dumps(dict(passed=True,actual_third_clear=True,chest_presentation_resume=False,results=results),indent=2));print('PASS actual third-region receipt and granted assets survive kill/suspend; completed regional chest presentation does not resume',flush=True)
