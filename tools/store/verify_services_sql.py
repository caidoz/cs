"""Disposable SQL/HTTP + real native account-deletion controls. No live writes."""
from pathlib import Path
import argparse,json,os,secrets,socket,subprocess,sys,time
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.store-review.exe');p.add_argument('--sql-only',action='store_true');a=p.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/store-review'/f'services-{time.time_ns()}';out.mkdir(parents=True)
def port():
 with socket.socket() as probe:probe.bind(('127.0.0.1',0));return probe.getsockname()[1]
dbport,httpport=port(),port();name='cs-store-review-'+secrets.token_hex(5);database='qa_store_review';password=secrets.token_hex(24)
env={k:v for k,v in os.environ.items() if not k.startswith(('INSAM_','GOOGLE_','APPLE_','CS_'))}
env.update(MARIADB_ROOT_PASSWORD=password,MYSQL_PWD=password,MARIADB_DATABASE=database,INSAM_TEST_DSN=f'root:{password}@tcp(127.0.0.1:{dbport})/{database}?parseTime=true&charset=utf8mb4',INSAM_DSN=f'root:{password}@tcp(127.0.0.1:{dbport})/{database}?parseTime=true&charset=utf8mb4',INSAM_TOKEN_KEY=secrets.token_hex(32),CS_TEST_STORE_REVIEW='1',CS_TEST_STORE_CATALOG='1',PYTHONIOENCODING='utf-8')
created=False;server=None;state=dict(scope='Own loopback SQL and HTTP, native desktop viewports, explicit test consent. No live payments or device certification.',results=[])
def sql(source):return subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',name,'mariadb','-N','-uroot',database],env=env,input=source,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE).stdout
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
try:
 subprocess.run(['docker','run','--rm','-d','--name',name,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE','-p',f'127.0.0.1:{dbport}:3306','mariadb:10.11.11'],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);created=True
 for attempt in range(90):
  try:sql(b'SELECT 1;');break
  except subprocess.CalledProcessError:time.sleep(1)
 else:raise RuntimeError('SQL readiness timeout')
 sql((root/'server/schema.sql').read_bytes());sql((root/'server/catalog.sql').read_bytes())
 for _ in range(2):sql((root/'server/migrations/017_player_safety.sql').read_bytes())
 with (out/'sql-tests.log').open('w',encoding='utf-8') as log:
  result=subprocess.run(['go','test','-count=1','-v','-run','TestStoreReview|TestStoreValue|TestPurchase|TestPassSeason|TestAsync|TestNickname','.'],cwd=root/'server/go',env=env,stdout=log,stderr=subprocess.STDOUT)
 assert result.returncode==0,'SQL tests failed; see local log'
 if not a.sql_only:
  with (out/'build.log').open('w') as log:subprocess.run(['go','build','-o',str(out/'server.exe'),'.'],cwd=root/'server/go',env=env,check=True,stdout=log,stderr=subprocess.STDOUT)
  with (out/'server.log').open('w') as log:
   server=subprocess.Popen([str(out/'server.exe'),'-addr',f'127.0.0.1:{httpport}','-db',database],cwd=root/'server/go',env=env,startupinfo=startup,stdout=log,stderr=subprocess.STDOUT)
   for attempt in range(60):
    if server.poll() is not None:raise RuntimeError('Review server exited')
    try:
     with socket.create_connection(('127.0.0.1',httpport),timeout=1):break
    except OSError:time.sleep(.2)
   for height in [850,1408]:
    account=out/f'account-{height}';account.mkdir()
    for mode in ['schedule','cancel']:
     with (out/f'native-{height}-{mode}.log').open('w',encoding='utf-8') as nativeLog:
      result=subprocess.run([sys.executable,'tools/store/run_native_review.py','--exe',a.exe,'--mode',mode,'--height',str(height),'--upstream',f'http://127.0.0.1:{httpport}','--account',str(account)],cwd=root,env=env,stdout=nativeLog,stderr=subprocess.STDOUT,timeout=180)
     assert result.returncode==0,f'native {height} {mode} failed; see log'
     pending=int(sql(b'SELECT COUNT(*) FROM account WHERE delete_at IS NOT NULL;').decode().strip())
     assert pending==(1 if mode=='schedule' else 0),(height,mode,pending)
     state['results'].append(dict(height=height,mode=mode,status='passed',sql_pending=pending));print('PASS native + SQL account deletion',height,mode,flush=True)
 state['status']='passed'
finally:
 if server and server.poll() is None:server.terminate();server.wait(10)
 if created:subprocess.run(['docker','stop',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 for attempt in range(25):
  state['container_removed']=subprocess.run(['docker','inspect',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE).returncode!=0
  if state['container_removed']:break
  time.sleep(.2)
 (out/'summary.json').write_text(json.dumps(state,indent=2)+'\n',encoding='utf-8')
print(out/'summary.json')
