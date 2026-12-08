from pathlib import Path
import datetime,hashlib,json
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
paths=['Classes/Core.h','Classes/EarlyProgression.h','Classes/HeroRegionFragmentLedger.h','Classes/Func_MergeRoulette.cpp','Classes/MergeSiege.inc','Classes/SiegeOpponentPolicy.h','Classes/Func_Item.cpp','Classes/Func_Net.cpp','Classes/Func_System.cpp','Classes/EquipmentMenuV2.inc','Classes/RailStoryReview.inc','Classes/SiegeOpponentReview.inc','Classes/QAPvpFallenReplay.inc','content/balance.tsv','content/runtime-assets.json','content/archived-runtime-assets.json','Resources/manifest.tsv','content/locales/game.tsv']
paths+=['Classes/NativeSkillReplay.inc','Classes/QAPartyProjectiles.inc']
path=out/'source-freeze.json';current={p:hashlib.sha256((root/p).read_bytes()).hexdigest() for p in paths}
if path.exists():
 saved=json.loads(path.read_text());assert all(current.get(p)==value for p,value in saved['sha256'].items()),'Frozen gameplay/review inputs changed'
 if set(current)!=set(saved['sha256']):
  saved['additional_rail_contact_inputs_utc']=datetime.datetime.now(datetime.timezone.utc).isoformat();saved['sha256']=current
  saved['late_change_scope']='Authored normal rail-boss CMF bounds and explicit projectile fixture added after ASAN build; changed rail-boss branch has direct native functional coverage, not the PVP ASAN soak.'
  path.write_text(json.dumps(saved,indent=2))
else:path.write_text(json.dumps(dict(frozen_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),sha256=current,scope='Latest fallen-guard source. Clock/boundary aliases and comparison ASAN builds predate this fix and are separately labeled. Final default target rebuild is queued after its endpoint run.'),indent=2))
print('PASS source freeze',len(current),'inputs')
