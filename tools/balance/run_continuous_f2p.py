"""Run one newly reset natural F2P account until an explicit STOP file exists.

Reuses actual native input and receipts, keeps all failure evidence, and resumes
from the same account after failures. No balance, account or timer edits.
"""
from pathlib import Path
import argparse,datetime,hashlib,json,os,subprocess,sys,time
ROOT=Path(__file__).resolve().parents[2]
def write(path,value):
 temp=path.with_suffix('.tmp');temp.write_text(json.dumps(value,ensure_ascii=False,indent=2),encoding='utf-8');os.replace(temp,path)
def now():return datetime.datetime.now(datetime.timezone.utc).isoformat()
def current(manifest,check_sources=True):
 try:
  b=json.loads(manifest.read_text());return b['passed'] and b.get('render_fps')==60 and b.get('native_updates_per_frame')==1 and not b.get('paid_survival') and hashlib.sha256((ROOT/b['exe']).read_bytes()).hexdigest()==b['exe_sha256'] and all(hashlib.sha256((ROOT/n).read_bytes()).hexdigest()==h for n,h in b.get('runtime_dependencies',{}).items()) and (not check_sources or all(hashlib.sha256((ROOT/n).read_bytes()).hexdigest()==h for n,h in {**b['sources'],**b.get('qa_sources',{})}.items()))
 except (OSError,KeyError,ValueError):return False
p=argparse.ArgumentParser();p.add_argument('--output',type=Path,required=True);p.add_argument('--build-manifest',type=Path,required=True);p.add_argument('--height',type=int,default=1408);p.add_argument('--realtime',action='store_true');p.add_argument('--adventure-only',action='store_true');p.add_argument('--verified-only',action='store_true',help='Keep the reviewed executable; never build working changes automatically');a=p.parse_args()
out=a.output.resolve();assert out.is_relative_to(ROOT/'output/rail-story') and out.name.startswith('f2p-native-reset-')
out.mkdir(parents=True,exist_ok=True);stop=out/'STOP';manifest=a.build_manifest.resolve();status=out/'supervisor.json';control=ROOT/'output/balance/continuous-f2p-current.json';control.parent.mkdir(parents=True,exist_ok=True)
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
previous=json.loads(status.read_text(encoding='utf-8')) if status.exists() else {}
meta=dict(supervisor_pid=os.getpid(),output=str(out),account=str(out/'account'),stop_file=str(stop),started_utc=previous.get('started_utc',now()),reset_once=True,cash=False,ads=False,funding=False,continuous=True)
if a.realtime:meta['wall_start_unix']=previous.get('wall_start_unix',time.time());meta['realtime']=True
if a.adventure_only:meta['adventure_only']=True
# Tool-maintenance restarts retain the same account, ordinal and failure logs.
attempt=max([int(path.stem.split('-')[-1]) for path in out.glob('runner-[0-9]*.log')]+[0]);failures=previous.get('failure_count',0)
write(control,meta)
while not stop.exists():
 if not current(manifest,not a.verified_only):
  if a.verified_only:
   write(status,{**meta,'status':'blocked_verified_executable_mismatch','build_manifest':str(manifest),'updated_utc':now()})
   for _ in range(30):
    if stop.exists():break
    time.sleep(1)
   continue
  build=out/'qa-build';env=os.environ.copy();env.update(F2P_QA_TARGET='cs.f2p-continuous-'+out.name.removeprefix('f2p-native-reset-'),F2P_QA_BUILD_DIR=str(build.relative_to(ROOT)))
  write(status,{**meta,'status':'rebuilding_changed_sources','updated_utc':now()})
  with (out/'rebuild.log').open('a',encoding='utf-8') as log:r=subprocess.run([sys.executable,'tools/balance/build_f2p_native.py'],cwd=ROOT,env=env,stdout=log,stderr=subprocess.STDOUT,startupinfo=si)
  manifest=build/'build.json'
  if r.returncode or not current(manifest):
   write(status,{**meta,'status':'waiting_to_retry_failed_build','updated_utc':now(),'build_log':str(out/'rebuild.log')})
   for _ in range(30):
    if stop.exists():break
    time.sleep(1)
   continue
 if stop.exists():break
 attempt+=1;resume=(out/'state.json').exists()
 # A fresh account is created exactly once; subsequent invocations always resume.
 if not resume and (out/'account').exists() and any(p.name!='terms.txt' for p in (out/'account').iterdir()):
  write(status,{**meta,'status':'blocked_before_initial_state','reason':'Account exists without state; retained for review, never reset automatically','updated_utc':now()})
  for _ in range(30):
   if stop.exists():break
   time.sleep(1)
  continue
 command=[sys.executable,'tools/balance/run_f2p_native_campaign.py','--fresh','--continuous','--output',str(out),'--height',str(a.height),'--minutes','30','--visits','2','--phase-timeout','1200','--stop-file',str(stop),'--build-manifest',str(manifest)]
 if resume:command.append('--resume')
 if a.verified_only and resume:command.append('--frozen-build')
 if a.realtime:command+=['--wall-start-unix',str(meta['wall_start_unix']),'--visible']
 if a.adventure_only:command.append('--adventure-only')
 logpath=out/f'runner-{attempt:04d}.log'
 with logpath.open('w',encoding='utf-8') as log:
  process=subprocess.Popen(command,cwd=ROOT,stdout=log,stderr=subprocess.STDOUT,startupinfo=si)
  write(status,{**meta,'status':'running','runner_pid':process.pid,'attempt':attempt,'resume':resume,'build_manifest':str(manifest),'runner_log':str(logpath),'updated_utc':now()})
  result=process.wait()
 if stop.exists():break
 failures+=int(result!=0)
 event=dict(utc=now(),attempt=attempt,exit_code=result,failures=failures,log=str(logpath),action='retain account and all phase evidence; resume without grants')
 with (out/'restarts.jsonl').open('a',encoding='utf-8') as f:f.write(json.dumps(event)+'\n')
 write(status,{**meta,'status':'retrying_after_native_or_harness_exit','last_exit':result,'failure_count':failures,'updated_utc':now(),'runner_log':str(logpath)})
 for _ in range(min(300,30*max(1,failures))):
  if stop.exists():break
  time.sleep(1)
write(status,{**meta,'status':'stopped_by_user','updated_utc':now(),'attempts':attempt,'failure_count':failures})
