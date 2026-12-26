"""Real native 3-target and shared-allied-pool audit at 640x1408."""
from pathlib import Path
import argparse,csv,json,hashlib,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--before',action='store_true');p.add_argument('--collision',action='store_true');p.add_argument('--fast',action='store_true');p.add_argument('--start-case',type=int,default=0);p.add_argument('--hero',type=int,choices=(0,1,2));p.add_argument('--pilot-cases',type=int,default=0);a=p.parse_args()
out=(ROOT/a.output).resolve();assert out.is_relative_to(ROOT/'output');out.mkdir(parents=True)
children=[]
try:
 for h in ([a.hero] if a.hero is not None else [1] if a.before else range(3)):
  folder=out/f'hero-{h}';folder.mkdir();(folder/'account').mkdir()
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
  env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='1408',CS_MERGE_REVIEW_PATH=folder.as_posix()+'/',CS_CREW_SKILL_MATRIX='1',CS_CREW_SKILL_MATRIX_HERO=str(h),CS_SKILL_FULL_AUDIT='1',CS_SKILL_AOE_AUDIT='1',CS_SKILL_PRESENTATION_AUDIT='1',CS_SFX_TRACE='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(folder/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
  if a.collision:env['CS_NATIVE_COLLISION_TRACE']='1'
  if a.fast:
   env['CS_SKILL_AUDIT_FAST']='1';env.pop('CS_SKILL_PRESENTATION_AUDIT',None)
  if a.start_case:env['CS_SKILL_AREA_START_CASE']=str(a.start_case)
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
  log=(folder/'stdout.log').open('w');proc=subprocess.Popen([str((ROOT/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log);children.append((folder,proc,log))
 deadline=time.monotonic()+1800;last=0
 while True:
  complete=0;progress=[]
  for folder,proc,_ in children:
   trace=(folder/'checks.log').read_text(encoding='utf-8') if (folder/'checks.log').exists() else '';count=trace.count('AOE_CASE ');progress.append(count)
   if 'FAIL' in trace:raise RuntimeError(trace[-4000:])
   if 'DONE native area audit' in trace or (a.before and count>=7) or (a.pilot_cases and count>=a.pilot_cases):complete+=1
   elif proc.poll() is not None:raise RuntimeError(str(folder))
  if complete==len(children):break
  if time.monotonic()>deadline:raise TimeoutError(str(out))
  if time.monotonic()-last>20:print('Area native progress '+str(progress),flush=True);last=time.monotonic()
  time.sleep(.25)
 rows=[]
 for folder,_,_ in children:rows+=list(csv.DictReader((folder/'area.tsv').open(encoding='utf-8'),delimiter='\t'))
 issues=[r for r in rows if r['status']!='pass']
 if a.before:assert issues,'Baseline pilot must expose the independently measured target defect'
 else:
  if not a.pilot_cases:
   assert len(rows)==210,len(rows)
   assert len({int(r['skill']) for r in rows if int(r['skill'])>=0})==41
   assert len({int(r['crew']) for r in rows if int(r['skill'])<0})==64
  assert all(r[k]=='1' for r in rows for k in ('hp_ok','display_ok','utility_ok')),issues
  assert not issues,issues
 result=dict(passed=not issues,before=a.before,height=1408,cases=len(rows),issues=issues,rows=rows,exe_sha256=hashlib.sha256((ROOT/a.exe).read_bytes()).hexdigest(),scope='Three actual enemy seats; three acquired diagnostic heroes and multiple companion seats; full-health/dead-enemy/dead-ally exclusions; independent per-target per-contact HP, displayed and actually drawn damage/HIT with viewport and label-overlap checks; native utility once against the shared allied HP pool, not invented individual companion HP.')
 (out/'results.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps({k:result[k] for k in ('passed','before','height','cases')},indent=2),flush=True)
finally:
 for _,proc,log in children:
  if proc.poll() is None:proc.terminate()
  try:proc.wait(timeout=15)
  except subprocess.TimeoutExpired:proc.kill();proc.wait(timeout=30)
  log.close()
