"""Read-only provenance audit for the December 11 balance QA candidate.

Evidence checks do not complete the goal. --final additionally requires the
original 36,000 awake-second budget and the real idle-return visit to finish.
"""
from pathlib import Path
import argparse,csv,datetime,hashlib,json,subprocess,sys

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/lobby'))
from qa_active_clock import now


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root',type=Path,default=ROOT/'output/qa-balance-20261211')
    parser.add_argument('--final',action='store_true')
    args=parser.parse_args();out=args.root.resolve()
    def read(name):return json.loads((out/name).read_text(encoding='utf8'))
    def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
    state=read('state.json');assert not state.get('error'),state.get('error')
    active=now()-state['started_active_tick']
    assert state['started_active_tick']==651751.4930783 and state['target_active_seconds']==36000
    if args.final:assert active>=36000,'The requested ten awake hours have not elapsed'
    initial=read('initial-source-hashes.json')
    current={name:digest(ROOT/name) for name in initial}
    changed=[name for name in initial if initial[name]!=current[name]]
    assert len(current)==754 and changed==['Classes/Func_MergeRoulette.cpp','Classes/MergeRouletteModel.h']
    native={name:read(name) for name in ('balancedhealth-debug-build.json','balancedhealth-asan-build.json','strategyqa-health-debug/build.json','strategyqa-health-asan/build.json')}
    for name,build in native.items():
        assert build['passed'] and build['sources']==current,name
        assert digest(ROOT/'proj.win32/Debug.win32'/build['exe'])==build['exe_sha256'],name
        if build.get('qa_input_only'):
            assert not build['production_candidate']
            assert all(digest(ROOT/p)==h for p,h in build['qa_sources'].items())
    asan=native['balancedhealth-asan-build.json']['exe_sha256']
    assert native['balancedhealth-asan-build.json']['game_source_asan']
    probe=read('durable-native-health-gear/results.json')
    assert len(probe['results'])==2 and probe['production_candidate'] is False
    for row in probe['results']:
        assert row['passed'] and row['height'] in (850,1408)
        for field,count in (('checks',5),('fallback_checks',3),('health_checks',5)):
            assert sum(s.startswith('PASS ') for s in row[field])==count
            assert not any('FAIL' in s for s in row[field])
    direct=read('health-direct-controls.json')
    assert len(direct)==3 and all(r['exit_code']==0 and r['victories']==15 and r['completed_region'] and not r['failures'] for r in direct)
    for name,count in (('restart-wave9-health-results.json',4),('restart-party-health-results.json',2),('supplemental-health-results.json',3)):
        rows=read(name);assert len(rows)==count and all(r['exit_code']==0 and r['exe_sha256']==asan for r in rows),name
    for name in ('natural-free-window-crossing.json','natural-paid-entry-boundary.json','paid-cannon-resume-results.json','paid-defeat-no-refund.json','fresh-seed101-four-policies.json','grown-seed101-four-policies.json','owned-merge-paired-seven-fix-sortie.json','boot-health-paired-native-sortie.json','boot-health-paired-funded-max-sortie.json'):
        assert read(name)['passed'],name
    paid=read('natural-paid-entry-boundary.json');assert [paid[k] for k in ('energy_before','energy_after_entry','energy_after')]==[65,60,62]
    resumed=read('paid-cannon-resume-results.json')
    assert resumed['exe_sha256']==asan and set(resumed['energy_at_each_native_checkpoint'].values())=={62}
    assert set(resumed['retained_paid_entry_quote'].values())=={5}
    loss=read('paid-defeat-no-refund.json');assert [loss[k] for k in ('energy_before','energy_after_entry','energy_after_defeat')]==[62,57,57]
    assert read('models-pure-exit.json')['exit_code']==0
    earlier=read('balancedpure-debug-build.json')
    assert all(current[p]==h for p,h in earlier['sources'].items() if p!='Classes/Func_MergeRoulette.cpp')
    def csv_rows(name,prefix):
        lines=(out/'models-pure'/name).read_text(encoding='utf8').splitlines()
        start=next(i for i,line in enumerate(lines) if line.startswith(prefix))
        return list(csv.DictReader(lines[start:]))
    normal=csv_rows('normal.csv','mode,');raids=csv_rows('raid.csv','region,build,won,');economy=csv_rows('economy.csv','region,build,seed,')
    assert len(normal)==380 and all(int(r['won']) for r in normal) and max(int(r['turns']) for r in normal)<=15
    assert len(raids)==150 and len(economy)==600
    release=read('release-balanced-r5.json');assert release['passed'] and release['sources']==current
    assert all(digest(ROOT/p)==h for p,h in release['metadata'].items())
    assert all(digest(ROOT/p)==h for p,h in release['android_artifacts'].items())
    exe=list((ROOT/release['steam_package']).rglob('CastleSurvivor.exe'))
    assert len(exe)==1 and digest(exe[0])==release['steam_exe_sha256']
    smoke=read('release-health-smoke-automated-results.json');assert len(smoke)==3 and all(r['exit_code']==0 for r in smoke)
    android=read('release-balanced-r5-android-boot.json');assert android['passed'] and not android['manual_visual_review_pending']
    assert android['final_aab_sha256'] in release['android_artifacts'].values()
    installed=read('android-installed-bundle-linkage.json')
    assert installed['passed'] and installed['all_aab_asset_files_equal_installed_apk'] and installed['matched_asset_files']>0
    assert digest(ROOT/installed['aab'])==installed['aab_sha256']==android['final_aab_sha256']
    assert digest(ROOT/installed['installed_universal_apk'])==installed['installed_universal_apk_sha256']==android['installed_local_qa_apk_sha256']
    assert digest(ROOT/android['actual_consents_screen'])==android['manual_visual_review']['screenshot_sha256']
    desktop=read('steam-release-health-manual-review.json');assert desktop['passed'] and desktop['exe_sha256']==release['steam_exe_sha256']
    assert all(digest(ROOT/p)==h for p,h in desktop['screenshots'].items())
    idle_file=out/'idle-return-real-clock/summary.json'
    idle=json.loads(idle_file.read_text()) if idle_file.exists() else None
    if idle:
        assert idle['status'] in ('running','passed') and not idle['funding'] and not idle['shortened_timers']
    if args.final:assert idle and idle['status']=='passed' and len(idle['runs'])==3
    cold_file=out/'idle-paid-construction-cold-results.json'
    cold=json.loads(cold_file.read_text()) if cold_file.exists() else None
    if cold:assert cold['passed'] and cold['owned_equipment_options_and_worn_ids_preserved']
    if args.final:assert cold and cold.get('second_strict_restart_passed') and not cold['expected_completion_exception_used_on_second_restart']
    stats=json.loads(subprocess.check_output([sys.executable,str(ROOT/'tools/balance/qa_balance_status.py'),'--root',str(out)],cwd=ROOT,text=True,encoding='utf8'))
    assert stats['current_candidate_generation']=='balancedhealth' and not stats['error']
    cases=[r for r in state['campaign_results'] if str(r.get('label','')).startswith('balance11-health-plan-final-')]
    assert all(r['exit_code']==0 and not r['failures'] for r in cases)
    matrix=read('final-control-matrix.json')
    assert matrix['all_checks_passed'] and matrix['initial_mr3_equal_within_each_account_seed']
    assert matrix['completed']==len(cases)==24 and matrix['rows']==cases and len(matrix['paired_groups'])==6
    assert matrix['defeats']==sum(r['defeat'] for r in cases)
    result=dict(passed_available_evidence=True,final_duration_required=args.final,requested_duration_complete=active>=36000,active_seconds=active,original_start_utc=state['start_utc'],checked_utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),product_fix_count=7,changed_game_files=changed,game_source_count=754,model_inputs_unchanged_from_six_fix_except_native_cpp=True,prepared_normal_cases=len(normal),prepared_normal_max_paid_actions=max(int(r['turns']) for r in normal),prepared_raid_cases=len(raids),raid_shop_cases=len(economy),completed_current_varied_controls=len(cases),current_varied_control_defeats=sum(r['defeat'] for r in cases),real_idle_return_passed=bool(idle and idle['status']=='passed'),native_builds={k:v['exe_sha256'] for k,v in native.items()},steam_release_sha256=release['steam_exe_sha256'],android_artifacts=release['android_artifacts'],scope='Read-only linkage and evidence integrity audit. Intentional/observed control defeats are retained; successful exit is not a claim that every input wins. QA input overlays, funded fixtures, natural acquisition, real devices and external authentication remain distinct.')
    (out/('final-evidence-audit.json' if args.final else 'candidate-evidence-audit.json')).write_text(json.dumps(result,indent=2),encoding='utf8')
    print(json.dumps(result),flush=True)


if __name__=='__main__':main()
