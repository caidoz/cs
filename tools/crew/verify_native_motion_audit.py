"""Audit every loaded status row and native boomerang flight in an isolated account."""
from pathlib import Path
import argparse,csv,collections,json,os,re,subprocess,time,hashlib
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
out=(ROOT/a.output).resolve();assert out.is_relative_to(ROOT/'output');out.mkdir(parents=True);(out/'account').mkdir()
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='1408',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_NATIVE_MOTION_AUDIT='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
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
  assert row and int(row[1])>10000 and int(row[2])==216 and int(row[3])>=216 and int(row[4])==0,row
  groups=collections.defaultdict(list)
  for r in csv.DictReader((out/"boomerang-motion.tsv").open(),delimiter="\t"):groups[tuple(r[k] for k in ("source","attack","level","direction"))].append(r)
  assert len(groups)==216 and all(v[-1]["active"] in ("0","\x00") for v in groups.values())
  result=dict(passed=True,status_rows=int(row[1]),boomerang_flights=int(row[2]),native_steps=int(row[3]),issues=int(row[4]),sha256=hashlib.sha256((ROOT/a.exe).read_bytes()).hexdigest())
  (out/'results.json').write_text(json.dumps(result,indent=2));print(json.dumps(result,indent=2))
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=30)
