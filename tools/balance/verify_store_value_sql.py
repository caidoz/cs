"""Own disposable database only; no credentials or live services are read."""
from pathlib import Path
import json,os,secrets,socket,subprocess,time
root=Path(__file__).resolve().parents[2];out=root/'output/store-catalog-audit';out.mkdir(exist_ok=True,parents=True)
with socket.socket() as probe:probe.bind(('127.0.0.1',0));port=probe.getsockname()[1]
name='cs-store-value-'+secrets.token_hex(5);database='qa_store_value';password=secrets.token_hex(24)
env=os.environ.copy();env.update(MARIADB_ROOT_PASSWORD=password,MYSQL_PWD=password,MARIADB_DATABASE=database,INSAM_TEST_DSN=f'root:{password}@tcp(127.0.0.1:{port})/{database}?parseTime=true&charset=utf8mb4',CS_TEST_STORE_CATALOG='1')
created=False;state=dict(scope='Disposable SQL; store verification is a test double, not a real payment.')
def sql(source):
 return subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',name,'mariadb','-uroot',database],env=env,input=source,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
try:
 subprocess.run(['docker','run','--rm','-d','--name',name,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE','-p',f'127.0.0.1:{port}:3306','mariadb:10.11.11'],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);created=True
 for attempt in range(90):
  try:sql(b'SELECT 1;');break
  except subprocess.CalledProcessError:time.sleep(1)
 else:raise RuntimeError('SQL readiness timeout')
 sql((root/'server/schema.sql').read_bytes());sql((root/'server/catalog.sql').read_bytes())
 migration=(root/'server/migrations/016_store_value.sql').read_bytes()
 # Reproduce an old catalog then apply the release migration twice.
 sql(b"UPDATE product_grant SET grant_amount=14000 WHERE product_id='coin_06' AND seq=0;")
 sql(migration);sql(migration)
 with (out/'sql-tests.log').open('w',encoding='utf-8') as log:
  result=subprocess.run(['go','test','-count=1','-v','-run','TestStoreValue|TestPurchaseGrantsOnce|TestPurchaseOnceDifferentOrdersConcurrent|TestPurchaseSeasonPassRenewal|TestPurchaseUnavailableRetainsReceiptAndAssets','.'],cwd=root/'server/go',env=env,stdout=log,stderr=subprocess.STDOUT)
 assert result.returncode==0,'see sql-tests.log'
 state.update(status='passed',migration_replays=2)
finally:
 if created:subprocess.run(['docker','stop',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 for attempt in range(25):
  state['container_removed']=subprocess.run(['docker','inspect',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE).returncode!=0
  if state['container_removed']:break
  time.sleep(.2)
 (out/'sql-summary.json').write_text(json.dumps(state,indent=2)+'\n',encoding='utf-8')
print('PASS actual catalog grants, receipt replay, concurrent ownership, season renewal and unavailable verifier; isolated SQL removed.')
