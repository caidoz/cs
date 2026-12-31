"""Native outdoor actors preserve size ratios at shared source-pixel scales."""
import argparse
from pathlib import Path
import sys
import time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',default='cs.exe');a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
    folder=f'outdoor-actor-scale-fixed-20261221-{height}-{time.time_ns()}'
    account=ROOT/'output/item-series/runtime'/folder/'account';account.mkdir(parents=True,exist_ok=True)
    runtime.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1',
        'CS_NATIVE_CAMP_REVIEW':'1','CS_LOBBY_HERO_SCALE_REVIEW':'1',
        'CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE restored lobby hero scale review',3)
    text=(account.parent/'checks.log').read_text(encoding='utf-8')
    assert text.count('PASS outdoor heroes and companions preserve native size ratios at common fixed scales')==3
    assert text.count('PASS human companion and dog use identical pixel zoom')==3
    assert text.count('PASS outdoor child and dog apply shared world multiplier to 54px and 45px bases')==3
    assert text.count('PASS card and indoor calibration remain unchanged')==3
    print(f'PASS {height}: three heroes and sixty-four companions retain common pixel scales and native size ratios across poses',flush=True)
