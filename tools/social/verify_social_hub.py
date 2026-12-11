"""Disposable MariaDB and authenticated native social hub integration."""
from pathlib import Path
import argparse,itertools,json,os,re,secrets,socket,subprocess,sys,threading,time,urllib.request,urllib.error,uuid,zlib
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer

p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.social-hub.exe');p.add_argument('--sql-only',action='store_true');p.add_argument('--repeat-concurrency',type=int,default=1);p.add_argument('--test-filter',default='TestSocial');p.add_argument('--languages',type=int,nargs='+',default=[0]);p.add_argument('--heights',type=int,nargs='+',default=[850,1408]);p.add_argument('--claim-fault',choices=['none','drop-after','drop-before','delayed-ack'],default='none');p.add_argument('--clock-only',action='store_true');p.add_argument('--daily-cap-only',action='store_true');p.add_argument('--native-dump',type=Path);p.add_argument('--native-profile',type=Path);p.add_argument('--pagination-only',action='store_true');a=p.parse_args()
assert 1 <= a.repeat_concurrency <= 2000
assert all(0<=v<12 for v in a.languages) and all(850<=v<=1600 for v in a.heights)
assert not a.pagination_only or (not a.sql_only and not a.clock_only and not a.daily_cap_only and a.claim_fault=='none')
assert not a.clock_only or (not a.sql_only and a.claim_fault=='none' and len(a.languages)*len(a.heights)==1)
assert not a.daily_cap_only or (not a.sql_only and not a.clock_only and a.claim_fault=='none' and len(a.languages)*len(a.heights)==1)
root=Path(__file__).resolve().parents[2];out=root/'output/social-hub'/('sql-'+str(time.time_ns()));out.mkdir(parents=True)
def port():
 with socket.socket() as s:s.bind(('127.0.0.1',0));return s.getsockname()[1]
dbport,httpport=port(),port();container='cs-social-hub-'+secrets.token_hex(4);database='qa_social_hub';password=secrets.token_hex(24)
env={k:v for k,v in os.environ.items() if not k.startswith(('INSAM_','CS_'))}
env.update(MARIADB_ROOT_PASSWORD=password,MYSQL_PWD=password,MARIADB_DATABASE=database,INSAM_DSN=f'root:{password}@tcp(127.0.0.1:{dbport})/{database}?parseTime=true&charset=utf8mb4',INSAM_TEST_DSN=f'root:{password}@tcp(127.0.0.1:{dbport})/{database}?parseTime=true&charset=utf8mb4',INSAM_TOKEN_KEY=secrets.token_hex(32),PYTHONIOENCODING='utf-8')
for fixture,key in [(a.native_dump,'INSAM_TEST_DUMP'),(a.native_profile,'CS_QA_ASYNC_PROFILE')]:
 if fixture:
  fixture=fixture.resolve();assert fixture.is_relative_to(root/'output') and fixture.is_file(),'Only isolated output fixtures are allowed'
  env[key]=str(fixture)
complete_sql = a.sql_only and a.test_filter == '.' and a.native_dump and a.native_profile
if complete_sql:
 env.update(CS_TEST_STORE_REVIEW='1',CS_TEST_STORE_CATALOG='1')
created=False;server=None;proxy=None;fault_state={'armed':False};fault_lock=threading.Lock()
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
def sql(raw):return subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',container,'mariadb','-N','-uroot',database],input=raw,env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE).stdout
def api(path,data,token=None):
 raw=json.dumps(data).encode() if isinstance(data,dict) else data.encode();headers={'Content-Type':'application/json'}
 if token:headers['Authorization']='Bearer '+token
 with urllib.request.urlopen(urllib.request.Request(f'http://127.0.0.1:{httpport}'+path,data=raw,headers=headers),timeout=30) as r:
  body=r.read().decode();return json.loads(body) if body.startswith('{') else body
