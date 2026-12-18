"""Two isolated real authenticated accounts, actual Core UI, disposable SQL.

The frozen maximum-castle source has funded gear and shortened historic timers.
This verifies transport and combat, not natural acquisition, retention or ranking.
"""
from pathlib import Path
import argparse,concurrent.futures,copy,hashlib,json,os,re,secrets,socket,subprocess,sys,time,urllib.request,urllib.error,uuid,zlib
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.async-siege.exe');p.add_argument('--height',type=int,default=850);p.add_argument('--skip-fight',action='store_true');p.add_argument('--safety',action='store_true');p.add_argument('--solo-defender',action='store_true',help='Explicit second-account fixture bounds castle ownership to the first 10 and locks support heroes; inventory remains unchanged');p.add_argument('--club-defender',action='store_true',help='Equip a real already-owned wooden club in the second-account fixture; no equipment grant');p.add_argument("--funnel",action="store_true",help="Opt in loopback-only QA analytics and verify the actual native naming batch");a=p.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/async-siege'/('sql-'+str(time.time_ns()));out.mkdir(parents=True)
source=root/'output/qa-continuation-20261207/continuation-decline-1796611387946080100/account';assert (source/'serverdb.dat').is_file()
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def port():
 with socket.socket() as s:s.bind(('127.0.0.1',0));return s.getsockname()[1]
dbport,httpport=port(),port();name='cs-async-siege-'+secrets.token_hex(4);database='qa_async_siege';url=f'http://127.0.0.1:{httpport}'
env=os.environ.copy();password=secrets.token_hex(24);env.update(MARIADB_ROOT_PASSWORD=password,MYSQL_PWD=password,MARIADB_DATABASE=database,INSAM_DSN=f'root:{password}@tcp(127.0.0.1:{dbport})/{database}?parseTime=true&charset=utf8mb4',INSAM_TOKEN_KEY=secrets.token_hex(32),PYTHONIOENCODING='utf-8')
server=None;created=False;checks=[]
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
def post(path,data,token=None,expected=200):
 body=json.dumps(data).encode() if isinstance(data,dict) else data.encode();headers={'Content-Type':'application/json'}
 if token:headers['Authorization']='Bearer '+token
 try:
  with urllib.request.urlopen(urllib.request.Request(url+path,data=body,headers=headers),timeout=30) as r:status=r.status;raw=r.read().decode()
 except urllib.error.HTTPError as e:status=e.code;raw=e.read().decode()
 assert status==expected,(path,status,expected,raw[:250]);return json.loads(raw) if raw.startswith('{') else raw
def api(user,action,expected=200,**values):return post('/v1/async-siege',dict(action=action,**values),user['token'],expected)
def check(ok,message):
 assert ok,message;checks.append(message);print('PASS',message,flush=True)
