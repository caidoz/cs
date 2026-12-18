"""Deploy the tested surprise-siege build without resets or test logins in production."""
from pathlib import Path
import argparse,datetime,hashlib,json,os,secrets,shlex,subprocess
import paramiko

p=argparse.ArgumentParser();p.add_argument('--key',required=True);p.add_argument('--qa',type=Path,required=True);p.add_argument('--apply',action='store_true');a=p.parse_args()
root=Path(__file__).resolve().parents[2]
qa=json.loads(a.qa.read_text(encoding='utf-8'));assert qa['status']=='passed' and len(qa['checks'])>=15
tag='siege-'+datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=9))).strftime('%Y%m%d-%H%M%S')+'-'+secrets.token_hex(3)
out=root/'output'/tag;out.mkdir();env=os.environ.copy();env.update(GOOS='linux',GOARCH='amd64',CGO_ENABLED='0')
with (out/'build.log').open('w') as log:
 subprocess.run(['go','test','./...'],cwd=root/'server/go',check=True,stdout=log,stderr=subprocess.STDOUT)
 subprocess.run(['go','build','-trimpath','-buildvcs=false','-ldflags=-s -w','-o',str(out/'insamd'),'.'],cwd=root/'server/go',env=env,check=True,stdout=log,stderr=subprocess.STDOUT)
payload={'insamd':(out/'insamd').read_bytes(),'025_siege_encounter.sql':(root/'server/migrations/025_siege_encounter.sql').read_bytes()}
config={'tag':tag,'apply':a.apply,'files':{n:hashlib.sha256(b).hexdigest() for n,b in payload.items()}}
(out/'manifest.json').write_text(json.dumps(dict(config,qa=str(a.qa)),indent=2),encoding='utf-8')
program=r'''
import pathlib,subprocess,json,hashlib,os,sys,shutil,gzip,time,urllib.request,urllib.error
c=json.loads(sys.stdin.readline())
def cmd(args,**kw):return subprocess.run(args,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE,**kw).stdout.decode().strip()
def digest(p):return hashlib.sha256(pathlib.Path(p).read_bytes()).hexdigest()
def scalar(sql):return cmd(['mysql','insam','-N','-e',sql])
def probe(path,post=False):
 req=urllib.request.Request('http://127.0.0.1:8080'+path,data=b'{"action":"encounter"}' if post else None,headers={'Content-Type':'application/json'})
 try:
  with urllib.request.urlopen(req,timeout=10) as r:return r.status
 except urllib.error.HTTPError as e:return e.code
binary=pathlib.Path('/opt/insam/insamd');env=pathlib.Path('/etc/insam/insamd.env')
r={'tag':c['tag'],'production_changed':False,'schema_before':int(scalar('SELECT MAX(version) FROM schema_version')),'previous_binary_sha256':digest(binary),'env_sha256':digest(env),'players_before':int(scalar('SELECT COUNT(*) FROM player'))}
assert r['schema_before'] in (24,25)
assert binary.resolve()==binary and cmd(['systemctl','is-active','insamd'])=='active'
assert r['previous_binary_sha256']==c['expected_previous'] and probe('/healthz')==200
assert shutil.disk_usage('/opt/insam').free>1024**3
if not c['apply']:print(json.dumps(r));sys.exit(0)
stage=pathlib.Path('/home/ubuntu')/c['tag'];backup=pathlib.Path('/opt/insam/deployments')/c['tag']
for n,h in c['files'].items():assert n in ('insamd','025_siege_encounter.sql') and digest(stage/n)==h
backup.mkdir(mode=0o700,parents=True,exist_ok=False);os.chmod(backup,0o700)
shutil.copy2(binary,backup/'insamd.previous');shutil.copy2(env,backup/'insamd.env.previous');os.chmod(backup/'insamd.env.previous',0o600)
dump=subprocess.Popen(['mysqldump','--single-transaction','--routines','--events','--triggers','--hex-blob','insam'],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
with gzip.open(backup/'database.sql.gz','wb') as f:shutil.copyfileobj(dump.stdout,f,1024*1024)
assert dump.wait()==0 and (backup/'database.sql.gz').stat().st_size>0;os.chmod(backup/'database.sql.gz',0o600)
r['backup_path']=str(backup);installed=False
try:
 cmd(['mysql','insam'],input=(stage/'025_siege_encounter.sql').read_bytes())
 assert int(scalar('SELECT MAX(version) FROM schema_version'))==25
 fresh=binary.with_name('insamd.'+c['tag']+'.next');shutil.copyfile(stage/'insamd',fresh);os.chmod(fresh,0o755);os.replace(fresh,binary);installed=True
 cmd(['systemctl','restart','insamd'])
 for _ in range(40):
  try:
   if probe('/healthz')==200:break
  except OSError:pass
  time.sleep(.25)
 else:raise RuntimeError('health check failed')
 assert probe('/v1/async-siege',True)==401
 assert probe('/admin/')==401
 assert digest(env)==r['env_sha256']
 assert int(scalar('SELECT COUNT(*) FROM player'))>=r['players_before']
 assert scalar("SELECT COUNT(*) FROM information_schema.tables WHERE table_schema='insam' AND table_name IN ('siege_encounter','siege_economy','siege_settlement')")=='3'
 r.update(production_changed=True,schema_after=25,binary_sha256=digest(binary),service=cmd(['systemctl','is-active','insamd']),health=200,async_auth=401,admin_auth=401,env_unchanged=True,players_after=int(scalar('SELECT COUNT(*) FROM player')),test_accounts_created=False)
except BaseException:
 if installed:
  shutil.copyfile(backup/'insamd.previous',binary);os.chmod(binary,0o755);cmd(['systemctl','restart','insamd'])
 raise
print(json.dumps(r))
'''
client=paramiko.SSHClient();client.load_system_host_keys(str(Path.home()/'.ssh/known_hosts'));client.connect('13.125.210.117',username='ubuntu',pkey=paramiko.PKey.from_path(Path(a.key)),look_for_keys=False,allow_agent=False,timeout=15)
try:
 _,probe,err=client.exec_command('sha256sum /opt/insam/insamd',timeout=15);config['expected_previous']=probe.read().decode().split()[0];assert probe.channel.recv_exit_status()==0
 if a.apply:
  with client.open_sftp() as sftp:
   remote='/home/ubuntu/'+tag;sftp.mkdir(remote,0o700)
   for n,data in payload.items():
    with sftp.open(remote+'/'+n,'wb') as f:f.write(data)
    sftp.chmod(remote+'/'+n,0o600)
 runner='import sys,json;exec(json.loads(sys.stdin.readline()))'
 stdin,stdout,stderr=client.exec_command('sudo -n python3 -c '+shlex.quote(runner),timeout=240);stdin.write(json.dumps(program)+'\n'+json.dumps(config)+'\n');stdin.flush();stdin.channel.shutdown_write()
 result=stdout.read().decode();error=stderr.read().decode();code=stdout.channel.recv_exit_status()
 (out/'result.json').write_text(result,encoding='utf-8');(out/'stderr.log').write_text(error,encoding='utf-8');assert code==0,error[-1500:]
 print(result);print(out/'result.json')
finally:client.close()
