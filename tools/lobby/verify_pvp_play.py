"""Play unforced native PVP matches on a fork; record wins/losses honestly."""
from pathlib import Path
import argparse,hashlib,json,os,re,shutil,subprocess,time,sys
from PIL import Image
from native_process_metrics import sample as memory_sample
from qa_active_clock import now as active_time
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa6h.play.exe');p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,default=850);p.add_argument('--matches',type=int,default=1);p.add_argument('--timeout',type=int,default=2400);p.add_argument('--label',default='actual');p.add_argument('--inactivity-timeout',type=int,default=0);p.add_argument('--policy',choices=['growth','tactical'],default='growth');p.add_argument('--entry-probe',action='store_true');p.add_argument('--reentry-probe',action='store_true');p.add_argument('--loss-probe',action='store_true');p.add_argument('--forecast-audit',action='store_true');p.add_argument('--expected-castle',type=int,choices=range(19));a=p.parse_args();assert not a.loss_probe or a.matches==1
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
def normal_journal(profile):
 sys.path.insert(0,str(root/'server/tools'))
 from split_dump import parse
 for name,cols,rows in parse(profile/'serverdb.dat')[1]:
  if name=='player_flag':return sorted((int(d['flag_idx']),int(d['value'])) for row in rows for d in [dict(zip(cols,row.split('\t')))] if int(d['flag_kind'])==9)
 return []
saved_normal_journal=normal_journal(source)
checkpoint_entry=os.environ.get('CS_QA_PVP_CHECKPOINT_ENTRY')=='1'
assert not checkpoint_entry or not (a.reentry_probe or a.loss_probe)
out=root/'output/rail-story'/f'pvp-play-{a.label}-{a.height}'/f'run-{time.time_ns()}'
account=out/'debug-pvp-play-account';shutil.copytree(source,account)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8') # Isolated QA consent fixture.
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env['CS_SOCIAL_REVIEW_URL']='' # This copied practice profile is strictly local.
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_PVP_PLAY='1',CS_QA_PVP_MATCHES=str(a.matches),CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
env['CS_QA_PVP_POLICY']=a.policy
env['CS_QA_NET_POINTER_BOOT']='1'
if a.reentry_probe:env['CS_QA_PVP_REENTRY']='1'
if a.entry_probe:env['CS_QA_PVP_ENTRY_PROBE']='1'
if a.loss_probe:env['CS_QA_PVP_LOSS_PROBE']='1'
if a.forecast_audit:env['CS_QA_PVP_FORECAST_AUDIT']='1'
if checkpoint_entry:env['CS_QA_PVP_CHECKPOINT_ENTRY']='1'
if os.environ.get('CS_QA_PVP_RESULT_HOLD_SECONDS'):
 seconds=int(os.environ['CS_QA_PVP_RESULT_HOLD_SECONDS']);assert 1<=seconds<=600
 env['CS_QA_PVP_RESULT_HOLD_SECONDS']=str(seconds)
