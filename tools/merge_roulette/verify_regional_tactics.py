"""Native Core actions against authored regional bosses; isolated funded fixture."""
from pathlib import Path
import argparse, json, os, subprocess, time,re
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser()
p.add_argument('--exe',default='proj.win32/Debug.win32/cs.regional-native-qa.exe')
p.add_argument('--height',type=int,default=850)
p.add_argument('--limit',type=int,default=65)
p.add_argument('--start',type=int,default=0)
p.add_argument('--multi-hit',action='store_true')
a=p.parse_args()
out=ROOT/'output'/('regional-native-'+str(time.time_ns()));(out/'account').mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(a.height),CS_MERGE_REVIEW_PATH=out.as_posix()+'/',
 CS_CREW_SKILL_SAMPLE='hero',CS_REGIONAL_TACTICS_REVIEW='1',CS_REGIONAL_REVIEW_LIMIT=str(a.limit),CS_REGIONAL_REVIEW_START=str(a.start),
 CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
if a.multi_hit:env['CS_ENEMY_MULTIHIT_REVIEW']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str((ROOT/a.exe).resolve())],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.IDLE_PRIORITY_CLASS)
 try:
  until=time.monotonic()+1200;reported=-1
  while time.monotonic()<until:
   trace=out/'checks.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
   assert 'FAIL' not in text,text[-4000:]
   count=text.count('PASS regional actual Core')
   if count!=reported:print(f'Native cases passed: {count}/{a.limit-a.start}',flush=True);reported=count
   if 'DONE regional tactics native review' in text:
    assert count==a.limit-a.start
    contacts=[]
    if a.multi_hit:
     expression=r'ENEMY_CONTACT npc=(\d+) turn=(\d+) hit=(\d+)/(\d+) frame=(\d+) damage=(\d+) blocked=(\d+) hp_before=(\d+) hp_after=(\d+) castle_before=(\d+) castle_after=(\d+) raw_total=(\d+) resolved=(\d+)'
     contacts=[list(map(int,m)) for m in re.findall(expression,text)]
     assert len(contacts)>1 and 'PASS ENEMY_COUNTER_MID_RESTORE' in text and 'PASS ENEMY_CONTACT_SAVE' in text
     for c in contacts:
      assert c[7]-c[8]+c[9]-c[10]==c[5] and bool(c[12])==(c[2]==c[3]),c
     assert sum(c[5]+c[6] for c in contacts)==sum(c[11] for c in contacts if c[2]==1)
     for c in contacts:
      if c[2]==1:assert c[5]+c[6]<c[11],c
     numbers=[list(map(int,m)) for m in re.findall(r'ENEMY_CONTACT_NUMBER group=(\d+) hits=(\d+) total=(\d+)',text)]
     assert len(numbers)==len(contacts)
     group=None;total=0;hits=0
     for c,number in zip(contacts,numbers):
      if c[2]==1:group=number[0];total=hits=0
      total+=c[5];hits+=c[5]>0
      assert number==[group,hits,total],(c,number,group,hits,total)
    (out/'summary.json').write_text(json.dumps(dict(passed=count,height=a.height,multi_hit_contacts=len(contacts),mid_counter_restore=a.multi_hit,scope='Actual Windows native Core input; funded isolated fixtures, not natural acquisition or device certification'),indent=2))
    print('PASS '+str(out),flush=True);break
   assert proc.poll() is None,f'native exit {proc.returncode}'
   time.sleep(.25)
  else:raise TimeoutError(out)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
