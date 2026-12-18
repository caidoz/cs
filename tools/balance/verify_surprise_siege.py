"""Surprise PVP: two isolated authenticated accounts, actual Core UI, disposable SQL.

The frozen maximum-castle source has funded gear and shortened historic timers.
This verifies transport and combat, not natural acquisition, retention or ranking.
"""
from pathlib import Path
import argparse,concurrent.futures,copy,hashlib,json,os,re,secrets,socket,subprocess,sys,time,urllib.request,urllib.error,uuid,zlib
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');p.add_argument('--height',type=int,default=850);p.add_argument('--skip-fight',action='store_true');p.add_argument('--safety',action='store_true');p.add_argument('--solo-defender',action='store_true',help='Explicit second-account fixture bounds castle ownership to the first 10 and locks support heroes; inventory remains unchanged');p.add_argument('--club-defender',action='store_true',help='Equip a real already-owned wooden club in the second-account fixture; no equipment grant');p.add_argument("--funnel",action="store_true",help="Opt in loopback-only QA analytics and verify the actual native naming batch");a=p.parse_args()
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
    v[cols.index('heart')]='5000' # Isolated input fixture: keep natural recovery from racing fee assertions.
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
     time.sleep(2) # Let the actual renderer complete asynchronous screen captures.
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
 for _ in range(120):
  try:query('SELECT 1');break
  except subprocess.CalledProcessError:time.sleep(1)
 else:raise TimeoutError('isolated MariaDB')
 subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',name,'mariadb','-uroot',database],env=env,input=(root/'server/schema.sql').read_bytes(),check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 with (out/'build.log').open('w') as log:subprocess.run(['go','build','-o',str(out/'server.exe'),'.'],cwd=root/'server/go',check=True,stdout=log,stderr=subprocess.STDOUT)
 with (out/'server.log').open('w') as log:
  server=subprocess.Popen([str(out/'server.exe'),'-addr',f'127.0.0.1:{httpport}','-db',database],cwd=root/'server/go',env=env,startupinfo=startup,stdout=log,stderr=subprocess.STDOUT)
  for _ in range(60):
   try:
    with socket.create_connection(('127.0.0.1',httpport),timeout=1):break
   except OSError:time.sleep(.3)
  u,v=newuser(1),newuser(2)
  for user in (u,v):native(user,'publish')
  check(query('SELECT COUNT(*) FROM async_siege_defense')=='2','legacy native export remains compatible')
  api(u,'withdraw');api(v,'withdraw')
  check(query('SELECT COUNT(*) FROM async_siege_defense')=='0','all legacy defense registrations removed before matchmaking')
  uid,vid=u['id'],v['id']
  collected=int(query(f'SELECT COALESCE(SUM(value*POW(256,flag_idx-28)),0) FROM player_flag WHERE user_id={vid} AND flag_kind=12 AND flag_idx BETWEEN 28 AND 31'))
  seats=3 if collected>=30 else 2 if collected>=10 else 1 if collected>=1 else 0
  selected=[int(v) for v in query(f'SELECT DISTINCT detail FROM inventory WHERE user_id={vid} AND item_type=39 AND cnt>0 AND lv>0 ORDER BY detail LIMIT {max(1,seats)}').splitlines()][:seats]
  packed=sum((c+1)<<(n*7) for n,c in enumerate(selected))
  for user in (u,v):
   for b in range(4):query(f'INSERT INTO player_flag(user_id,flag_kind,flag_idx,value) VALUES({user["id"]},12,{124+b},{(packed>>(8*b))&255}) ON DUPLICATE KEY UPDATE value=VALUES(value)')
   query(f'UPDATE player SET revision=revision+1 WHERE user_id={user["id"]}')
  rev=lambda user:int(query(f'SELECT revision FROM player WHERE user_id={user["id"]}'))
  wallet=lambda user:int(query(f'SELECT gold FROM player WHERE user_id={user["id"]}'))
  def encounter(user,forced=True,key=None,revision=None):
   return api(user,'spin' if forced else 'encounter',request=key or secrets.token_hex(16),revision=rev(user) if revision is None else revision,defense_version=2)
  query(f'UPDATE player SET lv=8 WHERE user_id={uid}')
  before=wallet(u);check(encounter(u)['encounter']['decision']=='normal' and wallet(u)==before,'displayed Lv9 cannot enter PVP despite old wins/time')
  query(f'UPDATE player SET lv=9 WHERE user_id={uid}')
  key=secrets.token_hex(16);before=wallet(u);r=rev(u)
  with concurrent.futures.ThreadPoolExecutor(4) as pool:results=list(pool.map(lambda _:encounter(u,key=key,revision=r),range(4)))
  bids={x['encounter']['battle'] for x in results};battle=next(iter(bids));fee=results[0]['encounter']['fee']
  check(len(bids)==1 and wallet(u)==before-fee,'concurrent/retried request freezes one opponent and charges exactly once')
  check(all(x['encounter']['opponent']['id']==vid for x in results),'server excludes self and selects the actual other defense')
  snapshot=results[0]['encounter']['opponent']['snapshot']
  check(snapshot['version']==2 and [c for c in snapshot['presets'] if c>=0]==selected,'server uses saved three-seat presets without choosing strongest inventory companions')
  check(snapshot['heroes']==7,'all three actually acquired heroes are included')
  check(query('SELECT COUNT(*) FROM async_siege_defense')=='0','a never-registered saved account is a real opponent')
  check(encounter(u)['encounter']['battle']==battle and wallet(u)==before-fee,'cold retry with a new request resumes the same paid battle without a second fee')
  api(u,'finish',expected=409,battle=battle,result='win');check(True,'victory below twenty real seconds is rejected')
  api(v,'finish',expected=404,battle=battle,result='win');check(True,'another account cannot settle the battle')
  query(f"UPDATE async_siege_battle SET started_at=started_at-21 WHERE battle_id='{battle}'")
  # Explicit isolated timing fixture, never used against production.
  query(f'UPDATE siege_economy SET shields=0 WHERE user_id={vid}')
  vb=wallet(v);ub=wallet(u);won=api(u,'finish',battle=battle,result='win');amount=won['gold']
  check(wallet(u)==ub+amount and wallet(v)==vb-amount and amount<=1500*19,'win transfers capped quoted gold atomically')
  again=api(u,'finish',battle=battle,result='win');check(wallet(u)==ub+amount and again['gold']==amount,'duplicate win returns the receipt without granting again')
  choices=won['damage_choices']
  if choices:
   damaged=api(u,'damage',battle=battle,choice=0)['part'];api(u,'damage',battle=battle,choice=0)
   check(query(f'SELECT value FROM player_flag WHERE user_id={vid} AND flag_kind=13 AND flag_idx={32+damaged}')=='100','one chosen actual structure is fully damaged and duplicate choice is idempotent')
  query(f"UPDATE async_siege_battle SET started_at=started_at-86400 WHERE user_id={uid}; UPDATE siege_economy SET protected_until=0,attacks_received=0,losses_received=0,shields=1 WHERE user_id={vid}")
  shieldBattle=encounter(u)['encounter']['battle']
  query(f"UPDATE async_siege_battle SET started_at=started_at-21 WHERE battle_id='{shieldBattle}'")
  ub,vb=wallet(u),wallet(v);shield=api(u,'finish',battle=shieldBattle,result='win')
  check(shield['shielded'] and wallet(v)==vb and wallet(u)==ub+shield['gold'] and not shield['damage_choices'],'shield consumes one charge and grants only capped compensation without stealing or damaging')
  api(u,'finish',battle=shieldBattle,result='win');check(wallet(v)==vb and wallet(u)==ub+shield['gold'],'duplicate shield settlement cannot mint compensation twice')
  check(encounter(u)['encounter']['decision']=='practice','protected/already-attacked opponent is unavailable; explicit practice has no fee')
  query(f'UPDATE player SET gold=0 WHERE user_id={uid}');check(encounter(u)['encounter']['decision']=='insufficient' and wallet(u)==0,'insufficient gold preserves normal expedition without a charge')
  query(f'UPDATE player SET gold=100000,revision=revision+1 WHERE user_id={uid}')
  # Exercise the shipped server probability rather than injecting a client RNG.
  counts={}
  for _ in range(100):
   d=encounter(u,forced=False)['encounter']['decision'];counts[d]=counts.get(d,0)+1
  check(counts.get('normal',0)>0 and counts.get('practice',0)>0,'server encounter RNG produces both normal departures and surprise practice')
  # Replay a persisted practice decision through the actual departure button.
  key=secrets.token_hex(16);r=encounter(u,key=key);check(r['encounter']['decision']=='practice','isolated unavailable-opponent ticket is committed')
  (u['folder']/f'siege-encounter-{uid}.txt').write_text(key,encoding='ascii')
  result=native(u,'encounter');check(True,'actual Core departure enters practice automatically with no bypass or energy fee')
  # Fresh pair reservation in the same isolated database; old receipts are kept.
  query(f"UPDATE async_siege_battle SET started_at=started_at-86400 WHERE user_id={uid}; UPDATE siege_economy SET protected_until=0,attacks_received=0,losses_received=0 WHERE user_id={vid}")
  key=secrets.token_hex(16);r=encounter(u,key=key);check(r['encounter']['decision']=='online','fresh server ticket selects real opponent')
  (u['folder']/f'siege-encounter-{uid}.txt').write_text(key,encoding='ascii')
  result=native(u,'encounter');check(True,'actual Core departure enters immutable real defense automatically without an energy fee')
  if not a.skip_fight:
   gb=wallet(u);nativeBattle=r['encounter']['battle']
   result=native(u,'fight',vid);check(True,'actual native paid PVP resolves physical combat and server settlement through Core result input')
   paid=int(query(f"SELECT paid_loot FROM siege_settlement WHERE battle_id='{nativeBattle}'"))
   check(wallet(u)==gb+paid,'actual native result grants exactly the server ledger amount and no extra battle gold')
  check(hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'funded source account remains untouched')
  status='passed'
finally:
 if server and server.poll() is None:server.terminate();server.wait(10)
 if created:subprocess.run(['docker','stop',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 (out/'summary.json').write_text(json.dumps(dict(status=locals().get('status','failed'),checks=checks,source_sha256=digest,height=a.height,scope=__doc__,encounter_counts=locals().get('counts',{})),indent=2),encoding='utf-8')
print(out/'summary.json')
