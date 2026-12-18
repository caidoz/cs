"""Generate the authored turn cooldown table. Native realtime seconds stay separate."""
from pathlib import Path
import argparse,csv
root=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--check',action='store_true');a=p.parse_args()
rows=list(csv.DictReader((root/'content/crew-skill-turns.tsv').open(encoding='utf-8'),delimiter='\t'))
assert [int(r['crew']) for r in rows]==list(range(64))
assert all(1<=int(r['interval_turns'])<=3 and 1<=int(r['potency_pct'])<=100 for r in rows)
text='#pragma once\n// Generated from content/crew-skill-turns.tsv by tools/crew/build_skill_turns.py.\nnamespace CrewSkillTurns {\nstatic const unsigned char Intervals[64]={'+','.join(r['interval_turns'] for r in rows)+'};\nstatic const unsigned char PotencyPct[64]={'+','.join(r['potency_pct'] for r in rows)+'};\ninline int interval(int crew){return crew>=0&&crew<64?Intervals[crew]:0;}\ninline long long scale(int crew,long long value){return crew>=0&&crew<64?value*PotencyPct[crew]/100:value;}\n}\n'
target=root/'Classes/Data/CrewSkillTurns.h'
if a.check:assert target.read_text(encoding='utf-8')==text
else:target.write_text(text,encoding='utf-8')
print('PASS 64 authored companion skill intervals (1..3 turns) and compensated potency')