def newuser(index,named=True):
 key=str(uuid.uuid4());login=post('/v1/login',key);uid=int(re.search(r'^#user\t(\d+)',login,re.M)[1]);token=re.search(r'^#token\t(.+)',login,re.M)[1]
 header,tables=parse(source/'serverdb.dat');body=f'#insamdb\t1\n#schema\t11\n#user\t{uid}\n#revision\t0\n#written\t{header["written"]}\n'
 club=None;club_id=0
 if index==2 and a.club_defender:
  cols,rows=next((c,r) for n,c,r in tables if n=='inventory')
  club=next(v for v in (dict(zip(cols,r.split('\t'))) for r in rows) if v['item_type']=='0' and v['detail']=='0' and int(v['cnt'])>0)
  cols,rows=next((c,r) for n,c,r in tables if n=='inventory_option')
  meta={int(v['slot']):int(v['opt_value']) for v in (dict(zip(cols,r.split('\t'))) for r in rows) if v['item_uid']==club['item_uid']}
  club_id=(meta[128]&0xffffffff)|((meta[129]&0xffffffff)<<32);assert club_id>0
 for table,cols,rows in tables:
  if table=='local_mail':continue
  converted=[]
  for row in rows:
   v=row.split('\t')
   if 'user_id' in cols:v[cols.index('user_id')]=str(uid)
   if table=='player':
    v[cols.index('revision')]='0'
    v[cols.index('heart')]='5000' # Explicit isolated input fixture; do not race natural recovery against ownership checks.
   if index==2 and a.solo_defender:
    if table=='player':v[cols.index('castle')]='9'
    if table=='player_flag' and v[cols.index('flag_kind')]=='6' and int(v[cols.index('flag_idx')])>9:continue
    if table=='player_flag' and v[cols.index('flag_kind')]=='15' and 5<=int(v[cols.index('flag_idx')])<=13:v[cols.index('value')]='0'
   if index==2 and a.club_defender:
    if table=='hero_equip' and v[cols.index('hero_idx')]=='0' and v[cols.index('slot')]=='0':
     for field in ('item_type','detail','grade'):v[cols.index(field)]=club[field]
    if table=='player_flag' and v[cols.index('flag_kind')]=='17' and 0<=int(v[cols.index('flag_idx')])<8:v[cols.index('value')]=str((club_id>>(8*int(v[cols.index('flag_idx')])))&255)
   converted.append('\t'.join(v))
  body+='\n#table\t'+table+'\n#cols\t'+'\t'.join(cols)+'\n#rows\t'+str(len(converted))+'\n'+''.join(row+'\n' for row in converted)
 dump=body+'#end\t%08x\n'%(zlib.crc32(body.encode())&0xffffffff)
 assert '#revision\t1\n' in post('/v1/save',dump,token)
 if named:post('/v1/nickname',dict(action='claim',name=f'QA성주{index}',locale='ko'),token)
 folder=out/f'user-{index}'/'debug-pvp-play-account';folder.mkdir(parents=True);(folder/'guestkey.txt').write_text(key)
 (folder/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
 return dict(id=uid,token=token,folder=folder,index=index)
def native(user,mode,opponent=0):
 dest=out/f'user-{user["index"]}'/f'{mode}-{time.time_ns()}';dest.mkdir();trace=dest/'phases.log';trace.write_text('')
 child={k:v for k,v in os.environ.items() if not k.startswith('CS_')};child.update(CS_QA_ACCOUNT_PATH=user['folder'].as_posix()+'/',CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_ASYNC_SIEGE_REVIEW=mode,CS_ASYNC_SIEGE_OPPONENT=str(opponent),CS_SOCIAL_REVIEW_URL=url,CS_QA_NET_POINTER_BOOT='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_QA_PVP_POLICY='tactical')
 if a.funnel:child['CS_QA_FUNNEL']='1'
 with (dest/'native.log').open('w',encoding='utf-8') as log:
  proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=child,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+(1200 if mode=='fight' else 180)
   while time.monotonic()<deadline:
    text=trace.read_text(encoding='utf-8');assert 'FAIL' not in text,(dest,text)
    if 'DONE async '+('battle' if mode=='fight' else mode) in text:
     if a.funnel and mode=='nickname':
      # Keep the real app alive for its 60-second batch; never call Mark or Flush in the driver.
      observed=query(f"SELECT reached FROM funnel_account WHERE user_id={user['id']}")
      required=(1<<0)|(1<<1)|(1<<2)|(1<<3)
      if not observed or int(observed)&required!=required:time.sleep(.2);continue
     return dest
    assert proc.poll() is None,(dest,proc.returncode)
    time.sleep(.2)
   raise TimeoutError(str(dest))
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(10)
def query(sql):
 r=subprocess.run(['docker','exec','-e','MYSQL_PWD',name,'mariadb','-N','-uroot',database,'-e',sql],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);return r.stdout.decode().strip()
try:
 subprocess.run(['docker','run','--rm','-d','--name',name,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE','-p',f'127.0.0.1:{dbport}:3306','mariadb:10.11.11'],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);created=True
 for _ in range(180):
  r=subprocess.run(['docker','exec','-e','MYSQL_PWD',name,'mariadb','-uroot',database,'-e','SELECT 1'],env=env,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
  if r.returncode==0:break
  time.sleep(1)
 else:
  (out/'sql-readiness-error.txt').write_text(r.stderr.decode(errors='replace').replace(password,'[redacted]'),encoding='utf-8');raise TimeoutError('SQL readiness')
 subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',name,'mariadb','-uroot',database],env=env,input=(root/'server/schema.sql').read_bytes(),check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 if a.funnel:
  testenv=env.copy();testenv['INSAM_TEST_DSN']=env['INSAM_DSN']
  with (out/'funnel-sql-tests.log').open('w') as log:subprocess.run(['go','test','-v','-run','^TestFunnel','./...'],cwd=root/'server/go',env=testenv,check=True,stdout=log,stderr=subprocess.STDOUT)
  check(True,'real SQL funnel dedup cooldown isolation ledger and account deletion tests pass')
 with (out/'build.log').open('w') as log:subprocess.run(['go','build','-o',str(out/'server.exe'),'.'],cwd=root/'server/go',check=True,stdout=log,stderr=subprocess.STDOUT)
 with (out/'server.log').open('w') as log:
  server=subprocess.Popen([str(out/'server.exe'),'-addr',f'127.0.0.1:{httpport}','-db',database],cwd=root/'server/go',env=env,startupinfo=startup,stdout=log,stderr=subprocess.STDOUT)
  for _ in range(50):
   if server.poll() is not None:raise RuntimeError('server exited')
   try:
    with socket.create_connection(('127.0.0.1',httpport),timeout=1):break
   except OSError:time.sleep(.3)
  u,v=newuser(1),newuser(2)
  check(api(u,'list')['opponents']==[],'empty service returns no invented opponents')
  for user in (u,v):
   result=native(user,'publish');user['profile']=json.loads((result/'profile.json').read_text(encoding='utf-8'));check(api(user,'list')['registered'],'actual Core publishes an authenticated owned defense')
   if user['index']==2 and a.solo_defender:check(user['profile']['castle']==9 and user['profile']['heroes']==1,'loaded defender truly has a different current castle and only the captain')
   if user['index']==2 and a.club_defender:check(user['profile']['equipment'][0][0]['detail']==0 and user['profile']['weapon']==20,'loaded defender truly wears the existing wooden club')
  listing=api(u,'list');check([o['id'] for o in listing['opponents']]==[v['id']],'list excludes self and includes the other real registered user')
  if a.funnel or a.safety or os.environ.get('CS_QA_NICKNAME_EDGE')=='1':
   unnamed=newuser(3,named=False);native(unnamed,'nickname')
   check(query(f"SELECT nickname FROM player WHERE user_id={unnamed['id']}")=='Rail-Lord.12345' and api(unnamed,'list')['registered'],'Core mandatory naming commits the exact 15-character punctuation name before normal gameplay entry')
  if a.funnel:
   check(query('SELECT COUNT(*) FROM funnel_account')=='3','only the three isolated native accounts reach analytics')
   check(query('SELECT COUNT(*) FROM funnel_day')=='3','many native observations coalesce into one row per account/day')
   check(True,'nickname open/check/claim reaches SQL through the shipped 60-second batch')
  api(v,'withdraw')
  native(u,'entry');check(True,'unified lobby entry auto-publishes and no-candidate spin falls back without rewards')
  native(v,'publish')
  if a.safety:
   api(u,'block',opponent=v['id']) # Explicit pre-existing block fixture; target selection is retired.
   native(u,'safety',v['id'])
   check(query(f"SELECT COUNT(*) FROM player_report WHERE user_id={u['id']} AND target_id={v['id']}")=='1','Core nickname report reaches the moderation queue once')
   check(query(f"SELECT COUNT(*) FROM player_block WHERE user_id={u['id']}")=='0','Core block then unblock leaves no stale block receipt')
  profile=copy.deepcopy(u['profile']);profile['revision']=int(query(f'SELECT revision FROM player WHERE user_id={u["id"]}'))
  for label,change,status in [
   ('stale revision',lambda p:p.update(revision=0),409),
   ('unowned cash grid',lambda p:p.update(grid=4),400),
   ('forged physical equipment identity',lambda p:p['equipment'][0][0].update(source=987654321),400),
   ('forged options',lambda p:p['equipment'][0][0]['options'][0].__setitem__(0,12345),400),
   ('overlapping board',lambda p:p['board'].append(copy.deepcopy(p['board'][0])),400)]:
   bad=copy.deepcopy(profile);change(bad);api(u,'publish',expected=status,profile=bad);check(True,'reject '+label)
  pre=query(f'SELECT gold,coin,castle,own_grid32 FROM player WHERE user_id={u["id"]}')
  with concurrent.futures.ThreadPoolExecutor(4) as pool:starts=list(pool.map(lambda _:api(u,'start',opponent=v['id']),range(4)))
  ids={s['battle'] for s in starts};check(len(ids)==1,'concurrent or retried start retains exactly one immutable battle')
  battle=starts[0]['battle'];snap=starts[0]['opponent']['snapshot'];check(all(e['source']==0 for row in snap['equipment'] for e in row),'public defense hides physical inventory source IDs')
  api(v,'withdraw');again=api(u,'start',opponent=v['id']);check(again['battle']==battle and again['opponent']['snapshot']==snap,'withdraw does not change an already-started defense')
  api(v,'finish',expected=404,battle=battle,result='win');api(u,'finish',battle=battle,result='loss');api(u,'finish',battle=battle,result='loss');api(u,'finish',expected=409,battle=battle,result='win')
  check(query(f'SELECT gold,coin,castle,own_grid32 FROM player WHERE user_id={u["id"]}')==pre,'foreign result rejected and duplicate settlement grants no wallet or entitlements')
  # Restore the actual second user's defense via Core, then run native combat.
  native(v,'publish')
  if not a.skip_fight:
   recovered=api(u,'start',opponent=v['id']);check(bool(recovered['battle']),'server retains interrupted battle before a new native process');result=native(u,'fight',v['id']);check(True,'actual Core native saved-formation battle finishes through result UI')
   resultRow=query(f"SELECT result FROM async_siege_battle WHERE user_id={u['id']} ORDER BY started_at DESC,battle_id DESC LIMIT 1")
   check(resultRow in ('win','loss'),'native outcome acknowledgement reaches SQL')
  check(hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'frozen funded source remains untouched')
  status='passed'
finally:
 if server and server.poll() is None:server.terminate();server.wait(10)
 if created:subprocess.run(['docker','stop',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 (out/'summary.json').write_text(json.dumps(dict(status=locals().get('status','failed'),checks=checks,source_sha256=digest,height=a.height,solo_defender_fixture=a.solo_defender,club_defender_fixture=a.club_defender,scope=__doc__),indent=2),encoding='utf-8')
print(out/'summary.json')
