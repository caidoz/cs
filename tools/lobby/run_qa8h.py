"""Eight-hour isolated regression/real-play ledger. Never edits live accounts."""
from pathlib import Path
import argparse, datetime, hashlib, json, os, shutil, subprocess, sys, time

p=argparse.ArgumentParser();p.add_argument('--state',type=Path,required=True);a=p.parse_args()
root=Path(__file__).resolve().parents[2];state_path=a.state.resolve()
assert state_path.is_relative_to(root/'output')
state=json.loads(state_path.read_text(encoding='utf8'));out=state_path.parent
deadline=datetime.datetime.fromisoformat(state['end_utc']).timestamp()
exe=state['exe'];source=state['fixture_source'];party_source=state.get('party_fixture_source',source);label=state['label']
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env['PYTHONIOENCODING']='utf-8'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
queue=[]
def add(name,script,*args,timeout=600,scope='isolated regression fixture'):
 queue.append(dict(name=name,cmd=[sys.executable,'tools/'+script,*map(str,args)],timeout=timeout,scope=scope))
for h in (850,1408):
 add(f'fresh-opening-{h}','lobby/verify_rail_story.py','--exe',exe,'--height',h,'--label',label+'-fresh','--pointer-boot','--qa-consent','--timeout','300',timeout=330,scope='real fresh starter state; consent fixture only')
add('social-authority-restart','social/verify_social_hub.py','--exe',exe,timeout=900,scope='disposable MariaDB; funded native social accounts')
for h in (850,1408):
 for fault in ('drop-after','drop-before','delayed-ack','foreign-save','foreign-before'):
  add(f'save-{fault}-{h}','lobby/verify_save_transport.py','--exe',exe,'--height',h,'--label',label,'--fault',fault,'--cold',timeout=420,scope='local revision-enforcing HTTP double, not live SQL')
 for reward in ('supply','attendance','pass','chest','repair','inventory','room-job','turret-job','expansion-job','production','production-cap','expedition','expedition-cap','expedition-gold-cap','hero-seen','rebase-cap','income-job'):
  add(f'reward-{reward}-{h}','lobby/verify_reward_restart.py','--exe',exe,'--height',h,'--label',label,'--source',reward,timeout=240,scope='synthetic receipt/capacity fixture; production suspend hook')
 for boundary in ('first','gunner','boomerang','counter','cannon','spin','spin-overlap','spin-last'):
  add(f'attack-{boundary}-{h}','lobby/verify_attack_restart.py','--exe',exe,'--height',h,'--label',label,'--account',party_source if boundary in ('gunner','boomerang') else source,'--boundary',boundary,timeout=1100,scope='frozen acquired-party profile for automatic hero boundaries; real Core turn and production suspend')
 add(f'mode-handoff-{h}','lobby/verify_mode_handoff.py','--exe',exe,'--source',source,'--height',h,timeout=330)
 add(f'practice-{h}','lobby/verify_pvp_play.py','--exe',exe,'--source',source,'--height',h,'--matches','3','--policy','tactical','--forecast-audit','--timeout','1800','--inactivity-timeout','180','--label',label,timeout=1850,scope='AI practice only; frozen owned-profile fork, no online matchmaking claim')
add('journey-native','balance/verify_growth_journey.py','--exe',exe,timeout=1500,scope='explicit day/crew fixtures, not natural unlock evidence')
add('boss-entrance','raid/verify_boss_entrance.py','--exe',exe,'--height','1408','850','--npc','51','102','357',timeout=600,scope='large-HP visual fixture, desktop viewports only')
for script in ('ui/check_reward_contract.py','ui/check_button_contract.py','assets/runtime_assets.py'):
 add(Path(script).stem,script,*(['check'] if 'runtime_assets' in script else []),timeout=180)
results=json.loads((out/'results.json').read_text()) if (out/'results.json').exists() else []
finished={r['name'] for r in results if r['exit_code']==0}
def publish(**changes):
 current=json.loads(state_path.read_text(encoding='utf8'));current.update(changes)
 temp=state_path.with_suffix('.tmp');temp.write_text(json.dumps(current,ensure_ascii=False,indent=2),encoding='utf8');os.replace(temp,state_path)
def execute(item):
 if time.time()>=deadline:return False
 name=item['name'];began=time.time();log=out/(name+'.log')
 print('START',name,flush=True)
 with log.open('w',encoding='utf8') as stream:
  proc=subprocess.Popen(item['cmd'],cwd=root,env=env,startupinfo=startup,stdout=stream,stderr=subprocess.STDOUT)
  publish(active=dict(name=name,pid=proc.pid,command=item['cmd'],started_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),scope=item['scope']))
  timeout=min(item['timeout'],max(1,deadline-time.time()))
  timed_out=False
  while proc.poll() is None:
   if time.time()-began>timeout:
    timed_out=True;subprocess.run(['taskkill','/PID',str(proc.pid),'/T','/F'],stdout=subprocess.PIPE,stderr=subprocess.PIPE);break
   publish(heartbeat_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),remaining_seconds=max(0,int(deadline-time.time())))
   time.sleep(5)
  proc.wait(timeout=30)
 record=dict(name=name,exit_code=proc.returncode,timed_out=timed_out,seconds=round(time.time()-began,2),scope=item['scope'],log=str(log),command=item['cmd'])
 results.append(record);(out/'results.json').write_text(json.dumps(results,ensure_ascii=False,indent=2),encoding='utf8')
 publish(active=None,completed=len(results),passed=sum(r['exit_code']==0 for r in results),failed=sum(r['exit_code']!=0 for r in results))
 print('END',name,proc.returncode,record['seconds'],flush=True)
 return proc.returncode==0
for item in queue:
 if item['name'] not in finished:
  if deadline-time.time()<60:break
  execute(item)
# Different real RNG matches provide a sustained native memory/forecast soak.
# Stop a failing family until the supervising agent fixes and requeues it.
cycle=0;failed_families=set()
while deadline-time.time()>120:
 cycle+=1;h=850 if cycle%2 else 1408
 if 'practice' not in failed_families:
  item=dict(name=f'soak-{cycle:03d}-practice-{h}',cmd=[sys.executable,'tools/lobby/verify_pvp_play.py','--exe',exe,'--source',source,'--height',str(h),'--matches','3','--policy','tactical','--forecast-audit','--timeout','1800','--inactivity-timeout','180','--label',label+f'-soak-{cycle}'],timeout=1850,scope='extended real-RNG native AI-practice/forecast/memory soak')
  if not execute(item):failed_families.add('practice')
 else:
  publish(status='awaiting_review',remaining_seconds=int(deadline-time.time()));time.sleep(20)
publish(status='time_window_elapsed',active=None,finished_utc=datetime.datetime.now(datetime.timezone.utc).isoformat())
print('QA TIME WINDOW ELAPSED',flush=True)
