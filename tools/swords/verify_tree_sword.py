"""Isolated actual equipped hero captures for the tree sword."""
from pathlib import Path
import sys,time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime
verify_runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
for height in (850,1408):
 folder=f'tree-sword/{height}/{time.time_ns()}'
 account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
 verify_runtime.run(height,{'CS_TREE_SWORD_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE tree sword review',1)
 print('PASS actual tree sword native poses',height,folder,flush=True)
