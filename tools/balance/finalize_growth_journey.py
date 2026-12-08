"""Collect already-completed evidence; never launches the game or alters saves."""
from pathlib import Path
import hashlib,json,subprocess
root=Path(__file__).resolve().parents[2];out=root/'output/growth-journey'
def load(relative):return json.loads((root/relative).read_text(encoding='utf-8'))
def log(name):
 raw=(out/name).read_bytes();return raw.decode('utf-16' if raw.startswith(b'\xff\xfe') else 'utf-8',errors='replace')
def artifact(relative):
 p=root/relative;assert p.is_file(),p
 return dict(path=relative,bytes=p.stat().st_size,sha256=hashlib.sha256(p.read_bytes()).hexdigest())
main=artifact('proj.win32/Debug.win32/cs.exe');alias=artifact('proj.win32/Debug.win32/cs.async-siege.exe');assert main['sha256']==alias['sha256']
final_native=[]
for path in ['native-1796639446134417800','native-1796639456077021300','native-1796639466258804200']:
 relative=f'output/growth-journey/{path}/summary.json';data=load(relative);assert data['sha256']==main['sha256'] and len(data['results'])==1
 final_native.append(dict(path=relative,results=data['results']))
async_cases=[]
for case in ['sql-1796637345309187900','sql-1796637230724736700','sql-1796638241088763600','sql-1796638652816510300']:
 relative=f'output/async-siege/{case}/summary.json';data=load(relative);assert data['status']=='passed'
 profiles=[json.loads(p.read_text(encoding='utf-8')) for p in (root/'output/async-siege'/case/'user-2').glob('publish-*/profile.json')]
 assert profiles
 async_cases.append(dict(path=relative,height=data['height'],defender_castle=profiles[-1]['castle'],defender_hero_mask=profiles[-1]['heroes'],defender_weapon=profiles[-1]['weapon'],checks=data['checks']))
assert any(c['defender_castle']==9 and c['defender_hero_mask']==1 and c['defender_weapon']==20 for c in async_cases)
sql=[]
for case in ['sql-1796636027277111800','sql-1796636584750746300']:
 relative=f'output/growth-journey/{case}/summary.json';data=load(relative);assert data['status']=='passed' and all(v['returncode']==0 for v in data['results']);sql.append(relative)
grid='output/reward-restart/growth-grid-cold-1796638943054655200/summary.json';assert load(grid)['status']=='passed'
assert 'BUILD SUCCESSFUL' in log('android-journey-bgm-final.log')
aab_validation=json.loads(log('android-final-aab-assets.log'));assert aab_validation['asset_files']==1437 and aab_validation['validated_manifest_entries']==1427
assert 'PASS' in log('async-assets-check.log')
assert 'PASS 1408: border animates independently' in log('shared-hero-card-retest.log')
assert 'PASS merge roulette' in log('shared-model-regression.log')
assert '1080 challenge seeds' in log('model-async-final.log')
assert 'PASS coverage-based PVP panels' in log('async-geometry-viewports-final.log')
assert 'PASS real HTTP transport fault foreign-save cold 1408' in log('remote-foreign-authority-final.log')
containers=subprocess.check_output(['docker','ps','--format','{{.Names}}'],text=True).splitlines()
assert not any(v.startswith(('cs-async-siege-','cs-growth-journey-')) for v in containers)
summary=dict(status='implementation_and_local_qa_complete',locale='Korean startup; shared Small22/Medium24/Large28 and native nickname Input40',
 deliverables=[main,alias,artifact('proj.android/app/build/outputs/apk/debug/cs-debug.apk'),artifact('proj.android/app/build/outputs/bundle/debug/cs-debug.aab')],
 schedule='content/onboarding/growth-journey.json',documentation='docs/성장여정_구현검증.md',qa_report='docs/qa-bug-report.md#qa-108',
 hero_active_days=[10,30],grid_fund_active_days=[7,14,28],mode_active_days=[3,5,18],cash_32_cells_preserved=True,
 primary_full_native=['output/growth-journey/native-1796633174214470600/summary.json','output/growth-journey/native-1796633174212597500/summary.json'],
 final_binary_native=final_native,sql_state_roundtrips=sql,actual_grid_purchase_and_cold=grid,asynchronous_pvp=async_cases,
 async_scope='Two isolated actual authenticated accounts and native Core combat against server-frozen defense snapshots. Unranked, no economic rewards, client-reported results. Not production matchmaking or server-replayed ranking.',
 model_challenge_seeds=1080,ordinary_model_random_operations=5000,pvp_geometry_viewports=150,pvp_geometry_frame_rates=[24,30,60,120],
 android_aab_validation=aab_validation,disposable_containers_removed=True,existing_containers_preserved=containers,
 prior_default_preserved='output/growth-journey/prior-default',
 limitations=['Activity-day fixtures are not 30 elapsed days or measured retention. Funded endpoint inventory and shortened historical timers are not natural acquisition or balance evidence.','Windows viewport checks are not physical-device/inset or iOS certification.','Production server deployment and live external-user matching were not performed. Store SDK submission was not certified.','The original QA-072 access violation has not been attributed conclusively. New local-save publication and development stack-overflow fixes do not prove its original cause.'],
 excluded_failures=['Pre-fix local checkpoint rollback reproductions retained as QA-109 evidence.','Initial SQL readiness timeout, unrelated automatic input driver interference and missing QA consent file; corrected fixtures reran.','Initial lower-castle fixture normalized to highest ownership; corrected fixture exposed and verified the signed SQL distance fix.','One simple native shooter controller loss retained as a legitimate loss, not counted as reward QA success.'])
(out/'summary.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print('PASS final executable, three challenge restarts/BGM, SQL receipts, real grid purchase, asynchronous battles, Android package and cleanup evidence')
print(out/'summary.json')
