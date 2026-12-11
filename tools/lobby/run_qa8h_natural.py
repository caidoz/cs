"""Continue the genuinely fresh QA profile without wallet/gear/timer injection."""
from pathlib import Path
import argparse, datetime, hashlib, json, os, shutil, subprocess, sys, time

p=argparse.ArgumentParser();p.add_argument('--variant',choices=['core','expedition'],default='core');a=p.parse_args()
root=Path(__file__).resolve().parents[2];session=root/'output/qa8h-20261209'
state=json.loads((session/'state.json').read_text());deadline=datetime.datetime.fromisoformat(state['end_utc']).timestamp()
out=session if a.variant=='core' else session/'natural-expedition';out.mkdir(exist_ok=True)
source_base=root/'output/rail-story'/(state['label']+'-fresh-850')
base=root/'output/rail-story'/('natural-session-'+state['label']+('-expedition' if a.variant=='expedition' else ''));account=base/'account'
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))};env['PYTHONIOENCODING']='utf-8'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
while time.time()<deadline:
 records=json.loads((session/'results.json').read_text()) if (session/'results.json').exists() else []
 if any(r['name']=='fresh-opening-850' and r['exit_code']==0 for r in records):break
 if any(r['name']=='fresh-opening-850' and r['exit_code']!=0 for r in records):raise RuntimeError('Fresh onboarding failed; preserve evidence before natural play')
 time.sleep(5)
else:raise TimeoutError('No fresh source before deadline')
source=next(p.parent for p in source_base.glob('account-*/serverdb.dat'))
assert source.is_relative_to(root/'output') and account.is_relative_to(root/'output/rail-story')
base.mkdir(exist_ok=True)
if not account.exists():shutil.copytree(source,account)
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def snapshot():
 raw=account/'serverdb.dat';header,tables=parse(raw);value=dict(sha256=hashlib.sha256(raw.read_bytes()).hexdigest())
 for table,cols,rows in tables:
  if table=='player' and rows:
   row=dict(zip(cols,rows[0].split('\t')));value.update({k:row.get(k) for k in ('gold','coin','heart','lv','castle','revision','battle_index')})
  if table=='inventory':value['inventory_rows']=len(rows)
 return value
previous=json.loads((out/'natural-state.json').read_text(encoding='utf8')) if (out/'natural-state.json').exists() else {}
records=previous.get('records',[]);step=max((r['step'] for r in records),default=0);paused=False
def save(**values):
 value=dict(source=str(source),account=str(account),no_funding_or_timer_changes=True,records=records,paused=paused);value.update(values)
 (out/'natural-state.json').write_text(json.dumps(value,indent=2),encoding='utf8')
def run(name,*flags):
 global step
 step+=1;label=state['label']+('-expedition' if a.variant=='expedition' else '')+f'-natural-{step:03d}-{name}'
 chosen_exe=(out/'natural-exe.txt').read_text(encoding='utf8').strip() if (out/'natural-exe.txt').exists() else state['exe']
 assert Path(chosen_exe).name==chosen_exe and (root/'proj.win32/Debug.win32'/chosen_exe).is_file()
 cmd=[sys.executable,'tools/lobby/verify_rail_story.py','--exe',chosen_exe,'--resume-account',str(account),'--height','1408','--label',label,'--timeout','1500',*flags]
 before=snapshot();began=time.time();log=out/(label+'.log');print('START',name,step,flush=True)
 with log.open('w',encoding='utf8') as stream:
  proc=subprocess.Popen(cmd,cwd=root,env=env,startupinfo=startup,stdout=stream,stderr=subprocess.STDOUT)
  save(active=dict(name=name,pid=proc.pid,log=str(log)),before=before)
  while proc.poll() is None:
   if time.time()>=deadline or time.time()-began>1550:
    subprocess.run(['taskkill','/PID',str(proc.pid),'/T','/F'],stdout=subprocess.PIPE,stderr=subprocess.PIPE);break
   time.sleep(5)
  proc.wait(timeout=30)
 records.append(dict(name=name,step=step,exit_code=proc.returncode,seconds=round(time.time()-began,2),before=before,after=snapshot(),log=str(log)))
 save(active=None);print('END',name,proc.returncode,flush=True)
 return proc.returncode==0
cycle=1 if records else 0
while time.time()<deadline-90:
 cycle+=1
 sequence=[('loadout',['--loadout']),('construction',['--growth','--growth-start-only','--earned-expansion']),('normal',['--normal','--difficulty-audit','--region-fragment-audit','--encounters','15','--play-policy','growth'])]
 if a.variant=='expedition':sequence=[sequence[0],sequence[2],('expedition',['--expedition']),sequence[1]]
 if cycle==1:sequence.insert(0,('free-claims',['--free-claims','--free-claims-in-place']))
 for name,flags in sequence:
  if time.time()>=deadline-90:break
  if not run(name,*flags):
   paused=True;save(active=None,reason='Failed natural phase; supervising agent must review, no synthetic grants applied')
   while time.time()<deadline and not (out/'resume-natural').exists():time.sleep(10)
   if (out/'resume-natural').exists():(out/'resume-natural').unlink();paused=False
   break
save(active=None,finished_utc=datetime.datetime.now(datetime.timezone.utc).isoformat())
