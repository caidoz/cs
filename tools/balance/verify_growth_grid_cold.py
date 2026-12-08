"""Cold native boot of an actual milestone-funded grid purchase; no grants."""
from pathlib import Path
import argparse,hashlib,json,os,shutil,subprocess,sys,time
p=argparse.ArgumentParser();p.add_argument('--account',type=Path,required=True);p.add_argument('--exe',default='cs.exe');a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.account.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
out=root/'output/reward-restart'/('growth-grid-cold-'+str(time.time_ns()));out.mkdir(parents=True);account=out/'account-grid';shutil.copytree(source,account)
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def state(path):
 _,tables=parse(path);result={}
 for name,cols,rows in tables:
  values=[dict(zip(cols,row.split('\t'))) for row in rows]
  if name=='player':result['gems']=int(values[0]['coin'])
  if name=='player_flag':
   flags={(int(v['flag_kind']),int(v['flag_idx'])):int(v['value']) for v in values};result['grid']=sum(flags.get((12,n),0)<<(8*n) for n in range(4))
   result['journey']=sorted((k,i,v) for (k,i),v in flags.items() if k==21)
  if name in ('inventory','inventory_option','inventory_socket','hero_equip'):result[name]=sorted(rows)
 return result
before=state(account/'serverdb.dat');assert before['grid']==1 and before['gems']==100,before['grid']
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_REWARD_RESTART='profile-roundtrip',CS_QA_REWARD_RELOAD='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850',CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  deadline=time.monotonic()+120
  while time.monotonic()<deadline:
   trace=(out/'phases.log').read_text(encoding='utf-8') if (out/'phases.log').exists() else ''
   assert 'FAIL' not in trace,trace
   if 'DONE reward cold restart' in trace:break
   assert proc.poll() is None,(proc.returncode,out)
   time.sleep(.1)
  else:raise TimeoutError(str(out))
  after=state(account/'serverdb.dat');assert after==before,'Grid, paid cost, milestone receipt or owned item rows changed during cold boot'
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(10)
assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
(out/'summary.json').write_text(json.dumps(dict(status='passed',source=str(source),source_sha256=digest,grid_cells=20,gems=100,journey_and_inventory_exact=True,scope='Actual Core purchase using claimed milestone diamonds, then cold native boot. Activity-day fixture, not seven elapsed days.'),indent=2),encoding='utf-8')
print('PASS actual milestone-funded 20-cell purchase, final gems and receipt survive cold native boot',out,flush=True)