if os.environ.get('CS_QA_ALLOC_TRACE_PATH'):env['CS_QA_ALLOC_TRACE_PATH']=os.environ['CS_QA_ALLOC_TRACE_PATH']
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
  end=active_time()+a.timeout;last_text='';last_activity=active_time()
  native_pid=None if os.environ.get('CS_QA_CDB') else proc.pid
  next_memory=active_time()+2
  while active_time()<end:
   trace=out/'phases.log';text=trace.read_text() if trace.exists() else ''
   if text!=last_text:
    last_text=text;last_activity=active_time()
    if a.expected_castle is not None:
     observed=re.findall(r'OBS PVP opening castle=(\d+)',text)
     assert all(int(stage)==a.expected_castle for stage in observed),('Observed native castle differs from the declared fixture',a.expected_castle,observed)
   if active_time()>=next_memory:
    if native_pid is None:
     query=f"Get-CimInstance Win32_Process -Filter 'ParentProcessId={proc.pid}' | Select-Object ProcessId,Name | ConvertTo-Json -Compress"
     rows=json.loads(subprocess.check_output(['powershell','-NoProfile','-Command',query],text=True,timeout=20) or '[]')
     if isinstance(rows,dict):rows=[rows]
     native_pid=next((row['ProcessId'] for row in rows if row['Name']==a.exe),None)
    if native_pid:
     metrics=memory_sample(native_pid);metrics['completed_matches']=text.count('PASS actual PVP match finishes')
     hold_observations=re.findall(r'OBS idle PVP result seconds=(\d+)',text)
     metrics['result_hold_seconds']=int(hold_observations[-1]) if hold_observations else None
     with (out/'process-metrics.jsonl').open('a',encoding='utf-8') as counters:counters.write(json.dumps(metrics)+'\n')
    next_memory=active_time()+10
   if a.inactivity_timeout and active_time()-last_activity>a.inactivity_timeout:
    note=dict(reason='QA trace inactivity; not automatically a product crash',last_trace=text[-4000:],seconds=a.inactivity_timeout)
    if os.environ.get('CS_QA_CDB') and proc.poll() is None and native_pid is None:
     query=f"Get-CimInstance Win32_Process -Filter 'ParentProcessId={proc.pid}' | Select-Object ProcessId,Name | ConvertTo-Json -Compress"
     rows=json.loads(subprocess.check_output(['powershell','-NoProfile','-Command',query],text=True,timeout=20) or '[]')
     if isinstance(rows,dict):rows=[rows]
     native_pid=next((row['ProcessId'] for row in rows if row['Name']==a.exe),None)
    if native_pid and proc.poll() is None:
     name='inactive-pvp-'+str(time.time_ns())
     try:
      subprocess.run([sys.executable,str(root/'tools/lobby/capture_native_dump.py'),str(native_pid),'--name',name,'--output',str(out/'diagnostics')],check=True,timeout=45);note['dump_name']=name
     except (subprocess.SubprocessError,OSError) as error:note['dump_error']=str(error)
    (out/'inactivity.json').write_text(json.dumps(note,indent=2))
    raise TimeoutError('QA trace inactive; diagnostic saved at '+str(out))
   if 'FAIL' in text:raise RuntimeError(str(out)+'\n'+text[-12000:])
   if 'DONE rail story review' in text:
    if env.get('CS_QA_PVP_RESULT_HOLD_SECONDS'):
     assert text.count('PASS idle PVP result preserves settled combat and owned assets')==a.matches,text
     if int(env['CS_QA_PVP_RESULT_HOLD_SECONDS'])>=60:
      samples=[json.loads(line) for line in (out/'process-metrics.jsonl').read_text().splitlines()]
      held=[row for row in samples if row.get('result_hold_seconds') is not None and row['result_hold_seconds']>=10]
      assert len(held)>=3,'Insufficient held-result memory samples'
      final=memory_sample(native_pid);growth=final['private_bytes']-held[0]['private_bytes']
      report=dict(samples=len(held),warm_private_bytes=held[0]['private_bytes'],final_private_bytes=final['private_bytes'],growth_bytes=growth,limit_bytes=64*1024*1024)
      (out/'held-result-memory.json').write_text(json.dumps(report,indent=2))
      assert growth<=report['limit_bytes'],('Held result retains memory every frame',report)
    if a.reentry_probe:
     assert text.count('PASS PVP abandon clears battle and preserves owned assets')==2,text
     assert 'PASS PVP opponent attack freezes during quit prompt' in text,text
     assert 'PASS PVP player turn freezes during quit prompt' in text,text
    assert not a.entry_probe or 'PASS PVP HUD down cancel drag leave castle gestures unchanged' in text
    expected_matches=0 if checkpoint_entry else a.matches
    assert 'PASS real PVP play tour' in text and text.count('PASS actual PVP match finishes')==expected_matches,text
    if checkpoint_entry:assert 'PASS practice entry calls production suspend without spending an action' in text
    actual_normal_journal=normal_journal(account)
    declined='OBS PVP preparation explicitly declines the earlier normal battle through Core' in text
    expected_journal=[] if declined else saved_normal_journal
    (out/'normal-journal.json').write_text(json.dumps(dict(preserved=actual_normal_journal==expected_journal,explicit_prior_decline=declined,source_entries=len(saved_normal_journal),expected_entries=len(expected_journal),after_entries=len(actual_normal_journal)),indent=2))
    assert actual_normal_journal==expected_journal,'Practice PVP changed the saved normal battle or paid reward presentation after the explicit entry decision'
    matches=[dict(zip(['match','castle','win','turns','spins','attacks','cannon','merges','discards','seconds','remaining_hp'],v)) for v in re.findall(r'OBS actual PVP match=(\d+) castle=(\d+) win=(\d+) turns=(\d+) player_spins=(\d+) attacks=(\d+)(?: cannon=(\d+))? merges=(\d+) discards=(\d+) seconds=([\d.]+) remaining_hp=(\d+)',text)]
    assert len(matches)==expected_matches
    if a.expected_castle is not None:assert all(int(match['castle'])==a.expected_castle for match in matches)
    if a.forecast_audit:
     assert text.count('PASS actual PVP action HP matches the exact public-board forecast')>0,'No actual accepted attack was audited'
    for file in out.glob('*.png'):
     with Image.open(file) as picture:assert picture.size==(640,a.height);picture.verify()
    (out/'matches.json').write_text(json.dumps(matches,indent=2))
    if a.matches >= 10:
     counters=[json.loads(line) for line in (out/'process-metrics.jsonl').read_text().splitlines()]
     warm=[row for row in counters if row.get('completed_matches',0)>=5 and 'private_bytes' in row]
     assert len(warm)>=3,'Long soak lacks memory samples after five warmup matches'
     final=memory_sample(native_pid)
     assert 'private_bytes' in final,'Cannot measure the final live process'
     report=dict(warmup_matches=5,samples_after_warmup=len(warm),pid=native_pid,
                 warm_private_bytes=warm[0]['private_bytes'],final_private_bytes=final['private_bytes'],
                 growth_bytes=final['private_bytes']-warm[0]['private_bytes'],limit_bytes=64*1024*1024)
     (out/'long-soak-memory.json').write_text(json.dumps(report,indent=2))
     assert report['growth_bytes']<=report['limit_bytes'],('Long practice soak retains memory',report)
    print('PASS practice production-suspend entry checkpoint' if checkpoint_entry else 'PASS synthetic defeat boundary' if a.loss_probe else 'PASS actual unforced PVP matches',out,json.dumps(matches),flush=True);break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
   time.sleep(.25)
  else:raise TimeoutError(text[-12000:])
 finally:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=5)
  except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=10)
  assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Source changed'
