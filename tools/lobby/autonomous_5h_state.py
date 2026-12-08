"""Maintain the reviewable ledger for the explicitly requested five-hour QA run."""
from pathlib import Path
import datetime, hashlib, json
root=Path(__file__).resolve().parents[2]
out=root/'output/qa-autonomous-5h-20261207'
out.mkdir(parents=True,exist_ok=True)
state=out/'state.json'
if not state.exists():
    source=root/'output/rail-story/nickname-fixed-850/account-1796569313588734400/serverdb.dat'
    state.write_text(json.dumps(dict(start_utc='2026-12-06T18:34:01Z',requested_end_utc='2026-12-06T23:34:01Z',
        status='running',source=str(source),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),
        scope={'shipped':['Korean startup','four-hour cumulative foreground protection','initial mode gates','kind-20 persistence'],
               'design_only':['day-based content cadence v2','gear-only dungeon','crew-only dungeon','castle shooter','v2 journal/fragment rewards']},
        results=[]),ensure_ascii=False,indent=2),encoding='utf-8')
print(state)
