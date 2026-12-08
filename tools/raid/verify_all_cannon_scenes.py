"""Check all 19 native raid cannon scenes in named isolated fixtures."""
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
import argparse
import json
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', default='cs.cannon-audit.exe')
p.add_argument('--height', type=int, nargs='+', default=[1408])
p.add_argument('--workers', type=int, default=2)
p.add_argument('--label', default='raid')
a = p.parse_args()
verify_runtime.EXE = ROOT / 'proj.win32/Debug.win32' / a.exe


def check(case):
    height, castle = case
    folder = f'cannon-current-audit/{a.label}/{height}-castle{castle:02}'
    dest = ROOT / 'output/item-series/runtime' / folder
    account = dest / 'debug-cannon-scene-account'
    account.mkdir(parents=True, exist_ok=True)
    result = dict(height=height, castle=castle, presentation_fixture=True,
                  natural_progression=False, passed=False)
    try:
        verify_runtime.run(height, {
            'CS_RAID_REVIEW': '1', 'CS_RAID_CANNON_REVIEW': '1',
            'CS_RAID_STAGE': str(castle), 'CS_RAID_CREW': '64',
            'CS_QA_ACCOUNT_PATH': account.as_posix() + '/',
        }, folder, 'DONE raid cannon review', 5)
        trace = (dest / 'checks.log').read_text(encoding='utf-8')
        for required in (
            'PASS cannon scene wheels retain rail contact above the hero lane',
            'PASS rendered raid rail matches the actual wheel plane',
            'PASS all volley ports stay registered to the raised turret',
            'PASS the cannon volley lands on the enemies',
            'PASS dragging back returns to the ground',
        ):
            assert required in trace, required
        result['passed'] = True
    except Exception as exc:
        result['error'] = str(exc)
    return result


summary = ROOT / f'output/cannon-current-audit/{a.label}-results.json'
summary.parent.mkdir(parents=True, exist_ok=True)
results = []
with ThreadPoolExecutor(max_workers=a.workers) as pool:
    jobs = [pool.submit(check, (h, c)) for h in a.height for c in range(19)]
    for job in as_completed(jobs):
        row = job.result()
        results.append(row)
        summary.write_text(json.dumps(sorted(results, key=lambda r: (r['height'], r['castle'])),
                                      indent=2), encoding='utf-8')
        print(json.dumps(row), flush=True)
assert all(row['passed'] for row in results), str(summary)
