"""Compare full-world and sparse native skill rendering in the real Debug game."""
from pathlib import Path
import argparse,json,os,re,statistics,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe');args=parser.parse_args()
exe=(ROOT/args.exe).resolve();root=ROOT/'output'/('skill-lag-'+str(time.time_ns()));root.mkdir(parents=True)
results=[]
for case in (16,3,13):
 pair=[]
 for full in (True,False):
  dest=root/f'case-{case}-{"full" if full else "sparse"}';dest.mkdir();account=dest/'account';account.mkdir()
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
  env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT='850',CS_MERGE_REVIEW_PATH=dest.as_posix()+'/',CS_CREW_SKILL_SAMPLE='hero',CS_COMBAT_FX_REVIEW='1',CS_COMBAT_FX_CASE=str(case),CS_CONTACT_SHARE_REVIEW='1',CS_NATIVE_SKILL_PERF_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
  if full:env['CS_NATIVE_DRAW_FULL_WORLD']='1'
  startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
  with (dest/'stdout.log').open('w') as log:
   process=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
   try:
    deadline=time.monotonic()+150
    while time.monotonic()<deadline:
     text=(dest/'checks.log').read_text(encoding='utf-8') if (dest/'checks.log').exists() else ''
     if 'FAIL' in text:raise RuntimeError(text)
     if 'DONE block combat feel review' in text:break
     if process.poll() is not None:raise RuntimeError('Unexpected simulator exit '+str(dest))
     time.sleep(.1)
    else:raise TimeoutError(str(dest))
   finally:
    if process.poll() is None:process.terminate()
    process.wait(timeout=15)
  samples=[(int(a),float(b)) for a,b in re.findall(r'NATIVE_DRAW .*?copied=(\d+) ms=([0-9.]+)',text)]
  assert samples,(case,full,text)
  contacts=re.findall(r'CONTACT_SHARE (.*)',text)
  row=dict(case=case,full_world=full,draw_samples=len(samples),copied_max=max(x[0] for x in samples),draw_mean_ms=statistics.mean(x[1] for x in samples),draw_max_ms=max(x[1] for x in samples),begin_ms=[float(x) for x in re.findall(r'NATIVE_BEGIN .*?ms=([0-9.]+)',text)],evidence=str(dest))
  pair.append((row,contacts));print(json.dumps(row),flush=True)
 assert pair[0][1]==pair[1][1],('Physical contacts changed',case)
 assert pair[1][0]['copied_max']<pair[0][0]['copied_max'],case
 assert pair[1][0]['draw_mean_ms']<pair[0][0]['draw_mean_ms'],case
 results.extend(x[0] for x in pair)
(root/'results.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
print('PASS actual native simulator: reduced skill drawing cost and identical physical contacts/damage; '+str(root))
