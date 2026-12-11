"""Independent visual/mechanical regressions using frozen, isolated QA inputs."""
from pathlib import Path
import datetime,json,os,subprocess,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa8h-20261209'
state=json.loads((out/'state.json').read_text());deadline=datetime.datetime.fromisoformat(state['end_utc']).timestamp()
exe='cs.qa8h.attention-final.frozen.exe';source=state['party_fixture_source']
assert (root/'proj.win32/Debug.win32'/exe).exists()
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))};env['PYTHONIOENCODING']='utf-8'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
queue=[]
def add(name,script,*args,timeout=600):queue.append((name,[sys.executable,'tools/'+script,*map(str,args)],timeout))
add('all-cannon-scenes','raid/verify_all_cannon_scenes.py','--exe',exe,'--height','850','1408','--workers','1','--label','qa8h',timeout=1500)
add('solid-wheel-contact','lobby/verify_wheel_contact.py','--exe',exe,'--height','850','1408',timeout=600)
for h in (850,1408):
 for mode in ('auto','spacing'):add(f'raid-{mode}-{h}','lobby/verify_rail_story.py','--exe',exe,'--height',h,'--resume-account',source,'--raid-party','--raid-'+mode,'--label',f'qa8h-raid-{mode}-{h}','--timeout','480',timeout=510)
add('practice-mid-party','lobby/verify_pvp_play.py','--exe',exe,'--source',source,'--height','1069','--matches','2','--policy','tactical','--forecast-audit','--timeout','1800','--inactivity-timeout','180','--label','qa8h-mid-party',timeout=1850)
add('async-registered-native','balance/verify_async_siege.py','--exe',exe,'--height','850','--skip-fight',timeout=1000)
for script in ['merge_roulette/test_model.cmd','merge_roulette/test_combat.cmd','merge_roulette/test_async_geometry.cmd','merge_roulette/test_portrait_layout.cmd','merge_roulette/test_transition.cmd','balance/test_growth_journey.cmd','balance/test_hero_fragment_pacing.cmd','raid/test_boss_entrance.cmd','ui/test_buttons.cmd']:
 queue.append((Path(script).stem,['cmd','/d','/c',str(Path('tools')/script)],240))
results=json.loads((out/'extra-results.json').read_text(encoding='utf8')) if (out/'extra-results.json').exists() else []
for name,cmd,limit in queue:
 if any(row['name']==name and row['exit_code']==0 for row in results):continue
 if deadline-time.time()<120:break
 print('START',name,flush=True);began=time.time();log=out/('extra-'+name+'.log')
 with log.open('w',encoding='utf8') as stream:
  proc=subprocess.Popen(cmd,cwd=root,env=env,startupinfo=startup,stdout=stream,stderr=subprocess.STDOUT)
  (out/'extra-active.json').write_text(json.dumps(dict(name=name,pid=proc.pid,command=cmd),indent=2),encoding='utf8')
  try:proc.wait(timeout=min(limit,max(1,deadline-time.time())))
  except subprocess.TimeoutExpired:
   subprocess.run(['taskkill','/PID',str(proc.pid),'/T','/F'],stdout=subprocess.PIPE,stderr=subprocess.PIPE);proc.wait(timeout=20)
 results.append(dict(name=name,exit_code=proc.returncode,seconds=round(time.time()-began,2),log=str(log),command=cmd,scope='native desktop or compiled model; raid/party views use existing funded fixture, never natural acquisition evidence'))
 (out/'extra-results.json').write_text(json.dumps(results,indent=2),encoding='utf8')
 print('END',name,proc.returncode,flush=True)
 if proc.returncode:break
