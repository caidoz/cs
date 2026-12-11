"""Native terminal-rule fixtures. Zero supplies are injected explicitly; HP is untouched."""
from pathlib import Path
import argparse
import importlib.util

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');a=p.parse_args()
spec=importlib.util.spec_from_file_location('native_review',ROOT/'tools/items/verify_runtime.py')
review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
review.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
    folder=f'siege-duel-budget-{height}'
    account=ROOT/'output/item-series/runtime'/folder/'debug-siege-account';account.mkdir(parents=True,exist_ok=True)
    review.run(height,{'CS_MERGE_SIEGE_REVIEW':'1','CS_SIEGE_BUDGET_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},
               folder,'DONE siege budget boundary',2)
print('PASS exhausted-budget result clocks, defender ties and untouched surviving HP; synthetic desktop boundary fixtures')
