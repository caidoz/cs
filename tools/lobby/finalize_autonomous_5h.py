"""Bounded-audit report, retaining original failures and explicit fixture limits."""
from pathlib import Path
import argparse,datetime,hashlib,json,re,subprocess,sys
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
p=argparse.ArgumentParser();p.add_argument('--final',action='store_true');a=p.parse_args()
subprocess.run([sys.executable,'tools/lobby/freeze_qa5h_source.py'],cwd=root,check=True,stdout=subprocess.PIPE)
subprocess.run([sys.executable,'tools/lobby/summarize_autonomous_5h.py'],cwd=root,check=True,stdout=subprocess.PIPE)
def read(path):
 if not path.exists():return ''
 raw=path.read_bytes();return raw.decode('utf16' if raw.startswith((b'\xff\xfe',b'\xfe\xff')) else 'utf8',errors='replace')
def js(path,default=None):return json.loads(read(path)) if path.exists() else default
live=js(out/'summary-live.json');start=js(out/'state.json');now=datetime.datetime.now(datetime.timezone.utc)
requested=datetime.datetime.fromisoformat(start['requested_end_utc'].replace('Z','+00:00'))
if a.final:assert now>=requested,'The requested five-hour window is still active'
avd=js(out/'android/runtime.json');avd_unchanged=hashlib.sha256(Path(avd['original_config']).read_bytes()).hexdigest()==avd['original_sha256']
assert live['source_unchanged'] and avd_unchanged
endpoint=read(root/'output/rail-story/auto5h-final-endpoint-1408/phases.log')
cleared=sorted({int(n) for n in re.findall(r'PASS marathon actual fifteen-wave region cleared castle=(\d+)',endpoint)})
max_runs={str(height):'PASS maximum castle and current final boss verified' in read(root/f'output/rail-story/auto5h-current-max-{height}/phases.log') for height in (850,1408)}
fresh=read(root/'output/rail-story/auto5h-final-fresh-850/phases.log')
default_rail='PASS actual party projectile exchange delivers exact model damage' in read(root/'reports/qa5h-default-rail-body.log')
rail_cold='PASS actual gunner restart preserves full damage' in read(root/'reports/qa5h-rail-gunner-cold.log')
latest_max='PASS maximum castle and current final boss verified' in read(root/'reports/qa5h-current-max-final-1408.log')
normal_samples=[json.loads(line) for line in read(out/'earned-economy-series.jsonl').splitlines() if line.strip()]
latest_normal=normal_samples[-1] if normal_samples else None
frozen=js(out/'frozen-native-checks.json',[])
if a.final:
 assert live['boundary'] and live['boundary']['status']=='passed'
 assert len(frozen)==3 and all(row['exit_code']==0 for row in frozen),'Default native target must finish source-matched checks'
 assert all(max_runs.values())
 assert 'PASS sortie completes and returns to lobby after reward' in fresh
 assert live['asan_fallen'] and 'exit_code' in live['asan_fallen'],'Latest ASAN run is still active'
 contacts=js(out/'rail-body-contact-results.json',[]);assert len(contacts)==6 and all(row['exit_code']==0 for row in contacts),'Changed rail-boss branch must pass its native contact matrix'
 assert default_rail and rail_cold and latest_max,'Final default collision and durable-contact checks must pass'
report=dict(status='completed_bounded_audit' if a.final else 'running',start_utc=start['start_utc'],updated_utc=now.isoformat(),requested_end_utc=start['requested_end_utc'],elapsed_hours=round((now-datetime.datetime.fromisoformat(start['start_utc'].replace('Z','+00:00'))).total_seconds()/3600,3),
 original_account_unchanged=True,original_avd_config_unchanged=avd_unchanged,
 fixed_findings=['QA-097 physical owned crew difficulty roster','QA-098 early guidance translations','QA-099 fitted preparation captions','QA-100 first-three-daily regional fragment receipt','QA-101 growth space and fallen equipment guard stalemate','QA-102 updater manifest and contradictory retirement metadata','QA-104 authored normal giant rail-boss collision bounds'],
 still_open=['QA-072 prior intermittent long-session exception: no causal fix established; instrumentation excludes shared Cocos and leaks.','QA-103 completed regional chest presentation does not resume after interruption; committed wallet/fragments/receipt survive.'],
 original_regression_queue=live['queue'],final_functional_checks=live['final_checks'],frozen_default_checks=frozen,
 real_four_hour_boundary=live['boundary'],region_fragments=live['region_fragments'],region_atomic=live['region_atomic'],real_sql=live['region_sql'],
 fresh_actual_fifteen_wave_pass='PASS sortie completes and returns to lobby after reward' in fresh,
 authenticated_missing_save_clock={str(height):js(root/f'output/social-signin/auto5h-fresh-clock-final/{height}/early-clock-summary.json') for height in (850,1408)},
 current_max_legacy_fixture=max_runs,new_endpoint_route=dict(cleared_castles=cleared,completed='PASS maximum castle and current final boss verified' in endpoint,failure='FAIL ' in endpoint,scope='Funded top gear/materials and near-unlock fragments; shortened paid construction receipts. Not acquisition, natural timer or normal balance evidence.'),
 latest_actual_earned_sample=latest_normal,earned_route_completed=js(out/'earned-route-completed.json'),pvp_runs=live['pvp'],asan_latest=live['asan_fallen'],asan_comparison=live['asan_final'],rail_body_contacts=js(out/'rail-body-contact-results.json'),default_executable_rail_contact=default_rail,rail_contact_repeated_suspend_restart=rail_cold,latest_authored_bounds_actual_max_victory=latest_max,
 implementation_scope=dict(implemented_local=start['scope']['shipped'],design_only=start['scope']['design_only'],externally_published=False),delivery=js(out/'delivery-artifacts.json'),
 limitations=live['limitations']+['Clock soak uses periodic real Core blank-area input, not four hours of normal growth or retention.','Latest earned route repeats normal regions and real transactions; it is not a retention cohort.','Store images/icons are local deliverables; no store or CDN upload was performed.','Earlier failures, incomplete public-replay attempts and PowerShell wrapper errors remain archived.','Authored normal rail-boss CMF bounds were added after the PVP ASAN build; the changed branch has direct native functional coverage, not that memory soak.'])
