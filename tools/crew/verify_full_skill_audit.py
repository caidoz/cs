"""Run all skills and duplicate/mixed formations inside the real native Debug game."""
from pathlib import Path
import argparse,csv,hashlib,json,os,re,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe');p.add_argument('--case',type=int);p.add_argument('--hero',type=int)
p.add_argument('--collision-trace',action='store_true');p.add_argument('--fast',action='store_true',help='16 native simulation ticks per draw; presentation audit remains one tick')
p.add_argument('--presentation',action='store_true',help='One simulation tick per rendered frame; assert camera, HIT, cumulative damage and timing')
p.add_argument('--down-attack',action='store_true',help='Capture run/apex/descent/impact/bounce/return for native down attacks')
p.add_argument('--height',type=int,choices=(850,1408),default=1408);p.add_argument('--output',type=Path);p.add_argument('--power',type=int,default=100);p.add_argument('--strength',action='store_true',help='Retain live companion quotes and use explicit direct-skill total budgets');args=p.parse_args()
assert 1<=args.power<=10000
root=(ROOT/args.output).resolve() if args.output else ROOT/'output'/('full-skill-audit-'+str(time.time_ns()))
assert root.is_relative_to((ROOT/'output').resolve())
root.mkdir(parents=True)
children=[]
try:
 for hero in ([args.hero] if args.hero is not None else range(3)):
  dest=root/f'hero-{hero}';dest.mkdir();(dest/'account').mkdir()
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
  env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(args.height),CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_CREW_SKILL_MATRIX='1',CS_CREW_SKILL_MATRIX_HERO=str(hero),CS_SKILL_FULL_AUDIT='1',CS_CONTACT_SHARE_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
  if args.fast:env['CS_SKILL_AUDIT_FAST']='1'
  if args.collision_trace:env['CS_NATIVE_COLLISION_TRACE']='1'
  if args.presentation:env['CS_SKILL_PRESENTATION_AUDIT']='1'
  if args.down_attack:env['CS_DOWN_ATTACK_REVIEW']='1'
  if args.strength:env['CS_SKILL_STRENGTH_AUDIT']='1'
  env['CS_SFX_TRACE']='1'
  env['CS_SKILL_AUDIT_POWER']=str(args.power)
  if args.case is not None:env['CS_SKILL_AUDIT_CASE']=str(args.case)
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
  log=(dest/'stdout.log').open('w');proc=subprocess.Popen([str((ROOT/args.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  children.append((hero,dest,proc,log))
 end=time.monotonic()+1800;last=0;done=set()
 while len(done)<len(children):
  progress={}
  for hero,dest,proc,_ in children:
   text=(dest/'checks.log').read_text(encoding='utf-8') if (dest/'checks.log').exists() else ''
   progress[hero]=text.count('AUDIT_CASE ')
   if 'FAIL' in text:raise RuntimeError(str(dest)+'\n'+text[-3500:])
   if 'DONE full native skill audit' in text:done.add(hero)
   elif proc.poll() is not None:raise RuntimeError(f'Unexpected simulator exit {hero}: {proc.returncode}')
  if time.monotonic()-last>20:print('Actual game progress '+str(progress),flush=True);last=time.monotonic()
  if time.monotonic()>end:raise TimeoutError(str(root))
  time.sleep(.25)
finally:
 for _,_,proc,log in children:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=20)
  except subprocess.TimeoutExpired:
   proc.kill();proc.wait(timeout=30)
  log.close()
rows=[]
ranges=[]
down=[]
for hero,dest,_,_ in children:
 rows.extend(dict(row,folder=str(dest)) for row in csv.DictReader((dest/'audit.tsv').open(encoding='utf-8'),delimiter='\t'))
 for match in re.finditer(r'NATIVE_REACH hero=(\d+) skill=(-?\d+) passes=(\d+) home=([-\d.]+) cast=([-\d.]+) declared=(\d+) contacts=(\d+)',(dest/'checks.log').read_text(encoding='utf-8')):
  h,skill,passes,home,cast,declared,contacts=match.groups()
  ranges.append(dict(hero=int(h),skill=int(skill),passes=int(passes),home=float(home),cast=float(cast),declared=int(declared),contacts=int(contacts)))
 for match in re.finditer(r'NATIVE_DOWN hero=(\d+) approach=(\d+) rise=(\d+) descent=(-?\d+) apex=(-?\d+) landing=(-?\d+) impact=(-?\d+) bounce=(-?\d+) return=(\d+)',(dest/'checks.log').read_text(encoding='utf-8')):
  down.append(dict(zip(('hero','approach','rise','descent','apex','landing','impact','bounce','return'),map(int,match.groups()))))
issues=[r for r in rows if r['status']!='pass']
if args.strength:
 policy={int(r['skill']):r for r in csv.DictReader((ROOT/'content/hero-skill-strength.tsv').open(encoding='utf-8'),delimiter='\t')}
 for row in rows:
  skill=int(row['skill'])
  if int(row['direct'])>=0 and row['copy_count']=='1' and skill in policy:
   quote=args.power*int(policy[skill]['total_pct'])//100
   expected=quote if skill in (23,49) else quote*99//100
   if int(row['damage'])!=expected:issues.append(dict(row,reason='integer authored total differs from matched basic/armor',expected=expected))
   if not 0<int(row['contacts'])<=int(policy[skill]['hits']):issues.append(dict(row,reason='effective contacts exceed authored hit budget'))
if args.case is None and args.hero is None:
 assert len(rows)==452,len(rows)
 assert len({(r['captain'],r['case']) for r in rows})==341
 assert len({int(r['direct']) for r in rows if int(r['direct'])>=0 and r['copy_count']=='1'})==41
 assert len({(r['crew'],r['band']) for r in rows if int(r['direct'])<0 and r['mixed']=='0' and r['copy_count']=='1'})==192
 assert len({r['crew'] for r in rows if int(r['direct'])<0 and r['mixed']=='0' and r['copy_count']=='2'})==64
# Independent authored-data icon check; the native renderer must use the atlas index, not skill ID.
skills={int(r['id']):r for r in csv.DictReader((x for x in (ROOT/'content/skill.tsv').read_text(encoding='utf-8-sig').splitlines() if not x.startswith('#')),delimiter='\t')}
for row in rows:
 if int(row['skill'])>=0:
  expected=int(skills[int(row['skill'])]['icon'])
  if int(row['icon'])!=expected:issues.append(dict(row,reason='authored icon mismatch',expected_icon=expected))
  hit_cap=int(skills[int(row['skill'])]['hit_max'])
  if hit_cap>0 and int(row['contacts'])>hit_cap:issues.append(dict(row,reason='exceeded authored native hit maximum',hit_cap=hit_cap))
 elif skills[int(row['request'])]['kind']=='CREWBULLET':
  expected=int(skills[int(row['request'])]['bullet_icon'])
  if int(row['icon'])!=expected:issues.append(dict(row,reason='authored projectile icon mismatch',expected_icon=expected))
for row in rows:
 if int(row['skill'])<0 and skills[int(row['request'])]['kind']=='CREWSUMMON' and int(row['actor'])!=int(row['expected_actor']):issues.append(dict(row,reason='native companion controller identity mismatch'))
result=dict(exe=str((ROOT/args.exe).resolve()),exe_sha256=hashlib.sha256((ROOT/args.exe).read_bytes()).hexdigest(),height=args.height,presentation=args.presentation,strength=args.strength,power=args.power,cases=sum(len(set(r['case'] for r in rows if int(r['captain'])==h)) for h,_,_,_ in children),actions=len(rows),issues=issues,rows=rows,evidence=str(root),scope='Actual native Core input, authored native contacts, exact total HP damage and one model commit per action. Presentation mode additionally checks rendered camera subjects/zoom, visible cumulative HIT/damage and readable phase lengths at one tick per rendered frame. Diagnostic owned-all fixtures are isolated, not real acquisition.')
(root/'results.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
if ranges:
 reach=dict(actions=len(ranges),stationary=sum(abs(r['home']-r['cast'])<.01 for r in ranges),geometry_positions=sum(r['passes']==2 for r in ranges),declared_positions=sum(r['passes']==3 for r in ranges),unresolved=[r for r in ranges if r['contacts']==0],rows=ranges)
 (root/'range-verification.json').write_text(json.dumps(reach,indent=2),encoding='utf-8')
if down:
 bad=[r for r in down if not(r['rise']==20 and r['descent']>0 and r['apex']<r['bounce']<0 and r['landing']==0 and r['impact']>=0 and r['return']>0)]
 (root/'down-verification.json').write_text(json.dumps(dict(passed=not bad,issues=bad,rows=down),indent=2),encoding='utf-8')
 if bad:raise RuntimeError('Down attack phase verification failed: '+str(bad))
print(json.dumps({k:result[k] for k in ('cases','actions','issues','evidence')},ensure_ascii=False,indent=2),flush=True)
if issues:raise SystemExit(1)
