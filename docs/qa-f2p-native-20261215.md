# 실제 게임 무과금 진행 검증 — 2026-12-15

**현재 상태: paused_after_native_phase_for_build**

승리를 가정한 기존 228일 경제 계산과 분리한 실제 Windows Debug 게임 실행이다. 그 계산은 실제 완주 결과로 사용하지 않는다.

- 실제 일반 전투 승리 3737개 / 패배 7개. 실제 일일 도전 승리 140개.
- 현재 성 10, 골드 444,465, 다이아 4,000, 에너지 197.
- 실제 조각: 주장 107, 거너 232, 헌터 229. 진형 28칸. 활동일 57일.
- 가속 실행 중 실제 게임 시간 1854.03분. 실행 도구를 포함한 실제 벽시계 2972.06분.
- 게임 시계의 달력 경과 55.511일. 진행 일괄 번호 56 / 접속 2.

## 무료 보상 수령

아래 횟수는 버튼을 눌렀다는 로그가 아니라 저장된 일일 게이트·수령 비트의 전후 차이로 센다. 같은 출석 버튼을 다시 눌러도 두 번 집계하지 않는다.

| 종류 | 실제 수령 영수증 |
|---|---:|
| 출석 | 57 |
| 일일 무료 상자 | 57 |
| 무료 일일 공급 | 57 |
| 무료 패스 단계 | 96 |

튜토리얼에서 받은 무료 상자와 전투 상자·지역 조각·생산·성장 여정 보상은 같은 실제 계정에 보존한다. 열린 일일 도전은 실제로 싸워 이긴 경우에만 수령한다. 현금 구매·광고 보상 대역·장비/재화 지급 픽스처는 사용하지 않는다.

## 막힘과 시간

패배·수령 실패·검사 도구 오류를 구분해 보존한다. 아직 관찰하지 않은 후반 적, 영웅 획득일, 최종 완주 기간은 예측값으로 채우지 않는다. 보고서는 각 실제 단계가 끝날 때 갱신한다.

| 최근 단계 | 결과 | 게임 시간 | 실제 승/패 | 골드 변화 |
|---|---|---:|---:|---:|
| 56일-1회 claims | complete | 2.7초 | 0/0 | 402,374 → 402,374 |
| 56일-1회 merge | complete | 13.4초 | 0/0 | 402,374 → 402,374 |
| 56일-1회 loadout | complete | 151.8초 | 0/0 | 402,374 → 402,374 |
| 56일-1회 growth | complete | 36.3초 | 0/0 | 402,374 → 401,645 |
| 56일-2회 claims | complete | 21.6초 | 0/0 | 401,645 → 401,945 |
| 56일-2회 extras | complete | 110.3초 | 0/0 | 401,945 → 437,089 |
| 56일-2회 claims | complete | 2.7초 | 0/0 | 437,089 → 437,089 |
| 56일-2회 merge | complete | 16.6초 | 0/0 | 437,089 → 436,889 |
| 56일-2회 loadout | complete | 151.8초 | 0/0 | 436,889 → 436,889 |
| 56일-2회 growth | complete | 34.2초 | 0/0 | 436,889 → 436,165 |
| 56일-2회 combat | complete | 27.7초 | 1/0 | 436,165 → 437,090 |
| 56일-2회 combat | complete | 34.3초 | 1/0 | 437,090 → 438,015 |
| 56일-2회 combat | complete | 39.0초 | 1/0 | 438,015 → 438,940 |
| 56일-2회 combat | complete | 49.7초 | 1/0 | 438,940 → 439,865 |
| 56일-2회 combat | complete | 232.9초 | 1/0 | 439,865 → 441,690 |
| 56일-2회 combat | complete | 95.2초 | 1/0 | 441,690 → 442,615 |
| 56일-2회 combat | complete | 48.7초 | 1/0 | 442,615 → 443,540 |
| 56일-2회 combat | complete | 44.9초 | 1/0 | 443,540 → 444,465 |

시간 기록 유실 단계는 소요 시간 합산에서 제외했다. 누적 플레이 시간은 하한값이다. 실제 저장 및 완료 로그는 보존했다.


