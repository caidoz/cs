"""Five active hours of serial native play; isolated accounts and explicit evidence."""
from pathlib import Path
import datetime,hashlib,json,os,subprocess,sys,time,shutil,re,psutil
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/lobby'))
from qa_active_clock import now as active_now
OUT=ROOT/'output/regional-fivehour-20261215';OUT.mkdir(exist_ok=True)
STATE=OUT/'state.json';RESULTS=OUT/'results.json'
resume='--resume' in sys.argv
if STATE.exists() and not resume:raise RuntimeError('Evidence exists; use --resume only for an unfinished session')
previous=json.loads(STATE.read_text(encoding='utf-8')) if resume else None
if previous and previous['status']=='window_finished':raise RuntimeError('Completed evidence cannot be resumed or replaced')
if previous and psutil.pid_exists(previous['pid']):raise RuntimeError('Existing runner still alive')
EXE='cs.regional-final-cadence.exe' if resume else 'cs.regional-fivehour.exe';duration=5*3600
start=active_now()-(previous['elapsed_active_seconds'] if previous else 0);started=datetime.datetime.now(datetime.timezone.utc)
records=json.loads(RESULTS.read_text(encoding='utf-8')) if resume else [];blocked=set();seq=len(records)
state=previous or dict(started_utc=started.isoformat(),planned_end_utc=(started+datetime.timedelta(hours=5)).isoformat(),active_seconds_required=duration,physical_devices=[],platform='Windows native, no connected Android device')
pending=state.get('active') if resume else None
if resume:state.setdefault('harness_recoveries',[]).append(dict(utc=started.isoformat(),reason='Windows atomic state replacement read conflict; orphan native phase preserved',counted_gap_seconds=0))
if resume:state.setdefault('prior_executables',[]).append(dict(exe=previous.get('exe'),sha256=previous.get('exe_sha256')))
state.update(exe=EXE,exe_sha256=hashlib.sha256((ROOT/'proj.win32/Debug.win32'/EXE).read_bytes()).hexdigest(),pid=os.getpid(),status='running')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))};env['PYTHONIOENCODING']='utf-8'
def save(**fields):
 state.update(fields);state.update(elapsed_active_seconds=round(active_now()-start,1),remaining_active_seconds=max(0,round(duration-(active_now()-start),1)),passed=sum(r['exit_code']==0 for r in records),failed=sum(r['exit_code']!=0 for r in records),blocked_families=sorted(blocked))
 temp=STATE.with_suffix('.tmp');temp.write_text(json.dumps(state,indent=2),encoding='utf-8')
 for attempt in range(100):
  try:os.replace(temp,STATE);break
  except PermissionError:
   if attempt==99:raise
   time.sleep(.02)
 RESULTS.write_text(json.dumps(records,indent=2),encoding='utf-8')
def run(family,script,args,timeout=1200,scope='native isolated actions'):
 global seq
 if family in blocked or active_now()-start>=duration:return False
 seq+=1;name=f'{seq:03d}-{family}';log=OUT/(name+'.log');cmd=[sys.executable,script,*map(str,args)];began=active_now()
 print('START',name,flush=True)
 with log.open('w',encoding='utf-8') as f:
  proc=subprocess.Popen(cmd,cwd=ROOT,env=env,startupinfo=startup,stdout=f,stderr=subprocess.STDOUT)
  save(active=dict(name=name,pid=proc.pid,scope=scope,command=cmd))
  while proc.poll() is None:
   save(heartbeat_utc=datetime.datetime.now(datetime.timezone.utc).isoformat())
   if active_now()-began>timeout or active_now()-start>=duration:
    # Only the runner's own child tree; never enumerate/stop unrelated games.
    subprocess.run(['taskkill','/PID',str(proc.pid),'/T','/F'],capture_output=True);break
   time.sleep(2)
  proc.wait(timeout=20)
 text=log.read_text(encoding='utf-8',errors='replace')
 record=dict(name=name,scope=scope,exe=EXE,exit_code=proc.returncode,seconds=round(active_now()-began,2),log=str(log.relative_to(ROOT)),command=cmd)
 record.update(victories=text.count('OBS normal victory'),defeats=text.count('OBS first normal encounter lost'),fail_lines=[x for x in text.splitlines() if 'FAIL' in x][-12:])
 records.append(record)
 if proc.returncode!=0:blocked.add(family)
 save(active=None);print('END',name,proc.returncode,flush=True)
 return proc.returncode==0

