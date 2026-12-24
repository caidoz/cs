# 실제 게임 무과금 진행 검증 — 2026-12-15

**현재 상태: running**

승리를 가정한 기존 228일 경제 계산과 분리한 실제 Windows Debug 게임 실행이다. 그 계산은 실제 완주 결과로 사용하지 않는다.

- 실제 일반 전투 승리 1개 / 패배 0개. 실제 일일 도전 승리 0개.
- 현재 성 1, 골드 360, 다이아 0, 에너지 31.
- 실제 조각: 주장 100, 거너 0, 헌터 0. 진형 16칸. 활동일 1일.
- 가속 실행 중 실제 게임 시간 18.58분. 실행 도구를 포함한 실제 벽시계 23.88분.
- 게임 시계의 달력 경과 0.013일. 진행 일괄 번호 1 / 접속 1.

## 무료 보상 수령

아래 횟수는 버튼을 눌렀다는 로그가 아니라 저장된 일일 게이트·수령 비트의 전후 차이로 센다. 같은 출석 버튼을 다시 눌러도 두 번 집계하지 않는다.

| 종류 | 실제 수령 영수증 |
|---|---:|
| 출석 | 0 |
| 일일 무료 상자 | 0 |
| 무료 일일 공급 | 0 |
| 무료 패스 단계 | 0 |

튜토리얼에서 받은 무료 상자와 전투 상자·지역 조각·생산·성장 여정 보상은 같은 실제 계정에 보존한다. 열린 일일 도전은 실제로 싸워 이긴 경우에만 수령한다. 현금 구매·광고 보상 대역·장비/재화 지급 픽스처는 사용하지 않는다.

## 막힘과 시간

패배·수령 실패·검사 도구 오류를 구분해 보존한다. 아직 관찰하지 않은 후반 적, 영웅 획득일, 최종 완주 기간은 예측값으로 채우지 않는다. 보고서는 각 실제 단계가 끝날 때 갱신한다.

| 최근 단계 | 결과 | 게임 시간 | 실제 승/패 | 골드 변화 |
|---|---|---:|---:|---:|
| 1일-1회 opening | harness_timeout | 898.0초 | 0/0 | 0 → 0 |
| 1일-1회 opening | harness_discarded_pending_run | 145.0초 | 1/0 | 0 → 360 |
| 1일-1회 opening | harness_or_game_failure | 9.0초 | 0/0 | 360 → 360 |
| 1일-1회 opening | harness_or_game_failure | 9.0초 | 0/0 | 360 → 360 |
| 1일-1회 opening | harness_or_game_failure | 9.0초 | 0/0 | 360 → 360 |
| 1일-1회 opening | harness_or_game_failure | 9.0초 | 0/0 | 360 → 360 |
| 1일-1회 opening | harness_or_game_failure | 9.0초 | 0/0 | 360 → 360 |
| 1일-1회 opening | harness_or_game_failure | 9.0초 | 0/0 | 360 → 360 |
| 1일-1회 opening | harness_or_game_failure | 9.0초 | 0/0 | 360 → 360 |
| 1일-1회 opening | harness_or_game_failure | 9.0초 | 0/0 | 360 → 360 |

남겨 둔 검사 실패 기록:

- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00000-day001-opening: 
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00001-day001-opening: FAIL story target absent; Maintenance input discarded an unfinished paid sortie; not a battle defeat.
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00002-day001-opening: FAIL story target absent
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00003-day001-opening: FAIL story target absent
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00004-day001-opening: FAIL story target absent
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00005-day001-opening: FAIL story target absent
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00006-day001-opening: FAIL story target absent
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00007-day001-opening: FAIL story target absent
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00008-day001-opening: FAIL story target absent
- output\rail-story\f2p-native-reset-one-hour-20261224-103928\00009-day001-opening: FAIL story target absent

## 재현 조건과 범위

- 신규 계정은 실제 NewGame의 장착 몽둥이 1개·동료 0명에서 출발하며 튜토리얼 보상을 직접 받는다. 동의는 별도로 명시한 격리 QA 준비다.
- 정상 물리 업데이트를 1/60초 단위로 실행한다. 전투·방어·NativeSkillReplay·접촉·적 HP·드롭·지출·보상 영수증은 실제 게임 코드다. 공사 영수증의 길이와 적 능력치·체력을 변경하지 않는다.
- 가속용 실행 파일은 별도 빌드다. 수령·합성·장착·강화·공사·전투는 Core 포인터 입력으로 진행한다. 다음 접속까지의 시간만 QA 게임 시계에서 건너뛰고 생산/자연 회복은 게임이 정산한다.
- 기준은 하루 30분·2회 접속이다. 한 실제 전투가 접속 예산 경계를 넘으면 그 전투 완료 시점까지의 초과분도 실제 시간으로 남긴다. 중단 출정은 저장해서 다음 접속에 잇는다.
- 테스트를 위해 프로세스를 다시 여는 준비 시간은 게임 예산에서 제외하고 벽시계 시간에 남긴다. 자동 조작의 빠른 읽기·입력은 사람의 평균 플레이 시간과 같다고 주장하지 않는다.
- 로컬 격리 계정이며 운영 서버·기기 시계·실제 사용자 계정은 바꾸지 않는다. Windows에서 실제 광고를 볼 수 없으므로 광고 보상을 성공 대역으로 지급하지 않는다.

원장: `output\rail-story\f2p-native-reset-one-hour-20261224-103928\state.json`. 각 단계 폴더의 `phases.log`, `before.json`, `after.json`, 게임 시계 진행 파일에서 확인할 수 있다.