try:
 subprocess.run(['docker','run','--rm','-d','--name',container,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE','-p',f'127.0.0.1:{dbport}:3306','mariadb:10.11.11'],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);created=True
 startup_deadline=time.monotonic()+180
 while time.monotonic()<startup_deadline:
  try:sql(b'SELECT 1;');break
  except subprocess.CalledProcessError:time.sleep(1)
 else:
  logs=subprocess.run(['docker','logs',container],stdout=subprocess.PIPE,stderr=subprocess.STDOUT).stdout
  (out/'docker-startup.log').write_bytes(logs)
  raise TimeoutError('isolated SQL startup; see '+str(out/'docker-startup.log'))
 sql((root/'server/schema.sql').read_bytes())
 if complete_sql:sql((root/'server/catalog.sql').read_bytes())
 for _ in range(2):
  for migration in ['018_social_hub.sql','019_social_help_clock.sql','020_social_profile_picture.sql']:sql((root/'server/migrations'/migration).read_bytes())
 with (out/'sql-tests.log').open('w',encoding='utf8') as log:r=subprocess.run(['go','test','-count=1','-v','-run',a.test_filter,'.'],cwd=root/'server/go',env=env,stdout=log,stderr=subprocess.STDOUT)
 assert r.returncode==0,'SQL social tests failed: '+str(out/'sql-tests.log')
 assert '=== RUN ' in (out/'sql-tests.log').read_text(encoding='utf8'),'Test filter matched no tests'
 if a.repeat_concurrency>1:
  with (out/'concurrency-stress.log').open('w',encoding='utf8') as log:
   r=subprocess.run(['go','test','-timeout','2h','-count',str(a.repeat_concurrency),'-v','-run','^TestSocialConcurrentSendBudgetAndHelpSlots$','.'],cwd=root/'server/go',env=env,stdout=log,stderr=subprocess.STDOUT)
  assert r.returncode==0,'SQL concurrency stress failed: '+str(out/'concurrency-stress.log')
 print('PASS isolated SQL social checks:',a.test_filter,flush=True)
 if not a.sql_only:
  with (out/'server-build.log').open('w') as log:subprocess.run(['go','build','-o',str(out/'server.exe'),'.'],cwd=root/'server/go',check=True,stdout=log,stderr=log)
  log=(out/'server.log').open('w');server=subprocess.Popen([str(out/'server.exe'),'-addr',f'127.0.0.1:{httpport}','-db',database],cwd=root/'server/go',env=env,startupinfo=startup,stdout=log,stderr=log)
  for _ in range(60):
   if server.poll() is not None:raise RuntimeError('isolated server exited')
   try:
    with socket.create_connection(('127.0.0.1',httpport),timeout=1):break
   except OSError:time.sleep(.2)
  source=root/'output/boss-demo-20261208-181448/debug-party-account/serverdb.dat';assert source.is_file()
  sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
  header,tables=parse(source)
  def account(index):
   key=str(uuid.uuid4());reply=api('/v1/login',key);uid=int(re.search(r'^#user\t(\d+)',reply,re.M)[1]);token=re.search(r'^#token\t(.+)',reply,re.M)[1]
   body=f'#insamdb\t1\n#schema\t11\n#user\t{uid}\n#revision\t0\n#written\t{header["written"]}\n'
   for table,cols,rows in tables:
    if table=='local_mail':continue
    converted=[]
    for row in rows:
     values=row.split('\t')
     if 'user_id' in cols:values[cols.index('user_id')]=str(uid)
     if table=='player':values[cols.index('revision')]='0'
     converted.append('\t'.join(values))
    body+='\n#table\t'+table+'\n#cols\t'+'\t'.join(cols)+'\n#rows\t'+str(len(converted))+'\n'+''.join(v+'\n' for v in converted)
   body+='#end\t%08x\n'%(zlib.crc32(body.encode())&0xffffffff);api('/v1/nickname',{'action':'claim','name':f'소셜성주{index}','locale':'ko'},token);api('/v1/save',body,token)
   folder=out/f'user-{index}'/'debug-social-account';folder.mkdir(parents=True);(folder/'guestkey.txt').write_text(key);(folder/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf8')
   return dict(id=uid,token=token,folder=folder)
  u,v=account(1),account(2)
  def social(user,action,**more):return api('/v1/social',dict(action=action,**more),user['token'])
  social(u,'friend_request',target=v['id']);social(v,'friend_accept',target=u['id']);social(v,'gift_send',target=u['id']);social(u,'guild_create',text='별빛성단');guild=social(u,'status')['guild']['id'];social(v,'guild_join',id=guild);social(v,'help_request')
  if a.clock_only:
   social(u,'help_request');now=social(u,'status')['now'];last=int(now)-28800+120
   sql(f'UPDATE social_help_clock SET last_at={last} WHERE user_id IN ({u["id"]},{v["id"]}); UPDATE social_help_request SET created_at={last},expires_at={last+28800} WHERE guild_id={guild};'.encode())
  if a.daily_cap_only:
   day=(int(social(u,'status')['now'])+9*3600)//86400
   sql(f'UPDATE social_daily SET received=10 WHERE user_id={u["id"]} AND day={day};'.encode())
  if a.pagination_only:
   for index in range(50):
    login=api('/v1/login',str(uuid.uuid4()));uid=int(re.search(r'^#user\t(\d+)',login,re.M)[1])
    # Explicit relationship/display fixtures, not naturally acquired friends.
    sql(f"INSERT INTO player(user_id,nickname) VALUES({uid},'PageFriend{index:02d}'); INSERT INTO social_friend(a,b,requested_by,accepted,created_at) VALUES({min(uid,u['id'])},{max(uid,u['id'])},{u['id']},1,1); INSERT INTO social_gift(receipt,sender,receiver,gold,energy,created_at,expires_at) VALUES('P:{uid}:{u['id']}',{uid},{u['id']},50,1,UNIX_TIMESTAMP(),UNIX_TIMESTAMP()+604800);".encode())
   ids=[];cursor=0
   while True:
    view=social(u,'friends',cursor=cursor);ids.extend(p['id'] for p in view['people']);cursor=view['next']
    if not cursor:break
   assert len(ids)==51
   (u['folder']/'pager-expected.txt').write_text('\n'.join(map(str,ids))+'\n',encoding='utf8')
   ids=[];cursor=0
   while True:
    view=social(u,'friends',scope='gifts',cursor=cursor);ids.extend(g['id'] for g in view['gifts']);cursor=view['gifts_next']
    if not cursor:break
   assert len(ids)==51
   (u['folder']/'pager-gifts-expected.txt').write_text('\n'.join(map(str,ids))+'\n',encoding='utf8')
  native_url=f'http://127.0.0.1:{httpport}'
  if a.claim_fault!='none':
   class Forward(BaseHTTPRequestHandler):
    def log_message(self,*args):pass
    def do_GET(self):self.forward()
    def do_POST(self):self.forward()
    def forward(self):
     raw=self.rfile.read(int(self.headers.get('Content-Length','0')));inject=False
     if self.path=='/v1/social':
      with fault_lock:
       if json.loads(raw).get('action')=='claim' and fault_state['armed']:fault_state['armed']=False;inject=True
     def drop():
      self.close_connection=True
      try:self.connection.shutdown(socket.SHUT_RDWR)
      except OSError:pass
      self.connection.close()
     if inject and a.claim_fault=='drop-before':
      with (out/'fault-events.jsonl').open('a') as f:f.write(json.dumps(dict(fault=a.claim_fault,committed=False))+'\n')
      drop();return
     req=urllib.request.Request(f'http://127.0.0.1:{httpport}'+self.path,data=raw if self.command=='POST' else None,headers={k:v for k,v in self.headers.items() if k.lower() in ('authorization','content-type')},method=self.command)
     try:
      with urllib.request.urlopen(req,timeout=30) as r:status=r.status;body=r.read();content_type=r.headers.get('Content-Type','application/octet-stream')
     except urllib.error.HTTPError as e:status=e.code;body=e.read();content_type=e.headers.get('Content-Type','application/json')
     if inject:
      assert status==200,'Claim fault requires a successful real server commit'
      with (out/'fault-events.jsonl').open('a') as f:f.write(json.dumps(dict(fault=a.claim_fault,committed=True))+'\n')
      if a.claim_fault=='drop-after':drop();return
      time.sleep(2)
     self.send_response(status);self.send_header('Content-Type',content_type);self.send_header('Content-Length',str(len(body)));self.end_headers();self.wfile.write(body)
   proxy=ThreadingHTTPServer(('127.0.0.1',0),Forward);threading.Thread(target=proxy.serve_forever,daemon=True).start();native_url=f'http://127.0.0.1:{proxy.server_port}'
  for case,(language,height) in enumerate(itertools.product(a.languages,a.heights)):
   # A fresh pending gift per viewport, with a server-clock day receipt fixture.
   if case and not a.pagination_only:
    sql(b"UPDATE social_daily SET day=day-1 ORDER BY user_id,day; UPDATE social_gift SET receipt=CONCAT('Q:',id,':',UUID()); UPDATE social_help_request SET created_at=created_at-28800,expires_at=expires_at-28800; UPDATE social_help_clock SET last_at=last_at-28800;")
    social(v,'gift_send',target=u['id']);social(v,'help_request')
   for mode in (['pagination'] if a.pagination_only else ['clock'] if a.clock_only else ['cap'] if a.daily_cap_only else ['1','restart']):
    dest=out/(f'native-{height}'+(f'-lang-{language}' if language else '')+('-restart' if mode=='restart' else ''));dest.mkdir();trace=dest/'phases.log';trace.write_text('')
    if mode=='1':fault_state['armed']=a.claim_fault!='none'
    child={k:value for k,value in env.items() if not k.startswith('CS_')};child.update(CS_QA_ACCOUNT_PATH=u['folder'].as_posix()+'/',CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_SOCIAL_HUB_REVIEW=mode,CS_SOCIAL_REVIEW_URL=native_url,CS_QA_NET_POINTER_BOOT='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_SOCIAL_REVIEW_LANGUAGE=str(language),CS_SOCIAL_CLAIM_FAULT=a.claim_fault)
    with (dest/'native.log').open('w',encoding='utf8') as nativeLog:
     proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=child,startupinfo=startup,stdout=nativeLog,stderr=nativeLog)
     try:
      deadline=time.monotonic()+240
      while time.monotonic()<deadline:
       text=trace.read_text(encoding='utf8');assert 'FAIL' not in text,text
       if 'DONE social hub review' in text:break
       assert proc.poll() is None,'native exited';time.sleep(.2)
      else:raise TimeoutError(text)
     finally:
      if proc.poll() is None:proc.terminate()
      proc.wait(timeout=15)
    native_text=(dest/'native.log').read_text(encoding='utf8',errors='replace')
    assert not any(marker in native_text for marker in ('ERROR: AddressSanitizer','SUMMARY: AddressSanitizer','AddressSanitizer:DEADLYSIGNAL','Assert failed:')),'Native diagnostic failure: '+str(dest/'native.log')
    assert not fault_state['armed'],'Expected claim fault was not exercised'
    print('PASS actual Core social flow',height,mode,'language',language,'fault',a.claim_fault,flush=True)
 summary=dict(passed=True,sql=True,native=not a.sql_only,concurrency_repeats=a.repeat_concurrency,languages=a.languages,heights=a.heights,claim_fault=a.claim_fault,shortened_request_deadline_fixture=a.clock_only,saturated_daily_quota_fixture=a.daily_cap_only,pagination_relationship_fixture=a.pagination_only,scope='isolated loopback MariaDB/native desktop; funded historical source; language and daily-receipt fixtures; no live writes or natural acquisition claim')
 (out/'summary.json').write_text(json.dumps(summary,indent=2),encoding='utf8');print(out,flush=True)
finally:
 if proxy is not None:proxy.shutdown();proxy.server_close()
 if server is not None:
  server.terminate();server.wait(timeout=15)
 if created:
  # Retain startup/connection diagnostics before removing the disposable DB.
  # Inspect only runtime state; the full container config contains credentials.
  logs=subprocess.run(['docker','logs','--tail','300',container],stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
  (out/'database.log').write_bytes(logs.stdout)
  runtime=subprocess.run(['docker','inspect','--format','{{json .State}}',container],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  (out/'database-state.json').write_bytes(runtime.stdout)
  subprocess.run(['docker','rm','-f',container],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
