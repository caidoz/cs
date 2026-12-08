"""Real Core review in named disposable accounts; never uses the default save."""
from pathlib import Path
import argparse,json,os,subprocess,time,urllib.parse
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.store-review.exe');p.add_argument('--mode',choices=['odds','schedule','cancel'],default='odds');p.add_argument('--height',type=int,default=850);p.add_argument('--upstream',default='');p.add_argument('--account',type=Path);a=p.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/store-review'/f'native-{a.mode}-{a.height}-{time.time_ns()}';out.mkdir(parents=True)
account=a.account.resolve() if a.account else out/'account';assert account.is_relative_to(root/'output/store-review');account.mkdir(exist_ok=True)
if a.mode!='odds':
 uri=urllib.parse.urlsplit(a.upstream);assert uri.scheme=='http' and uri.hostname=='127.0.0.1' and uri.port
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL=a.upstream)
env['CS_QA_STORE_REVIEW' if a.mode=='odds' else 'CS_QA_ACCOUNT_DELETE']='1' if a.mode=='odds' else a.mode
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=subprocess.STDOUT)
 try:
  end=time.monotonic()+120
  while time.monotonic()<end:
   trace=out/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
   if 'FAIL' in text:raise RuntimeError(text)
   if ('DONE store review export' if a.mode=='odds' else 'DONE account deletion review') in text:break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
   time.sleep(.2)
  else:raise TimeoutError(text)
  if a.mode=='odds':
   data=json.loads((out/'odds.json').read_text(encoding='utf-8'));assert len(data['profiles'])==4
   for profile in data['profiles']:
    assert len(profile['tiers'])==6
    for tier in profile['tiers']:
     assert sum(i['tickets'] for i in tier['items'])==tier['total_tickets']
     assert abs(sum(i['percent'] for i in tier['items'])-100)<1e-7
  (out/'summary.json').write_text(json.dumps(dict(status='passed',mode=a.mode,height=a.height,account=str(account),scope='Isolated native QA; not physical-device or real-payment certification.'),indent=2),encoding='utf-8')
  print(out,flush=True)
 finally:
  if proc.poll() is None:time.sleep(2);proc.terminate()
  proc.wait(timeout=10)
