"""Disposable loopback SQL roundtrip of naturally accumulated early clock bytes."""
from pathlib import Path
import argparse,json,os,secrets,socket,subprocess,sys,time
root=Path(__file__).resolve().parents[2];default_out=root/'output/qa-autonomous-5h-20261207';records=[]
p=argparse.ArgumentParser();p.add_argument('--source',type=Path,default=default_out/'clock-idle/1796582499700632100/account');p.add_argument('--label',default='clock-sql');p.add_argument('--exe',default='cs.qa5h.boundary.exe');p.add_argument('--output',type=Path,default=default_out);p.add_argument('--journey',action='store_true');a=p.parse_args()
out=a.output.resolve();assert out.is_relative_to(root/'output');out.mkdir(parents=True,exist_ok=True)
assert a.label.replace('-','').isalnum();prefix=a.label
name='cs-qa5h-clock-'+secrets.token_hex(3);database='qa_early_clock';dbport=33347;httpport=18117
for port in (dbport,httpport):
 with socket.socket() as probe:probe.bind(('127.0.0.1',port))
env=os.environ.copy();password=secrets.token_hex(24);env['MARIADB_ROOT_PASSWORD']=password;env['MYSQL_PWD']=password
env['INSAM_DSN']=f'root:{password}@tcp(127.0.0.1:{dbport})/{database}?parseTime=true&charset=utf8mb4';env['INSAM_TOKEN_KEY']=secrets.token_hex(32);env['PYTHONIOENCODING']='utf-8'
meta=dict(container=name,database=database,db_port=dbport,http_port=httpport,status='starting',scope='Disposable loopback SQL; isolated test identity rebound. No production credentials or accounts.')
server=None;created=False
try:
 subprocess.run(['docker','run','--rm','-d','--name',name,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE='+database,'-p',f'127.0.0.1:{dbport}:3306','mariadb:10.11.11'],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);created=True
 for attempt in range(60):
  r=subprocess.run(['docker','exec','-e','MYSQL_PWD',name,'mariadb','--protocol=TCP','-h127.0.0.1','-uroot',database,'-e','SELECT 1'],env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  if r.returncode==0:break
  time.sleep(1)
 else:raise RuntimeError('Disposable SQL readiness timeout')
 subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',name,'mariadb','-uroot',database],env=env,input=(root/'server/schema.sql').read_bytes(),check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 with (out/(prefix+'-build.log')).open('w') as log:subprocess.run(['go','build','-o',str(out/'qa-clock-server.exe'),'.'],cwd=root/'server/go',check=True,stdout=log,stderr=subprocess.STDOUT)
 with (out/(prefix+'-server.log')).open('w') as log:
  server=subprocess.Popen([str(out/'qa-clock-server.exe'),'-addr',f'127.0.0.1:{httpport}','-db',database],cwd=root/'server/go',env=env,stdout=log,stderr=subprocess.STDOUT)
  for attempt in range(40):
   if server.poll() is not None:raise RuntimeError('QA server exited')
   try:
    with socket.create_connection(('127.0.0.1',httpport),timeout=1):break
   except OSError:time.sleep(.5)
  else:raise RuntimeError('QA HTTP readiness timeout')
  source=a.source.resolve();assert (source/'serverdb.dat').is_file()
  for height in (850,1408):
   meta.update(active=height,completed=records,source=str(source));(out/(prefix+'-state.json')).write_text(json.dumps(meta,indent=2))
   with (out/f'{prefix}-profile-{height}.log').open('w',encoding='utf-8') as stream:
    cmd=[sys.executable,'tools/lobby/verify_native_sql_profile.py','--exe',a.exe,'--account',str(source),'--upstream',f'http://127.0.0.1:{httpport}','--height',str(height),'--label',prefix,'--early-clock']
    if a.journey:cmd+=['--journey']
    r=subprocess.run(cmd,cwd=root,env=env,stdout=stream,stderr=subprocess.STDOUT)
   records.append(dict(height=height,exit_code=r.returncode));print('SQL clock',height,r.returncode,flush=True)
  meta.update(status='passed' if all(r['exit_code']==0 for r in records) else 'failed',active=None,completed=records)
finally:
 if server and server.poll() is None:server.terminate();server.wait(timeout=10)
 if created:
  subprocess.run(['docker','stop',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  for attempt in range(25):
   meta['container_removed']=subprocess.run(['docker','inspect',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE).returncode!=0
   if meta['container_removed']:break
   time.sleep(.2)
 (out/(prefix+'-state.json')).write_text(json.dumps(meta,indent=2))
