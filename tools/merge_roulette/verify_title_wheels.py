"""Verify rolling title entrance and parked lobby handoff in isolated accounts."""
import argparse
import sys
import time
from pathlib import Path
ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime as runtime
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs_title_wheel_review.exe')
args = parser.parse_args()
runtime.EXE = ROOT / 'proj.win32/Debug.win32' / args.exe
for height in (850, 1408):
    for flag, captures in (('CS_TITLE_ENTRANCE_REVIEW', 25), ('CS_TITLE_CAMP_REVIEW', 4)):
        folder = f'title-wheels-{height}-{flag.lower()}'
        account = ROOT / 'output/item-series/runtime' / folder / f'account-{time.time_ns()}'
        account.mkdir(parents=True)
        (account / 'terms.txt').write_text('#terms\t1\n#age_ok\t1\n', encoding='utf-8')
        runtime.run(height, {'CS_PORTRAIT_REVIEW': '1', 'CS_PORTRAIT_LOBBY': '1',
                            flag: '1', 'CS_QA_ACCOUNT_PATH': account.as_posix() + '/'},
                    folder, 'DONE portrait review', captures)
        trace = (account.parent / 'checks.log').read_text(encoding='utf-8')
        if flag == 'CS_TITLE_ENTRANCE_REVIEW':
            for check in ('title wheel travel follows eased hull displacement',
                          'entering title wheels keep rolling', 'arrived title wheels cruise slowly'):
                assert 'PASS ' + check in trace, trace
        else:
            assert 'PASS title and lobby keep castle, rails and backdrop stationary' in trace, trace
print('PASS title wheels follow entrance displacement then cruise very slowly at both heights')
