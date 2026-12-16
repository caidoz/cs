"""Prepared boss fixtures, two full pattern cycles through actual Core input."""
import argparse,json,os,re,subprocess,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--npc',type=int);p.add_argument('--start-npc',type=int);a=p.parse_args()
out=ROOT/'output/rail-story'/('f2p-native-boss-pattern-'+str(time.time_ns()));(out/'account').mkdir(parents=True)
(out/'clock.txt').write_text('850000000 0\n',encoding='ascii')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='850',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',
 CS_CREW_SKILL_SAMPLE='hero',CS_QA_BOSS_PATTERN_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',
 CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1',ALSOFT_DRIVERS='null',
 CS_QA_NATIVE_CLOCK=(out/'clock.txt').as_posix(),CS_QA_NATIVE_CLOCK_PROGRESS=(out/'clock-progress.txt').as_posix())
if a.npc is not None:env['CS_QA_BOSS_PATTERN_NPC']=str(a.npc)
if a.start_npc is not None:env['CS_QA_BOSS_PATTERN_START']=str(a.start_npc)
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'stdout.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(ROOT/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
 try:
  deadline=time.monotonic()+2400
  while time.monotonic()<deadline:
   path=out/'checks.log';trace=path.read_text(encoding='utf-8') if path.exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace[-3500:])
   if 'DONE actual boss pattern cycles' in trace:
    rows=[dict(npc=int(m[0]),turn=int(m[1]),pattern=int(m[2]),expected=int(m[3]),patterns=int(m[4])) for m in re.findall(r'BOSS_CYCLE npc=(\d+) turn=(\d+) pattern=(\d+) expected=(\d+) patterns=(\d+)',trace)]
    assert rows and all(r['pattern']==r['expected'] for r in rows)
    for n in {r['npc'] for r in rows}:
     group=[r for r in rows if r['npc']==n];assert len(group)==group[0]['patterns']*2
    result=dict(passed=True,bosses=len({r['npc'] for r in rows}),actual_paid_turns=len(rows),rows=rows,
     scope='Windows native prepared account, actual Core attacks and full counter timelines. Two complete cycles, no forced victories. Not natural F2P or physical-device certification.')
    (out/'summary.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps({k:v for k,v in result.items() if k!='rows'}),flush=True);break
   assert proc.poll() is None,proc.returncode
   time.sleep(.5)
  else:raise TimeoutError(trace[-1500:])
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
