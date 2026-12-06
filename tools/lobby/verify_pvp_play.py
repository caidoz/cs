"""Play unforced native PVP matches on a fork; record wins/losses honestly."""
from pathlib import Path
import argparse,hashlib,json,os,re,shutil,subprocess,time,sys
from PIL import Image
from native_process_metrics import sample as memory_sample
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa6h.play.exe');p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,default=850);p.add_argument('--matches',type=int,default=1);p.add_argument('--timeout',type=int,default=2400);p.add_argument('--label',default='actual');p.add_argument('--inactivity-timeout',type=int,default=0);p.add_argument('--policy',choices=['growth','tactical'],default='growth');p.add_argument('--entry-probe',action='store_true');p.add_argument('--reentry-probe',action='store_true');p.add_argument('--loss-probe',action='store_true');a=p.parse_args();assert not a.loss_probe or a.matches==1
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
out=root/'output/rail-story'/f'pvp-play-{a.label}-{a.height}'/f'run-{time.time_ns()}'
account=out/'debug-pvp-play-account';shutil.copytree(source,account)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env['CS_SOCIAL_REVIEW_URL']='' # This copied practice profile is strictly local.
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_PVP_PLAY='1',CS_QA_PVP_MATCHES=str(a.matches),CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
env['CS_QA_PVP_POLICY']=a.policy
env['CS_QA_NET_POINTER_BOOT']='1'
if a.reentry_probe:env['CS_QA_PVP_REENTRY']='1'
if a.entry_probe:env['CS_QA_PVP_ENTRY_PROBE']='1'
if a.loss_probe:env['CS_QA_PVP_LOSS_PROBE']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w') as log:
 command=[str(root/'proj.win32/Debug.win32'/a.exe)]
 if os.environ.get('CS_QA_CDB'):
  debugger=Path(os.environ['CS_QA_CDB']);assert debugger.is_file()
  script=out/'capture-crash.txt'
  # Publish the exception dump before symbol-heavy analysis can stall or fail.
  capture='.dump /ma '+(out/'native-crash.dmp').as_posix()+'; .exr -1; kv; q'
  script.write_text('sxd -c2 "'+capture+'" av\nsxd -c2 "'+capture+'" eh\ng\n')
  # Do not skip the initial breakpoint: the command file must install both
  # second-chance filters before the application runs, not after its first crash.
  command=[str(debugger),'-G','-o','-y',str(root/'proj.win32/Debug.win32'),'-logo',str(out/'debugger.log'),'-cf',str(script)]+command
 proc=subprocess.Popen(command,cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  end=time.monotonic()+a.timeout;last_text='';last_activity=time.monotonic()
  native_pid=None if os.environ.get('CS_QA_CDB') else proc.pid
  next_memory=time.monotonic()+2
  while time.monotonic()<end:
   trace=out/'phases.log';text=trace.read_text() if trace.exists() else ''
   if text!=last_text:last_text=text;last_activity=time.monotonic()
   if time.monotonic()>=next_memory:
    if native_pid is None:
     query=f"Get-CimInstance Win32_Process -Filter 'ParentProcessId={proc.pid}' | Select-Object ProcessId,Name | ConvertTo-Json -Compress"
     rows=json.loads(subprocess.check_output(['powershell','-NoProfile','-Command',query],text=True,timeout=20) or '[]')
     if isinstance(rows,dict):rows=[rows]
     native_pid=next((row['ProcessId'] for row in rows if row['Name']==a.exe),None)
    if native_pid:
     metrics=memory_sample(native_pid);metrics['completed_matches']=text.count('PASS actual PVP match finishes')
     with (out/'process-metrics.jsonl').open('a',encoding='utf-8') as counters:counters.write(json.dumps(metrics)+'\n')
    next_memory=time.monotonic()+10
   if a.inactivity_timeout and time.monotonic()-last_activity>a.inactivity_timeout:
    note=dict(reason='QA trace inactivity; not automatically a product crash',last_trace=text[-4000:],seconds=a.inactivity_timeout)
    if os.environ.get('CS_QA_CDB') and proc.poll() is None:
     query=f"Get-CimInstance Win32_Process -Filter 'ParentProcessId={proc.pid}' | Select-Object ProcessId,Name | ConvertTo-Json -Compress"
     rows=json.loads(subprocess.check_output(['powershell','-NoProfile','-Command',query],text=True,timeout=20) or '[]')
     if isinstance(rows,dict):rows=[rows]
     for row in rows:
      if row['Name']==a.exe:
       name='inactive-pvp-'+str(time.time_ns());subprocess.run([sys.executable,str(root/'tools/lobby/capture_native_dump.py'),str(row['ProcessId']),'--name',name],check=True,timeout=30);note['dump_name']=name
    (out/'inactivity.json').write_text(json.dumps(note,indent=2))
    raise TimeoutError('QA trace inactive; diagnostic saved at '+str(out))
   if 'FAIL' in text:raise RuntimeError(str(out)+'\n'+text[-12000:])
   if 'DONE rail story review' in text:
    if a.reentry_probe:
     assert text.count('PASS PVP abandon clears battle and preserves owned assets')==2,text
     assert 'PASS PVP opponent attack freezes during quit prompt' in text,text
     assert 'PASS PVP player turn freezes during quit prompt' in text,text
    assert not a.entry_probe or 'PASS PVP HUD down cancel drag leave castle gestures unchanged' in text
    assert 'PASS real PVP play tour' in text and text.count('PASS actual PVP match finishes')==a.matches,text
    matches=[dict(zip(['match','castle','win','turns','spins','attacks','cannon','merges','discards','seconds','remaining_hp'],v)) for v in re.findall(r'OBS actual PVP match=(\d+) castle=(\d+) win=(\d+) turns=(\d+) player_spins=(\d+) attacks=(\d+)(?: cannon=(\d+))? merges=(\d+) discards=(\d+) seconds=([\d.]+) remaining_hp=(\d+)',text)]
    assert len(matches)==a.matches
    for file in out.glob('*.png'):
     with Image.open(file) as picture:assert picture.size==(640,a.height);picture.verify()
    (out/'matches.json').write_text(json.dumps(matches,indent=2))
    print('PASS synthetic defeat boundary' if a.loss_probe else 'PASS actual unforced PVP matches',out,json.dumps(matches),flush=True);break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
   time.sleep(.25)
  else:raise TimeoutError(text[-12000:])
 finally:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=5)
  except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=10)
  assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Source changed'
