from pathlib import Path
from datetime import datetime,timezone,timedelta
import json,re,hashlib,statistics,sys
ROOT=Path('.').resolve();OUT=ROOT/'output/regional-fivehour-20261215'
s=json.loads((OUT/'state.json').read_text());a=json.loads((OUT/'assessment.json').read_text(encoding='utf-8'));r=json.loads((OUT/'results.json').read_text());f=json.loads((OUT/'followup.json').read_text())
assert s['status']=='window_finished' and s['elapsed_active_seconds']>=18000
assert all(x['exit_code']==0 for x in f)
raw=(OUT/'followup-loss-confirmed.log').read_bytes();loss=raw.decode('utf-16' if raw.startswith(b'\xff\xfe') else 'utf-8-sig',errors='replace');assert 'energy=0 spins=5' in loss and 'PASS defeat returns to lobby through actual button' in loss and 'PASS normal combat fork preserves supplied source bytes' in loss
for tag in ('before','after'):
 text=(ROOT/f'output/rail-story/cannon-comparison-shell-{tag}-850/phases.log').read_text(encoding='utf-8')
 assert 'DONE rail story review' in text
shell=json.loads((OUT/'shell-comparison.json').read_text(encoding='utf-8'));assert shell[0]['initial']==shell[1]['initial']
pvp=[]
for q in [x for x in r if x['exit_code']==0 and x['name'].endswith('-practice')]:
 text=(ROOT/q['log']).read_text(encoding='utf-8',errors='replace')
 match=re.search(r'(\[\{"match"[^\n]+\])',text)
 if match:pvp.extend(json.loads(match[1]))
