"""Summarize real model outcomes, including bad draws and budget non-kills."""
from pathlib import Path
import collections
import csv
import json

root=Path(__file__).resolve().parents[2]
folder=root/'output/siege-duel'
rows=list(csv.DictReader((folder/'calibration.csv').open()))
duels=list(csv.DictReader((folder/'duels.csv').open()))
groups=[]
for source in sorted({r['source'] for r in rows}):
    group=[r for r in rows if r['source']==source]
    histogram=collections.Counter(r['formation_attacks_after_two_draws'] if r['kill']=='1' else 'not_defeated_in_budget' for r in group)
    values=sorted(int(r['formation_attacks_after_two_draws']) if r['kill']=='1' else 999 for r in group)
    groups.append(dict(source=source,trials=len(group),two_paid_draws=True,
                       within_two_pct=round(sum(v<=2 for v in values)*100/len(values),2),
                       median_required_attacks=values[len(values)//2] if values[len(values)//2]!=999 else None,
                       histogram=dict(histogram)))
assert all(int(r['actions0'])<=5 and int(r['actions1'])<=5 for r in duels)
summary=dict(scope='Declared model profiles and retained native-stat scenarios; not real-user win rates or natural acquisition evidence',
             groups=groups,duels=len(duels),
             budget_verdicts=sum(r['budget_verdict']=='1' for r in duels),
             model_attacker_win_pct=round(sum(r['winner']=='0' for r in duels)*100/len(duels),2),
             rules='HP from own health/castle only; uncapped authored protection and artillery growth; no target attack-count condition')
(folder/'natural-summary.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps(summary,ensure_ascii=False,indent=2))
