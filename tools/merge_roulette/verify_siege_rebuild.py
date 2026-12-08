"""Native synthetic full-board strategy fixture; no normal acquisition claim."""
from pathlib import Path
import argparse,json,sys,time
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root/'tools/items'));import verify_runtime
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.qa5h.fixture.exe');a=p.parse_args();verify_runtime.EXE=root/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
 folder=f'siege-rebuild/{height}/run-{time.time_ns()}';out=root/'output/item-series/runtime'/folder;account=out/'debug-siege-account';account.mkdir(parents=True)
 verify_runtime.run(height,{'CS_MERGE_SIEGE_REVIEW':'1','CS_FOE_REBUILD_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE opponent rebuild review',3)
 trace=(out/'checks.log').read_text(encoding='utf8');assert 'PASS native opponent discards two individual defensive cards' in trace
 (out/'summary.json').write_text(json.dumps(dict(passed=True,height=height,synthetic_board=True,synthetic_guard=True,synthetic_one_cell_calibration=True,normal_acquisition=False,physical_device=False,one_paid_growth_action=True),indent=2))
 print('PASS synthetic native visible rebuild',height,out,flush=True)
