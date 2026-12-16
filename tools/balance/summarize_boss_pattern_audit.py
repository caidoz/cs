"""Combine completed Core cycles, requiring every authored regional boss ID."""
import argparse,csv,hashlib,json,re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('logs',nargs='+');p.add_argument('--output',required=True);a=p.parse_args()
table=list(csv.DictReader((s for s in (ROOT/'content/enemy.tsv').read_text(encoding='utf-8-sig').splitlines() if not s.startswith('#')),delimiter='\t'))
ids={r['enum_name']:int(r['id']) for r in table}
rosters=re.findall(r'\{\{[^}]*\},\{([^}]*)\}\}',(ROOT/'Classes/Data/RegionCombatRoster.h').read_text(encoding='utf-8-sig'))
assert len(rosters)==15
required={ids[n] for group in rosters for n in re.findall(r'ENEMY_[A-Z0-9_]+',group)}
records={};sources=[]
for name in a.logs:
 path=ROOT/name;trace=path.read_text(encoding='utf-8');groups={}
 for m in re.findall(r'BOSS_CYCLE npc=(\d+) turn=(\d+) pattern=(\d+) expected=(\d+) patterns=(\d+)',trace):
  row=dict(zip(('npc','turn','pattern','expected','patterns'),map(int,m)));groups.setdefault(row['npc'],[]).append(row)
 for npc,group in groups.items():
  if len(group)==group[0]['patterns']*2:
   assert [r['turn'] for r in group]==list(range(len(group)))
   assert all(r['pattern']==r['expected'] for r in group)
   half=len(group)//2;assert [r['pattern'] for r in group[:half]]==[r['pattern'] for r in group[half:]]
   records[npc]=dict(npc=npc,sequence=[r['pattern'] for r in group],paid_turns=len(group),source=name)
 sources.append(dict(log=name,sha256=hashlib.sha256(path.read_bytes()).hexdigest(),failed_iteration_lines=[s for s in trace.splitlines() if s.startswith('FAIL')]))
assert required<=records.keys(),dict(missing=sorted(required-records.keys()))
result=dict(passed=True,authored_boss_ids=len(required),actual_paid_turns=sum(records[n]['paid_turns'] for n in required),
 rows=[records[n] for n in sorted(required)],extra_non_roster_ids=sorted(records.keys()-required),sources=sources,
 scope='Completed actual Core cycles only. Requires every boss ID in all 15 authored regional rosters. Earlier interrupted/failed iteration logs are retained, not labelled passing in their entirety. Prepared isolated Windows accounts; no forced victories or natural acquisition/timing claims.')
dest=ROOT/a.output;dest.parent.mkdir(parents=True,exist_ok=True);dest.write_text(json.dumps(result,indent=2),encoding='utf-8')
print(json.dumps({k:v for k,v in result.items() if k not in ('rows','sources')},indent=2))
