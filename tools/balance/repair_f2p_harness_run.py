"""Restore only the campaign's own paid MR3 record accidentally discarded by QA.

This is an explicitly recorded harness repair, not a gameplay victory. All
post-claim wallets, loot, ownership, construction and reward receipts stay exact.
"""
import hashlib
import json
import os
from pathlib import Path
import sys
import zlib

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'server/tools'))
from split_dump import parse
sys.path.insert(0, str(ROOT / 'tools/balance'))
from run_f2p_native_campaign import snapshot, live_report
from qa_state_io import write_json

out = ROOT / 'output/rail-story/f2p-native-full-20261215'
phase = out / '00031-day001-claims'
account = out / 'account'
assert account.resolve().is_relative_to(ROOT / 'output/rail-story/f2p-native-full-20261215')
state_file = out / 'state.json'
state = json.loads(state_file.read_text())
assert state['status'] == 'stopped_for_actual_failure_or_harness_review' and state.get('active') is None
before = json.loads((phase / 'before.json').read_text())
after = json.loads((phase / 'after.json').read_text())
saved = account / 'serverdb.dat'
assert before['run'] and not after['run']
assert hashlib.sha256(saved.read_bytes()).hexdigest() == after['sha256'], 'Account changed since the identified harness failure'
header, tables = parse(saved)
assert not any(int(r.split('\t')[1]) == 9 for name, cols, rows in tables if name == 'player_flag' for r in rows)
backup = out / 'harness-repair-00031'
backup.mkdir(exist_ok=False)
(backup / 'account-before.dat').write_bytes(saved.read_bytes())
restored = []
for name, cols, rows in tables:
    if name == 'player_flag':
        assert cols == ['user_id', 'flag_kind', 'flag_idx', 'value']
        rows = rows + ['\t'.join((header['user'], '9', str(k), str(v)))
                       for k, v in sorted(before['flags']['9'].items(), key=lambda kv: int(kv[0]))]
    restored.append((name, cols, rows))
prefix = saved.read_text(encoding='utf-8').split('#table\t', 1)[0]
body = prefix + ''.join('#table\t' + name + '\n#cols\t' + '\t'.join(cols) + '\n#rows\t' + str(len(rows)) + '\n' +
                       ''.join(row + '\n' for row in rows) + '\n' for name, cols, rows in restored)
encoded = (body + '#end\t%08x\n' % (zlib.crc32(body.encode('utf-8')) & 0xffffffff)).encode('utf-8')
temporary = account / 'serverdb.f2p-run-repair.tmp'
temporary.write_bytes(encoded)
new_header, new_tables = parse(temporary)
assert new_header == header
for original, changed in zip(tables, new_tables):
    if original[0] != 'player_flag':
        assert original == changed, 'Repair changed an owned/save table'
    else:
        assert original[2] == [r for r in changed[2] if int(r.split('\t')[1]) != 9]
        actual = {int(r.split('\t')[2]): int(r.split('\t')[3]) for r in changed[2] if int(r.split('\t')[1]) == 9}
        assert actual == {int(k): v for k, v in before['flags']['9'].items()}
os.replace(temporary, saved)
(backup / 'account-after.dat').write_bytes(saved.read_bytes())
repair = dict(kind='QA helper paid-run restoration', source_phase=str(phase.relative_to(ROOT)),
              before_sha256=after['sha256'], after_sha256=hashlib.sha256(saved.read_bytes()).hexdigest(),
              changed_flag_kind=9, exact_pre_failure_run_restored=True,
              wallet_inventory_equipment_all_other_flags_and_claim_receipts_unchanged=True,
              entry_energy_refunded=False, victory_granted=False,
              reason='QA claims helper selected the real discard button. Restore only the same account paid MR3 bytes; keep all genuinely claimed daily rewards.')
write_json(backup / 'repair.json', repair)
state['phases'][-1]['status'] = 'harness_discarded_pending_run'
state['phases'][-1]['errors'].append('QA helper discarded the already paid run; exact flag-kind-9 restoration recorded separately, not a battle defeat.')
state.setdefault('recoveries', []).append(repair)
state['latest'] = snapshot(account)
state['status'] = 'recovered_harness_checkpoint_ready_to_resume'
write_json(state_file, state)
live_report(state, out)
print(json.dumps(repair))
