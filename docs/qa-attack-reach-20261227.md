# 공격 도달 거리 검증 — 2026-12-27

요구사항은 기본 공격만 가까이 당기는 것이 아니라, 모든 공격의 실제 오브젝트가 원본 이동·모션 함수로 적 CMF 몸체에 닿는지 계산한 뒤 발동 위치를 확정하는 것이다. 고유 발동 거리, 발동 중 이동, 발사체 비행을 구분한다.

## 확인된 기본 공격 결함

Robin의 첫 검격은 native WAIT 이벤트에서 회복 모션으로 넘어간다. 재생하지 않는 후속 콤보를 사거리 계산에 포함하여, 실제 첫 검격(전방 100 native px)보다 긴 112px 판정을 참조했다. `requestHeroAction`에서 기존 `PlayerMove_SkillMotionEvent`로 실제 분기만 구성하도록 수정했다. 임의 거리 상수나 공격 판정 확대를 추가하지 않았다.

동일 fixture의 수정 전/후:

| 항목 | 수정 전 | 수정 후 |
|---|---:|---:|
| cast X | 428.91 | 442.75 |
| CMF 수평 겹침 | -12 | 1 |
| 실제 접촉 | 0 | 1 |
| 실제 HP 감소 | 0 | 99 |

증거는 `output/skill-complete-20261224/contact-reach-before` 및 `contact-reach-final-proof`이다. 세 영웅 기본 공격은 실제 접촉·총 피해 99 보존·모델 1회 반영을 확인했다. Maxx의 native 왕복 접촉 수를 임의의 고정 6회로 강제하는 오래된 Python assertion도 제거했다.

## 발사체별 원본 계산

기존 `NativeMotionAudit.inc`에 선택 실행하는 거리 검사를 추가했다. 실제 AddObject, Bullet3wayMove, BulletLaserMove, BulletBombMove, BulletGuidedMove, BulletSateliteMove, BulletBoomerangMove, FollowMove 및 기존 nativeSkillCollision/SweepContact를 사용한다. 별도 이동 모사 함수나 가짜 명중 처리는 없다. 기존 nativeSkillAnchors의 실전 비행 공간을 그대로 사용한다.

`output/contact-reach-20261227/projectile-reach-native/results.json` 및 TSV:

- 영웅 발사 유형 16개와 동료 발사 스킬 135개.
- 각각 적 3종 CMF, 좌우, 적 배율 0.65/1.3, native 거리 32~512(16 간격): 총 56,172개 실제 native 비행.
- Robin 검기, Diana 일반탄/3way/반사/포탄/유도/위성, Maxx 기본/공중/내려찍기/short/air/camping/homing/circle/mega 및 모든 동료 추적탄을 포함한다.
- 생성 위치·궤적·수명·가속·왕복·실제 공격 영역과 최초 접촉을 기록한다. 포탄은 도착점만 보지 않고 실전 이동 구간 충돌을 사용한다.
- 미사일과 위성은 시험한 전 구간에서 접촉했다. 동료 추적탄 135개도 시험 구간에서 모두 도달했다. short/circle 같은 유한 궤적과 최소 발사 거리가 있는 유형은 같은 값으로 묶지 않는다.
- 공중 공격 및 검기처럼 본체의 모션·점프와 결합하는 것은 발사체 단독 비행 결과만으로 최종 사거리를 정하지 않고 전체 native 재생으로 검증한다. 이 검사의 passed는 검사 실행·원본 데이터 일치이며 모든 거리에서 반드시 명중한다는 의미가 아니다.

## 실전 발동 위치 결정

기존 `planNativeSkillContacts`의 원본 재생 예측을 재사용한다. 각 공격을 현재 자리에서 먼저 계산하여 앞 적에게 실제 접촉하면 접근을 생략한다. 범위 공격은 살아 있는 모든 수신자에 대한 실제 접촉을 확인해야 한다.

도달하지 않으면 기록된 무기/발사체 궤적과 적 몸체의 같은 높이에서 필요한 전진량을 계산하고, 그 위치에서 원본 함수를 다시 실행해 접촉을 검증한다. 접근은 적 앞 몸체 경계까지로 제한하며, 발동 중 authored 이동은 유지한다. 추적 궤적을 단순 평행 이동한 결과를 명중으로 간주하지 않는다. 계산 위치가 성립하지 않을 때만 기존 GetAttackRange 위치도 검증하며, 접촉 없는 공격에 지연 피해를 주입하지 않는다.

최대 세 번의 기존 native 예측을 재사용하며 새 이동 컨트롤러를 만들지 않았다. NATIVE_RANGE/NATIVE_REACH와 실제 플레이 OBS 로그에 선언 거리, home/cast, 검증 횟수, 실제 접촉을 남긴다.

최종 기본 공격 검증(`verified-reach-all-basics/results.json`):

