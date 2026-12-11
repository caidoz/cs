"""Summarize completed real Core sorties; never count model wins as native play."""
from pathlib import Path
import argparse,collections,csv,hashlib,json,re,statistics
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--root',type=Path,default=Path('output/qa-balance-20261211'))
p.add_argument('--output',type=Path)
a=p.parse_args();root=Path(__file__).resolve().parents[2];out=a.output or a.root/'native-telemetry';out.mkdir(parents=True,exist_ok=True)
victory=re.compile(r'OBS normal victory wave=(\d+) spins=(\d+) merges=(\d+) attacks=(\d+) cannon=(\d+) seconds=([\d.]+) cards=(\d+) hp=(\d+)/(\d+)')
counter=re.compile(r'OBS enemy counter stage=(\d+) wave=(\d+) npc=(\d+) hp=(\d+)->(\d+)/(\d+) guard=(\d+)->(\d+)/(\d+) damage=(\d+) absorbed=(\d+) enemy_heal=(\d+)')
qa_overlay_hashes=set()
for manifest in ('strategyqa-debug/build.json','strategyqa-asan/build.json','strategyqa-health-debug/build.json','strategyqa-health-asan/build.json'):
 file=a.root/manifest
 if file.exists():
  build=json.loads(file.read_text(encoding='utf8'))
  assert build.get('qa_input_only') and not build.get('production_candidate')
  qa_overlay_hashes.add(build['exe_sha256'])
rows=[];decisions=[];traces=set();sessions=[]
sorties=[]
counter_rows=[]
for file in a.root.rglob('natural-session-*/summary.json'):
 try:j=json.loads(file.read_text(encoding='utf8'))
 except (OSError,json.JSONDecodeError):continue
 qa_input_only=j.get('exe_sha256') in qa_overlay_hashes
 sessions.append(dict(summary=str(file),status=j['status'],exe=j.get('exe'),exe_sha256=j.get('exe_sha256'),policy=j.get('policy'),qa_input_only=qa_input_only,funding=j.get('funding'),shortened_timers=j.get('shortened_timers')))
 for job in j['runs']:
  if job['kind']!='combat':continue
  trace=root/job['trace'];key=str(trace.resolve())
  if key in traces:continue
  traces.add(key);text=trace.read_text(encoding='utf8');start=re.search(r'OBS normal start castle=(\d+)',text)
  sorties.append(dict(session=file.parent.name,sortie=job['index'],defeat=job.get('defeat',False),completed_region='PASS sortie completes and returns to lobby after reward' in text,encounter_victories=len(victory.findall(text)),trace=str(trace.relative_to(root)),qa_input_only=qa_input_only))
  for m in counter.finditer(text):
   values=list(map(int,m.groups()));fields=dict(zip(('stage','wave','npc','hp_before','hp_after','hp_max','guard_before','guard_after','guard_max','reported_damage','absorbed','enemy_heal'),values))
   fields.update(session=file.parent.name,sortie=job['index'],hp_after_pct=round(100*fields['hp_after']/max(1,fields['hp_max']),3),trace=str(trace.relative_to(root)),qa_input_only=qa_input_only)
   counter_rows.append(fields)
  for m in victory.finditer(text):
   wave,spins,merges,attacks,cannon,seconds,cards,hp,hpmax=m.groups()
   rows.append(dict(session=file.parent.name,sortie=job['index'],stage=int(start[1]) if start else -1,wave=int(wave),spins=int(spins),merges=int(merges),formation_attacks=int(attacks),cannon=int(cannon),seconds=float(seconds),final_cards=int(cards),hp_pct=round(100*int(hp)/max(1,int(hpmax)),3),trace=str(trace.relative_to(root)),exe=j.get('exe','historical baseline; see build manifest'),exe_sha256=j.get('exe_sha256'),policy=j.get('policy'),qa_input_only=qa_input_only))
  for line in text.splitlines():
   if not line.startswith('OBS action comparison '):continue
   fields=dict((k,int(v)) for k,v in re.findall(r'(\w+)=(-?\d+)',line))
   if fields:decisions.append(dict(session=file.parent.name,sortie=job['index'],**fields))
