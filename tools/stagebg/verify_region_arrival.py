"""Capture native region arrival and its fade against all nineteen scene routes."""
from pathlib import Path
import argparse,json,sys,time
ROOT=Path(__file__).resolve().parents[2];sys.path.insert(0,str(ROOT/'tools/items'));import verify_runtime as runtime
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');p.add_argument('--heights',type=int,nargs='+',default=[850,1408]);a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in a.heights:
 folder=f'region-arrival-20261221/{height}-{time.time_ns()}';dest=ROOT/'output/item-series/runtime'/folder;account=dest/'isolated-account';account.mkdir(parents=True)
 runtime.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1','CS_REGION_ARRIVAL_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE region arrival review',57)
 trace=(dest/'checks.log').read_text(encoding='utf-8')
 assert trace.count('PASS new region arrival excludes resumed and cleared runs')==19
 assert trace.count('PASS arrival draws exact next region scenery')==57
 assert trace.count('PASS arrival preserves battle journal wallet and energy')==57
 (dest/'summary.json').write_text(json.dumps(dict(passed=True,height=height,scenes=19,captures=57,resumed_runs_excluded=True,cleared_regions_excluded=True,no_gameplay_changes=True),indent=2))
 print('PASS region arrival',height,dest,flush=True)
