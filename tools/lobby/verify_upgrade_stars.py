"""Isolated funded native upgrade transactions, Core confirmation and cold restart."""
from pathlib import Path
import argparse,json,os,subprocess,time
ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser();parser.add_argument('--height',type=int,default=850);parser.add_argument('--exe',default='cs.exe');args=parser.parse_args()
out=ROOT/'output'/('upgrade-stars-'+str(time.time_ns()));account=out/'account';account.mkdir(parents=True)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8',newline='\n')
trace=out/'phases.log';trace.write_text('',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_ACCOUNT_UPGRADE_REVIEW='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(args.height))
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
for cold in (False,True):
 if cold:env['CS_ACCOUNT_UPGRADE_COLD']='1'
 with (out/('cold.log' if cold else 'run.log')).open('w') as log:
  proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
  try:
   deadline=time.monotonic()+150
   while time.monotonic()<deadline:
    text=trace.read_text(encoding='utf-8');assert 'FAIL' not in text,text
    if ('DONE account upgrade cold review' if cold else 'DONE account upgrade native review') in text:break
    assert proc.poll() is None,proc.returncode;time.sleep(.15)
   else:raise TimeoutError(text)
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(timeout=10)
text=trace.read_text(encoding='utf-8')
assert text.count('PASS real upgrade commits')==7,text
assert text.count('PASS Core confirmation')==7,text
assert 'PASS cold restart' in text,text
assert text.count('PASS full meter visibly holds before level rollover')==6,text
assert len(list(out.glob('upgrade-*-full-meter.png')))==6
assert len(list(out.glob('upgrade-*-filling.png')))==7
assert 'PASS multi-level full holds, exact carry-over and maximum meter' in text
assert len(list(out.glob('upgrade-*-flight.png')))==7
assert len(list(out.glob('upgrade-*-celebration.png')))==7
(out/'summary.json').write_text(json.dumps(dict(passed=True,height=args.height,scope='Funded isolated Windows fixtures; seven real upgrade transactions including non-level fill and Core confirmation, local cold restart'),indent=2),encoding='utf-8')
print('PASS '+str(out),flush=True)
