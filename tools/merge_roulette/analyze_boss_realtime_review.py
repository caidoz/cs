"""Read actual native event order and wall-clock pace; never drive the game."""
from pathlib import Path
import argparse, collections, json, re
p=argparse.ArgumentParser()
p.add_argument('output',type=Path)
a=p.parse_args()
rows=[]
for line in (a.output/'checks.log').read_text(encoding='utf-8',errors='replace').splitlines():
    if line.startswith('BOSS_REALTIME '): rows.append(dict(re.findall(r'(\w+)=([^ ]+)',line)))
groups=collections.defaultdict(list)
for row in rows: groups[(int(row['boss']),int(row['round']))].append(row)
skills=((0,4,18,19,20,21,22,23,24),(30,34,48,49,50,51,52,53,54),(60,64,79,80,81,82,83,84,85))
issues=[];turns=[]
for (boss,round),events in groups.items():
    start=next((e for e in events if e['event']=='TURN_BEGIN'),None)
    end=next((e for e in events if e['event'] in ('TURN_END','CLEAR','DEFEAT')),None)
    if not start or not end: continue
    observed=[e['event'] for e in events]
    def issue(reason): issues.append(dict(boss=boss,round=round,reason=reason))
    if int(start['hero'])!=round%3 or int(start['skill'])!=skills[round%3][round//3]:issue('hero/skill rotation differs')
    if 'HERO_BEGIN' not in observed or 'HERO_CONTACT' not in observed:issue('missing real hero action/contact')
    if 'BOSS_BEGIN_ATTACK' in observed:
        if 'HERO_RETURNED' not in observed or observed.index('HERO_RETURNED')>observed.index('BOSS_BEGIN_ATTACK'):issue('boss started before hero returned')
        if 'BOSS_RETURNED' not in observed:issue('missing boss return completion')
    if any(int(e.get('overlap',0)) for e in events):issue('simultaneous hero/boss action')
    wall=float(end['wall'])-float(start['wall']);ticks=int(end['tick'])-int(start['tick'])
    if wall>0 and ticks/wall>63:issue('simulation advanced faster than wall-clock 60Hz')
    turns.append(dict(boss=boss,round=round,hero=int(start['hero']),skill=int(start['skill']),
                      wall_seconds=float(f'{wall:.3f}'),ticks=ticks,
                      ticks_per_second=ticks/wall if wall>0 else 0,
                      hero_hits=int(end['hero_hits']),boss_hits=int(end['boss_hits']),
                      enemy_hp=int(end['enemy_hp']),ally_hp=int(end['ally_hp']),outcome=end['event']))
completed=[int(e['boss']) for e in rows if e['event']=='BOSS_END']
for e in rows:
    if e['event'].startswith('FAIL'):issues.append(e)
result=dict(completed_bosses=completed,completed_turns=len(turns),issues=issues,turns=turns,
            all_bosses_finished=any(e['event']=='DONE' for e in rows),
            limitation='Event checks establish actual contact/order/pace. They do not establish that every visual is correct.')
(a.output/'order-and-pace.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
print(json.dumps({k:v for k,v in result.items() if k!='turns'},ensure_ascii=False))
