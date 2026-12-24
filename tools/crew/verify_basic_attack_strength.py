from pathlib import Path
import os,subprocess,time,sys,re,json
ROOT=Path(__file__).resolve().parents[2];label=sys.argv[1];exe=ROOT/sys.argv[2];dest=ROOT/'output/skill-complete-20261224'/label
children=[]
try:
 for hero in range(3):
  folder=dest/f'hero-{hero}';folder.mkdir(parents=True,exist_ok=True);account=folder/'account';account.mkdir(exist_ok=True)
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
  env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='1408',CS_MERGE_REVIEW_PATH=folder.as_posix()+'/',CS_CREW_SKILL_SAMPLE='hero',CS_COMBAT_FX_REVIEW='1',CS_BASIC_ATTACK_REVIEW=str(hero),CS_CONTACT_SHARE_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/')
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
  log=(folder/'stdout.log').open('w');proc=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log);children.append((folder,proc,log))
 end=time.monotonic()+240
 while True:
  complete=0
  for folder,proc,_ in children:
   trace=(folder/'checks.log').read_text(encoding='utf-8') if (folder/'checks.log').exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace)
   if 'DONE block combat feel review' in trace:complete+=1
   elif proc.poll() is not None:raise RuntimeError(f'Unexpected exit: {folder}')
  if complete==3:break
  if time.monotonic()>end:raise TimeoutError('basic motion audit')
  time.sleep(.25)
 results=[]
 for hero,(folder,_,_) in enumerate(children):
  trace=(folder/'checks.log').read_text(encoding='utf-8')
  rows=[tuple(map(int,x)) for x in re.findall(r'CONTACT_SHARE skill=(-?\d+) hit=(\d+) count=(\d+) frame=(\d+) total=(\d+) damage=(\d+) guard_total=(\d+) guard=(\d+)',trace)]
  assert rows and all(r[0]==-1 for r in rows),trace
  assert len(rows)==rows[0][2] and sum(r[5] for r in rows)==rows[0][4]
  assert 'PASS all visible hits conserve queued damage' in trace
  assert 'PASS exact one model resolution after all visible contacts' in trace
  assert sum(r[5] for r in rows)==99,rows
  assert len(rows)==(1 if hero<2 else 6),rows
  results.append(dict(hero=hero,contacts=len(rows),damage=sum(r[5] for r in rows),first_frame=rows[0][3],last_frame=rows[-1][3]))
 (dest/'results.json').write_text(json.dumps(results,indent=2),encoding='utf-8');print(json.dumps(results),flush=True)
finally:
 for _,proc,log in children:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=30);log.close()
