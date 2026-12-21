"""Tap locked crew slots through Core on a separate account; preserve selection."""
from pathlib import Path
import argparse,os,subprocess,time,json
p=argparse.ArgumentParser();p.add_argument('--workspace',type=Path,default=Path(__file__).resolve().parents[2]);p.add_argument('--exe',default='cs-crew-lock-notice-20261221.exe');a=p.parse_args();root=a.workspace.resolve()
for height in (850,1408):
 folder=root/'output'/f'crew-lock-notice-{height}-{time.time_ns()}';account=folder/'account';account.mkdir(parents=True)
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=folder.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1',CS_CREW_DETAIL_REVIEW='1',CS_CREW_ROOM_REVIEW='1',CS_CREW_LOCK_NOTICE_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (folder/'native.log').open('w') as log:
  proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+150
   while time.monotonic()<deadline:
    trace=folder/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    assert 'FAIL' not in text,text
    if 'DONE crew lock notice review' in text:
     assert text.count('PASS touch shows the correct collection notice')==2,text
     assert text.count('PASS locked slot preserves account and preset')==2,text
     assert 'PASS no collection notice before touch' in text and 'PASS unlocked slot still replaces through Core touch' in text,text
     assert all((folder/(name+'.png')).is_file() for name in ['crew-locked-idle','crew-locked-10-notice','crew-locked-30-notice'])
     (folder/'summary.json').write_text(json.dumps(dict(height=height,passed=True,scope='Isolated Core touch; locked notice and unlocked replacement')))
     print('PASS',height,folder,flush=True);break
    assert proc.poll() is None,f'Native exit {proc.returncode}: {folder}'
    time.sleep(.2)
   else:raise TimeoutError(folder)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=20)
