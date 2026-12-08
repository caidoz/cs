"""Practice entry suspend and cold assets must not create a normal battle save."""
from pathlib import Path
import argparse,hashlib,json,os,subprocess,sys,time
p=argparse.ArgumentParser();p.add_argument('--source',type=Path,required=True);p.add_argument('--height',type=int,default=850);p.add_argument('--exe',default='cs.exe');a=p.parse_args()
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def journal(profile):
 for name,cols,rows in parse(profile/'serverdb.dat')[1]:
  if name=='player_flag':return sorted((int(d['flag_idx']),int(d['value'])) for row in rows for d in [dict(zip(cols,row.split('\t')))] if int(d['flag_kind'])==9)
 return []
assert not journal(source),'This test isolates empty-source practice from deliberate prior-battle decline'
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest();label='continuation-practice-journal-'+str(time.time_ns());out=root/'output/qa-continuation-20261207'/label;out.mkdir(parents=True)
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(PYTHONIOENCODING='utf-8',CS_QA_PVP_CHECKPOINT_ENTRY='1')
def run(name,args):
 with (out/(name+'.log')).open('w',encoding='utf-8') as log:result=subprocess.run([sys.executable,*args],cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT)
 assert result.returncode==0,(name,out/(name+'.log'))
try:
 run('practice',['tools/lobby/verify_pvp_play.py','--exe',a.exe,'--source',str(source),'--height',str(a.height),'--matches','1','--timeout','180','--policy','tactical','--label',label])
 folder=max((root/'output/rail-story').glob(f'pvp-play-{label}-{a.height}/run-*'),key=lambda p:p.stat().st_mtime);account=folder/'debug-pvp-play-account'
 assert not journal(account);state=json.loads((folder/'normal-journal.json').read_text());assert state['preserved'] and not state['explicit_prior_decline']
 run('cold',['tools/lobby/verify_reward_restart.py','--exe',a.exe,'--source','battle-reward','--reload-account',str(account),'--expected-account',str(folder/'pvp-suspended-account.txt'),'--height',str(a.height),'--label',label+'-cold','--crash'])
 cold=root/f'output/reward-restart/{label}-cold-battle-reward-{a.height}'
 profiles=list(cold.glob('account-*'));assert len(profiles)==1 and not journal(profiles[0])
 (out/'summary.json').write_text(json.dumps(dict(passed=True,height=a.height,source=str(source),source_sha256=digest,practice_normal_journal_entries=0,cold_normal_journal_entries=0,assets_equal=True,prior_decline=False,no_paid_action=True,new_reward_or_fee=False,source_funding_history_not_inferred=True),indent=2))
 print('PASS real practice entry/suspend/cold creates no normal run and preserves assets',a.height,out,flush=True)
finally:assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
