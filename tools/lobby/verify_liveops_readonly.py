"""Navigate all rail destinations through Core on a disposable natural-account fork."""
from pathlib import Path
import argparse,hashlib,json,os,re,shutil,subprocess,time
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,choices=(850,1408),default=850);p.add_argument('--retail',action='store_true',help='Exercise the production catalog filter in the isolated debug Core driver');a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
out=root/'output/rail-story'/f'qa10h-liveops-{"retail-" if a.retail else ""}{a.height}-{time.time_ns()}';out.mkdir();account=out/'account';shutil.copytree(source,account)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(CS_QA_LIVEOPS_READONLY='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL='')
env['CS_QA_EXPECTED_VERSION']=re.search(r'versionName "([^"]+)"',(root/'proj.android/app/build.gradle').read_text(encoding='utf-8'))[1]
if a.retail:env['CS_QA_RETAIL_CATALOG']='1'
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
with (out/'native.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
 try:
  end=time.monotonic()+600
  while time.monotonic()<end:
   path=out/'phases.log';text=path.read_text(encoding='utf-8') if path.exists() else ''
   assert 'FAIL' not in text,(out,text[-3000:])
   if 'DONE read-only rail review' in text:
    count=12 if a.retail else 35
    assert text.count('PASS rail icon opens its actual live view or authored proposal')==count
    assert len(list(out.glob('rail-*.png')))==count
    (out/'summary.json').write_text(json.dumps(dict(status='passed',height=a.height,destinations=count,production_catalog_filter=a.retail,source_sha256=digest,scope='Read-only debug Core navigation and exact assets; no purchase or reward claim. Production filter uses the same mapping; not a physical Release-device certification.'),indent=2),encoding='utf-8');print(out,flush=True);break
   assert proc.poll() is None,proc.returncode
   time.sleep(.2)
  else:raise TimeoutError((out,text[-2000:]))
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=15)
  assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
