"""Read-only proof of the first paid sortie on an unmodified earned QA account."""
from pathlib import Path
import argparse
import hashlib
import json
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'server/tools'))
from split_dump import parse


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--summary', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    summary = json.loads(args.summary.read_text(encoding='utf8'))
    assert summary['status'] == 'passed_four_hour_paid_boundary'
    assert summary['snapshot_combats'] and not summary['funding'] and not summary['shortened_timers']
    paid = next(row for row in summary['runs'] if row['kind'] == 'combat'
                and row['state']['early']['active_seconds'] >= 14400
                and row['state']['early']['last_entry_cost'] > 0)
    assert paid['exit_code'] == 0 and not paid['failures']
    assert paid['state']['early']['version'] == 1 and paid['state']['early']['legacy'] == 0
    assert paid['state']['early']['last_entry_cost'] == 5
    snapshot = (ROOT / paid['before_account']).resolve()
    assert snapshot.is_relative_to(ROOT / 'output')
    database = snapshot / 'serverdb.dat'
    digest = hashlib.sha256(database.read_bytes()).hexdigest()
    assert digest == paid['before_sha256']
    _, tables = parse(database)
    players = [dict(zip(cols, rows[0].split('\t'))) for name, cols, rows in tables if name == 'player']
    assert len(players) == 1
    before = int(players[0]['heart'])
    trace = ROOT / paid['trace']
    text = trace.read_text(encoding='utf8')
    start = re.search(r'OBS normal start castle=\d+ wave=(\d+).*? energy=(\d+)', text)
    assert start and int(start[1]) == 0
    after_entry = int(start[2])
    assert before - after_entry == 5
    confirmations = [(int(w), int(e)) for w, e in re.findall(
        r'OBS normal confirmed wave=(\d+).*? energy_after=(\d+)', text)]
    cleared = 'PASS sortie completes and returns to lobby after reward' in text
    after = int(paid['state']['player']['heart'])
    assert all(energy == after_entry for wave, energy in confirmations if wave < 14)
    if cleared:
        assert not paid['defeat'] and [wave for wave, _ in confirmations] == list(range(15))
        assert confirmations[-1][1] == after_entry + 2 == after
    else:
        assert paid['defeat'] and all(wave < 14 for wave, _ in confirmations)
        assert after == after_entry
    result = dict(passed=True, summary=str(args.summary), snapshot=str(snapshot.relative_to(ROOT)),
                  before_sha256=digest, trace=str(trace.relative_to(ROOT)),
                  exe_sha256=summary['exe_sha256'], active_game_seconds=paid['state']['early']['active_seconds'],
                  energy_before=before, energy_after_entry=after_entry, energy_after=after,
                  entry_cost=5, completed_region=cleared, completion_refund=2 if cleared else 0,
                  actual_net_cost=before-after, funding=False, shortened_timers=False,
                  scope='Actual first paid entry after the earned account four-hour active-play window. '
                        'Original snapshot hash and real Core start/reward confirmations; no clock, wallet or ownership mutation. '
                        'One local QA account, not external authentication or physical-device evidence.')
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2), encoding='utf8')
    print(json.dumps(result), flush=True)


if __name__ == '__main__':
    main()
