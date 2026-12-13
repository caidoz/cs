"""Native formation baseline regression in isolated strategy fixtures."""
from pathlib import Path
import importlib.util
import json
import argparse
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('native_review',ROOT/'tools/items/verify_runtime.py')
review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
parser=argparse.ArgumentParser();parser.add_argument('--exe',default=str(ROOT/'proj.win32/Debug.win32/cs.damage-accumulate.exe'));args=parser.parse_args()
review.EXE=Path(args.exe).resolve()
for height in (850,1408):
 folder=f'formation-ground-{height}'
 dest=ROOT/'output/item-series/runtime'/folder
 account=dest/'account';account.mkdir(parents=True,exist_ok=True)
 review.run(height,{'CS_CREW_SKILL_SAMPLE':'buff','CS_CREW_STRATEGY_REVIEW':'strike',
                   'CS_FORMATION_GROUND_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/',
                   'CS_DEBUG_LOCAL_SAVE':'1'},folder,'DONE crew strategy tutorial',3)
 text=(dest/'checks.log').read_text(encoding='utf-8')
 assert 'PASS grounded hero and companion share rendered foot anchor' in text,text
 assert 'PASS Core row drag preserves shared ground baseline' in text,text
 assert 'PASS Core row drag separates companion within its column' in text,text
 print('PASS shared rendered baseline',height,flush=True)
