"""Summarize prepared Run-model preferences without calling them user win rates."""
from pathlib import Path
import argparse,collections,csv,hashlib,json,statistics
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--csv',type=Path,required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--profile',type=Path,help='Optional captured native input provenance; freezes that snapshot, not full native replay');a=p.parse_args()
rows=[{k:int(v) for k,v in r.items()} for r in csv.DictReader(a.csv.open(encoding='utf8'))]
assert rows
keys={(r['stage'],r['capacity'],r['preferred_build'],r['seed']) for r in rows};assert len(keys)==len(rows)
seeds=sorted({r['seed'] for r in rows});assert seeds==list(range(1,len(seeds)+1))
stages=sorted({r['stage'] for r in rows});assert all(0<=s<19 for s in stages)
assert len(rows)==len(stages)*5*10*len(seeds)
for r in rows:
 assert 0<=r['waves']<=15 and r['won']==(r['waves']==15)
 assert r['won_within_boss15']==(r['won'] and r['boss_actions']<=15)
 assert r['capacity'] in (16,20,24,28,32) and 0<=r['final_build']<=9
def quantile(values,pct):
 v=sorted(values);return v[min(len(v)-1,(len(v)-1)*pct//100)] if v else None
groups=[];by_stage=[]
def stats(group):
 wins=[r for r in group if r['won']];actions=[r['boss_actions'] for r in wins]
 return dict(trials=len(group),wins=len(wins),win_pct=round(100*len(wins)/len(group),2),within_boss15=sum(r['won_within_boss15'] for r in group),boss_actions_p50_p90_p99=[quantile(actions,n) for n in (50,90,99)],winning_boss_over120=sum(v>120 for v in actions),mean_total_actions=round(statistics.mean(r['actions'] for r in group),2),mean_waves=round(statistics.mean(r['waves'] for r in group),2),supply_stops=sum(r['stuck'] for r in group),hp_losses=sum(r['died'] for r in group),other_unfinished=sum(not r['won'] and not r['stuck'] and not r['died'] for r in group),final_build_histogram=dict(collections.Counter(r['final_build'] for r in group)))
for cap in (16,20,24,28,32):
 for build in range(10):
  group=[r for r in rows if r['capacity']==cap and r['preferred_build']==build]
  groups.append(dict(capacity=cap,preferred_build=build,achieved_preferred_label=sum(r['final_build']==build for r in group),**stats(group)))
 for stage in stages:by_stage.append(dict(capacity=cap,stage=stage,**stats([r for r in rows if r['capacity']==cap and r['stage']==stage])))
report=dict(cases=len(rows),seed_count=len(seeds),csv_sha256=hashlib.sha256(a.csv.read_bytes()).hexdigest(),groups=groups,by_stage=by_stage,scope='Prepared captain-only stats and eligible crew catalog. Actual Run draws/merges/geometry/counters/supply; policies use visible cards and no future RNG. Preferences are not guaranteed final types. This does not certify natural acquisition, physical play, human completion time, or real-user win rates. Long fights above 15/120 boss actions are explicitly separated from wins within budget. 32 cells remain the cash-only entitlement.')
a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_text(json.dumps(report,indent=2))
if a.profile:
 profile=json.loads(a.profile.read_text(encoding='utf8'));assert profile['read_only'] and len(stages)==1 and stages[0]==profile['stage']
 report.update(profile_path=str(a.profile),profile_sha256=hashlib.sha256(a.profile.read_bytes()).hexdigest(),native_exe_sha256=profile['exe_sha256'],snapshot_wave=profile['wave'],scope='Actual QA-process stats, eligible/owned crew, opening weapon and gear geometry frozen at one capture. Run draws, merges and counters use this fixed input; native costume/stat refresh and per-spawn recalibration are not reproduced. Not native play, natural acquisition probability, physical-device evidence or real-user win rates. Alternative capacities are model counterfactuals and grant no entitlement. Long boss fights are separated from the 15-action budget.')
 a.output.write_text(json.dumps(report,indent=2))
for cap in (16,20,24,28,32):
 selected=[r for r in rows if r['capacity']==cap];s=stats(selected)
 print(cap,'cells',s['wins'],'/',s['trials'],'model wins;',s['within_boss15'],'within boss15; boss p50/90/99',s['boss_actions_p50_p90_p99'])
print('PASS complete',len(rows),'case identities and explicit outcome/long-fight accounting')
