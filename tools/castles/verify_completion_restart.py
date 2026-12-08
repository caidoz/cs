"""Native completed-job fixtures, real presentation acknowledgement and cold reload."""
import argparse,os,subprocess,time
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');p.add_argument('--height',type=int,default=0);p.add_argument('--kind',type=int,choices=[1,2,3,4]);p.add_argument('--label',default='verified');a=p.parse_args()
root=Path(__file__).resolve().parents[2]
for height in ([a.height] if a.height else [850,1408]):
 for kind in ([a.kind] if a.kind else [1,2,3,4]):
  out=root/f'output/completion-restart/{a.label}-{kind}-{height}';out.mkdir(parents=True,exist_ok=True)
  account=out/('account-'+str(time.time_ns()));account.mkdir()
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
  env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_COMPLETION_RESTART=str(kind),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_CASTLE_INTERIOR_PARTS_REVIEW='1',CS_SOCIAL_REVIEW_URL='')
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
  for reload in [False,True]:
   trace=out/'phases.log';trace.write_text('')
   if reload:env['CS_COMPLETION_RELOAD']='1'
   with (out/('reload.log' if reload else 'scene.log')).open('w') as stream:
    proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=stream,stderr=stream)
    try:
     deadline=time.monotonic()+100
     while time.monotonic()<deadline:
      text=trace.read_text()
      if 'FAIL' in text:raise RuntimeError(text)
      if ('DONE completion restart' if reload else 'DONE completion checkpoint') in text:
       (out/('reload-checks.log' if reload else 'scene-checks.log')).write_text(text);print(height,kind,text,flush=True);break
      if proc.poll() is not None:raise RuntimeError('Completion process exited')
      time.sleep(.1)
     else:raise TimeoutError(text)
    finally:
     if proc.poll() is None:proc.terminate()
     proc.wait(timeout=10)