assert rows and len({(r['session'],r['sortie'],r['wave']) for r in rows})==len(rows)
with (out/'encounters.csv').open('w',newline='',encoding='utf8') as stream:
 writer=csv.DictWriter(stream,fieldnames=list(rows[0]));writer.writeheader();writer.writerows(rows)
if counter_rows:
 with (out/'counter-observations.csv').open('w',newline='',encoding='utf8') as stream:
  writer=csv.DictWriter(stream,fieldnames=list(counter_rows[0]));writer.writeheader();writer.writerows(counter_rows)
groups=[]
for (session,stage,wave),group in __import__('itertools').groupby(sorted(rows,key=lambda r:(r['session'],r['stage'],r['wave'])),key=lambda r:(r['session'],r['stage'],r['wave'])):
 g=list(group);groups.append(dict(session=session,stage=stage,wave=wave,completed=len(g),formation_attacks=sum(r['formation_attacks'] for r in g),cannon=sum(r['cannon'] for r in g),mean_seconds=round(statistics.mean(r['seconds'] for r in g),2),mean_hp_pct=round(statistics.mean(r['hp_pct'] for r in g),2),max_paid_actions=max(r['formation_attacks']+r['cannon']+r['spins'] for r in g)))
report=dict(completed_encounters=len(rows),completed_final_enemies=sum(r['wave']==14 for r in rows),formation_attacks=sum(r['formation_attacks'] for r in rows),cannon=sum(r['cannon'] for r in rows),spins=sum(r['spins'] for r in rows),low_hp_finishes=sum(r['hp_pct']<25 for r in rows),sessions=sessions,groups=groups,decisions=decisions,scope='Completed controller-checkpointed Core sorties only. Same evolving QA account may span candidate generations; controls and synthetic models excluded. No player funding or shortened timers. Completion duration includes native presentation and QA inputs; not human speed or observed user retention. Source trace paths are retained; no account identifiers or authentication fields copied.')
report.update(completed_sortie_attempts=len(sorties),actual_defeats=sum(r['defeat'] for r in sorties),completed_regions=sum(r['completed_region'] for r in sorties),completed_qa_input_overlay_encounters=sum(r['qa_input_only'] for r in rows),sorties=sorties)
final_actions=[r['spins']+r['formation_attacks']+r['cannon'] for r in rows if r['wave']==14]
report['completed_final_enemy_paid_actions']=dict(observations=len(final_actions),minimum=min(final_actions,default=None),median=statistics.median(final_actions) if final_actions else None,maximum=max(final_actions,default=None),over15=sum(n>15 for n in final_actions),scope='Actual paid button actions in completed natural final-enemy encounters: spin + formation attack + cannon. Free merges/drags excluded. Historical and current candidate generations remain identified by session/executable; no guarantee for unobserved draws or player win rates.')
report['observed_counter_pressure']=dict(recorded_counters=len(counter_rows),minimum_hp_after_counter_pct=min((r['hp_after_pct'] for r in counter_rows),default=None),counters_below25pct=sum(r['hp_after_pct']<25 for r in counter_rows),actual_hp_removed=sum(max(0,r['hp_before']-r['hp_after']) for r in counter_rows),absorbed=sum(r['absorbed'] for r in counter_rows),scope='Actual logged enemy counters in completed controller-checkpointed sorties. Victory hp_pct/low_hp_finishes are post-reward and may already include the regional heal; never use them as minimum battle HP. In-flight sorties and unlogged phases are excluded.')
(out/'summary.json').write_text(json.dumps(report,indent=2),encoding='utf8')
print(json.dumps({k:v for k,v in report.items() if k not in ('sessions','groups','decisions','sorties')},ensure_ascii=True))
