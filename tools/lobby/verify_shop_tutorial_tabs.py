from pathlib import Path
import os,subprocess,time,json,sys
r=Path(__file__).resolve().parents[2];p=r/'output/tutorial-tabs-flow-20261225'
label,exename=sys.argv[1:3]
d=p/label;account=d/'account';account.mkdir(parents=True,exist_ok=True)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env.update(CS_CASTLE_REVIEW_PATH=d.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='1408',CS_RAIL_STORY_REVIEW='1',CS_QA_SHOP_TOUR='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1',ALSOFT_DRIVERS='null')
si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
times={}
with (d/'stdout.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(r/'proj.win32/Debug.win32'/exename)],cwd=r/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
 try:
  until=time.monotonic()+180
  while time.monotonic()<until:
   f=d/'phases.log';s=f.read_text(encoding='utf-8') if f.exists() else ''
   for name in ('01-start','03-bronze-guide'):
    if name not in times and (d/(name+'.png')).exists():times[name]=time.monotonic()
   if 'FAIL' in s:raise RuntimeError(s)
   if 'DONE shop return ad review' in s:
    elapsed=times['03-bronze-guide']-times['01-start']
    assert s.count('PASS automatic overview visits the next real shop category')==3,s
    assert s.count('PASS tour reaches actual list bottom')==3,s
    assert 'PASS overview visits treasure currency packages then returns without a purchase' in s,s
    for n in range(3):
     assert (d/('01-start.png' if n==0 else f'tour-tab-{n}.png')).exists() and (d/f'tour-bottom-{n}.png').exists()
    assert elapsed<6,elapsed
    result={'height':1408,'passed':True,'browse_seconds':round(elapsed,3),'timestamps':times}
    (d/'result.json').write_text(json.dumps(result,indent=2))
    print(label,json.dumps(result),flush=True)
    break
   if proc.poll() is not None:raise RuntimeError('native exit '+str(proc.returncode))
   time.sleep(.05)
  else:raise TimeoutError(s[-3000:])
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=20)
