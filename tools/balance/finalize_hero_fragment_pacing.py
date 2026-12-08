"""Collect fragment-only unlock evidence without changing game accounts."""
from pathlib import Path
import hashlib,json,shutil,struct,sys
root=Path(__file__).resolve().parents[2];out=root/'output/hero-fragment-pacing'
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def load(path):return json.loads(path.read_text(encoding='utf-8-sig'))
def log(path):
 raw=path.read_bytes();return raw.decode('utf-16' if raw.startswith(b'\xff\xfe') else 'utf-8',errors='replace')
def state(account):
 _,tables=parse(account/'serverdb.dat');cols,rows=next((c,r) for n,c,r in tables if n=='player_flag')
 flags={(int(v['flag_kind']),int(v['flag_idx'])):int(v['value']) for v in (dict(zip(cols,row.split('\t'))) for row in rows)}
 fragments=list(struct.unpack('<3i',bytes(flags.get((15,n),0) for n in range(1,13))))
 claims=struct.unpack('<i',bytes(flags.get((21,n),0) for n in range(12,16)))[0]
 return fragments,claims
delivery=load(out/'delivery.json');exe=root/delivery['alias'];digest=hashlib.sha256(exe.read_bytes()).hexdigest();assert digest.upper()==delivery['sha256']
if delivery['default_updated']:assert hashlib.sha256((root/'proj.win32/Debug.win32/cs.exe').read_bytes()).hexdigest()==digest
model=load(out/'model.json');assert model['status']=='passed' and model['cohorts']==8766 and model['first'][1]==10 and model['second'][1]==30
goals=root/'output/growth-journey/native-1796647564550495400/summary.json';legacy=root/'output/growth-journey/native-1796647573339008300/summary.json'
assert load(goals)['sha256']==load(legacy)['sha256']==digest
checked=[]
for result in load(goals)['results']:
 if result['claim'] not in (1,4):continue
 account=Path(result['path'])/'account';fragments,claims=state(account)
 assert fragments[1:]==[0,0] and claims==0,(account,fragments,claims)
 assert 'Core pointer at retired claim position cannot grant' in log(Path(result['path'])/'claim-checks.log')
 checked.append(dict(account=str(account),fragments=fragments,claims=claims))
for result in load(legacy)['results']:
 account=Path(result['path'])/'account';fragments,claims=state(account)
 assert fragments[1:]==[137,137] and claims==18,(account,fragments,claims)
 checked.append(dict(account=str(account),fragments=fragments,claims=claims))
for height in (850,1408):
 base=root/f'output/reward-restart/fragment-pacing-chest-{height}'
 account=max(base.glob('account-*'),key=lambda p:p.stat().st_mtime)
 fragments,_=state(account);assert fragments[1:]==[6,0],fragments
 assert 'Core retry after restart cannot grant twice' in log(base/'reload-checks.log')
 assert 'PASS daily free supply grants two or three cards and preserves claim guards' in log(root/f'output/hero-reward-cards/fragment-pacing/{height}/phases.log')
assert 'BUILD SUCCESSFUL' in log(out/'android-build.log')
aab=json.loads(log(out/'aab-assets.log'));assert aab['asset_files']==1437 and aab['validated_manifest_entries']==1427
assert 'PASS' in log(out/'assets-check.log')
summary=dict(status='complete',correction='Hero 10/30 days are approximate collected-fragment acquisition targets. No calendar grant, top-up or date eligibility gate. Unlock only at 100 fragments.',
 exe=delivery['alias'],sha256=digest,default_updated=delivery['default_updated'],
 daily_free_chest=dict(gunner=6,hunter=2),regional_clear=dict(gunner=3,hunter=2,daily_limit=3),attendance='Existing 5/10 quantities and dates retained',priority='Gunner then Boomerang Hunter; existing fragments and unlocked heroes retained',
 model=model,native_goals=str(goals),native_legacy=str(legacy),cold_states=checked,native_chest_restart_heights=[850,1408],
 runtime_checks='Native source assertions cover Gunner daily 6, Hunter daily 2, Hunter region 2 x 3 and fourth-clear denial. Actual Core chest claim/retry and cold ownership checks passed.',
 android_aab_validation=aab,limitations='Budget cohorts are not observed player retention or elapsed 30-day play. Faster/slower play changes the dates. Physical-device/iOS certification not performed.')
(out/'summary.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
previous=root/'output/growth-journey/summary.json';history=root/'output/growth-journey/summary-before-fragment-correction.json'
if not history.exists():shutil.copyfile(previous,history)
prior=load(previous);prior.update(status='complete_with_fragment_timing_correction',hero_timing_semantics='Natural fragment acquisition targets; no date grants or missing-fragment top-ups',latest_hero_correction='output/hero-fragment-pacing/summary.json',latest_executable=delivery['alias'],latest_sha256=digest)
prior.pop('hero_active_days',None);prior['hero_approximate_acquisition_days']=[10,30]
previous.write_text(json.dumps(prior,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print('PASS fragment-only unlock goals, 8766 budget cohorts, actual source grants, legacy ownership, cold receipts and Android packaging')
print(out/'summary.json')
