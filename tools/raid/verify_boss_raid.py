"""보스 습격을 실제 화면·입력으로 검증한다(CS_RAID_REVIEW). 결과: output/item-series/runtime/raid/."""
from pathlib import Path
import argparse
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime  # noqa: E402

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--exe', default='cs.tutorial-review.exe')
args = parser.parse_args()
verify_runtime.EXE = ROOT / 'proj.win32/Debug.win32' / args.exe
for height in (850, 1408):
    # (성, 동료 수): 첫 성에 동료 둘, 중간 성에 열둘, 큰 성에 전원.
    for castle, crew in ((0, 2), (4, 12), (18, 64)):
        verify_runtime.run(height, {'CS_RAID_REVIEW': '1', 'CS_RAID_STAGE': str(castle), 'CS_RAID_CREW': str(crew)},
                           f'raid/{height}-castle{castle}-crew{crew}', 'DONE raid review', 12)
