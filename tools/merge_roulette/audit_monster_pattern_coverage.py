"""Source-table coverage candidates, explicitly separate from native motion validation."""
import csv
import json
from pathlib import Path
import re
ROOT=Path(__file__).resolve().parents[2]
rows=list(csv.DictReader((line for line in (ROOT/'content/enemy.tsv').read_text(encoding='utf-8-sig').splitlines() if not line.startswith('#')),delimiter='\t'))
profiles=json.loads((ROOT/'content/monster_parts/behaviors.json').read_text(encoding='utf-8'))['profiles']
header=(ROOT/'Classes/Data/MonsterPartsData.h').read_text(encoding='utf-8')
body=header.split('static const EnemyDef Enemies[]={',1)[1].split('};',1)[0]
mapping=[tuple(map(int,m)) for m in re.findall(r'\{(\d+),(\d+),(\d+)\}',body)]
result=[]
for row in rows:
    npc=int(row['id'])
    if not 3<=npc<=53:continue
    profile=profiles[mapping[npc-3][0]]
    patterns=[i for i in range(3) if row[f'ap{i}_4'].strip() not in ('0','') and row[f'ap{i}_5'].strip() not in ('0','')]
    selected=sorted({patterns[int(action['native_pattern'])%len(patterns)] for action in profile['actions']}) if patterns else []
    result.append(dict(npc=npc,name=row['enum_name'],declared=patterns,fixed_part_patterns=selected,
                       unselected=sorted(set(patterns)-set(selected)),normal_zoom=row['zoom'],boss_zoom=row['boss_zoom']))
out=ROOT/'output/monster-pattern-coverage-20261215.json'
out.write_text(json.dumps(dict(scope='Source table candidates only; excludes runtime CMF-valid filtering and special Bahamut overrides. Not proof of native playback or physical contact.',rows=result),indent=2),encoding='utf-8')
print(json.dumps(dict(families=len(result),families_with_unselected_patterns=sum(bool(r['unselected']) for r in result),report=str(out))))
