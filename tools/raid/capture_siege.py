"""PVP(공성전)를 실제 화면·입력으로 한 판 돌려 장면을 남긴다(CS_MERGE_SIEGE_REVIEW)."""
from pathlib import Path
import argparse
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime  # noqa: E402

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe', default='cs.tutorial-review.exe')
parser.add_argument('--heights', type=int, nargs='+', default=[850, 1408])
args = parser.parse_args()
verify_runtime.EXE = ROOT / 'proj.win32/Debug.win32' / args.exe
failed = False
for height in args.heights:
    try:
        verify_runtime.run(height, {'CS_MERGE_SIEGE_REVIEW': '1'}, f'siege/{height}', 'DONE siege review', 7)
    except RuntimeError as error:
        failed = True
        print(f'FAIL {height}\n{error}')
sys.exit(1 if failed else 0)
