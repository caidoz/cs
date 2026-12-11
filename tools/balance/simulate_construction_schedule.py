"""Timer-only lower bound with one real builder and explicit daily visits."""
import argparse,csv,json
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--quotes',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
quotes=list(csv.DictReader(a.quotes.open(encoding='utf8')));assert quotes and sum(int(q['seconds'])==3 for q in quotes)==1
results=[]
for visits in (1,2,4):
 duration=1800/visits;index=0;pending_until=None;day=0;elapsed=0
 while index<len(quotes):
  assert day<5000
  for visit in range(visits):
   now=day*86400+visit*86400/visits;end=now+duration
   while now<end and index<len(quotes):
    if pending_until is None:pending_until=now+int(quotes[index]['seconds'])
    if pending_until>end:break
    now=max(now,pending_until);pending_until=None;index+=1;elapsed=now
  day+=1
 results.append(dict(visits_per_day=visits,minutes_per_visit=duration/60,all_max_calendar_days=round(elapsed/86400,3),active_calendar_days=day,jobs=len(quotes)))
report=dict(continuous_builder_days=round(sum(int(q['seconds']) for q in quotes)/86400,3),scenarios=results,scope='Timer-only lower bounds: all required resources assumed immediately available, authored room inheritance, one builder, no shortened receipt and no account mutation. Thirty active minutes/day split into declared visits; a finished offline job cannot start another job before the next visit. Resource acquisition, user decisions and battle progression can only extend these schedules. Not natural retention evidence.')
a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_text(json.dumps(report,indent=2));print(json.dumps(report,indent=2))
