"""Source-matched native practice soak and read-only second-chance capture."""
from pathlib import Path
import argparse,datetime,hashlib,json,os,subprocess,sys,time
from qa_active_clock import MODE as WATCHDOG_CLOCK,now as active_time,wait_active
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa5h.asan-final.exe');p.add_argument('--prefix',default='asan-final');p.add_argument('--matches',type=int,default=20);p.add_argument('--timeout',type=int,default=6000)
p.add_argument('--source',type=Path,default=Path('output/rail-story/nickname-fixed-850/account-1796569313588734400'))
p.add_argument('--output',type=Path,default=Path('output/qa-autonomous-5h-20261207'))
p.add_argument('--height',type=int,choices=(850,1408),default=1408)
p.add_argument('--forecast-audit',action='store_true',help='Compare each accepted attack with the exact public-board forecast')
p.add_argument('--result-hold-seconds',type=int,default=0,choices=range(0,601),help='Keep settled results visible and measure their private-memory growth')
p.add_argument('--watcher-name',help='Exact named watcher within the selected output directory')
p.add_argument('--regular-debug',action='store_true',help='Explicit uninstrumented Debug comparison; reject an ASAN-linked executable')
p.add_argument('--expected-castle',type=int,choices=range(19),help='Fail immediately if the actual native profile stage differs from the fixture label')
a=p.parse_args();assert a.prefix.replace('-','').isalnum()
assert not a.watcher_name or (Path(a.watcher_name).name==a.watcher_name and a.watcher_name.startswith('qa-exception-watch') and a.watcher_name.endswith('.exe'))
root=Path(__file__).resolve().parents[2];out=(root/a.output).resolve();source=(root/a.source).resolve()
assert out.is_relative_to(root/'output') and source.is_relative_to(root/'output') and (source/'serverdb.dat').is_file()
out.mkdir(exist_ok=True);exe=root/'proj.win32/Debug.win32'/a.exe;prefix=a.prefix
end=active_time()+900
while not exe.exists() or exe.stat().st_size<1000000 or time.time()-exe.stat().st_mtime<5:
 if active_time()>end:raise TimeoutError('ASAN final build')
 time.sleep(2)
env=os.environ.copy();env['PYTHONIOENCODING']='utf-8'
if a.result_hold_seconds:env['CS_QA_PVP_RESULT_HOLD_SECONDS']=str(a.result_hold_seconds)
asan_import=b'clang_rt.asan' in exe.read_bytes().lower()
assert asan_import!=a.regular_debug,'Declared instrumentation differs from the executable runtime import'
if a.regular_debug:env.pop('ASAN_OPTIONS',None)
else:env['ASAN_OPTIONS']='abort_on_error=1:detect_leaks=0:quarantine_size_mb=8:thread_local_quarantine_size_kb=64:malloc_context_size=8'
env['PATH']=r'C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.44.35207\bin\Hostx64\x86'+';'+env['PATH']
state=dict(start_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),exe_sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),source=str(source.relative_to(root)),source_sha256=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest(),height=a.height,target_matches=a.matches,game_source_asan=not a.regular_debug,asan_runtime_import=asan_import,shared_cocos_instrumented=False,leak_detection=False,exact_action_forecast_audit=a.forecast_audit)
if a.expected_castle is not None:state['expected_castle_stage']=a.expected_castle
state['watchdog_clock']=WATCHDOG_CLOCK
active_began=active_time()
with (out/(prefix+'-driver.log')).open('w',encoding='utf8') as log:
 command=[sys.executable,'tools/lobby/verify_pvp_play.py','--exe',exe.name,'--source',str(source),'--height',str(a.height),'--matches',str(a.matches),'--timeout',str(a.timeout),'--inactivity-timeout','180','--policy','tactical','--label','auto5h-'+prefix]
 if a.forecast_audit:command+=['--forecast-audit']
 if a.expected_castle is not None:command+=['--expected-castle',str(a.expected_castle)]
 driver=subprocess.Popen(command,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT)
 watcher=None;state['driver_pid']=driver.pid
 try:
  for attempt in range(40):
   query=f"Get-CimInstance Win32_Process -Filter \"Name='{exe.name}'\" | Select-Object ProcessId,ParentProcessId,Name | ConvertTo-Json -Compress"
   rows=json.loads(subprocess.check_output(['powershell','-NoProfile','-Command',query],text=True,timeout=20) or '[]')
   if isinstance(rows,dict):rows=[rows]
   native=next((row['ProcessId'] for row in rows if row['Name']==exe.name and row['ParentProcessId']==driver.pid),None)
   if native:
    folder=out/(prefix+'-exceptions');folder.mkdir(exist_ok=True)
    watch=out/(a.watcher_name or ('qa-exception-watch-fallen.exe' if prefix=='asan-fallen' else 'qa-exception-watch.exe'))
    with (out/(prefix+'-exception-watch.log')).open('w') as stream:watcher=subprocess.Popen([str(watch),str(native),str(folder)],cwd=root,stdout=stream,stderr=subprocess.STDOUT)
    state.update(native_pid=native,watcher_pid=watcher.pid)
    attached=False
    for _ in range(100):
     watch_text=(out/(prefix+'-exception-watch.log')).read_text(errors='replace')
     if 'ATTACHED pid=' in watch_text:attached=True;break
     if watcher.poll() is not None:break
     time.sleep(.1)
    state['watcher_attached']=attached
    if not attached:raise RuntimeError('Exception watcher did not attach; review its log')
    break
   if driver.poll() is not None:break
   time.sleep(1)
  (out/(prefix+'-state.json')).write_text(json.dumps(state,indent=2))
  state['exit_code']=wait_active(driver,a.timeout+150)
 finally:
  if driver.poll() is None:
   subprocess.run(['taskkill','/PID',str(driver.pid),'/T','/F'],stdout=subprocess.PIPE,stderr=subprocess.PIPE);wait_active(driver,20)
  if watcher:
   try:state['watcher_exit_code']=wait_active(watcher,20)
   except subprocess.TimeoutExpired:watcher.terminate();watcher.wait(timeout=10);state['watcher_forced_stop']=True
  state['active_seconds']=round(active_time()-active_began,2)
  state['end_utc']=datetime.datetime.now(datetime.timezone.utc).isoformat();(out/(prefix+'-state.json')).write_text(json.dumps(state,indent=2))
print('Regular Debug soak completed' if a.regular_debug else 'ASAN final soak completed',state.get('exit_code'),flush=True)
assert state.get('exit_code')==0,'Native soak failed; inspect the driver log'
assert state.get('watcher_attached') and state.get('watcher_exit_code')==0,'Exception capture was incomplete or caught a second-chance exception'
