"""Disposable Go/MariaDB authority and cold native checks for journey flags."""
from pathlib import Path
import argparse,json,os,secrets,socket,subprocess,sys,time
p=argparse.ArgumentParser();p.add_argument('--source',type=Path,required=True);p.add_argument('--exe',default='cs.growth-journey.exe');a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output') and (source/'serverdb.dat').is_file()
out=root/'output/growth-journey'/('sql-'+str(time.time_ns()));out.mkdir(parents=True)
def port():
 with socket.socket() as probe:probe.bind(('127.0.0.1',0));return probe.getsockname()[1]
dbport,httpport=port(),port();name='cs-growth-journey-'+secrets.token_hex(4);database='qa_growth_journey'
env=os.environ.copy();password=secrets.token_hex(24);env.update(MARIADB_ROOT_PASSWORD=password,MYSQL_PWD=password,MARIADB_DATABASE=database,INSAM_DSN=f'root:{password}@tcp(127.0.0.1:{dbport})/{database}?parseTime=true&charset=utf8mb4',INSAM_TOKEN_KEY=secrets.token_hex(32),PYTHONIOENCODING='utf-8')
server=None;created=False;results=[];state=dict(container=name,scope='Disposable loopback SQL. Day/crew fixtures are not natural acquisition, device or retention certification.')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
try:
 subprocess.run(['docker','run','--rm','-d','--name',name,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE','-p',f'127.0.0.1:{dbport}:3306','mariadb:10.11.11'],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);created=True
 for attempt in range(180):
  r=subprocess.run(['docker','exec','-e','MYSQL_PWD',name,'mariadb','--protocol=TCP','-h127.0.0.1','-uroot',database,'-e','SELECT 1'],env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  if r.returncode==0:break
  time.sleep(1)
 else:raise RuntimeError('SQL readiness timeout')
 subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',name,'mariadb','-uroot',database],env=env,input=(root/'server/schema.sql').read_bytes(),check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 with (out/'build.log').open('w') as log:subprocess.run(['go','build','-o',str(out/'server.exe'),'.'],cwd=root/'server/go',check=True,stdout=log,stderr=subprocess.STDOUT)
 with (out/'server.log').open('w') as log:
  server=subprocess.Popen([str(out/'server.exe'),'-addr',f'127.0.0.1:{httpport}','-db',database],cwd=root/'server/go',env=env,startupinfo=startup,stdout=log,stderr=subprocess.STDOUT)
  for attempt in range(50):
   if server.poll() is not None:raise RuntimeError('QA server exited')
   try:
    with socket.create_connection(('127.0.0.1',httpport),timeout=1):break
   except OSError:time.sleep(.3)
  else:raise RuntimeError('HTTP readiness timeout')
  for height in (850,1408):
   with (out/f'profile-{height}.log').open('w',encoding='utf-8') as stream:
    proc=subprocess.run([sys.executable,'tools/lobby/verify_native_sql_profile.py','--exe',a.exe,'--account',str(source),'--upstream',f'http://127.0.0.1:{httpport}','--height',str(height),'--label','growth-journey-sql-'+str(out.name),'--journey'],cwd=root,env=env,stdout=stream,stderr=subprocess.STDOUT,timeout=300)
   results.append(dict(height=height,returncode=proc.returncode));assert proc.returncode==0,results[-1];print('PASS journey SQL/native',height,flush=True)
 state['status']='passed'
finally:
 if server and server.poll() is None:server.terminate();server.wait(10)
 if created:
  subprocess.run(['docker','stop',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  for attempt in range(25):
   state['container_removed']=subprocess.run(['docker','inspect',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE).returncode!=0
   if state['container_removed']:break
   time.sleep(.2)
 state['results']=results;(out/'summary.json').write_text(json.dumps(state,indent=2),encoding='utf-8')
print(out/'summary.json')
