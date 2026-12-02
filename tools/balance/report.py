"""Budget estimate from the compiled runtime model, not a second set of game costs."""
import csv
import json
from pathlib import Path

ROOT=Path(__file__).resolve().parents[2]
lines=(ROOT/'output/balance/audit.csv').read_text(encoding='utf8').splitlines()
rows=list(csv.DictReader(lines[:20]))
free_daily=float(next(line.split(',')[1] for line in lines if line.startswith('free_daily,')))
base_daily=float(next(line.split(',')[1] for line in lines if line.startswith('base_daily,')))
pass_tiers=[tuple(map(int,line.split(',')[1:])) for line in lines if line.startswith('pass_tier,')]
results=[]
for kills,minutes in ((15,15),(30,30),(60,60)):
    cumulative=0;stages=[]
    monthly_progress=(kills*30,50*(minutes/30)*30,min(3,minutes//15)*10)
    seasonal_daily=sum(gold/30 for p,t,goal,gold in pass_tiers if monthly_progress[p]>=goal)
    for row in rows:
        r={k:int(v) for k,v in row.items()}
        # Two offline collections + active collecting; 8h elapsed-production cap.
        offline=2*min(r['income_cap'],r['income_hour']*8)
        gold=offline+r['income_hour']*minutes/60+kills*r['encounter_gold']+kills/15*r['clear_gold']+base_daily+seasonal_daily
        # Reserve 35% for enhancement, merging and repairs, rather than assuming
        # every earned coin can be spent on the castle. No paid rewards or ads.
        gold_days=(r['upgrade_gold']+r['expansion_gold'])/(gold*.65)
        material_days=max(r[k]/(192 if k in ('iron','wood') else 96) for k in ('iron','leather','cloth','wood'))
        days=max(gold_days,material_days);cumulative+=days
        stages.append(dict(castle=r['castle'],estimated_daily_gold=round(gold),days=round(days,2),cumulative_days=round(cumulative,2),gold_limited=gold_days>=material_days))
    results.append(dict(minutes=minutes,kills=kills,fully_upgraded_final_castle_days=round(cumulative,1),stages=stages))
out=ROOT/'content/balance-review-20261202.json'
out.write_text(json.dumps(dict(
    status='first calibration; budget estimate, not measured player retention',
    assumptions=['two daily offline collections','2 + 3 * castle-index owned companions (capped at 64)',
                 'fully upgraded income/storage bonuses within each segment (optimistic)',
                 f'{free_daily:.2f}/day expected attendance, free chest, basic supply and all three free passes',
                 'fewer monthly pass claims in the 15-minute scenario; 1/2/3 raids per event day, ten event days per 30-day season',
                 '35% gold reserved for gear/repairs','no paid rewards, ads, expedition materials or rare-material gates',
                 'castle clear progression and combat skill are separate checks; no prediction of acquisition RNG'],
    scenarios=results),ensure_ascii=False,indent=2)+'\n',encoding='utf8')
for r in results:print(f"{r['minutes']} min/day: estimated final max {r['fully_upgraded_final_castle_days']} days")
