"""Actual native Core input and viewport changes in an isolated local account."""
from pathlib import Path
import argparse,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.adaptive-review.exe');p.add_argument('--width',type=int,default=1280);p.add_argument('--height',type=int,default=900);a=p.parse_args()
out=ROOT/f'output/adaptive-native/{a.width}x{a.height}-{time.time_ns()}';out.mkdir(parents=True)
(out/'account').mkdir()
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_MERGE_REVIEW='1',CS_CASTLE_INTERIOR_PARTS_REVIEW='1',CS_ADAPTIVE_REVIEW='1',CS_PREVIEW_ADAPTIVE='1',CS_ADAPTIVE_WIDTH=str(a.width),CS_ADAPTIVE_HEIGHT=str(a.height),CS_HIDE_DEBUG='1',CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
 try:
  until=time.monotonic()+150
  while time.monotonic()<until:
   trace=out/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
   if 'DONE adaptive native viewport review' in text:break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}: {out}')
   time.sleep(.25)
  else:raise TimeoutError(str(out))
  fails=[s for s in text.splitlines() if s.startswith('FAIL')]
  result=dict(width=a.width,height=a.height,failures=fails,scope='Native desktop viewport and Core pointer checks; not Android/iOS physical-device certification.',output=str(out.relative_to(ROOT)))
  (out/'summary.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
  print(json.dumps(result,ensure_ascii=False),flush=True)
  if fails:raise SystemExit(1)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
