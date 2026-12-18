"""Visible normal-speed native PVP from unchanged copies of the running F2P save.
Only the encounter is explicitly prepared. No inventory, wallet or growth grant.
The game and isolated loopback service stay open until the user closes the game.
"""
from pathlib import Path
import shutil,ctypes,argparse,concurrent.futures,copy,hashlib,json,os,re,secrets,socket,subprocess,sys,time,urllib.request,urllib.error,uuid,zlib
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');p.add_argument('--height',type=int,default=850);p.add_argument('--source',type=Path);a=p.parse_args();a.club_defender=a.solo_defender=a.funnel=False
root=Path(__file__).resolve().parents[2];out=root/'output/async-siege'/('visible-'+str(time.time_ns()));out.mkdir(parents=True)
source=(a.source or root/'output/rail-story/f2p-native-full-20261215/account').resolve();assert (source/'serverdb.dat').is_file()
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

game=None
def status(**values):
 values.update(source=str(source),source_sha256=digest,output=str(out),loopback=url,scope='Visible normal-speed replay of an unchanged natural-F2P save copy; one explicitly prepared encounter. No wallet, gear, levels or presets granted.')
 (out/'viewer-status.json').write_text(json.dumps(values,ensure_ascii=False,indent=2),encoding='utf-8')

try:
 status(state='preparing isolated server')
 subprocess.run(['docker','run','--rm','-d','--name',name,'-e','MARIADB_ROOT_PASSWORD','-e','MARIADB_DATABASE','-p',f'127.0.0.1:{dbport}:3306','mariadb:10.11.11'],env=env,check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE);created=True
 for _ in range(120):
  try:query('SELECT 1');break
  except subprocess.CalledProcessError:time.sleep(1)
 else:raise TimeoutError('isolated SQL readiness')
 subprocess.run(['docker','exec','-i','-e','MYSQL_PWD',name,'mariadb','-uroot',database],env=env,input=(root/'server/schema.sql').read_bytes(),check=True,stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 with (out/'build.log').open('w') as log:subprocess.run(['go','build','-o',str(out/'server.exe'),'.'],cwd=root/'server/go',check=True,stdout=log,stderr=subprocess.STDOUT)
 with (out/'server.log').open('w',encoding='utf-8') as log:
  server=subprocess.Popen([str(out/'server.exe'),'-addr',f'127.0.0.1:{httpport}','-db',database],cwd=root/'server/go',env=env,startupinfo=startup,stdout=log,stderr=subprocess.STDOUT)
  for _ in range(60):
   try:
    with socket.create_connection(('127.0.0.1',httpport),timeout=1):break
   except OSError:time.sleep(.3)
  attacker,defender=newuser(1),newuser(2)
  (out/'eligibility.txt').write_text(query('SELECT p.user_id,p.lv,p.castle,p.gold,LENGTH(p.nickname),COALESCE(f.value,-1) FROM player p LEFT JOIN player_flag f ON f.user_id=p.user_id AND f.flag_kind=14 AND f.flag_idx=0')+'\nblocks='+query('SELECT COUNT(*) FROM player_block'),encoding='utf-8')
  revision=int(query(f'SELECT revision FROM player WHERE user_id={attacker["id"]}'))
  ticket=secrets.token_hex(16)
  decision=api(attacker,'spin',request=ticket,revision=revision,defense_version=2)
  (out/'decision.json').write_text(json.dumps(decision['encounter'],ensure_ascii=False,indent=2),encoding='utf-8')
  assert decision['encounter']['decision']=='online',decision['encounter']['decision']
  assert query('SELECT COUNT(*) FROM async_siege_defense')=='0'
  (out/'prepared-encounter.json').write_text(json.dumps(decision['encounter'],ensure_ascii=False,indent=2),encoding='utf-8')
  (attacker['folder']/f'siege-encounter-{attacker["id"]}.txt').write_text(ticket,encoding='ascii')
  dest=out/'visible-game';dest.mkdir();trace=dest/'phases.log';trace.write_text('')
  exe=root/'proj.win32/Debug.win32'/('cs.visible-balance-'+str(time.time_ns())+'.exe');shutil.copy2(root/'proj.win32/Debug.win32'/a.exe,exe)
  child={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
  child.update(CS_QA_ACCOUNT_PATH=attacker['folder'].as_posix()+'/',CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_ASYNC_SIEGE_REVIEW='encounter-fight',CS_SOCIAL_REVIEW_URL=url,CS_QA_NET_POINTER_BOOT='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_QA_PVP_POLICY='tactical',CS_QA_PVP_FORECAST_AUDIT='1')
  shown=subprocess.STARTUPINFO();shown.dwFlags|=subprocess.STARTF_USESHOWWINDOW;shown.wShowWindow=5
  with (dest/'native.log').open('w',encoding='utf-8') as game_log:
   game=subprocess.Popen([str(exe)],cwd=root/'Resources',env=child,startupinfo=shown,stdout=game_log,stderr=subprocess.STDOUT,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
   user32=ctypes.windll.user32;hwnd=None
   @ctypes.WINFUNCTYPE(ctypes.c_bool,ctypes.c_void_p,ctypes.c_void_p)
   def find_window(window,lparam):
    global hwnd
    pid=ctypes.c_ulong();user32.GetWindowThreadProcessId(window,ctypes.byref(pid))
    if pid.value==game.pid and user32.GetWindow(window,4)==0:hwnd=window;return False
    return True
   started=time.monotonic();mode='running';manual=False
   while game.poll() is None:
    if hwnd is None:
     user32.EnumWindows(find_window,0)
     if hwnd:
      user32.SetWindowTextW(hwnd,'Castle Survivor - F2P save copy / PVP balance / 1x')
      user32.ShowWindow(hwnd,5);user32.SetWindowPos(hwnd,0,40,20,0,0,0x0001|0x0040);user32.SetForegroundWindow(hwnd)
    text=trace.read_text(encoding='utf-8',errors='replace')
    if 'FAIL' in text:mode='needs review; game remains visible'
    elif 'DONE async battle' in text:mode='manual control; automatic match completed';manual=True
    status(state=mode,pid=game.pid,hwnd=int(hwnd or 0),elapsed_seconds=round(time.monotonic()-started,1),last_lines=text.splitlines()[-6:],automatic_match_completed=manual)
    time.sleep(1)
   status(state='game closed',exit_code=game.returncode,automatic_match_completed=manual)
finally:
 if game and game.poll() is None:game.terminate();game.wait(10)
 if server and server.poll() is None:server.terminate();server.wait(10)
 if created:subprocess.run(['docker','stop',name],stdout=subprocess.PIPE,stderr=subprocess.PIPE)
 assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Original F2P account changed'
