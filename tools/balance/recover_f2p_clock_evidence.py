"""Preserve the completed phase whose old clock writer was interrupted. No save edits."""
import copy
import json
import shutil
from run_f2p_native_campaign import ROOT, snapshot, receipts, write_json

out = ROOT / 'output/rail-story/f2p-native-full-20261215'
state_file = out / 'state.json'
state = json.loads(state_file.read_text(encoding='utf-8'))
phase = out / '00411-day007-extras'
assert len(state['phases']) == 411 and state['active'] is None
trace = (phase / 'phases.log').read_text(encoding='utf-8')
assert 'DONE rail story review' in trace and 'FAIL' not in trace
assert (phase / 'clock-progress.txt').stat().st_size == 0
before = json.loads((phase / 'before.json').read_text(encoding='utf-8'))
after = snapshot(out / 'account')
assert not before['run'] and not after['run']
shutil.copy2(state_file, phase / 'state-before-clock-recovery.json')
write_json(phase / 'after.json', after)
shutil.copy2(out / 'account/serverdb.dat', phase / 'after.dat')
row = copy.deepcopy(state['phases'][-1])
row.update(kind='extras', path=str(phase.relative_to(ROOT)), status='complete_clock_evidence_lost',
           game_clock_before=state['clock'], game_clock_after=state['clock'], game_seconds=0,
           wall_seconds=0, victories=0, defeats=0, challenge_wins=0, challenge_losses=0,
           gold_before=int(before['player']['gold']), gold_after=int(after['player']['gold']),
           run_before='', run_after='', errors=[])
row.update(receipts(before, after))
row['pointer_log_counts'] = {k: 0 for k in row['pointer_log_counts']}
row['timing_note'] = 'Native DONE and saved growth confirmed; interrupted non-atomic clock write lost duration. Excluded from measured time; totals are a lower bound. No account edits.'
state['phases'].append(row)
state['latest'] = after
state.setdefault('timing_gaps', []).append(dict(path=row['path'], reason=row['timing_note']))
write_json(phase / 'clock-recovery.json', row)
write_json(state_file, state)
print(row['timing_note'])
