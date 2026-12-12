"""Deploy the reviewed admin/funnel build to the existing authenticated game service.

No account login/grant fixtures on production. Private key and service secrets never
enter the package/log; DB and env backups stay root-only on the server.
"""
from pathlib import Path
import argparse,datetime,hashlib,json,os,secrets,subprocess,time
import paramiko

p=argparse.ArgumentParser();p.add_argument('--key',required=True);p.add_argument('--apply',action='store_true');a=p.parse_args()
root=Path(__file__).resolve().parents[2]
tag='admin-'+datetime.datetime.now(datetime.timezone(datetime.timedelta(hours=9))).strftime('%Y%m%d-%H%M%S')+'-'+secrets.token_hex(3)
out=root/'output'/tag;out.mkdir()
env=os.environ.copy();env.update(GOOS='linux',GOARCH='amd64',CGO_ENABLED='0')
with (out/'build.log').open('w') as log:
    subprocess.run(['go','build','-trimpath','-buildvcs=false','-ldflags=-s -w','-o',str(out/'insamd'),'.'],cwd=root/'server/go',env=env,stdout=log,stderr=subprocess.STDOUT,check=True)
payload={'insamd':(out/'insamd').read_bytes(),'021_funnel.sql':(root/'server/migrations/021_funnel.sql').read_bytes()}
manifest=dict(tag=tag,files={name:hashlib.sha256(data).hexdigest() for name,data in payload.items()},schema=21,production_changed=False)
(out/'manifest.json').write_text(json.dumps(manifest,indent=2),encoding='utf-8')
client=paramiko.SSHClient();client.load_system_host_keys(str(Path.home()/'.ssh/known_hosts'))
client.connect('13.125.210.117',username='ubuntu',pkey=paramiko.PKey.from_path(Path(a.key)),look_for_keys=False,allow_agent=False,timeout=15)
try:
    program=r'''
import pathlib,subprocess,hashlib,json,os,sys,time,shutil,gzip,urllib.request,urllib.error,base64
config=json.loads(sys.stdin.readline())
def command(args,**kwargs):return subprocess.run(args,stdout=subprocess.PIPE,stderr=subprocess.PIPE,check=True,**kwargs).stdout.decode().strip()
def digest(p):return hashlib.sha256(pathlib.Path(p).read_bytes()).hexdigest()
def runtime_env():
 pid=command(['systemctl','show','insamd','-p','MainPID','--value'])
 return dict(x.split(b'=',1) for x in pathlib.Path('/proc/'+pid+'/environ').read_bytes().split(bytes([0])) if b'=' in x)
result={'tag':config['tag'],'production_changed':False,'schema_before':int(command(['mysql','insam','-N','-e','SELECT MAX(version) FROM schema_version']))}
binary=pathlib.Path('/opt/insam/insamd');envpath=pathlib.Path('/etc/insam/insamd.env')
assert binary.resolve()==binary and result['schema_before'] in (20,21),'Unexpected binary path or schema'
assert command(['systemctl','is-active','insamd'])=='active','Existing service is not active'
result['previous_binary_sha256']=digest(binary);result['env_sha256']=digest(envpath)
assert result['previous_binary_sha256']==config['expected_previous'],'Service binary changed after preflight'
assert len(runtime_env().get(b'KPI_ADMIN_PASSWORD',b''))>=12,'Existing admin password is not configured'
assert shutil.disk_usage('/opt/insam').free>1024**3,'Less than 1GB free disk'
if not config['apply']:
 print(json.dumps(result));sys.exit(0)
stage=pathlib.Path(config['stage']);assert stage.parent==pathlib.Path('/home/ubuntu') and stage.name==config['tag']
for name,expected in config['files'].items():assert name in ('insamd','021_funnel.sql') and digest(stage/name)==expected,'Uploaded artifact hash differs'
backup=pathlib.Path('/opt/insam/deployments')/config['tag'];backup.mkdir(mode=0o700,parents=True,exist_ok=False);os.chmod(backup,0o700)
shutil.copy2(binary,backup/'insamd.previous');shutil.copy2(envpath,backup/'insamd.env.previous');os.chmod(backup/'insamd.env.previous',0o600)
dump=subprocess.Popen(['mysqldump','--single-transaction','--routines','--events','--triggers','--hex-blob','insam'],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
with gzip.open(backup/'database.sql.gz','wb') as destination:shutil.copyfileobj(dump.stdout,destination,1024*1024)
error=dump.stderr.read();assert dump.wait()==0,'Database backup failed';os.chmod(backup/'database.sql.gz',0o600)
result['backup_path']=str(backup);result['backup_bytes']=(backup/'database.sql.gz').stat().st_size
assert result['backup_bytes']>0
installed=False;start=time.monotonic()
def request(path,authenticated=False,public=False):
 headers={}
 if authenticated:
  password=runtime_env()[b'KPI_ADMIN_PASSWORD']
  headers['Authorization']='Basic '+base64.b64encode(b'admin:'+password).decode()
 target=('https://api.bigpixel.kr' if public else 'http://127.0.0.1:8080')+path
 try:
  with urllib.request.urlopen(urllib.request.Request(target,headers=headers),timeout=12) as response:return response.status,response.read()
 except urllib.error.HTTPError as error:return error.code,error.read()
try:
 command(['mysql','insam'],input=(stage/'021_funnel.sql').read_bytes())
 result['schema_after']=int(command(['mysql','insam','-N','-e','SELECT MAX(version) FROM schema_version']))
 assert result['schema_after']==21
 fresh=binary.with_name('insamd.'+config['tag']+'.next');shutil.copyfile(stage/'insamd',fresh);os.chmod(fresh,0o755);os.replace(fresh,binary);installed=True;result['production_changed']=True
 command(['systemctl','restart','insamd'])
 for attempt in range(30):
  try:
   if request('/healthz')[0]==200:break
  except Exception:pass
  time.sleep(.25)
 else:raise RuntimeError('Service did not become healthy')
 checks={}
 for path in ('/admin/','/admin/kpi','/admin/kpi.json','/admin/funnel.json','/admin/status.json'):
  status,body=request(path);assert status==401,'Anonymous admin route must require authentication: '+path;checks['anonymous '+path]=status
  status,body=request(path,True);assert status==200,'Authenticated admin route failed: '+path;checks['authenticated '+path]=status
  if path=='/admin/':assert b'data-page="retention"' in body and b'ARPPU' in body
  if path=='/admin/status.json':assert json.loads(body)['schema_ready'] is True
 for path in ('/admin/','/admin/kpi.json','/admin/funnel.json','/admin/status.json'):
  status,body=request(path,True,True);assert status==200,'Public HTTPS route failed: '+path;checks['HTTPS '+path]=status
 assert digest(envpath)==result['env_sha256'],'Existing service environment changed'
 result.update(passed=True,checks=checks,binary_sha256=digest(binary),service=command(['systemctl','is-active','insamd']),elapsed_seconds=round(time.monotonic()-start,2))
except Exception as error:
 result.update(passed=False,error=str(error))
 if installed:
  rollback=binary.with_name('insamd.'+config['tag']+'.rollback');shutil.copyfile(backup/'insamd.previous',rollback);os.chmod(rollback,0o755);os.replace(rollback,binary);command(['systemctl','restart','insamd']);result['rolled_back']=True
finally:
 (backup/'result.json').write_text(json.dumps(result,indent=2))
print(json.dumps(result))
'''
    remote='/home/ubuntu/'+tag
    if a.apply:
        with client.open_sftp() as sftp:
            sftp.mkdir(remote,0o700)
            for name,data in payload.items():
                with sftp.open(remote+'/'+name,'wb') as file:file.write(data)
                sftp.chmod(remote+'/'+name,0o600)
    # Python code and config go over encrypted stdin; no service secret in argv/output.
    _,probe,probe_error=client.exec_command('sha256sum /opt/insam/insamd',timeout=15)
    expected=probe.read().decode().split()[0];assert len(expected)==64 and probe.channel.recv_exit_status()==0
    runner="import sys,json; exec(json.loads(sys.stdin.readline()))"
    stdin,stdout,stderr=client.exec_command('sudo -n python3 -c '+__import__('shlex').quote(runner),timeout=180)
    stdin.write(json.dumps(program)+'\n')
    stdin.write(json.dumps(dict(manifest,apply=a.apply,stage=remote,expected_previous=expected))+'\n');stdin.channel.shutdown_write()
    raw=stdout.read().decode();error=stderr.read().decode();code=stdout.channel.recv_exit_status()
    (out/'remote.log').write_text(raw,encoding='utf-8')
    assert code==0,error
    result=json.loads(raw.strip().splitlines()[-1]);(out/'result.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(json.dumps(result,ensure_ascii=False))
    if a.apply:assert result.get('passed'),str(out/'result.json')
finally:client.close()
print(out)
