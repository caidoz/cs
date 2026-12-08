"""Capture native dark-knight entrance without changing production balance."""
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path
import argparse
import json
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/items'))
import verify_runtime

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', default='cs.boss-entrance.exe')
p.add_argument('--height', type=int, nargs='+', default=[1408])
p.add_argument('--npc', type=int, nargs='+', default=[102])
a = p.parse_args()
verify_runtime.EXE = ROOT / 'proj.win32/Debug.win32' / a.exe


def check(case):
    height, npc = case
    folder = f'boss-entrance/{height}-npc{npc}'
    dest = ROOT / 'output/item-series/runtime' / folder
    account = dest / 'debug-boss-entrance-account'
    account.mkdir(parents=True, exist_ok=True)
    verify_runtime.run(height, {
        'CS_RAID_REVIEW': '1', 'CS_RAID_ENTRANCE_REVIEW': '1',
        'CS_RAID_ENTRANCE_NPC': str(npc), 'CS_RAID_CREW': '0', 'CS_RAID_STAGE': '14',
        'CS_QA_ACCOUNT_PATH': account.as_posix() + '/',
    }, folder, 'DONE boss entrance review', 4)
    trace = (dest / 'checks.log').read_text(encoding='utf-8')
    rows = [tuple(map(float, row)) for row in re.findall(
        r'ENTRANCE npc=\d+ time=([\d.]+) model_x=([\d.]+) center=([\d.]+) body_width=([\d.]+) visible=([\d.]+)', trace)]
    assert len(rows) == 4 and rows[0][4] == 0, rows
    assert rows[0][2] > rows[1][2] > rows[2][2] >= rows[3][2], rows
    assert rows[3][1] < rows[2][1], rows  # Slow advance can round to the same pixel.
    assert all(row[4] >= row[3] * .6 for row in rows[2:]), rows
    return dict(height=height, npc=npc, passed=True, samples=rows,
                isolated_fixture=True, natural_progression=False)


results = []
with ThreadPoolExecutor(max_workers=2) as pool:
    jobs = [pool.submit(check, (h, n)) for h in a.height for n in a.npc]
    for job in as_completed(jobs):
        row = job.result()
        results.append(row)
        print(json.dumps(row), flush=True)
out = ROOT / 'output/boss-entrance-results.json'
out.write_text(json.dumps(results, indent=2), encoding='utf-8')
