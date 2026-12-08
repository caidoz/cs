"""Real Core pause/cancel and deliberate normal defeat, with bounded idle memory."""
import argparse,hashlib,json,os,re,shutil,subprocess,sys,time
from pathlib import Path
from native_process_metrics import sample

p=argparse.ArgumentParser();p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,default=850);p.add_argument('--seconds',type=int,default=120);p.add_argument('--exe',default='cs.exe');a=p.parse_args()
assert 60<=a.seconds<=600
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
label='continuation-frozen-'+str(time.time_ns());out=root/'output/qa-continuation-20261207'/label;out.mkdir(parents=True)
account=out/'account';shutil.copytree(source,account);native=root/f'output/rail-story/{label}-{a.height}'
env={k:v for k,v in os.environ.items() if k not in ('CS_QA_CDB','CS_QA_ALLOC_TRACE_PATH')}
env.update(PYTHONIOENCODING='utf-8',CS_QA_NORMAL_PAUSE_SECONDS=str(a.seconds),CS_QA_NORMAL_DEFEAT_SECONDS=str(a.seconds))
metrics=[];pid=None;next_sample=0
try:
 with (out/'driver.log').open('w',encoding='utf-8') as log:
  driver=subprocess.Popen([sys.executable,str(root/'tools/lobby/verify_rail_story.py'),'--exe',a.exe,'--resume-account',str(account),'--normal','--lose','--height',str(a.height),'--label',label,'--timeout',str(a.seconds*2+300)],cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT)
  try:
   while driver.poll() is None:
    if pid is None:
     query=f"Get-CimInstance Win32_Process -Filter 'ParentProcessId={driver.pid}' | Select-Object ProcessId,Name | ConvertTo-Json -Compress"
     children=json.loads(subprocess.check_output(['powershell','-NoProfile','-Command',query],text=True) or '[]')
     if isinstance(children,dict):children=[children]
     pid=next((row['ProcessId'] for row in children if row['Name']==a.exe),None)
    if pid and time.monotonic()>=next_sample:
     text=(native/'phases.log').read_text(encoding='utf-8') if (native/'phases.log').exists() else ''
     observations=list(re.finditer(r'OBS normal frozen kind=(pause|defeat) seconds=(\d+)',text))
     try:row=sample(pid)
     except OSError:
      if driver.poll() is not None:break
      raise
     row['kind']=None
     if observations:
      match=observations[-1];kind=match[1];elapsed=int(match[2]);end=text.rfind('PASS normal '+kind+' hold')
      if end<match.start() and 10<=elapsed<a.seconds:row.update(kind=kind,held_seconds=elapsed)
     metrics.append(row)
     with (out/'memory.jsonl').open('a') as stream:stream.write(json.dumps(row)+'\n')
     next_sample=time.monotonic()+10
    time.sleep(.5)
   assert driver.wait(timeout=15)==0,out/'driver.log'
  finally:
   if driver.poll() is None:driver.terminate();driver.wait(timeout=20)
 text=(native/'phases.log').read_text(encoding='utf-8')
 for expected in ['PASS normal pause hold preserves combat and owned assets','PASS actual pause cancel resumes the same normal battle','PASS normal defeat hold preserves combat and owned assets','PASS defeat returns to lobby through actual button']:assert expected in text,expected
 reports=[]
 for kind in ('pause','defeat'):
  rows=[r for r in metrics if r['kind']==kind];assert len(rows)>=3,(kind,rows)
  growth=max(r['private_bytes'] for r in rows)-min(r['private_bytes'] for r in rows)
  reports.append(dict(kind=kind,samples=len(rows),private_range_bytes=growth,limit_bytes=64*1024*1024));assert growth<=64*1024*1024,reports
 (out/'summary.json').write_text(json.dumps(dict(passed=True,height=a.height,seconds_per_scene=a.seconds,source=str(source),source_sha256=digest,reports=reports,scope='Actual Core pause/cancel and deliberately discarded transient battle cards to lose; no HP/stat/currency/ownership grants or timer acceleration. Natural wallet recovery is excluded from ownership equality.'),indent=2))
 print('PASS normal pause/cancel and defeat idle memory',a.height,out,flush=True)
finally:assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen source changed'
