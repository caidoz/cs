"""Native battle-action rectangles retain their authored drawing and input bounds."""
import argparse
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.exe')
a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
    folder=f'battle-button-size-20261219-{height}'
    account=ROOT/'output/item-series/runtime'/folder/'account'
    account.mkdir(parents=True,exist_ok=True)
    runtime.run(height,{'CS_UI_BUTTON_REVIEW':'1','CS_BATTLE_BUTTON_REVIEW':'1',
        'CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},
        folder,'DONE battle button size review',2)
    text=(account.parent/'checks.log').read_text(encoding='utf-8')
    assert text.count('PASS battle action faces and input keep all three authored rectangles')==2
    print(f'PASS {height}: cannon/attack/roulette retain authored sizes and exact enabled/disabled input bounds',flush=True)