text=(OUT/'followup-practice.log').read_text(encoding='utf-8',errors='replace');match=re.search(r'(\[\{"match"[^\n]+\])',text)
if match:pvp.extend(json.loads(match[1]))
mem=a['memory_by_pid'];peak=round(max(v['peak_private'] for v in mem.values())/2**20,1)
sys.path.insert(0,str(ROOT/'server/tools'));from split_dump import parse
player=next(dict(zip(cols,rows[0].split('\t'))) for name,cols,rows in parse(Path(s['natural_account'])/'serverdb.dat')[1] if name=='player')
meta=dict(active_seconds=s['elapsed_active_seconds'],started_utc=s['started_utc'],finished_utc=s['finished_utc'],normal_victory_observations=a['natural_victory_records'],normal_defeats=a['defeat_records'],practice_matches=len(pvp),median_encounter_seconds=a['median_encounter_seconds'],max_encounter_seconds=a['max_encounter_seconds'],peak_sampled_private_mib=peak,source_castle_index=int(player['castle']),passed_phases=s['passed'],driver_failures=8,deadline_stops=4,final_followup_codes={x['name']:x['exit_code'] for x in f},confirmed_supply_loss=True,final_exe=s['exe'],final_exe_sha256=s['exe_sha256'],final_checked_utc=datetime.now(timezone.utc).isoformat())
(OUT/'final-summary.json').write_text(json.dumps(meta,ensure_ascii=False,indent=2),encoding='utf-8')
kst=timezone(timedelta(hours=9));fmt=lambda value:datetime.fromisoformat(value).astimezone(kst).strftime('%Y-%m-%d %H:%M:%S')
doc=f'''# 5시간 네이티브 플레이 QA — 최종 기록

실제 실행으로 전략과 진행을 확인했고, 보급과 껍질 주기가 맞물리는 막힘 및 긴 연타의 과도한 타격 정지를 수정했다. 체력 위협보다 보급 소진에 압박이 집중되는 경향은 남아 있다. 이 기록은 출시 승인이나 사람의 재미 평가를 대체하지 않는다.

## 실행 범위

- 실행 구간: 한국시간 {fmt(s['started_utc'])} ~ {fmt(s['finished_utc'])}. 활성 시간 {s['elapsed_active_seconds']:.0f}초, 약 5시간. 기록 도구 복구의 공백은 유리하게 더하지 않았다.
- 연결된 모바일 기기 없음. Windows 네이티브 실제 Core 입력·화면 캡처·물리 접촉 검증이다. 모바일 실기기 인증이 아니다.
- 첫 계정은 장착한 몽둥이 하나와 동료 0명에서 시작했다. 동의는 명시한 QA 준비 항목이다. 이후 실제 보상·장착·합성·건설 비용과 실제 타이머를 사용했다.
- 자연 계정과 그 복사본, 지정 장비를 지급한 기능 픽스처를 분리했다. 고정 난수 비교도 복사 계정에서만 했다. 실제 사용자/운영 서버/유료 진형 권한을 변경하지 않았다.
- 여러 실행·재시작·메뉴·준비 픽스처를 합친 5시간이다. 한 프로세스의 5시간 연속 사용자 플레이 또는 자연 성장 속도 측정이라고 주장하지 않는다.

## 실제 결과

| 항목 | 관찰 |
|---|---|
| 획득 계정 및 복사본의 일반 전투 승리 표본 | {a['natural_victory_records']}개 |
| 일반 전투의 실제 보급 패배 | {a['defeat_records']}개, 로비 복귀 확인 |
| 전투 중앙 시간 | {a['median_encounter_seconds']}초, 모든 빌드·복사 계정 합산 |
| 가장 긴 관찰 전투 | {a['max_encounter_seconds']}초, 수정 전 검은 달팽이 |
| AI 연습 대전 완료 | {len(pvp)}판, 공개 보드 예측과 실제 HP 대조 |
| 자연 계정 성 단계 | 인덱스 {player['castle']}, 시작 성에서 실제 비용으로 증축 |
| 메모리 수집 구간 최고 private bytes | 약 {peak}MiB |

모델 285배치, 그룹 1,000단계 및 기존 전략·보급·회복·저장·성장 회귀 스위트가 통과했다. 최종 빌드에서 지역·스킬 출처·상성·상태이상 61개 네이티브 사례를 다시 통과했다. 중복 검사 스킬 두 종류와 거너 레이저도 3개 픽스처/6개 동작에서 접촉·정확한 피해·아이콘·정산을 확인했다.

5시간 원장에는 {s['passed']}개 PASS, 8개 검사 경로 오류, 4개 종료 시각 중단이 남아 있다. 오류 기록은 삭제하지 않았다. 검사 경로 오류는 로비 입력 등록 시점·건설 완료 정산·잠금/대전 메뉴 단계·고정 난수용 격리 폴더 이름과 관련됐다. 수정 후 설정/연습 대전과 최종 사례를 다시 통과했다. 4개 종료 시각 중단은 앱 크래시로 분류하지 않는다.

최종 후속 검사도 설정, 연습 대전, 레이드 자동 조작이 통과했다. 첫 패배 후속 검사는 기존 보상을 이어 받아 목적을 검사하지 못했다. 따라서 이를 패배 검증으로 세지 않고, 기존 전투를 비운 복사본에서 실제 카드 버리기·돌리기 5회로 번개 0 패배와 실제 버튼으로 로비 복귀를 재확인했다. 복사 원본은 변경되지 않았다. 레이드는 자동 켜기/끄기·실제 구매·일시정지 지출 차단 검증이며 보스 처치 증거가 아니다.

## 수정한 동작

1. 검은 달팽이: 두 행동 숨기 / 한 행동 개방에서 두 행동 숨기 / 두 행동 개방으로 변경. 체력이 가득해도 다음 개방 전에 번개가 끝나는 패배가 반복돼, 열린 틈에 연속 공격할 기회를 확보했다. 닫힌 동안 피해 1과 방어 무시 대응은 유지했다.
2. 긴 연타: 실제 접촉 8회를 넘는 히어로 스킬에서 중간 타격 정지를 제거하고 마지막 타격 정지는 유지했다. 접촉 목록·누적 HIT·총피해·타격별 저장은 바꾸지 않았다.
3. 검사 도구: 실제 건설 완료 확인 및 로비 버튼 등록을 기다리고, 실제 대전 메뉴의 연습 버튼을 사용한다. 기존에 지불한 유효 건설 영수증의 정확한 한 단계 변화만 자산 비교에서 허용한다. 골드·장비·관련 없는 진행 변화는 여전히 실패다. Windows 기록 파일 교체 충돌은 재시도하고 완료 기록은 덮어쓰지 않는다.

동일 획득 계정·동일 초기 Run·동일 난수의 검은 달팽이 비교:

| 빌드 | 공격 | 소요 시간 |
|---|---:|---:|
| 변경 전 | 4회 | 57.1초 |
| 개방 주기 변경 후 | 2회 | 35.8초 |

한 쌍의 통제된 사례이며 전체 사용자 개선율로 일반화하지 않는다. 이 비교에는 뒤에 적용한 연타 정지 변경을 섞지 않았다.

## 재미와 스트레스 소견

- 합성으로 전력을 올리고 약점/개방 시점을 노리는 선택, 진형 공격의 보급 회복과 포격을 섞는 선택이 실제로 작동했다. 증축 후 보스전에서 진형 공격 1회와 포격 4회로 완료한 사례도 있다.
- 초반 다수 전투는 빠르게 진행됐다. 보스는 길어지고, 특히 긴 연타가 반복되면 강해졌는데 더 오래 기다리는 구간이 있었다. 중간 타격 정지를 줄인 이유다.
- 압박은 체력 손실보다 번개 관리에 치우쳐 있다. 승리 시 체력이 대체로 최대였고 일부 보급 패배도 최대 체력에서 발생했다. 따라서 전반적으로 재미와 스트레스가 적절하다고 확정하지 않는다. 후속으로 초반 방어/회복과 몬스터 위협, 일반 전투의 번개 안내를 사람의 플레이로 비교할 필요가 있다.
- 자동 조작 정책은 사람의 다양한 선택을 대표하지 않는다. 반복 AI 연습 대전도 실제 유저 PVP 승률이나 공정한 매칭을 증명하지 않는다. 5시간 내의 성장량을 30분/일 장기 성장으로 환산하지 않는다.
- 메모리는 프로세스별 수집이다. 재시작과 일부 복구 공백이 있으므로 최고값만으로 누수 없음을 결론 내리지 않는다.

## 근거

- `output/regional-fivehour-20261215/final-summary.json`, `state.json`, `results.json`, `assessment.json`, `memory.jsonl`
- `output/regional-fivehour-20261215/shell-comparison.json` 및 `output/rail-story/cannon-comparison-shell-before-850`, `cannon-comparison-shell-after-850`
- 최종 네이티브 61사례: `output/regional-native-1797285728593042300`
- 중복 스킬: `079-cadence-native-0-1.log`, `080-cadence-native-0-3.log`, `081-cadence-native-1-3.log`
- 실제 패배 확인: `followup-loss-confirmed.log`; 설정/연습/레이드: `followup-settings.log`, `followup-practice.log`, `followup-raid-auto.log`
- 최종 검사 EXE: `proj.win32/Debug.win32/{s['exe']}`, SHA-256 `{s['exe_sha256']}`. 실행한 QA 게임은 모두 종료했다.
'''
(ROOT/'docs/qa-regional-fivehour-final-20261215.md').write_text(doc,encoding='utf-8')
p=ROOT/'docs/qa-bug-report.md'
with p.open('a',encoding='utf-8') as stream:stream.write('\n\n### REGIONAL-FIVEHOUR-20261215 — 실제 실행 템포·보급 검증\n\n- 약 5시간 Windows 네이티브 검사 및 최종 후속 확인 완료. 모바일 미연결. 자연 획득과 준비 픽스처를 분리했다.\n- 검은 달팽이의 두 행동 개방을 확보하고, 긴 연타의 중간 타격 정지를 줄였다. 통제 비교에서 공격 4→2회, 57.1→35.8초. 접촉·피해·저장 회귀 통과.\n- 초반 체력 위협은 약하고 보급 압박이 강한 경향은 후속 인간 플레이 검토 사항. 원장 오류/시간 종료 중단은 실제 앱 오류와 분리했다.\n- 상세: [qa-regional-fivehour-final-20261215.md](qa-regional-fivehour-final-20261215.md).\n')
print(json.dumps(meta,ensure_ascii=False,indent=2))
