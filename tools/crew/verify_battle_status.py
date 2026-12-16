"""Explicit status display fixtures, not acquisition or proc-rate evidence."""
from pathlib import Path
import importlib.util
from PIL import Image, ImageChops
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('native_review',ROOT/'tools/items/verify_runtime.py')
review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
review.EXE=ROOT/'proj.win32/Debug.win32/cs.status-preview.exe'
for height in (850,1408):
    folder=f'battle-status-{height}'
    account=ROOT/'output/item-series/runtime'/folder/'account'
    account.mkdir(parents=True,exist_ok=True)
    review.run(height,{'CS_CREW_SKILL_SAMPLE':'buff','CS_BATTLE_STATUS_REVIEW':'1',
                      'CS_QA_ACCOUNT_PATH':account.as_posix()+'/', 'CS_DEBUG_LOCAL_SAVE':'1'},
               folder,'DONE battle status presentation',13)
    path=ROOT/'output/item-series/runtime'/folder
    with Image.open(path/'status-stun-a.png') as a, Image.open(path/'status-stun-b.png') as b:
        assert ImageChops.difference(a.convert('RGB'),b.convert('RGB')).getbbox(), 'Stun presentation did not animate'
    with Image.open(path/'status-clear-before.png') as a, Image.open(path/'status-petrified.png') as b:
        assert ImageChops.difference(a.convert('RGB'),b.convert('RGB')).getbbox(), 'Missing petrification presentation'
    with Image.open(path/'status-turn-stun-a.png') as a, Image.open(path/'status-turn-stun-b.png') as b:
        assert ImageChops.difference(a.convert('RGB'),b.convert('RGB')).getbbox(), 'Tactical stun presentation did not animate'
print('PASS original status icons and animated effects, cleared-state/account checks at two native desktop viewports')