def rail(family,args,timeout=1200,scope='natural earned account; no funding or timer injection'):
 return run(family,'tools/lobby/verify_rail_story.py',['--exe',EXE,'--height','850' if seq%2==0 else '1408','--label','regionalfivehour'+str(seq+1),'--timeout',str(timeout-30),*args],timeout,scope)

save()
account=Path(state['natural_account']) if resume and state.get('natural_account') else None
if pending:
 seq+=1;began=active_now();owned_pid=pending['pid'];save(active=pending)
 while psutil.pid_exists(owned_pid):
  try:
   process=psutil.Process(owned_pid)
   if Path(pending['command'][1]).name not in ' '.join(process.cmdline()):break
  except (psutil.NoSuchProcess,psutil.ZombieProcess):break
  save(heartbeat_utc=datetime.datetime.now(datetime.timezone.utc).isoformat());time.sleep(2)
 log=OUT/(pending['name']+'.log');text=log.read_text(encoding='utf-8',errors='replace')
 rc=0 if ('DONE rail story review' in text or 'PASS ' in text) and 'FAIL' not in text and 'Traceback' not in text else 1
 records.append(dict(name=pending['name'],scope=pending['scope']+'; child preserved across harness recovery',exe=pending['command'][pending['command'].index('--exe')+1],exit_code=rc,seconds=round(active_now()-began,2),log=str(log.relative_to(ROOT)),command=pending['command'],victories=text.count('OBS normal victory'),defeats=text.count('OBS first normal encounter lost'),fail_lines=[x for x in text.splitlines() if 'FAIL' in x][-12:]))
 if rc:blocked.add('normal')
 save(active=None)
if not resume:
 # Fresh starter owns only one wooden club. Consent is explicitly a QA fixture.
 ok=rail('fresh',['--pointer-boot','--qa-consent'],600,'actual fresh onboarding; only consent fixture')
 account=None
 if ok:
  source=next((ROOT/'output/rail-story').glob('regionalfivehour1-*/account-*/serverdb.dat')).parent
  base=ROOT/'output/rail-story/natural-session-regionalfivehour';base.mkdir(exist_ok=True);account=base/'account'
  if account.exists():raise RuntimeError('Do not replace an existing natural account')
  shutil.copytree(source,account);save(natural_source=str(source),natural_account=str(account))
  rail('free',['--resume-account',account,'--free-claims','--free-claims-in-place'])
  rail('loadout',['--resume-account',account,'--loadout'])
  rail('normal',['--resume-account',account,'--normal','--difficulty-audit','--region-fragment-audit','--encounters','15','--play-policy','growth'],1500)
 # Prepared tests validate contacts/source mapping; never counted as natural growth.
 run('attributes','tools/merge_roulette/verify_regional_tactics.py',['--exe','proj.win32/Debug.win32/'+EXE,'--limit','61'],1250,'prepared fixtures: all regional boss contacts, elemental/ailment targeting and resume')
 run('continuous','tools/merge_roulette/verify_regional_playthrough.py',['--exe','proj.win32/Debug.win32/'+EXE],1250,'prepared weapon/vitals/boots, continuous 15 actual encounters and chest confirmation')
