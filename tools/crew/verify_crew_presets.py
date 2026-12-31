"""Isolated funded Windows UI/boarding review, not natural progression."""
from pathlib import Path
import argparse,os,subprocess,time,json
root=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe');p.add_argument('--battle',action='store_true');p.add_argument('--cooldowns',action='store_true');p.add_argument('--detail',action='store_true');p.add_argument('--effects',action='store_true');p.add_argument('--height',type=int,default=1408);p.add_argument('--crew',type=int,default=0);a=p.parse_args()
out=root/'output'/('crew-preset-'+str(time.time_ns()));(out/'account').mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_SOCIAL_REVIEW_URL='',CS_HIDE_DEBUG='1')
if a.battle or a.cooldowns or a.effects:
 env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(a.height),CS_MERGE_REVIEW_PATH=out.as_posix()+'/',CS_CREW_PRESET_BATTLE_REVIEW='1')
 trace=out/'checks.log';done='DONE crew preset battle review'
 if a.cooldowns:
  env.pop('CS_CREW_PRESET_BATTLE_REVIEW');env['CS_CREW_SKILL_TURNS_REVIEW']='1';done='DONE crew skill turns native review'
 if a.effects:
  env.pop('CS_CREW_PRESET_BATTLE_REVIEW');env['CS_EFFECT_TIMING_REVIEW']='1';done='DONE effect timing native review'
else:
 env.update(CS_CREW_DETAIL_REVIEW='1',CS_CREW_ROOM_REVIEW='1',CS_CREW_PRESET_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height))
 trace=out/'phases.log';done='DONE crew preset upgraded room'
 if a.detail:
  env.pop('CS_CREW_ROOM_REVIEW');env.pop('CS_CREW_PRESET_REVIEW');env['CS_CREW_DETAIL_CASE']=str(a.crew);done='DONE crew detail capture'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
print(out,flush=True)
with (out/'native.log').open('w') as log:
 proc=subprocess.Popen([str(root/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,creationflags=subprocess.IDLE_PRIORITY_CLASS)
 try:
  deadline=time.monotonic()+180
  while time.monotonic()<deadline:
   text=trace.read_text(encoding='utf-8') if trace.exists() else ''
   assert 'FAIL' not in text,text[-3000:]
   if done in text:
    names=['effects-01-applied-2','effects-02-cannon-1','effects-03-expired-0'] if a.effects else ['cooldown-01-used','cooldown-02-waiting'] if a.cooldowns else ['preset-01-weapons','preset-02-castle-deploy','preset-03-companion-flight','preset-04-landed'] if a.battle else ['crew-detail'] if a.detail else ['crew-detail','crew-preset-upgraded']
    if any(not (out/(name+'.png')).exists() or not (out/(name+'.png')).read_bytes().endswith(bytes.fromhex('0000000049454e44ae426082')) for name in names):
     time.sleep(.1);continue
    (out/'summary.json').write_text(json.dumps(dict(passed=True,battle=a.battle,cooldowns=a.cooldowns,effects=a.effects,detail=a.detail,height=a.height,scope='Funded isolated Windows native fixture'),indent=2));print('PASS '+str(out),flush=True);break
   assert proc.poll() is None,f'Native exit {proc.returncode}'
   time.sleep(.2)
  else:raise TimeoutError(out)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