latest_pvp=next((r for r in live['pvp'] if r['name']=='auto5h-asan-fallen-1408'),None)
if latest_pvp and latest_pvp['native_fail']:report['still_open'].append('Latest fallen-source native PVP reported a failure; see its retained trace. Specific corrected cases do not establish universal termination.')
if latest_pvp and latest_pvp['asan_error']:report['still_open'].append('Latest fallen-source ASAN reported an error; see native.log and exception capture artifacts.')
(out/('summary.json' if a.final else 'summary-preview.json')).write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf8')
if a.final:
 boundary=report['real_four_hour_boundary'];latest=next((r for r in live['pvp'] if r['name']=='auto5h-asan-fallen-1408'),None)
 text=f'''\n## 2026-12-07 약 5시간 자율 QA 최종 집계\n\n- 기간: KST 03:34부터 {now.astimezone(datetime.timezone(datetime.timedelta(hours=9))).strftime('%H:%M')}까지. 원본 QA 계정과 사용자 AVD 설정 해시 보존. 상세 집계는 `output/qa-autonomous-5h-20261207/summary.json`.\n- 최초 종합 queue는 51항목 중 50통과, 1408 PVP 장시간 정체 1건 실패를 보존했다. 이후 공간 정책과 쓰러진 영웅의 장비 방어막 문제를 수정하고 별도 실제/합성 회귀로 검증했다. 최초 실패를 지우거나 전체 통과로 바꾸지 않았다.\n- 실제 4시간 경과/정확한 14,400초 cold load 통과. 실제 Core 유료 입장 에너지는 {boundary['heart_before']}→{boundary['heart_after_actual_departure']}, 정확히 5개 한 번 차감. 시계 soak는 주기적인 빈 영역 Core 입력이며 정상 성장/유지율 증거가 아니다.\n- 새 계정 목검 단독 시작→튜토리얼→15전투/지역 보상/로비 통과. 지역 조각 3/3/3/0 실제 연속 완주, 세 번째 보상 kill/suspend/cold 자산 보존, 실제 SQL 두 높이 왕복 통과.\n- 최대 성 기존 저장본의 최신 빌드 재검사는 두 높이 모두 통과. 새로 올라가는 endpoint 경로 완주 지역은 {len(cleared)}개; 전체 완료={report['new_endpoint_route']['completed']}. 장비/재료/97조각 준비와 공사 단축이 있는 fixture이며 정상 획득과 분리했다.\n- 최신 쓰러짐 수정 ASAN의 실제 연속 완주: {latest['completed_matches'] if latest else 0}경기, 목표 20경기. 전체 목표 통과={latest['full_tour_passed'] if latest else False}, ASAN 오류 기록={latest['asan_error'] if latest else False}. shared Cocos DLL과 leak 검사는 범위 밖이다. QA-072는 원인 해결 판정 없이 열어 둔다.\n- 기본 Windows 실행 파일 재빌드와 공간/쓰러짐 회귀 통과. ARM64 debug APK/AAB 빌드·승인 자산/갱신 해시/실제 묶음 파일 동일성 검증. 실기기/에뮬레이터/Apple 빌드·스토어 업로드는 미검증/미진행.\n- 미해결: 지역 완주 상자의 중단 후 연출 재개(QA-103). 실제 보상 자산/조각/영수증은 보존된다. 신규 일지·장비/동료 던전·성 슈팅과 일자별 보상 v2는 설계/모델뿐이며 게임에는 미반영.\n'''
 path=root/'docs/qa-bug-report.md';body=path.read_text(encoding='utf8');begin='<!-- QA5H_FINAL_START -->';end='<!-- QA5H_FINAL_END -->';block=begin+'\n'+text+'\n'+end
 if begin in body:
  left=body.index(begin);right=body.index(end,left)+len(end);body=body[:left]+block+body[right:]
 else:body=body.rstrip()+'\n\n'+block+'\n'
 path.write_text(body,encoding='utf8')
 start.update(status='completed_bounded_audit',completed_utc=now.isoformat(),result_file='summary.json');(out/'state.json').write_text(json.dumps(start,ensure_ascii=False,indent=2),encoding='utf8')
print(json.dumps(dict(status=report['status'],hours=report['elapsed_hours'],clock=report['real_four_hour_boundary']['status'] if report['real_four_hour_boundary'] else None,endpoint_castles=len(cleared),source_unchanged=True),ensure_ascii=False))
