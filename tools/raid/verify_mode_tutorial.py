"""보스 습격·공성전의 첫 안내를 실제 화면·입력으로 검증한다(CS_MODE_TUTORIAL_REVIEW).
결과: output/item-series/runtime/mode-tutorial/."""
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
    for mode, captures in (('raid', 7), ('siege', 5)):
        try:
            verify_runtime.run(height, {'CS_MODE_TUTORIAL_REVIEW': mode}, f'mode-tutorial/{mode}-{height}',
                               'DONE mode tutorial review', captures)
        except RuntimeError as error:
            failed = True
            print(f'FAIL {mode} {height}\n{error}')
sys.exit(1 if failed else 0)
