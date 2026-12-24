"""Native before/after locked expedition and unlocked neighbor on isolated accounts."""
from pathlib import Path
import argparse
import json
import sys
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',required=True)
p.add_argument('--label',choices=['before','after'],required=True)
a=p.parse_args()
out=ROOT/'output/expedition-lock-gray-20261223'
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
    name=f'expedition-lock-gray-20261223-{height}-{a.label}'
    folder=ROOT/'output/item-series/runtime'/name
    account=folder/'account';account.mkdir(parents=True,exist_ok=True)
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
    runtime.run(height,{'CS_EXPEDITION_LOCK_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1',
                       'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1','CS_PORTRAIT_STAGE':'0',
                       'CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},
                name,('expedition-locked.png' if a.label=='before' else 'DONE expedition lock review'),1 if a.label=='before' else 2)
    for state in (('locked',) if a.label=='before' else ('locked','unlocked')):
        with Image.open(folder/f'expedition-{state}.png') as image:
            image.save(out/f'{height}-{a.label}-{state}.png')
    checks=(folder/'checks.log').read_text(encoding='utf-8')
    assert checks.count('PASS expedition native tap retains preparation or locked notice')==(1 if a.label=='before' else 2)
    assert checks.count('PASS expedition inspection does not spend resources')==(1 if a.label=='before' else 2)
    (out/f'{height}-{a.label}-checks.log').write_text(checks,encoding='utf-8')
print(f'PASS {a.label}: actual gates, locked notice, unlocked preparation and unchanged resources')