남겨 둔 검사 실패 기록:

- output\rail-story\f2p-native-full-20261215\00031-day001-claims: QA helper discarded the already paid run; exact flag-kind-9 restoration recorded separately, not a battle defeat.
- output\rail-story\f2p-native-full-20261215\00368-day006-claims: FAIL affordable grid preview not reachable
- output\rail-story\f2p-native-full-20261215\00411-day007-extras:
- output\rail-story\f2p-native-full-20261215\00882-day011-combat:
- output\rail-story\f2p-native-full-20261215\01224-day014-combat:
- output\rail-story\f2p-native-full-20261215\02192-day023-combat:
- output\rail-story\f2p-native-full-20261215\03963-day037-extras:
- output\rail-story\f2p-native-full-20261215\03992-day037-extras:
- output\rail-story\f2p-native-full-20261215\03998-day037-growth: FAIL affordable facility unreachable through actual scrolling
- output\rail-story\f2p-native-full-20261215\04116-day038-combat: FAIL tactical cannon Core input or energy debit
- output\rail-story\f2p-native-full-20261215\04342-day040-combat:
- output\rail-story\f2p-native-full-20261215\04545-day042-combat:
- output\rail-story\f2p-native-full-20261215\04669-day043-combat:
- output\rail-story\f2p-native-full-20261215\05277-day049-combat:
- output\rail-story\f2p-native-full-20261215\05283-day049-claims:
- output\rail-story\f2p-native-full-20261215\05286-day049-claims:
- output\rail-story\f2p-native-full-20261215\05295-day049-combat:
- output\rail-story\f2p-native-full-20261215\05315-day049-claims:
- output\rail-story\f2p-native-full-20261215\05317-day049-extras:
- output\rail-story\f2p-native-full-20261215\05319-day049-extras:
- output\rail-story\f2p-native-full-20261215\05538-day052-claims:
- output\rail-story\f2p-native-full-20261215\05612-day054-loadout:
- output\rail-story\f2p-native-full-20261215\05617-day054-loadout:
- output\rail-story\f2p-native-full-20261215\05665-day055-growth: FAIL affordable construction confirmation absent
- output\rail-story\f2p-native-full-20261215\05716-day056-merge:
- output\rail-story\f2p-native-full-20261215\05721-day056-loadout: FAIL owned hero equipment selector absent

## 재현 조건과 범위

- 신규 계정은 실제 NewGame의 장착 몽둥이 1개·동료 0명에서 출발하며 튜토리얼 보상을 직접 받는다. 동의는 별도로 명시한 격리 QA 준비다.
- 정상 물리 업데이트를 1/60초 단위로 실행한다. 전투·방어·NativeSkillReplay·접촉·적 HP·드롭·지출·보상 영수증은 실제 게임 코드다. 공사 영수증의 길이와 적 능력치·체력을 변경하지 않는다.
- 가속용 실행 파일은 별도 빌드다. 수령·합성·장착·강화·공사·전투는 Core 포인터 입력으로 진행한다. 다음 접속까지의 시간만 QA 게임 시계에서 건너뛰고 생산/자연 회복은 게임이 정산한다.
- 기준은 하루 30분·2회 접속이다. 한 실제 전투가 접속 예산 경계를 넘으면 그 전투 완료 시점까지의 초과분도 실제 시간으로 남긴다. 중단 출정은 저장해서 다음 접속에 잇는다.
- 테스트를 위해 프로세스를 다시 여는 준비 시간은 게임 예산에서 제외하고 벽시계 시간에 남긴다. 자동 조작의 빠른 읽기·입력은 사람의 평균 플레이 시간과 같다고 주장하지 않는다.
- 로컬 격리 계정이며 운영 서버·기기 시계·실제 사용자 계정은 바꾸지 않는다. Windows에서 실제 광고를 볼 수 없으므로 광고 보상을 성공 대역으로 지급하지 않는다.

원장: `output\rail-story\f2p-native-full-20261215\state.json`. 각 단계 폴더의 `phases.log`, `before.json`, `after.json`, 게임 시계 진행 파일에서 확인할 수 있다.
