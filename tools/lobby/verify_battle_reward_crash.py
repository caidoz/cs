"""Actual Core victory, explicit suspend or immediate kill, cold check and replay."""
import argparse,hashlib,json,shutil,subprocess,sys,time
from pathlib import Path
p=argparse.ArgumentParser()
p.add_argument('--exe',default='cs.exe')
p.add_argument('--account',type=Path,required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--label',default='qa-battle-reward-crash')
p.add_argument('--cannon',action='store_true')
p.add_argument('--suspend-hook',action='store_true',help='Use production suspend hooks instead of immediate termination without suspend')
p.add_argument('--boundary',choices=('closed','opening','card','summary'),default='closed')
p.add_argument('--completed-region',action='store_true',help='Require a completed-region presentation receipt and replay without another battle or grant')
a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.account.resolve()
assert source.is_relative_to(root/'output') and (source/'serverdb.dat').is_file()
assert a.label and all(c.isalnum() or c=='-' for c in a.label)
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
dest=root/f'output/rail-story/{a.label}-source-{a.height}'/('account-'+str(time.time_ns()));shutil.copytree(source,dest)
out=root/f'output/rail-story/{a.label}-{a.height}';out.mkdir(parents=True,exist_ok=True)
def run(name,tool,arguments):
 with (out/(name+'.log')).open('w',encoding='utf-8') as stream:
  result=subprocess.run([sys.executable,str(root/tool),'--exe',a.exe,'--height',str(a.height)]+arguments,cwd=root,stdout=stream,stderr=subprocess.STDOUT)
 assert result.returncode==0,(name,out/(name+'.log'))
def receipt_state():
 sys.path.insert(0,str(root/'server/tools'))
 from split_dump import parse
 _,tables=parse(dest/'serverdb.dat');flags={};heart=None
 for name,cols,rows in tables:
  if name=='player':heart=int(dict(zip(cols,rows[0].split('\t')))['heart'])
  if name=='player_flag':
   for row in rows:
    value=dict(zip(cols,row.split('\t')));flags[int(value['flag_kind']),int(value['flag_idx'])]=int(value['value'])
 return dict(heart=heart,region_receipt=[flags.get((20,i),0) for i in range(12,16)],run_bytes=sum(k==9 and i<8191 for k,i in flags))
try:
 checkpoint=a.label+'-checkpoint';checkpoint_dir=root/f'output/rail-story/{checkpoint}-{a.height}'
 run('victory','tools/lobby/verify_rail_story.py',['--resume-account',str(dest),'--normal','--checkpoint-reward','--suspend-checkpoint' if a.suspend_hook else '--crash-checkpoint','--reward-boundary',a.boundary,'--label',checkpoint,'--timeout','300']+(['--cannon'] if a.cannon else []))
 if a.suspend_hook:assert 'OBS reward checkpoint called production NetSuspend hook' in (checkpoint_dir/'phases.log').read_text(encoding='utf-8')
 run('cold-assets','tools/lobby/verify_reward_restart.py',['--source','battle-reward','--reload-account',str(dest),'--expected-account',str(checkpoint_dir/'live-reward-account.txt'),'--label',a.label+'-assets','--crash'])
 before=receipt_state()
 run('chest-replay','tools/lobby/verify_rail_story.py',['--resume-account',str(dest),'--normal','--encounters','1','--resume-reward',str(checkpoint_dir),'--label',a.label+'-replay','--timeout','300'])
 after=receipt_state()
 assert before['region_receipt']==after['region_receipt'] and after['heart']>=before['heart'],(before,after)
 if a.completed_region:
  replay=(root/f'output/rail-story/{a.label}-replay-{a.height}/phases.log').read_text(encoding='utf-8')
  assert 'PASS sortie completes and returns to lobby after reward' in replay
  assert before['run_bytes']>0 and after['run_bytes']==0,(before,after)
 (out/'receipt-state.json').write_text(json.dumps(dict(before=before,after=after),indent=2),encoding='utf-8')
 (out/'summary.json').write_text(json.dumps({'source':str(source),'source_sha256':digest,'account':str(dest),'height':a.height,'boundary':a.boundary,'production_suspend_hook':a.suspend_hook,'immediate_kill_without_suspend':not a.suspend_hook,'live_assets_match_cold':True,'chest_replay_grants_nothing':True,'completed_region_chest_resume_supported':True if a.completed_region else None,'new_funding_or_progress_injection':False,'source_funding_history_not_inferred':True},indent=2),encoding='utf-8')
 print('PASS real victory '+('production suspend' if a.suspend_hook else 'immediate kill')+', cold live-account match'+(' and completed-region replay returns to lobby' if a.completed_region else ' and reward replay without duplicate grants'),a.height,flush=True)
finally:
 assert digest==hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest(),'Frozen source modified'
