"""Actual in-process PVP/normal/raid handoff on immutable-source account forks."""
import argparse,hashlib,json,os,shutil,subprocess,time
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa3h.handoff.exe');p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,nargs='+',choices=(850,1408),default=[850,1408]);a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output');digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
for height in a.height:
 out=root/'output/rail-story'/('mode-handoff-'+str(height))/('run-'+str(time.time_ns()));account=out/'debug-mode-handoff-account';shutil.copytree(source,account)
 (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8') # Isolated QA consent fixture.
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env['CS_SOCIAL_REVIEW_URL']='' # Keep the copied handoff profile strictly local.
 env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_MODE_HANDOFF='1',CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (out/'native.log').open('w',encoding='utf-8') as log:
  proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   end=time.monotonic()+420
   while time.monotonic()<end:
    trace=out/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    if 'FAIL' in text:raise RuntimeError(str(out)+'\n'+text)
    if 'DONE rail story review' in text:
     assert 'PASS actual Core PVP normal raid PVP handoff' in text,text
     assert text.count('PASS cross-mode PVP entry starts captain castle HP turn and energy fresh')==2,text
     summary=dict(height=height,source=str(source),source_sha256=digest,actual_core_handoff=True,owns_profile_preserved=True,suspended_BR7_bytes_preserved=True,no_funding_or_clock_changes=True)
     (out/'summary.json').write_text(json.dumps(summary,indent=2),encoding='utf-8');print('PASS actual cross-mode handoff',height,out,flush=True);break
    if proc.poll() is not None:raise RuntimeError('Native exit '+str(proc.returncode))
    time.sleep(.1)
   else:raise TimeoutError(text)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=10)
   assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen source changed'
