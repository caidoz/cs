"""Native CMF/rig and ordinary/raid species-scale checks, without claiming combat wins."""
import argparse,csv,json,os,subprocess,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='proj.win32/Debug.win32/cs.fogra-native-20261216.exe');args=p.parse_args()
out=ROOT/'output'/('monster-scale-native-'+str(time.time_ns()));(out/'account').mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_MERGE_REVIEW_HEIGHT='850',CS_COMPLEX_MONSTER_REVIEW='1',
 CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='',ALSOFT_DRIVERS='null')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'stdout.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(ROOT/args.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
 try:
  deadline=time.monotonic()+90
  while time.monotonic()<deadline:
   f=out/'checks.log';trace=f.read_text(encoding='utf-8') if f.exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace[-3000:])
   if 'PASS complex audit ' in trace:
    rows=list(csv.DictReader((out/'motion-checks.csv').open(encoding='utf-8')))
    assert len(rows)==714 and all(r['result']=='PASS' for r in rows)
    fogra=[r for r in rows if int(r['npc']) in [45+51*p for p in range(7)] and r['mode']=='turn']
    assert len(fogra)==7 and all(int(r['parts'])==3 for r in fogra)
    result=dict(checks=len(rows),fogra_palettes=len(fogra),scope='Native CMF poses/rigs and fixed authored zoom in ordinary/raid roles. Not 714 actual battles, full attack-pattern coverage, 85 captures, or physical-device certification.')
    (out/'summary.json').write_text(json.dumps(result,indent=2),encoding='utf-8');print(json.dumps(result),flush=True);break
   assert proc.poll() is None,proc.returncode
   time.sleep(.2)
  else:raise TimeoutError(trace[-1000:])
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
