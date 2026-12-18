"""Isolated native formation/death/escalation/castle-impact fixture."""
from pathlib import Path
import sys,time,argparse
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');a=p.parse_args()
verify_runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
 folder=f'siege-formation/{height}/{time.time_ns()}'
 account=ROOT/'output/item-series/runtime'/folder/'debug-siege-account';account.mkdir(parents=True)
 verify_runtime.run(height,{'CS_MERGE_SIEGE_REVIEW':'1','CS_SIEGE_FORMATION_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE siege formation review',6)
 print('PASS isolated native formation/death/escalation/castle impact',height,folder,flush=True)
