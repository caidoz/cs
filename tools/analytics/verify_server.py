"""Disposable local SQL only; never reads a production DSN or sends real grants."""
from pathlib import Path
import json,os,secrets,socket,subprocess,time
root=Path(__file__).resolve().parents[2]
out=root/'output/funnel'/('sql-'+str(time.time_ns()));out.mkdir(parents=True)
with socket.socket() as sock:sock.bind(('127.0.0.1',0));port=sock.getsockname()[1]
name='cs-funnel-'+secrets.token_hex(4);database='qa_funnel';password=secrets.token_hex(24)
env=os.environ.copy();env.update(MARIADB_ROOT_PASSWORD=password,MYSQL_PWD=password,MARIADB_DATABASE=database,INSAM_TEST_DSN=f'root:{password}@tcp(127.0.0.1:{port})/{database}?parseTime=true&charset=utf8mb4')
created=False;passed=False
try:
    subprocess.run(['docker','run','--rm','-d','--name',name,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE','-p',f'127.0.0.1:{port}:3306','mariadb:10.11.11'],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);created=True
    for _ in range(180):
        result=subprocess.run(['docker','exec','-e','MYSQL_PWD',name,'mariadb','-uroot',database,'-e','SELECT 1'],env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
        if result.returncode==0:break
        time.sleep(1)
    else:raise TimeoutError('isolated SQL readiness')
    for source in ('schema.sql','migrations/021_funnel.sql'):
        subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',name,'mariadb','-uroot',database],input=(root/'server'/source).read_bytes(),env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    with (out/'tests.log').open('w') as log:
        result=subprocess.run(['go','test','-v','-count=3','-run','^Test(Funnel|Admin)','./...'],cwd=root/'server/go',env=env,stdout=log,stderr=subprocess.STDOUT)
    assert result.returncode==0,str(out/'tests.log')
    passed=True;print('PASS 3 repeated real SQL runs: concurrent idempotency, cooldown, preserved wallet/revision, retention, deletion, authoritative ledger, admin routes/auth, KPI cache and bounded request/report inputs')
finally:
    if created:subprocess.run(['docker','stop',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
    (out/'summary.json').write_text(json.dumps(dict(passed=passed,scope=__doc__,repeated_runs=3),indent=2),encoding='utf-8')
print(out)
