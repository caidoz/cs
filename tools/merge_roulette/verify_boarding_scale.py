"""Real renderer: all nineteen castles retain at least their room actor zoom while boarding."""
import argparse
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe',default='cs.exe')
args=parser.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/args.exe
for height in (850,1408):
    folder=f'boarding-room-scale-20261219-{height}'
    account=ROOT/'output/item-series/runtime'/folder/'account'
    account.mkdir(parents=True,exist_ok=True)
    runtime.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1',
        'CS_NATIVE_CAMP_REVIEW':'1','CS_BASE_CAMP_REVIEW':'1','CS_BOARDING_SCALE_REVIEW':'1',
        'CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},
        folder,'DONE boarding room scale review',9)
    checks=(account.parent/'checks.log').read_text(encoding='utf-8')
    assert checks.count('PASS boarding heroes and crew never shrink below this castle room zoom')==57
    assert checks.count('PASS whole boarding party shares enlarged source pixel zoom')==57
    print(f'PASS {height}: nineteen castles, three boarding phases, hero/support/crew floor and no doorway shrinking',flush=True)
