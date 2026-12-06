"""Render 16,384 distinct captions across real native frames on isolated accounts."""
from pathlib import Path
import argparse,sys,time
root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'tools/items'))
import verify_runtime
p=argparse.ArgumentParser();p.add_argument('--exe',required=True);p.add_argument('--height',type=int,nargs='+',default=[850,1408]);a=p.parse_args()
verify_runtime.EXE=root/'proj.win32/Debug.win32'/a.exe
for height in a.height:
    folder=f'text-pool/{height}/run-{time.time_ns()}'
    account=root/'output/item-series/runtime'/folder/'debug-text-pool-account';account.mkdir(parents=True)
    verify_runtime.run(height,{'CS_MERGE_TEXT_POOL_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE text pool review',1)
    print('PASS native changing captions remain bounded',height,account.parent,flush=True)
