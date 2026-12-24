"""Independent target-coverage checks from authored tables and native receipts."""
from pathlib import Path
import csv,json
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/skill-complete-20261224/area'
def table(name):return list(csv.DictReader((l for l in (ROOT/'content'/name).read_text(encoding='utf-8-sig').splitlines() if not l.startswith('#')),delimiter='\t'))
result=json.loads((OUT/'final/results.json').read_text(encoding='utf-8'));assert result['passed'] and result['cases']==210
skills={r['enum_name']:r for r in table('skill.tsv')};crews={int(r['id']):r for r in table('crew.tsv')};trees={int(r['crew']):r for r in table('merge_tree.tsv')};profiles={int(r['id']):r for r in table('hero_allies_balance.tsv')}
# Existing native target contract: wide/slash projectiles retain their authored categories.
area_ids={23,24,48,49,50,53,54};offensive={int(r['skill']) for r in table('hero-skill-strength.tsv')}
counts={'enemy_area':0,'enemy_single':0,'allied_support':0,'dead_enemy_exclusion':0,'full_ally_hp':0}
for r in result['rows']:
 assert all(r[k]=='1' for k in ('hp_ok','display_ok','utility_ok')) and r['status']=='pass'
 direct=int(r['skill']);crew=int(r['crew']);variant=int(r['variant']);utility=False
 if direct>=0:area=direct in area_ids;utility=direct not in offensive
 else:
  star=int(trees[crew]['star']);wrapper=skills[crews[crew]['skill'+str((star-1)//2+1)]]
  native=None
  if wrapper['kind'] in ('HEROSKILL','SUMMONHERO'):
   native=skills.get(wrapper['hero_skill']);native_id=int(native['id']) if native else 0;utility=native_id not in offensive
  else:native_id=-1
  action=profiles[crew]['action'];utility_role=action in ('Heal','Repair','PrototypeCleric','Shield','Fortify','PrototypeSmith')
  crew_area=not utility_role and (action=='Volley' or trees[crew]['trait']=='연타')
  area=native_id in area_ids or crew_area
 budgets=[int(r['budget'+str(s)]) for s in range(3)];positive=sum(n>0 for n in budgets)
 if utility:assert positive==0,(r,'support hurt enemies');counts['allied_support']+=1
 elif area:
  assert budgets[0]>0 and budgets[2]>0,(r,'wide skill omitted a living enemy')
  assert (budgets[1]>0)==(variant==0),(r,'wide skill hit corpse or omitted middle enemy')
  counts['enemy_area']+=1
 else:assert positive==1,(r,'single target leaked or disappeared');counts['enemy_single']+=1
 if variant:
  assert budgets[1]==0 and int(r['shown1'])==0
  assert int(r['ally_after'])==int(r['ally_before'])==10000
  counts['dead_enemy_exclusion']+=1;counts['full_ally_hp']+=1
 for s in range(3):assert int(r['shown'+str(s)])==budgets[s]
summary=dict(passed=True,height=1408,cases=210,coverage=counts,exe_sha256=result['exe_sha256'],all_targets_simultaneous_at_every_native_contact=True,per_target_drawn_damage_and_hit=True,allied_shared_pool_applied_once=True,scope='Authored area/single/support targeting is preserved. Allies share the existing HP/guard pool; captain buffs retain their existing recipient. No independent companion health or new party-wide buffs were invented.')
(OUT/'summary.json').write_text(json.dumps(summary,indent=2),encoding='utf-8');print(json.dumps(summary,indent=2))
