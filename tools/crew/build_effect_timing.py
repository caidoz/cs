"""Generate the shared turn-effect lifetime rules."""
from pathlib import Path
import argparse,csv
root=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--check',action='store_true');a=p.parse_args()
rows=list(csv.DictReader((root/'content/combat-effect-timing.tsv').open(encoding='utf-8'),delimiter='\t'))
keys=['slow','blind','poison','stun','curse','burn','bleed','empower','expose','mitigation','summon','heal','shield_refill','cleanse']
assert [r['effect'] for r in rows]==keys and all(0<=int(r['duration'])<=3 for r in rows)
text='#pragma once\n// Generated from content/combat-effect-timing.tsv by tools/crew/build_effect_timing.py.\nnamespace CombatEffectTiming {\nenum Kind {Slow,Blind,Poison,Stun,Curse,Burn,Bleed,Empower,Expose,Mitigation,Summon,Heal,ShieldRefill,Cleanse,Count};\nstatic const unsigned char Duration[Count]={'+','.join(r['duration'] for r in rows)+'};\ninline int statusTurns(int status){return status>=0&&status<5?Duration[status]:0;}\ninline int dotTurns(int kind){return kind==1?Duration[Burn]:kind==2?Duration[Poison]:kind==3?Duration[Bleed]:0;}\ninline bool enemyAges(int status,bool fresh){return status!=Poison||!fresh;}\n}\n'
target=root/'Classes/Data/CombatEffectTiming.h'
if a.check:assert target.read_text(encoding='utf-8')==text
else:target.write_text(text,encoding='utf-8')
print('PASS 14 authored effect lifetime policies')
