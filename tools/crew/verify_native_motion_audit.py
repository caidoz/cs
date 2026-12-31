"""Audit every loaded status row and native boomerang flight in an isolated account."""
from pathlib import Path
import argparse,csv,collections,json,os,re,subprocess,time,hashlib
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--projectile-reach',action='store_true');a=p.parse_args()
out=(ROOT/a.output).resolve();assert out.is_relative_to(ROOT/'output');out.mkdir(parents=True);(out/'account').mkdir()
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='1408',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_NATIVE_MOTION_AUDIT='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
if a.projectile_reach:env['CS_NATIVE_PROJECTILE_REACH']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'stdout.log').open('w') as log:
 proc=subprocess.Popen([str((ROOT/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  end=time.monotonic()+240
  while True:
   trace=(out/'checks.log').read_text(encoding='utf-8') if (out/'checks.log').exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace[-4000:])
   if 'DONE native status and boomerang motion audit' in trace:break
   if proc.poll() is not None:raise RuntimeError('Unexpected native exit: '+str(proc.returncode))
   if time.monotonic()>end:raise TimeoutError(str(out))
   time.sleep(.2)
  row=re.search(r'NATIVE_MOTION_AUDIT status_rows=(\d+) boomerang_flights=(\d+) native_steps=(\d+) issues=(\d+)',trace)
  assert row and int(row[1])>10000 and int(row[2]) in (216,648) and int(row[3])>=int(row[2]) and int(row[4])==0,row
  groups=collections.defaultdict(list)
  for r in csv.DictReader((out/"boomerang-motion.tsv").open(),delimiter="\t"):groups[tuple(r[k] for k in ("source","attack","level","direction"))+(r.get('owner_zoom','1'),)].append(r)
  assert len(groups)==int(row[2]) and all(v[-1]["active"] in ("0","\x00") for v in groups.values())
  zoom_rows=list(csv.DictReader((out/'projectile-zoom.tsv').open(),delimiter='\t')) if (out/'projectile-zoom.tsv').exists() else []
  if zoom_rows:
   assert len({(r['source'],r['attack'],r['direction'],r['owner_zoom']) for r in zoom_rows})==90
   assert all(abs(float(r['object_zoom'])-float(r['owner_zoom']))<.0001 for r in zoom_rows)
  result=dict(passed=True,status_rows=int(row[1]),boomerang_flights=int(row[2]),native_steps=int(row[3]),issues=int(row[4]),projectile_zoom_objects=len(zoom_rows),sha256=hashlib.sha256((ROOT/a.exe).read_bytes()).hexdigest())
  if a.projectile_reach:
   reach=list(csv.DictReader((out/'projectile-reach.tsv').open(),delimiter='\t'))
   assert all(int(r['spawned'])>0 for r in reach)
   groups=collections.defaultdict(list)
   for r in reach:groups[(r['hero'],r['attack'])].append(r)
   assert len(reach)==len(groups)*3*2*2*31,len(reach)
   result['projectile_reach_cases']=len(reach)
   result['projectile_reach']=[dict(hero=int(k[0]),attack=int(k[1]),handlers=sorted({int(r['handler']) for r in v}),all_target_contact_distances=[d for d in range(32,513,16) if all(int(r['contacts'])>0 for r in v if int(r['distance'])==d)],contact_cases=sum(int(r['contacts'])>0 for r in v),cases=len(v)) for k,v in groups.items()]
  (out/'results.json').write_text(json.dumps(result,indent=2));print(json.dumps(result,indent=2))
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=30)
