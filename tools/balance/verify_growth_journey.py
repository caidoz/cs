"""Explicit day/crew fixtures; actual Core play, production suspend and cold receipts."""
from pathlib import Path
import argparse,os,subprocess,time,json,hashlib,shutil,sys
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.growth-journey.exe');p.add_argument('--height',type=int,default=0);p.add_argument('--mode',type=int,choices=[0,1,2]);p.add_argument('--claims-only',action='store_true');p.add_argument('--owned-heroes',action='store_true');p.add_argument('--layout-only',action='store_true');a=p.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/growth-journey'/f'native-{time.time_ns()}';out.mkdir(parents=True)
sys.path.insert(0,str(root/'server/tools'))
from split_dump import parse
exe=root/'proj.win32/Debug.win32'/a.exe;results=[]
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
def run(dest,height,mode,stage,claim=-1):
 account=dest/'account';account.mkdir(exist_ok=True,parents=True)
 if not (account/'terms.txt').exists():(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
 trace=dest/'phases.log';trace.write_text('')
 env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
 env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_GROWTH_JOURNEY_REVIEW=str(mode),CS_CASTLE_INTERIOR_PARTS_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_SOCIAL_REVIEW_URL='',CS_QA_NET_POINTER_BOOT='1')
 if claim>=0:env['CS_GROWTH_JOURNEY_CLAIM']=str(claim)
 if a.owned_heroes:env['CS_GROWTH_JOURNEY_OWNED']='1'
 if stage=='resume':env['CS_GROWTH_JOURNEY_RELOAD']='1'
 if stage=='final':env['CS_GROWTH_JOURNEY_FINAL']='1'
 if stage=='layout':env['CS_GROWTH_JOURNEY_LAYOUT']='1'
 done={'checkpoint':'DONE journey checkpoint','resume':'DONE journey reward','claim':'DONE journey claim','final':'DONE journey final','layout':'DONE journey layout'}[stage]
 with (dest/f'{stage}.log').open('w',encoding='utf-8') as stream:
  proc=subprocess.Popen([str(exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=stream,stderr=stream)
  try:
   deadline=time.monotonic()+300
   while time.monotonic()<deadline:
    text=trace.read_text(encoding='utf-8')
    assert 'FAIL' not in text,text
    if done in text:
     (dest/f'{stage}-checks.log').write_text(text,encoding='utf-8');print(f'PASS {height} mode={mode} claim={claim} {stage}',flush=True);return text
    assert proc.poll() is None,(stage,proc.returncode,dest)
    time.sleep(.1)
   raise TimeoutError(str(dest))
  finally:
   if proc.poll() is None:proc.terminate()
   proc.wait(15)
for height in ([a.height] if a.height else [850,1408]):
 if a.layout_only:
  for mode in ([a.mode] if a.mode is not None else [0,1]):
   assert mode in (0,1),'Layout capture covers formation challenges'
   dest=out/f'layout-{mode}-{height}';run(dest,height,mode,'layout');results.append(dict(height=height,mode=mode,path=str(dest),fixture='prepared visual state; no inventory, currency or victory granted'))
 elif not a.claims_only and not a.owned_heroes:
  for mode in ([a.mode] if a.mode is not None else [0,1,2]):
   dest=out/f'mode-{mode}-{height}'
   for stage in ('checkpoint','resume','final'):
    run(dest,height,mode,stage)
    if stage=='checkpoint':
     shutil.copytree(dest/'account',dest/'checkpoint-account')
     _,tables=parse(dest/'checkpoint-account/serverdb.dat')
     cols,rows=next((c,r) for n,c,r in tables if n=='player_flag')
     flags=[dict(zip(cols,row.split('\t'))) for row in rows]
     journal=''.join(chr(int(f['value'])) for f in sorted((f for f in flags if f['flag_kind']=='22'),key=lambda f:int(f['flag_idx'])))
     assert journal==(dest/'expected-run.txt').read_text(encoding='utf-8').strip(),'Published checkpoint differs before cold native load'
   results.append(dict(height=height,mode=mode,path=str(dest),stages=3))
 if a.mode is None and not a.layout_only:
  for claim in ([1,4] if a.owned_heroes else range(5)):
   dest=out/f'claim-{claim}-{height}'
   for stage in ('claim','final'):run(dest,height,0,stage,claim)
   results.append(dict(height=height,claim=claim,path=str(dest),stages=2))
 (out/'summary.json').write_text(json.dumps(dict(exe=str(exe),sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),results=results,fixture='30 active days; crew mode funds one owned companion. Not elapsed retention or natural companion acquisition.'),ensure_ascii=False,indent=2),encoding='utf-8')
print(out/'summary.json')
