"""Capture native stat sprites and the dedicated SRPG phase pennants, isolated account."""
import argparse
from pathlib import Path
import sys
import time
import shutil

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs-combat-text-20261220.exe')
a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
    folder=f'combat-text-{height}-{time.time_ns()}'
    account=ROOT/'output/item-series/runtime'/folder/'account'
    account.mkdir(parents=True)
    runtime.run(height,{'CS_COMBAT_TEXT_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE combat text sprite review',7)
    text=(account.parent/'checks.log').read_text(encoding='utf-8')
    assert 'PASS stat sprite feed preserves combat model and ownership' in text
    assert 'PASS turn sprite motion preserves combat model and ownership' in text
    selected=ROOT/'output/combat-text-20261220'/f'native-{height}'
    selected.mkdir(parents=True,exist_ok=True)
    for image in account.parent.glob('*.png'):shutil.copy2(image,selected/image.name)
    shutil.copy2(account.parent/'checks.log',selected/'checks.log')
    print(f'PASS {height}: native text atlas, stat values, both turn sweeps, unchanged combat and account',flush=True)
