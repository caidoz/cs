"""Read the real PVP sword contact frames and compare actual/model damage."""
from pathlib import Path
import argparse,hashlib,os,shutil,subprocess,time
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa6h.contacts.exe');p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,default=850);p.add_argument('--cannon',action='store_true');p.add_argument('--owner-snapshot',action='store_true');p.add_argument('--castle-contact',action='store_true');p.add_argument('--party',action='store_true');p.add_argument('--guide-early',action='store_true');a=p.parse_args();assert sum((a.party,a.guide_early,a.castle_contact,a.cannon))<=1;assert not a.owner_snapshot or a.cannon
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output');digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
out=root/'output/rail-story'/f'pvp-{"cannon" if a.cannon else "castle-contact" if a.castle_contact else "guide-early" if a.guide_early else "party" if a.party else "melee"}-{a.height}'/f'run-{time.time_ns()}';account=out/'debug-pvp-melee-account';shutil.copytree(source,account)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_PVP_MELEE='1',CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
if a.cannon:env['CS_QA_PVP_CANNON']='1'
if a.owner_snapshot:env['CS_QA_PVP_OWNER_SNAPSHOT']='1'
if a.castle_contact:env['CS_QA_PVP_CASTLE_CONTACT']='1'
if a.party:env['CS_QA_PVP_PARTY']='1'
if a.guide_early:env['CS_QA_PVP_GUIDE_EARLY']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  end=time.monotonic()+180
  while time.monotonic()<end:
   f=out/'phases.log';text=f.read_text() if f.exists() else ''
   if 'FAIL' in text:raise RuntimeError(str(out)+'\n'+text)
   if 'DONE rail story review' in text:
    if a.owner_snapshot:assert 'PASS PVP rendered hull and physical muzzle keep entry castle when owner index changes' in text,text
    assert ('PASS actual PVP player cannon' if a.cannon else 'PASS actual PVP castle party contacts' if a.castle_contact else 'PASS first PVP guide gates early input' if a.guide_early else 'PASS PVP opponent shows three unique heroes' if a.party else 'PASS actual PVP sword contacts') in text,text;print(text,flush=True);print('PASS actual PVP guided scene',out,flush=True);break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
   time.sleep(.1)
  else:raise TimeoutError(text)
 finally:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=5)
  except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=10)
  assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
