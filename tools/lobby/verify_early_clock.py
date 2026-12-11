"""Real-time native clock lifecycle/soak on an earned new-account fork."""
from pathlib import Path
import argparse,hashlib,json,os,shutil,subprocess,time
from native_process_metrics import sample
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--source',type=Path,required=True)
p.add_argument('--exe',default='cs.qa5h.clock.exe')
p.add_argument('--idle',action='store_true')
p.add_argument('--cold-probe',action='store_true',help='Stop after observing the genuine saved initial time on a new native boot')
p.add_argument('--height',type=int,default=850)
p.add_argument('--timeout',type=int,default=15500)
p.add_argument('--output',type=Path,default=Path('output/qa-autonomous-5h-20261207'))
a=p.parse_args();root=Path(__file__).resolve().parents[2];source=a.source.resolve()
import sys,re
sys.path.insert(0,str(root/'server/tools'))
from split_dump import parse
_,tables=parse(source/'serverdb.dat');clock_bytes={}
for table,columns,rows in tables:
 if table=='player_flag':
  for row in rows:
   d=dict(zip(columns,row.split('\t')))
   if int(d['flag_kind'])==20:clock_bytes[int(d['flag_idx'])]=int(d['value'])
assert set(clock_bytes)==set(range(20)),'Source lacks a complete naturally earned kind-20 clock'
saved_seconds=int.from_bytes(bytes(clock_bytes[i] for i in range(4,8)),'little')
assert source.is_relative_to(root/'output') and (source/'serverdb.dat').is_file()
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
base=(root/a.output).resolve();assert base.is_relative_to(root/'output')
out=base/('clock-idle' if a.idle else 'clock-four-hours')/str(time.time_ns())
account=out/'account';shutil.copytree(source,account)
(out/'source.json').write_text(json.dumps(dict(path=str(source),sha256=digest),indent=2))
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
 CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),
 CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1',CS_QA_RESUME='1',CS_QA_EARLY_CLOCK='1')
if a.idle:env['CS_QA_EARLY_CLOCK_IDLE']='1'
if a.cold_probe:env['CS_QA_EARLY_CLOCK_COLD_PROBE']='1'
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
print(out,flush=True);started=time.monotonic();last_metric=started;last_line=''
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
 try:
  while time.monotonic()-started<a.timeout:
   trace=(out/'phases.log').read_text(errors='replace') if (out/'phases.log').exists() else ''
   native=(out/'native.log').read_text(errors='replace')
   assert 'FAIL ' not in trace and 'Assert failed:' not in native,trace+'\n'+native[-1500:]
   if trace:
    line=trace.splitlines()[-1]
    if line!=last_line and ('early clock' in line or 'inactive clock' in line):print(line,flush=True);last_line=line
   if time.monotonic()-last_metric>=60:
    with (out/'metrics.jsonl').open('a') as f:f.write(json.dumps(sample(proc.pid))+'\n')
    last_metric=time.monotonic()
   cold=re.search(r'OBS early clock begin .*?seconds=(\d+).*?cost=(\d+)',trace) if a.cold_probe else None
   if cold:
    assert saved_seconds<=int(cold[1])<=saved_seconds+2,(saved_seconds,cold[1])
    assert int(cold[2])==(5 if saved_seconds>=14400 else 0)
    (out/'cold-summary.json').write_text(json.dumps(dict(passed=True,saved_seconds=saved_seconds,loaded_seconds=int(cold[1]),entry_quote=int(cold[2]),source=str(source),source_sha256=digest),indent=2))
    print('PASS cold boot retains saved clock without offline catch-up',flush=True);break
   if 'DONE early clock QA' in trace:
    time.sleep(3)
    assert (account/'serverdb.dat').is_file()
    assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
    (out/'summary.json').write_text(json.dumps(dict(pass_=True,idle=a.idle,elapsed=time.monotonic()-started,source_sha256=digest,account=str(account),trace=str(out/'phases.log')),indent=2))
    print('PASS actual foreground clock and production suspend checkpoint',flush=True);break
   assert proc.poll() is None,'Native process exited '+str(proc.returncode)
   time.sleep(.5)
  else:raise TimeoutError(trace)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
