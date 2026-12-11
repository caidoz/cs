"""Compact current campaign evidence; never equates controls with real-user rates."""
from pathlib import Path
import argparse,datetime,json,re,sys
root=Path(__file__).resolve().parents[2];sys.path.insert(0,str(root/'tools/lobby'))
from qa_active_clock import now
p=argparse.ArgumentParser();p.add_argument('--root',type=Path,default=root/'output/qa-balance-20261211');p.add_argument('--compact',action='store_true');a=p.parse_args();out=a.root.resolve()
def read(path):
 try:return json.loads(path.read_text(encoding='utf8'))
 except (OSError,json.JSONDecodeError):return None
s=read(out/'state.json');assert s
result=dict(status=s['status'],phase=s.get('phase'),active_minutes=round((now()-s['started_active_tick'])/60,1),remaining_active_minutes=round(max(0,s['target_active_seconds']-(now()-s['started_active_tick']))/60,1),current_log=s.get('active_log'),recorded_cases=len(s.get('campaign_results',[])),error=s.get('error'))
natural=[]
for summary in sorted(out.glob('**/natural-session-*/summary.json')):
 j=read(summary)
 if not j:continue
 rows=j.get('runs',[]);combats=[r for r in rows if r.get('kind')=='combat'];victories=0
 for row in combats:
  try:victories+=len(re.findall('OBS normal victory wave=',(root/row['trace']).read_text(encoding='utf8')))
  except OSError:pass
 last=rows[-1] if rows else {};player=last.get('state',j.get('initial',{})).get('player',{})
 natural.append(dict(folder=str(summary.parent.relative_to(out)),status=j['status'],exe=j.get('exe','see stage build manifest'),exe_sha256=j.get('exe_sha256'),completed_jobs=len(rows),completed_actual_encounter_victories=victories,completed_sortie_attempts=len(combats),actual_losses=sum(r.get('defeat',False) for r in combats),last_job=last.get('kind'),castle=player.get('castle'),gold=player.get('gold'),diamonds=player.get('coin'),early=last.get('state',j.get('initial',{})).get('early')))
result['natural']=natural
result['completed_control_encounter_victories']=sum(r.get('victories',0) for r in s.get('campaign_results',[]))
result['completed_natural_encounter_victories']=sum(r['completed_actual_encounter_victories'] for r in natural)
extra=[]
for name in ('cannon-controls.json','cannon-controls-ui.json','maximum-controls.json','maximum-fresh-controls.json','maximum-ui-attackonly.json','maximum-ui-growth-same-seed.json','maximum-power-attackonly.json','maximum-power-growth-same-seed.json','maximum-pure-attackonly.json','maximum-pure-growth-same-seed.json','maximum-health-attackonly.json','maximum-health-growth-same-seed.json','health-direct-controls.json'):
 j=read(out/name)
 if not j:continue
 cases=j.get('results',[]) if isinstance(j,dict) else j
 extra.extend(dict(suite=name,exit_code=c['exit_code'],victories=len(c['victory_waves']) if 'victory_waves' in c else c.get('victories',0),defeat=c.get('defeat',False),completed_region=c.get('completed_region',False),funded=c.get('funded_maximum_fixture',False),exe_sha256=c.get('exe_sha256')) for c in cases)
result['supplemental_controls']=extra
result['completed_supplemental_encounter_victories']=sum(c['victories'] for c in extra)
result['completed_total_normal_encounter_victories']=result['completed_control_encounter_victories']+result['completed_natural_encounter_victories']+result['completed_supplemental_encounter_victories']
generation='balancedhealth' if all((out/(name+'-build.json')).exists() for name in ('balancedhealth-debug','balancedhealth-asan')) else 'balancedpure'
result['current_candidate_generation']=generation
approved={j['exe_sha256'] for name in (generation+'-debug-build.json',generation+'-asan-build.json') for j in [read(out/name)] if j}
result['completed_current_candidate_encounter_victories']=sum(r['completed_actual_encounter_victories'] for r in natural if r.get('exe_sha256') in approved)+sum(r.get('victories',0) for r in s.get('campaign_results',[]) if r.get('exe_sha256') in approved)+sum(r['victories'] for r in extra if r.get('exe_sha256') in approved)
qa_only={j['exe_sha256'] for name in ('strategyqa-debug/build.json','strategyqa-asan/build.json','strategyqa-health-debug/build.json','strategyqa-health-asan/build.json') for j in [read(out/name)] if j and j.get('qa_input_only')}
current_sources=read(out/(generation+'-debug-build.json'))['sources']
qa_current={j['exe_sha256'] for name in ('strategyqa-debug/build.json','strategyqa-asan/build.json','strategyqa-health-debug/build.json','strategyqa-health-asan/build.json') for j in [read(out/name)] if j and j.get('qa_input_only') and j['sources']==current_sources}
assert not (approved & qa_only), 'QA input overlays must remain separate from production candidates'
result['completed_qa_input_overlay_encounter_victories']=sum(r['completed_actual_encounter_victories'] for r in natural if r.get('exe_sha256') in qa_only)+sum(r.get('victories',0) for r in s.get('campaign_results',[]) if r.get('exe_sha256') in qa_only)
result['completed_current_gameplay_qa_input_overlay_encounter_victories']=sum(r['completed_actual_encounter_victories'] for r in natural if r.get('exe_sha256') in qa_current)+sum(r.get('victories',0) for r in s.get('campaign_results',[]) if r.get('exe_sha256') in qa_current)
result['completed_funded_control_encounters']=sum(r.get('victories',0) for r in s.get('campaign_results',[]) if r.get('funded_maximum_fixture'))+sum(r['victories'] for r in extra if r['funded'])
result['scope']='Completed observations only; active in-flight victories may not be included until the sortie controller checkpoints. Original budget is not reset at a candidate handoff.'
if a.compact:
 result['natural']=[{k:r[k] for k in ('status','completed_sortie_attempts','actual_losses','last_job','castle')} for r in natural]
 result.pop('scope');result.pop('current_log')
 for row in result['supplemental_controls']:row.pop('exe_sha256',None)
print(json.dumps(result))
