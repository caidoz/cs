"""Run all skills and duplicate/mixed formations inside the real native Debug game."""
from pathlib import Path
import argparse,csv,json,os,re,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe');p.add_argument('--case',type=int);p.add_argument('--hero',type=int);args=p.parse_args()
root=ROOT/'output'/('full-skill-audit-'+str(time.time_ns()));root.mkdir(parents=True)
children=[]
try:
 for hero in ([args.hero] if args.hero is not None else range(3)):
  dest=root/f'hero-{hero}';dest.mkdir();(dest/'account').mkdir()
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
  env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='850',CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_CREW_SKILL_MATRIX='1',CS_CREW_SKILL_MATRIX_HERO=str(hero),CS_SKILL_FULL_AUDIT='1',CS_CONTACT_SHARE_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
  if args.case is not None:env['CS_SKILL_AUDIT_CASE']=str(args.case)
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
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
  proc.wait(timeout=20);log.close()
rows=[]
for hero,dest,_,_ in children:
 rows.extend(dict(row,folder=str(dest)) for row in csv.DictReader((dest/'audit.tsv').open(encoding='utf-8'),delimiter='\t'))
issues=[r for r in rows if r['status']!='pass']
if args.case is None and args.hero is None:
 assert len(rows)==347,len(rows)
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
 elif skills[int(row['request'])]['kind'] in ('CREWBULLET','CREWSUMMON'):
  expected=int(skills[int(row['request'])]['bullet_icon'])
  if int(row['icon'])!=expected:issues.append(dict(row,reason='authored projectile icon mismatch',expected_icon=expected))
result=dict(exe=str((ROOT/args.exe).resolve()),cases=sum(len(set(r['case'] for r in rows if int(r['captain'])==h)) for h,_,_,_ in children),actions=len(rows),issues=issues,rows=rows,evidence=str(root),scope='Actual native battle-pointer input, native skill playback and renderer, exact physical HP damage, one model commit per card, same/different skill queues and authored atlas indices. Diagnostic owned-all fixtures are isolated, not real acquisition.')
(root/'results.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps({k:result[k] for k in ('cases','actions','issues','evidence')},ensure_ascii=False,indent=2),flush=True)
if issues:raise SystemExit(1)
