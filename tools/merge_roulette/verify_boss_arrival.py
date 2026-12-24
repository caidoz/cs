"""Isolated boss-banner/audio checks and same-scene wave-transition comparisons."""
from pathlib import Path
import argparse,sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--mode',choices=('before','after','boss','turn'),required=True);p.add_argument('--label',default='boss-arrival-20261224');a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
 folder=f'{a.label}-{a.mode}-{height}'
 account=ROOT/'output/item-series/runtime'/folder/'account';account.mkdir(parents=True,exist_ok=True)
 (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
 flags={'CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/','CS_SOCIAL_REVIEW_URL':''}
 if a.mode=='turn':
  flags.update(CS_COMBAT_TEXT_REVIEW='1',CS_TURN_TIMELINE_REVIEW='1')
  runtime.run(height,flags,folder,'DONE SRPG turn timeline',26)
  text=(account.parent/'checks.log').read_text(encoding='utf-8')
  assert 'PASS SRPG turn timeline preserves combat model and ownership' in text
 elif a.mode=='boss':
  flags['CS_BOSS_ARRIVAL_REVIEW']='1'
  runtime.run(height,flags,folder,'DONE boss arrival review',8)
  text=(account.parent/'checks.log').read_text(encoding='utf-8')
  for required in ('muted boss arrival plays no voice','turn presentation waits behind boss banner','boss presentation preserves combat and ownership','boss warning emitted exactly once','dedicated boss warning decoded and playing','turn banner resumes after boss warning'):
   assert 'PASS '+required in text,required
 else:
  flags['CS_WAVE_TRANSITION_REVIEW']='1'
  runtime.run(height,flags,folder,'DONE wave transition review',17)
  text=(account.parent/'checks.log').read_text(encoding='utf-8')
  assert text.count('PASS defeat travel incoming settle input lock and preserved board')==3
  assert text.count('PASS reward acknowledgement holds incoming enemy and health empty for ninety frames')==3
 print('PASS',a.mode,height,flush=True)
