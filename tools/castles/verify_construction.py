"""Exercise real saved transactions and capture native completion cinematics."""
import os,subprocess,time,argparse
from pathlib import Path
from PIL import Image
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.construction.exe');p.add_argument('--height',type=int,default=0);p.add_argument('--output-root',default='output/construction');p.add_argument('--motion',action='store_true');p.add_argument('--region-unlock',action='store_true');args=p.parse_args()
root=Path(__file__).resolve().parents[2]
for height in ([args.height] if args.height else [850,1408]):
 out=root/args.output_root/str(height);out.mkdir(parents=True,exist_ok=True);trace=out/'phases.log';trace.write_text('')
 account=out/('account-'+str(time.time_ns()));account.mkdir()
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_SOCIAL_REVIEW_URL='',CS_SFX_TRACE='1')
 env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CONSTRUCTION_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
 if args.motion:env['CS_CURTAIN_MOTION_REVIEW']='1'
 if args.region_unlock:env['CS_REGION_UNLOCK_REVIEW']='1'
 startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
 with (out/'run.log').open('w') as log:
  proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+100
   while time.monotonic()<deadline:
    checks=trace.read_text()
    if 'FAIL' in checks:raise RuntimeError(checks)
    if 'DONE construction review' in checks:
     assert checks.count('PASS construction capture')==25,checks
     assert 'PASS seven sequential cloth folds' in checks,checks
     for image in out.glob('*.png'):
      with Image.open(image) as im:assert im.width>=600 and im.height==height,(image,im.size)
     print(height,checks,flush=True);break
    if proc.poll() is not None:raise RuntimeError('Exited '+str(proc.returncode))
    time.sleep(.2)
   else:raise TimeoutError(checks)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=5)
