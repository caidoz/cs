"""Cold native option reload, corrupt-ID normalization and real new-account boot."""
import argparse,hashlib,json,os,re,shutil,subprocess,time
from pathlib import Path
root=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--source',type=Path,required=True);p.add_argument('--layout-log',type=Path,required=True);p.add_argument('--fresh',action='store_true');p.add_argument('--corrupt',action='store_true');p.add_argument('--exe',default='cs.qa-settings.exe');p.add_argument('--label',default='');a=p.parse_args()
source=a.source.resolve();assert source.is_relative_to(root/'output')
assert not a.label or all(c.isalnum() or c=='-' for c in a.label)
out=root/('output/qa-autonomous-5h-20261207' if a.label else 'output/qa-settings-20261206')/((a.label+'-' if a.label else '')+('fresh' if a.fresh else 'corrupt' if a.corrupt else 'reload'));out.mkdir(parents=True,exist_ok=True)
account=out/('account-'+str(time.time_ns()));digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
if a.fresh:account.mkdir();shutil.copy2(source/'option.dat',account/'option.dat')
else:shutil.copytree(source,account)
offset=int(re.search(r'language_offset=(\d+)',a.layout_log.read_text(encoding='utf-8'))[1])
if a.corrupt:
 data=bytearray((account/'option.dat').read_bytes());data[offset]=255;(account/'option.dat').write_bytes(data)
trace=out/'phases.log';trace.write_text('')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env['CS_SOCIAL_REVIEW_URL']=''
env.update(CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_QA_SETTINGS='1',CS_QA_SETTINGS_RELOAD='255' if a.corrupt else '11',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850')
if a.fresh:env['CS_QA_SETTINGS_FRESH']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'stdout.log').open('w') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+90
  while time.monotonic()<deadline:
   result=trace.read_text(encoding='utf-8')
   if 'FAIL' in result:raise RuntimeError(result)
   if 'DONE rail story review' in result:print(result);break
   if proc.poll() is not None:raise RuntimeError('Process exited '+str(proc.returncode))
   time.sleep(.2)
  else:raise TimeoutError(result)
 finally:
  proc.terminate()
  try:proc.wait(timeout=5)
  except subprocess.TimeoutExpired:proc.kill();proc.wait()
assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
(out/'result.json').write_text(json.dumps(dict(passed=True,source_unchanged=True,source_sha256=digest,account=str(account)),indent=2))
