"""Stable taxonomy parity and instrumented hook coverage (not gameplay evidence)."""
from pathlib import Path
import csv
import re
root=Path(__file__).resolve().parents[2]
rows=list(csv.DictReader((line for line in (root/'content/funnel-events.tsv').read_text(encoding='utf-8').splitlines() if not line.startswith('#')),delimiter='\t'))
assert len(rows)<=63
assert [int(r['id']) for r in rows]==list(range(len(rows)))
assert len({r['key'] for r in rows})==len(rows)
header=(root/'Classes/Funnel.h').read_text(encoding='utf-8')
go=(root/'server/go/funnel_catalog.go').read_text(encoding='utf-8')
compiled=re.findall(r'\{\s*"([a-z0-9_]+)",\s*"([^"]+)"\s*\}',go)
assert compiled==[(r['key'],r['label']) for r in rows]
hooks='\n'.join(p.read_text(encoding='utf-8-sig') for p in (root/'Classes').iterdir() if p.suffix in ('.cpp','.inc','.h') and p.name not in ('Funnel.h','FunnelProtocol.inc'))
for r in rows:
    assert re.search(r'[가-힣]',r['label']) and '?' not in r['label'],('damaged Korean label',r)
    assert re.search(r'\b'+r['symbol']+r'\s*=\s*'+r['id']+r'\b',header),r
    assert 'Funnel::'+r['symbol'] in hooks,('missing actual hook',r)
assert f'Count={len(rows)}' in header
print(f'PASS {len(rows)} fixed funnel signals: C++/Go parity and semantic hook presence; no gameplay completion inferred')
