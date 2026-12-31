"""Isolated native fixtures: real Core pointer drags and release acknowledgements."""
from pathlib import Path
import argparse
import importlib.util
from concurrent.futures import ThreadPoolExecutor

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='proj.win32/Debug.win32/cs.exe')
parser.add_argument('--height', type=int, nargs='+', default=[850, 1408])
parser.add_argument('--lesson', nargs='+', default=['inspire', 'heal', 'shield', 'expose', 'strike', 'volley', 'chill', 'burn', 'cannon', 'summon', 'hero'])
parser.add_argument('--workers', type=int, default=2)
parser.add_argument('--output-prefix', default='')
args = parser.parse_args()
spec = importlib.util.spec_from_file_location('native_review', ROOT/'tools/items/verify_runtime.py')
review = importlib.util.module_from_spec(spec)
spec.loader.exec_module(review)
review.EXE = (ROOT/args.exe).resolve()
def run_case(case):
    height, mode = case
    folder = f'{args.output_prefix}crew-strategy-{mode}-{height}'
    account = ROOT/'output/item-series/runtime'/folder/'debug-strategy-account'
    account.mkdir(parents=True, exist_ok=True)
    review.run(height, {'CS_CREW_SKILL_SAMPLE': 'buff', 'CS_CREW_STRATEGY_REVIEW': mode,
                       'CS_DEBUG_LOCAL_SAVE': '1', 'CS_QA_ACCOUNT_PATH': account.as_posix()+'/'},
               folder, 'DONE crew strategy tutorial', 2)

with ThreadPoolExecutor(max_workers=args.workers) as pool:
    list(pool.map(run_case, [(h, mode) for h in args.height for mode in args.lesson]))
print('PASS selected strategic lessons and physical grid-to-world movement through actual Core input; native desktop viewport checks')
