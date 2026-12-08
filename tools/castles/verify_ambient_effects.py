"""Compare original native castle pixels against animated layers; never touch account assets."""
from pathlib import Path
import argparse,hashlib,json,math,os,shutil,subprocess,time,sys
from PIL import Image,ImageChops,ImageDraw
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.castle-ambient.exe');p.add_argument('--height',type=int,default=1408);a=p.parse_args()
out=ROOT/'output/castle-effects-audit'/f'native-{a.height}-{time.time_ns()}';out.mkdir(parents=True)
source=ROOT/'output/rail-story/pvp-play-unified-entry-850/run-1796662816537040600/debug-pvp-play-account'
account=out/'debug-ambient-account';shutil.copytree(source,account)
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
sys.path.insert(0,str(ROOT/'server/tools'));from split_dump import parse
def ownership(path):
 _,tables=parse(path);snapshot={}
 for name,cols,rows in tables:
  if name=='player':
   fields=['lv','exps','gold','heart','coin','hammer','castle','stage','own_robin','own_diana','own_maxx','own_grid32']
   snapshot[name]=[{k:dict(zip(cols,row.split('\t')))[k] for k in fields} for row in rows]
  elif name.startswith('inventory') or name in ('player_castle','player_consumable','hero_equip','hero_skill','hero_skill_slot','crew_slot'):
   snapshot[name]=sorted('\t'.join(value for col,value in zip(cols,row.split('\t')) if col!='user_id') for row in rows)
  elif name=='player_flag':
   snapshot['worn_fragments']=sorted('\t'.join(value for col,value in zip(cols,row.split('\t')) if col!='user_id') for row in rows if int(dict(zip(cols,row.split('\t')))['flag_kind']) in (4,5,6,7,10,14,15,17))
 return snapshot
before=ownership(account/'serverdb.dat')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_CASTLE_EFFECTS='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
with (out/'native.log').open('w',encoding='utf-8') as log:
 proc=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 try:
  end=time.monotonic()+240
  while time.monotonic()<end:
   trace=(out/'phases.log').read_text() if (out/'phases.log').exists() else ''
   if 'FAIL' in trace:raise RuntimeError(trace)
   if 'DONE castle effects review' in trace:break
   if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
   time.sleep(.2)
  else:raise TimeoutError(trace)
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
rows=[json.loads(s) for s in (out/'regions.jsonl').read_text().splitlines()]
assert len(rows)==38 and trace.count('PASS effect capture')==152
reports=[]
for row in rows:
 stem=f"stage-{row['stage']:02}-{'interior' if row['interior'] else 'exterior'}"
 original=Image.open(out/(stem+'-0.png')).convert('RGB');first=Image.open(out/(stem+'-1.png')).convert('RGB');second=Image.open(out/(stem+'-2.png')).convert('RGB')
 assert original.size==(640,a.height)
 sw,sh=row['size'];z=min(560/sw,(a.height-180)/sh);left=40+int((560-sw*z)*.5);top=40+int((a.height-180-sh*z)*.5)
 mask=Image.new('L',original.size,255);draw=ImageDraw.Draw(mask)
 def ignore(x,y,w,h):draw.rectangle((math.floor(left+x*z)-3,math.floor(top+y*z)-3,math.ceil(left+(x+w)*z)+3,math.ceil(top+(y+h)*z)+3),fill=0)
 for kind,x,y,w,h in row['regions']:
  ignore(x,y,w,h)
  if kind==2:
   # Complete possible original-pixel plume travel, including expansion and wind.
   ignore(x-w*.5-50,y-h*.5-110,w*2+170,h*2+160)
 difference=ImageChops.difference(original,first)
 outside=ImageChops.multiply(difference,Image.merge('RGB',(mask,mask,mask)))
 extrema=outside.getextrema();maximum=max(t[1] for t in extrema)
 changed=ImageChops.difference(first,second).getbbox() is not None
 reports.append(dict(stage=row['stage'],interior=row['interior'],regions=len(row['regions']),outside_effect_max_channel_delta=maximum,moving=changed))
assert all(r['outside_effect_max_channel_delta']==0 for r in reports),[r for r in reports if r['outside_effect_max_channel_delta']]
assert all(r['moving'] for r in reports if r['regions']),[r for r in reports if r['regions'] and not r['moving']]
result=dict(passed=True,height=a.height,captures=152,source_account_file_unchanged=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,isolated_account_assets_unchanged=before==ownership(account/'serverdb.dat'),original_colors_outside_effects_exact=True,cases=reports)
result['passed']=result['source_account_file_unchanged'] and result['isolated_account_assets_unchanged']
(out/'result.json').write_text(json.dumps(result,indent=2));assert result['passed']
print(json.dumps({'passed':True,'evidence':str(out.relative_to(ROOT)),'captures':152,'cases':38,'outside_effect_pixels':'exact match'}),flush=True)
