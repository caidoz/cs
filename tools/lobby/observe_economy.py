"""Record actual elapsed offline production without injecting economic clocks."""
from pathlib import Path
import argparse,hashlib,json,os,shutil,subprocess,time
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa6h.exe');p.add_argument('--source',type=Path);p.add_argument('--account',type=Path);p.add_argument('--label',required=True);p.add_argument('--output-root',type=Path);a=p.parse_args()
root=Path(__file__).resolve().parents[2];base=(a.output_root or root/'output/qa-six-half-hours-20261205/economy').resolve();assert base.is_relative_to(root/'output');base.mkdir(parents=True,exist_ok=True)
assert (a.source is None)!=(a.account is None)
if a.source:
 source=a.source.resolve();assert source.is_relative_to(root/'output')
 digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
 account=base/('debug-economy-observer-'+str(time.time_ns()));shutil.copytree(source,account)
else:account=a.account.resolve();assert account.is_relative_to(base) and 'debug-economy-observer' in account.name
out=base/(a.label+'-'+str(time.time_ns()));out.mkdir()
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_ECONOMY_OBSERVE='1',CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  end=time.monotonic()+90
  while time.monotonic()<end:
   trace=out/'phases.log';text=trace.read_text() if trace.exists() else ''
   if 'FAIL' in text:raise RuntimeError(text)
   if 'DONE rail story review' in text:
    assert 'PASS real-time economy observation' in text
    data=json.loads((out/'economy.json').read_text());data.update(host_epoch=time.time(),account=str(account),label=a.label)
    elapsed=min(28800,max(0,data['now']-data['income_clock']));held=max(0,data['carry'])
    assert data['collectable']==held+min(max(0,data['capacity']-held),data['hourly']*elapsed//3600),data
    (out/'observation.json').write_text(json.dumps(data,indent=2))
    with (base/'observations.jsonl').open('a') as f:f.write(json.dumps(data)+'\n')
    print('PASS actual clock observation',json.dumps(data),flush=True);break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
   time.sleep(.15)
  else:raise TimeoutError(text)
 finally:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=5)
  except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=10)
if a.source:assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
