"""Serial native wide-PVP Core inputs and both-turn captures on an isolated fixture."""
import argparse,json,os,subprocess,time
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--width',type=int,default=1280);p.add_argument('--height',type=int,default=900);a=p.parse_args()
out=ROOT/'output'/('wide-pvp-'+str(a.width)+'x'+str(a.height)+'-'+str(time.time_ns()));(out/'account').mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_MERGE_REVIEW_HEIGHT=str(a.height),
 CS_CREW_SKILL_SAMPLE='hero',CS_QA_WIDE_SIEGE_AUDIT='1',CS_PREVIEW_ADAPTIVE='1',CS_ADAPTIVE_WIDTH=str(a.width),CS_ADAPTIVE_HEIGHT=str(a.height),
 CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'stdout.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32/cs.pvp-wide-mirror.exe')],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
 try:
  until=time.monotonic()+240
  while time.monotonic()<until:
   f=out/'checks.log';text=f.read_text(encoding='utf-8') if f.exists() else ''
   if 'FAIL' in text:raise RuntimeError(text[-3000:])
   if 'DONE wide PVP native audit' in text:
    time.sleep(2)
    result=dict(width=a.width,height=a.height,scope='Prepared Windows Debug profiles; real Core input and opponent turn. Not device certification or natural progression.',checks=text.splitlines())
    (out/'summary.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8');print('PASS '+str(out),flush=True);break
   assert proc.poll() is None,proc.returncode
   time.sleep(.25)
  else:raise TimeoutError(text[-1500:])
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