cycle=0
if resume and account:
 rail('settings-retest',['--resume-account',account,'--settings'])
 if not state.get('dense_cadence_native_audited'):
  state['dense_cadence_native_audited']=True;save()
  for hero,case in [(0,1),(0,3),(1,3)]:
   run('cadence-native-'+str(hero)+'-'+str(case),'tools/crew/verify_full_skill_audit.py',['--exe','proj.win32/Debug.win32/'+EXE,'--hero',str(hero),'--case',str(case)],600,'prepared native duplicate-skill fixture; actual contact count, exact damage, icons and single commit; one hero process at a time')
  run('cadence-attributes','tools/merge_roulette/verify_regional_tactics.py',['--exe','proj.win32/Debug.win32/'+EXE,'--limit','61'],1250,'final cadence build: all 61 regional/source/status native regressions')
 if state.get('shell_window_comparison_started') and not state.get('shell_window_comparison_retested'):
  state['shell_window_comparison_retested']=True;save();frozen=OUT/'shell-comparison-earned-profile'
  for tag,binary in [('before','cs.regional-settings-diagnostic.exe'),('after',EXE)]:
   run('shell-valid-'+tag,'tools/lobby/verify_rail_story.py',['--exe',binary,'--height','850','--label','cannon-comparison-shell-'+tag,'--resume-account',frozen,'--fork-account','--normal','--encounters','15','--play-policy','growth','--combat-seed','2093657565','--timeout','1200'],1250,'same frozen earned profile and RNG; valid named guarded comparison fork, no funding')
 if not state.get('shell_window_comparison_started'):
  state['shell_window_comparison_started']=True;save()
  frozen=OUT/'shell-comparison-earned-profile';shutil.copytree(account,frozen)
  for tag,binary in [('before','cs.regional-settings-diagnostic.exe'),('after',EXE)]:
   run('shell-'+tag,'tools/lobby/verify_rail_story.py',['--exe',binary,'--height','850','--label','regionalshell'+tag,'--resume-account',frozen,'--fork-account','--normal','--encounters','15','--play-policy','growth','--combat-seed','2093657565','--timeout','1200'],1250,'same earned profile and combat seed; isolated before/after shell-window comparison, no funding')
  run('attributes-shell','tools/merge_roulette/verify_regional_tactics.py',['--exe','proj.win32/Debug.win32/'+EXE,'--limit','61'],1250,'new shell-window build: 61 native regional/source/status/contact regressions')
while active_now()-start<duration-90:
 cycle+=1
 if account:
  if 'normal' not in blocked:
   rail('loadout',['--resume-account',account,'--loadout'])
   rail('growth',['--resume-account',account,'--growth','--growth-start-only','--earned-expansion'])
   rail('normal',['--resume-account',account,'--normal','--difficulty-audit','--region-fragment-audit','--encounters','15','--play-policy','growth'],1500)
  if cycle==1:
   for policy in ('budget','attack-only'):
    rail('policy-'+policy,['--resume-account',account,'--fork-account','--normal','--encounters','15','--play-policy',policy],1500,'fork of genuinely earned account; alternate play policy, no funding')
   rail('settings',['--resume-account',account,'--settings'])
  rail('inspect',['--resume-account',account,'--inspect'])
  run('practice','tools/lobby/verify_pvp_play.py',['--exe',EXE,'--source',account,'--height','850' if cycle%2 else '1408','--matches','2','--policy','tactical','--forecast-audit','--timeout','1500','--inactivity-timeout','180','--label','regionalfivehour'+str(cycle)],1550,'AI practice on an earned-account fork; not online matchmaking')
 run('billy','tools/crew/verify_billy_damage.py',['--exe','proj.win32/Debug.win32/'+EXE],200,'native skill full damage and cumulative-hit regression')
 if not account or {'normal','practice','billy'}<=blocked:
  save(status='needs_review',reason='Failed families suspended; no fabricated successful test hours')
  marker=OUT/'resume.json'
  while active_now()-start<duration and not marker.exists():save();time.sleep(10)
  if marker.exists():blocked.difference_update(json.loads(marker.read_text()).get('families',[]));marker.unlink();save(status='running')
save(status='window_finished',active=None,finished_utc=datetime.datetime.now(datetime.timezone.utc).isoformat())
print('FIVE-HOUR WINDOW FINISHED; reviewer must analyze results, not equate duration with fun',flush=True)