| 공격 | home X | 검증된 cast X | 접촉 | 실제 피해 |
|---|---:|---:|---:|---:|
| Robin 검격 | 409 | 443.59 | 1 | 99 |
| Diana 일반 사격 | 409 | 409 | 1 | 99 |
| Maxx 일반 부메랑 | 409 | 409 | 6 | 99 |

검사만 실제 전방 도달 부족분을 접근한다. 사격과 부메랑은 원본 비행이 현재 위치에서 실제로 닿으므로 이동하지 않는다. 거리를 짧게 잡아 추가 접근시키지 않았다.

## 검증 및 계정

기본 오류 수정 빌드의 341 구성 / 452 액션은 통과했다(`full-skills/results.json`). 최종 도달 위치 계산 빌드의 기본·전체 스킬·다중 적 검사는 별도 결과 디렉터리로 기록한다. 중간 실패 결과는 보존한다.

같은 F2P 계정은 유지한다. 실제 phase 128에서 기본 검격 접촉 1회/겹침 1px와 자연 승리를 확인했다. 이후 일반 전투도 계속 진행했다. 추가 초기화, 자금 지급, 강제 승리, 광고, 시간 단축은 없다.

최종 빌드 중 기존 이미지 예산이 62,703바이트 초과하여 중단됐다. 예산을 올리거나 검사를 우회하지 않고 기존 `tools/assets/optimize_images.py --apply`를 실행했다. 원본 이미지를 변경하지 않는 검증된 RGBA 동일 인코딩으로 1,502개를 확인했으며 증거는 `lossless-budget.log` 및 `reports/runtime-assets/lossless-encoding.json`이다.

## 정수 피해 예산 및 세 영웅 하방 공격

단일 원본은 `content/hero-skill-strength.tsv`이며 27개 공격 스킬의 정수 총배율과 목표 타격 수를 함께 둔다. [전체 피해표](skill-damage-budget-20261227.md). 위성은 12배/12타, 유도는 8배/8타, short는 4배/1타다. 이미 발생하는 실제 접촉 프레임만 선택하고 적별 마스크를 유지한다. 접촉 기회가 부족하면 회당 피해를 올려 총 예산을 보존한다. 별도 가짜 타격이나 중복 피해를 만들지 않는다. 영웅 스킬에 중복 적용되던 동료 공통 65% 보정은 제거하고 실제 수신자 분배는 유지했다.

빠른 발사체도 기존 이동 구간 충돌을 사용하도록 확장했다. 원본 발사·유도·왕복 함수는 그대로 사용하며 동료 발사체도 이전 위치를 같은 충돌 검사에 전달한다.

Robin/Diana/Maxx 하방 공격은 앞 적의 CMF 경계까지 달려감 → 원본 jump[]로 상승 → 고점에서 하방 모션으로 낙하 → 실제 접촉 1타/3배 → 착지 → 원본 _JUMP2 반동 → 기본 보폭으로 복귀한다. 낙하 중 긴 공격 영역이 먼저 적에게 닿을 수 있다. 바닥 접촉과 공격 접촉을 인위적으로 같은 시각으로 만들지 않는다. 상속된 보행 dx를 제거하여 낙하가 수평으로 밀리지 않는다. 반동 중에도 실제 원본 모션을 표시한다.

`final-budget-skills/results.json`: release 빌드의 341 구성/452 액션, 오류 0. 정수 피해 예산과 실제 접촉 수를 독립 계산해 대조했다. 이후 ready 빌드는 반동 캡처 시점 수정과 미사용 생성 헬퍼 제거만 포함한다. `ready-down-review/results.json`과 `down-verification.json`: 세 영웅 모두 접근·상승·낙하·착지·반동·복귀 통과, 각 1타/297 피해. 상승 20프레임/고점 -81, 반동 -67, 각 기본 보폭 복귀 27/23/19프레임. `final-budget-basics.log`: 기본 검격/총탄/부메랑은 각각 총 99 피해, 접촉 수 1/1/6으로 통과했다.

원본 실기 화면 18장은 `output/contact-reach-20261227/review/index.html`에서 비교한다. 중간 실패 결과는 보존한다. 최종 실행 파일과 소스 해시는 `hit-budget-build/build.json`에 기록한다.

ready 빌드의 `final-budget-area/results.json`: 실제 다중 적 210 구성 통과. 전체 스킬 release 검사에서 767회 예측/액션 중 제자리 587, 실제 도달 위치 153, 명목 거리 fallback 0, 접촉 미해결 0이다(나머지는 별도 하방 접근 경로). 실기 640x1408에서 기본 공격 3종, 하방 공격 3종, 범위 타격을 확인했다.

동일 계정은 `budget-down-handoff.json`의 정상 창 닫기와 runner 종료를 거쳐 ready 빌드로 인계했다. `supervisor.json`은 `hit-budget-build/build.json`을 가리키며 실제 phase 225의 창 제목은 `Castle Survivor - F2P day 1 / combat`, 프로세스는 `cs.f2p-budget-down-ready-20261227.exe`다. 저장된 출전을 이어서 실행했고 추가 리셋이나 지급은 하지 않았다.
