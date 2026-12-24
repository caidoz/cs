"""Exercise real gear contacts at full, nearly full and empty guard; isolated accounts."""
from pathlib import Path
import argparse
import sys

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs-three-tutorial-20261223.exe')
p.add_argument('--before',action='store_true',help='Reconstruct the former +0 contact display for visual comparison')
a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
    folder=f'armor-support-20261223-{height}-'+('before' if a.before else 'after')
    account=ROOT/'output/item-series/runtime'/folder/'account'
    account.mkdir(parents=True,exist_ok=True)
    flags={'CS_COMBAT_TEXT_REVIEW':'1','CS_GEAR_SUPPORT_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1',
           'CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
    if a.before:flags['CS_GEAR_SUPPORT_BEFORE']='1'
    runtime.run(height,flags,folder,'DONE armor support review',3)
    text=(account.parent/'checks.log').read_text(encoding='utf-8')
    assert text.count('PASS armor contact family=')==9
    assert text.count('PASS repeated contact emits no duplicate support number')==9
    assert 'PASS armor presentation preserves ownership' in text
    print(f'PASS {height}: all three armor families, capped guard unchanged, exact nominal amount and one event per contact')
