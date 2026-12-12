"""Isolated native group fixtures, not natural acquisition or live-device evidence."""
from pathlib import Path
import importlib.util
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('native_review',ROOT/'tools/items/verify_runtime.py')
review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
review.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
for height in (850,1408):
    folder=f'group-encounter-{height}'
    account=ROOT/'output/item-series/runtime'/folder/'account';account.mkdir(parents=True,exist_ok=True)
    review.run(height,{'CS_CREW_SKILL_SAMPLE':'buff','CS_GROUP_ENCOUNTER_REVIEW':'1',
        'CS_QA_ACCOUNT_PATH':account.as_posix()+'/', 'CS_DEBUG_LOCAL_SAVE':'1'},
        folder,'DONE grouped encounter presentation',5)
print('PASS one/two/three real native bodies, surviving group after lead death, paid attack and account invariants at two desktop viewports')
