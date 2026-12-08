"""Replay captured public deadlock board; not a normal acquisition/win test."""
from pathlib import Path
import argparse,hashlib,json,os,shutil,subprocess,time,sys
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa5h.fallen.exe');p.add_argument('--height',type=int,nargs='+',default=[850,1408]);p.add_argument('--source',type=Path);p.add_argument('--forecast-profile',type=Path);p.add_argument('--finish-result',action='store_true');a=p.parse_args();assert not a.finish_result or a.forecast_profile
root=Path(__file__).resolve().parents[2];source=a.source.resolve() if a.source else root/'output/rail-story/nickname-fixed-850/account-1796569313588734400';profile=a.forecast_profile.resolve() if a.forecast_profile else root/'output/qa-autonomous-5h-20261207/pvp-chip-public-profile.txt'
assert source.is_relative_to(root/'output') and profile.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
sys.path.insert(0,str(root/'server/tools'))
from split_dump import parse
def normal_journal(account):
 for name,cols,rows in parse(account/'serverdb.dat')[1]:
  if name=='player_flag':return sorted((int(v['flag_idx']),int(v['value'])) for row in rows for v in [dict(zip(cols,row.split('\t')))] if int(v['flag_kind'])==9)
 return []
original_journal=normal_journal(source)
done='DONE fallen-party forecast recovery' if a.forecast_profile else 'DONE fallen-castle public-state recovery'
if a.finish_result:done='DONE fallen-party forecast defeat return'
captures=('qa-forecast-replay-start.png','qa-forecast-replay-settled.png') if a.forecast_profile else ('qa-fallen-castle-start.png','qa-fallen-castle-cannon.png','qa-fallen-castle-recovered.png')
if a.finish_result:captures+=('qa-forecast-replay-defeat.png','qa-forecast-replay-return.png')
for height in a.height:
 out=root/'output/rail-story'/(('pvp-forecast-recovery-' if a.forecast_profile else 'pvp-fallen-recovery-')+str(height))/str(time.time_ns());account=out/'debug-rebuild-account';shutil.copytree(source,account)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(CS_SOCIAL_REVIEW_URL='',CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_PVP_FALLEN_PROFILE=str(profile))
 if a.forecast_profile:env.pop('CS_QA_PVP_FALLEN_PROFILE');env['CS_QA_PVP_FORECAST_PROFILE']=str(profile)
 if a.finish_result:env['CS_QA_PVP_FORECAST_FINISH']='1'
 si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
 with (out/'native.log').open('w') as log:
  proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
  try:
   end=time.monotonic()+600
   while time.monotonic()<end:
    trace=(out/'phases.log').read_text() if (out/'phases.log').exists() else ''
    assert 'FAIL ' not in trace,trace
    if done in trace:
     # DONE can precede captureScreen's asynchronous PNG publication.
     # Wait for complete images instead of killing a successful final capture.
     try:
      for name in captures:
       with Image.open(out/name) as im:assert im.size==(640,height);im.verify()
     except (OSError,EOFError):
      time.sleep(.1);continue
     assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
     assert normal_journal(account)==original_journal,'Practice overwrote the copied normal-battle journal'
     (out/'summary.json').write_text(json.dumps(dict(passed=True,height=height,public_board_fixture=True,normal_acquisition=False,exact_native_cannon_hp=not bool(a.forecast_profile),exact_formation_forecast=bool(a.forecast_profile),one_paid_action=True,natural_opponent_defeat_and_return=a.finish_result,owned_assets_preserved=True,source_sha256=digest,profile_sha256=hashlib.sha256(profile.read_bytes()).hexdigest()),indent=2));print('PASS native fallen-party forecast defeat return' if a.finish_result else 'PASS native fallen-party forecast' if a.forecast_profile else 'PASS native fallen-castle recovery',height,out,flush=True);break
    assert proc.poll() is None,'Native exit '+str(proc.returncode)
    time.sleep(.2)
   else:raise TimeoutError(trace)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=10)
