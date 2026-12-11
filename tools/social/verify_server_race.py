"""Full server SQL suite under Go's race detector in two disposable containers.

Only server sources and named QA fixture files are mounted read-only. Production
credentials, settings and databases are never loaded or contacted.
"""
from pathlib import Path
import json,os,secrets,subprocess,time
root=Path(__file__).resolve().parents[2]
out=root/'output/server-race'/str(time.time_ns());out.mkdir(parents=True)
database='qa_server_race';tag=secrets.token_hex(5);db='cs-server-race-db-'+tag;runner='cs-server-race-go-'+tag
password=secrets.token_hex(24)
env={k:v for k,v in os.environ.items() if not k.startswith(('INSAM_','CS_','GOOGLE_','APPLE_'))}
env.update(MARIADB_ROOT_PASSWORD=password,MYSQL_PWD=password,MARIADB_DATABASE=database,
 INSAM_TEST_DSN=f'root:{password}@tcp(127.0.0.1:3306)/{database}?parseTime=true&charset=utf8mb4',
 INSAM_TEST_DUMP='/fixtures/native.dat',CS_QA_ASYNC_PROFILE='/fixtures/profile.json',CS_TEST_STORE_REVIEW='1',CS_TEST_STORE_CATALOG='1')
fixtures={root/'output/boss-demo-20261208-181448/debug-party-account/serverdb.dat':'native.dat',root/'output/async-siege/sql-1796636123739338300/user-1/publish-1796636189500569400/profile.json':'profile.json'}
assert all(p.is_file() and p.resolve().is_relative_to(root/'output') for p in fixtures)
def run(args,**kwargs):return subprocess.run(args,env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,**kwargs)
def sql(raw):return run(['docker','exec','-i','-e','MYSQL_PWD',db,'mariadb','-uroot',database],input=raw)
state={'scope':'Isolated Linux/amd64 Go race + real SQL; payment verifier test doubles; not real payments','status':'starting','output':str(out)}
created=False
try:
 run(['docker','run','--rm','-d','--name',db,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE','mariadb:10.11.11']);created=True
 for _ in range(120):
  try:sql(b'SELECT 1');break
  except subprocess.CalledProcessError:time.sleep(1)
 else:raise TimeoutError('race SQL readiness')
 sql((root/'server/schema.sql').read_bytes());sql((root/'server/catalog.sql').read_bytes())
 for _ in range(2):
  for path in sorted((root/'server/migrations').glob('*.sql')):
   if 15<=int(path.name[:3])<=20:sql(path.read_bytes())
 command=['docker','run','--rm','--name',runner,'--network','container:'+db,'--cpus','4','--memory','4g','--mount','type=bind,source='+str(root/'server/go')+',target=/src,readonly','--mount','type=bind,source='+str(root/'server/migrations')+',target=/migrations,readonly','-w','/src']
 for p,name in fixtures.items():command+=['--mount','type=bind,source='+str(p)+',target=/fixtures/'+name+',readonly']
 for key in ['INSAM_TEST_DSN','INSAM_TEST_DUMP','CS_QA_ASYNC_PROFILE','CS_TEST_STORE_REVIEW','CS_TEST_STORE_CATALOG']:command+=['-e',key]
 command+=['-e','CGO_ENABLED=1','golang:1.22.12-bookworm','go','test','-race','-count=1','-timeout=20m','-v','.']
 with (out/'race.log').open('w',encoding='utf8') as log:
  result=subprocess.run(command,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=1800)
 text=(out/'race.log').read_text(encoding='utf8');state.update(exit_code=result.returncode,passed=text.count('--- PASS:'),skipped=text.count('--- SKIP:'),race_warnings=text.count('WARNING: DATA RACE'),status='passed' if result.returncode==0 else 'failed')
 assert result.returncode==0 and not state['skipped'] and not state['race_warnings'],'See '+str(out/'race.log')
except Exception as error:
 state.update(status='failed',error_type=type(error).__name__)
 raise
finally:
 run_result=subprocess.run(['docker','rm','-f',runner],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 if created:
  diagnostics=subprocess.run(['docker','logs','--tail','300',db],stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
  (out/'database.log').write_bytes(diagnostics.stdout)
  subprocess.run(['docker','stop',db],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 for _ in range(30):
  state['containers_removed']=all(subprocess.run(['docker','inspect',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE).returncode!=0 for name in (db,runner))
  if state['containers_removed']:break
  time.sleep(.2)
 (out/'summary.json').write_text(json.dumps(state,indent=2))
print('PASS full server race detector, zero skips; '+str(out),flush=True)
