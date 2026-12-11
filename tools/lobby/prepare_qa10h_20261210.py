"""Prepare an isolated ten-hour QA ledger and queue; never reads live credentials."""
from pathlib import Path
import datetime,hashlib,json
root=Path(__file__).resolve().parents[2]
out=root/'output/qa10h-20261210';out.mkdir(exist_ok=True)
now=datetime.datetime.now(datetime.timezone.utc)
previous=json.loads((root/'output/qa8h-20261209/state.json').read_text())
state=dict(start_utc=now.isoformat(),end_utc=(now+datetime.timedelta(hours=10)).isoformat(),
 status='building',label='qa10h-20261210',exe='cs.qa10h.current.frozen.exe',
 fixture_source=previous['fixture_source'],party_fixture_source=previous['party_fixture_source'],
 scope='Isolated output profiles, local HTTP doubles, disposable SQL; no live writes or physical-device claims')
for field in ['fixture_source','party_fixture_source']:
 state[field+'_sha256']=hashlib.sha256((Path(state[field])/'serverdb.dat').read_bytes()).hexdigest()
if (out/'state.json').exists():state=json.loads((out/'state.json').read_text())
else:(out/'state.json').write_text(json.dumps(state,indent=2))
source=(root/'tools/lobby/run_qa8h.py').read_text()
extra='''
for photo in ('valid','default','broken','invalid'):
 add('profile-'+photo,'social/verify_social.py','--exe',exe,'--signin','--photo',photo,'--label',label,timeout=300,scope='real Core login and image fallback; loopback identity/image doubles')
for height in (850,1408):
 add('asan-initial-'+str(height),'lobby/run_final_asan_soak.py','--exe','cs.qa10h.current.asan.frozen.exe','--prefix','initial-'+str(height),'--matches','2','--height',height,'--timeout','1800','--source',party_source,'--output',str(out),'--forecast-audit','--result-hold-seconds','60',timeout=1980,scope='source-matched game ASAN, second-chance watcher, held-result memory; shared Cocos is uninstrumented')
add('store-service-native','store/verify_services_sql.py','--exe',exe,timeout=900)
for height in (850,1408):
 add('async-native-'+str(height),'balance/verify_async_siege.py','--exe',exe,'--height',height,timeout=1500,scope='two authenticated fixture accounts, isolated MariaDB and saved-defense combat')
 add('normal-region-'+str(height),'lobby/verify_rail_story.py','--exe',exe,'--height',height,'--resume-account',source,'--normal','--encounters','15','--difficulty-audit','--region-fragment-audit','--play-policy','growth','--label',label+'-region','--timeout','1800',timeout=1830,scope='existing acquired-profile copy, actual Core 15-encounter run; no win-rate claim')
for script in ('merge_roulette/test_strategy_balance.cmd','merge_roulette/test_combat.cmd','merge_roulette/test_async_geometry.cmd','merge_roulette/test_portrait_layout.cmd','merge_roulette/test_transition.cmd','balance/test_growth_journey.cmd','balance/test_hero_fragment_pacing.cmd','raid/test_boss_entrance.cmd','ui/test_buttons.cmd','store/test_release_policy.cmd'):
 queue.append(dict(name='model-'+Path(script).stem,cmd=['cmd','/d','/c',str(Path('tools')/script)],timeout=300,scope='compiled actual models / regression assertions'))
for script in ('store/verify_display_version.py','store/verify_release_catalog.py','store/verify_locales.py','store/audit_submission.py','ios/project_audit.py','ios/library_audit.py','ios/webview_audit.py'):
 add('static-'+Path(script).stem,script,timeout=300,scope='local source/package audit; no actual store payment or Apple Archive claim')
'''
# Preserve the existing sequential-input queue and extend it before its first task.
needle='for h in (850,1408):\n'
source=source.replace(needle,extra+'\n'+needle,1)
source=source.replace("cycle+=1;h=850 if cycle%2 else 1408", "cycle+=1;h=850 if cycle%2 else 1408\n exe='cs.qa10h.current.asan.frozen.exe' if cycle%3==0 else state['exe']\n env['ASAN_OPTIONS']='abort_on_error=1:detect_leaks=0:quarantine_size_mb=8:thread_local_quarantine_size_kb=64:malloc_context_size=8'")
(out/'run.py').write_text(source,encoding='utf-8')
print(out)
