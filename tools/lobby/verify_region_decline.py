"""Decline an actual paid region receipt, then cold-check its assets and retirement."""
from pathlib import Path
import argparse,hashlib,json,shutil,subprocess,sys,time
p=argparse.ArgumentParser();p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,default=850);p.add_argument('--exe',default='cs.exe');a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
label='continuation-decline-'+str(time.time_ns());out=root/'output/qa-continuation-20261207'/label;out.mkdir(parents=True);account=out/'account';shutil.copytree(source,account)
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def state():
 _,tables=parse(account/'serverdb.dat');result={'run_bytes':0}
 for name,cols,rows in tables:
  if name=='player':
   fields=dict(zip(cols,rows[0].split('\t')));result['player']={key:fields[key] for key in ('lv','exps','gold','coin','hammer','heart')}
  if name=='player_flag':
   flags=[dict(zip(cols,row.split('\t'))) for row in rows];result['run_bytes']=sum(int(v['flag_kind'])==9 and int(v['flag_idx'])<8191 for v in flags)
 return result
def run(name,arguments):
 with (out/(name+'.log')).open('w',encoding='utf-8') as log:r=subprocess.run([sys.executable,*arguments],cwd=root,stdout=log,stderr=subprocess.STDOUT)
 assert r.returncode==0,(name,out/(name+'.log'))
try:
 before=state();assert before['run_bytes']>0
 run('decline',['tools/lobby/verify_rail_story.py','--exe',a.exe,'--resume-account',str(account),'--decline-region','--height',str(a.height),'--label',label,'--timeout','120'])
 after=state();assert after['run_bytes']==0 and after['player']==before['player'],(before,after)
 expected=root/f'output/rail-story/{label}-{a.height}/declined-account.txt';assert expected.is_file()
 run('cold-assets',['tools/lobby/verify_reward_restart.py','--exe',a.exe,'--source','battle-reward','--reload-account',str(account),'--expected-account',str(expected),'--height',str(a.height),'--label',label+'-cold','--crash'])
 (out/'summary.json').write_text(json.dumps(dict(passed=True,height=a.height,before=before,after=after,cold_assets_equal=True,source=str(source),source_sha256=digest,new_reward_or_cost=False,source_funding_history_not_inferred=True),indent=2))
 print('PASS actual region decline retires presentation only, preserves level EXP energy and assets across cold restart',a.height,out,flush=True)
finally:assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen source changed'
