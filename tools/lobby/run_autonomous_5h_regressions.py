"""Sequential isolated regression queue for the user's five-hour QA request."""
from pathlib import Path
import datetime,json,os,subprocess,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207';out.mkdir(exist_ok=True)
exe='cs.qa5h.fixed.exe';source='output/rail-story/nickname-fixed-850/account-1796569313588734400'
queue=[]
def add(name,script,*args):queue.append((name,[sys.executable,'tools/'+script,*args]))
for height in (850,1408):
 for fault in ('drop-before','delayed-ack','foreign-save','foreign-before'):
  add(f'save-{fault}-{height}','lobby/verify_save_transport.py','--exe',exe,'--height',str(height),'--label','auto5h-save','--fault',fault,'--cold')
 for reward in ('supply','attendance','pass','chest','repair','inventory','room-job','turret-job','expansion-job','production','production-cap','expedition','expedition-cap','expedition-gold-cap','hero-seen','rebase-cap','income-job'):
  add(f'reward-{reward}-{height}','lobby/verify_reward_restart.py','--exe',exe,'--height',str(height),'--source',reward,'--label','auto5h')
 add(f'modes-{height}','lobby/verify_mode_handoff.py','--exe',exe,'--source',source,'--height',str(height))
 add(f'attack-first-{height}','lobby/verify_attack_restart.py','--exe',exe,'--account',source,'--height',str(height),'--boundary','first','--label','auto5h-first')
 add(f'pvp-{height}','lobby/verify_pvp_play.py','--exe',exe,'--source',source,'--height',str(height),'--matches','3','--policy','tactical','--timeout','2400','--inactivity-timeout','180','--label','auto5h')
for script in ('ui/check_reward_contract.py','ui/check_button_contract.py','balance/verify_content_cadence.py'):
 add(Path(script).stem,script)
results=[];deadline=time.monotonic()+15500
for name,cmd in queue:
 if time.monotonic()>deadline:break
 began=time.time();print('START',name,flush=True)
 env=os.environ.copy();env['PYTHONIOENCODING']='utf-8'
 with (out/(name+'.log')).open('w',encoding='utf-8') as log:
  proc=subprocess.Popen(cmd,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT)
  (out/'queue-active.json').write_text(json.dumps(dict(name=name,pid=proc.pid,command=cmd,start=began),indent=2))
  code=proc.wait()
 record=dict(name=name,exit_code=code,seconds=round(time.time()-began,2),log=str(out/(name+'.log')),command=cmd)
 results.append(record);(out/'queue-results.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
 print('END',name,code,record['seconds'],flush=True)
(out/'queue-completed.json').write_text(json.dumps(dict(completed=len(results),total=len(queue),passed=sum(x['exit_code']==0 for x in results),finished_utc=datetime.datetime.now(datetime.timezone.utc).isoformat()),indent=2))
