"""Native enemy projectile spawn/movement/contact audit in isolated accounts."""
from pathlib import Path
import os,sys,time,subprocess,argparse,json,re,hashlib
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe');p.add_argument('--height',type=int,default=1408);p.add_argument('--all-attacks',action='store_true');p.add_argument('--sequence',action='store_true');p.add_argument('--dead-middle',action='store_true');p.add_argument('--fast',action='store_true');p.add_argument('--begin',type=int);p.add_argument('--end',type=int);p.add_argument('--wave',type=int,default=14);p.add_argument('--trace',action='store_true');p.add_argument('--output',type=Path);a=p.parse_args()
height=a.height
out=(ROOT/a.output if a.output else ROOT/'output/enemy-projectiles'/str(time.time_ns())).resolve();account=out/'isolated-account';account.mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_MERGE_REVIEW='1',CS_ENEMY_PROJECTILE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),CS_MERGE_REVIEW_PATH=out.as_posix()+'/')
if a.all_attacks:
 env.pop('CS_ENEMY_PROJECTILE_REVIEW');env['CS_MONSTER_ALL_ATTACKS_REVIEW']='1'
if a.sequence:env['CS_ENEMY_SEQUENCE_REVIEW']='1'
if a.dead_middle:env['CS_ENEMY_SEQUENCE_DEAD_MIDDLE']='1'
if a.fast:env['CS_MONSTER_AUDIT_FAST']='1'
if a.trace:env['CS_MONSTER_AUDIT_TRACE']='1'
env['CS_MONSTER_AUDIT_WAVE']=str(a.wave)
if a.begin is not None:env['CS_MONSTER_AUDIT_BEGIN']=str(a.begin)
if a.end is not None:env['CS_MONSTER_AUDIT_END']=str(a.end)
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=1 if a.all_attacks and not a.fast else 0
with (out/'stdout.log').open('w') as log:
 p=subprocess.Popen([str(ROOT/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
 try:
  end=time.monotonic()+(1800 if a.all_attacks else 240);reported=-1
  while time.monotonic()<end:
   text=(out/'checks.log').read_text(encoding='utf-8') if (out/'checks.log').exists() else ''
   if a.all_attacks:
    count=text.count('MONSTER_ALL npc=')
    if count//100!=reported:print('Native monster attacks:',count,flush=True);reported=count//100
    if 'MONSTER_ALL_DONE' in text:
     rows=[dict((k,float(v) if '.' in v else int(v)) for k,v in re.findall(r'(\w+)=(-?[\d.]+)',line)) for line in text.splitlines() if line.startswith('MONSTER_ALL npc=')]
     issues=[r for r in rows if not r['pass']]
     result=dict(passed=not issues,height=height,exe=str(ROOT/a.exe),sha256=hashlib.sha256((ROOT/a.exe).read_bytes()).hexdigest(),cases=len(rows),issues=issues,rows=rows)
     (out/'results.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(dict(cases=len(rows),issues=len(issues),output=str(out))),flush=True)
     assert not issues, str(out/'results.json')
     break
   elif 'FAIL ' in text:raise RuntimeError(str(out)+'\n'+text[-2500:])
   if 'DONE enemy projectile review' in text and text.count('PASS capture ')==3:print('PASS native enemy projectiles',out,flush=True);break
   if p.poll() is not None:raise RuntimeError('native exit '+str(p.returncode)+' '+text[-1000:])
   time.sleep(.2)
  else:raise TimeoutError(str(out)+' '+text[-1000:])
 finally:
  if p.poll() is None:p.terminate()
  p.wait(timeout=10)
