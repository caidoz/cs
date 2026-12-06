"""Summarize explicitly supplied native QA logs without counting repeated previews."""
import argparse
import hashlib
import json
import re
from pathlib import Path

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('logs', nargs='+', type=Path)
p.add_argument('--output', type=Path)
args = p.parse_args()
jobs, expansions, clears, failures, free_claims, retries = {}, {}, [], [], [], []
last_wallet = None
successes,final_state=[],None
sources_verified=[]
for path in args.logs:
    source_file=path.parent/'marathon-source.txt'
    digest_file=path.parent/'marathon-source-sha256.txt'
    if source_file.exists() and digest_file.exists():
        source=Path(source_file.read_text(encoding='utf-8'))
        assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest_file.read_text(encoding='utf-8'),f'QA modified its frozen source: {source}'
        sources_verified.append(str(source))
    castle, quote, pending = None, None, None
    for number, line in enumerate(path.read_text(encoding='utf-8').splitlines(), 1):
        source = {'log': str(path), 'line': number}
        m = re.search(r'OBS actual growth account .*?castle=(\d+)', line)
        if m:
            castle = int(m[1])
        m = re.search(r'OBS expansion preview next=(\d+).*?price=(\d+)', line)
        if m:
            quote = (int(m[1]), int(m[2]))
        m = re.search(r'OBS real construction part=(-?\d+) from=(\d+) paid=(\d+) seconds=(\d+)', line)
        if m:
            assert castle is not None, f'{path}:{number}: missing castle context'
            part, level, gold, seconds = map(int, m.groups())
            pending = (castle, part, level)
            if pending in jobs:
                previous = jobs[pending]
                assert not previous['completed'], f'completed construction repeated: {pending}'
                assert previous['gold'] == gold and previous['nominal_seconds'] == seconds
                retries.append(dict(key=pending, previous=previous, retry=source))
            jobs[pending] = dict(castle=castle, part=part, from_level=level,
                                 gold=gold, nominal_seconds=seconds, completed=False, **source)
        if 'PASS real timer completion upgrades once' in line and pending:
            jobs[pending]['completed'] = True
        if 'PASS expansion spends exact quote' in line:
            assert quote, f'{path}:{number}: expansion quote absent'
            target, gold = quote
            assert target not in expansions, f'duplicate paid expansion: {target}'
            expansions[target] = dict(target=target, gold=gold, **source)
        m = re.search(r'PASS marathon actual fifteen-wave region cleared castle=(\d+)', line)
        if m:
            clears.append(dict(castle=int(m[1]), **source))
        m = re.search(r'OBS real free diamond collection delta=(-?\d+) balance=(\d+) grid_cells=(\d+)', line)
        if m:
            last_wallet = dict(delta=int(m[1]), balance=int(m[2]), grid_cells=int(m[3]), **source)
            free_claims.append(last_wallet)
        if 'FAIL ' in line:
            failures.append(dict(message=line, **source))
        if 'PASS maximum castle and current final boss verified' in line:
            successes.append(source)
        m=re.search(r'OBS final maximum ownership castles=(\d+) rooms=(\d+) turrets=(\d+) all_level_five=(\d+) diamonds=(\d+) grid_cells=(\d+)',line)
        if m:
            final_state=dict(zip(('castles','rooms','turrets','all_level_five','diamonds','grid_cells'),map(int,m.groups())),**source)

result = dict(unique_facility_jobs=len(jobs), acknowledged_facility_jobs=sum(j['completed'] for j in jobs.values()),
              paid_expansions=len(expansions), unique_quote_gold=sum(j['gold'] for j in jobs.values()) + sum(e['gold'] for e in expansions.values()),
              cleared_castles=sorted({c['castle'] for c in clears}), actual_region_clear_runs=len(clears),
              endpoint_verified=bool(successes),final_state=final_state,successful_endpoints=successes,
              source_accounts_verified=len(sources_verified),
              free_diamond_claimed=sum(c['delta'] for c in free_claims), last_wallet=last_wallet,
              failures=failures, interrupted_unacknowledged_retries=retries, jobs=list(jobs.values()), expansions=list(expansions.values()), clears=clears)
encoded = json.dumps(result, ensure_ascii=False, indent=2)
if args.output:
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(encoded, encoding='utf-8')
print(json.dumps({k: v for k, v in result.items() if k not in ('jobs', 'expansions', 'clears')}, ensure_ascii=False, indent=2))
