# 성장 여정 합성 도전 화면 개선 — 2026-12-16

기존 장비만/동료만 던전은 작은 캐릭터 두 명, 16px 수준의 아이콘과 `+8` 수치만 표시하는 별도 JC1 도전이었다. 일반 전투의 피해 기록과 구분되는 독립 모드이며 이번 변경은 해당 모드의 표시와 입력 대상 정리에 한정한다.

진행 화면을 전체 화면으로 구성하고 기존 지역 배경·성·레일·검사/몬스터·장비/동료 아트를 사용한다. 아군 내구도와 적 체력을 각각 수치/게이지로 구분하고, 단계·3웨이브 진행·남은 행동 횟수를 헤더에 표시한다. 하단 진형에는 큰 아이콘과 합성 단계/배수를, 다음 카드에는 큰 아트와 실제 이름을 표시한다. 선택 카드는 녹색 테두리, 합성 가능한 같은 카드는 민트 테두리, 빈 칸은 `+`로 구분한다. 공격 버튼은 실제 총 공격력을 함께 표시한다. 동료의 전장 모습은 배치된 카드만 반영한다.

도전 이름은 장비 합성 도전/동료 합성 도전으로 정리했다. 질주하는 성, 도전 입장 조건, JC1 내용·저장 형식·진형/행동 횟수·피해 산식·하루 보상과 영수증·MR3/BR7은 변경하지 않았다. 일시정지·결과·성장 여정 허브는 기존 Dialog와 공통 버튼을 사용한다.

네이티브 입력 검사는 팝업 열림 애니메이션이 끝난 뒤 실제 Core 터치를 보낸다. 즉시 다음 프레임에 누르면 입력 차단 중인 애니메이션을 건드리던 QA 타이밍을 보완했다.

## 검증 방식

- `verify_growth_journey.py --exe cs.exe --mode 0/1`: 실제 Core 카드 선택·배치·공격·일시정지, 생산용 suspend, cold JC1 복원, 실제 보상·하루 영수증 및 재지급 차단.
- `--layout-only`: 격리 계정의 준비된 5단계/2웨이브/혼합 합성 단계 화면. 표시용 run만 준비하며 인벤토리·재화·승리를 지급하지 않는다. 자연 성장 결과로 주장하지 않는다.
- 공통 버튼/보상 계약 검사.

1차 640×850 준비 화면: `output/growth-journey/native-1797427436498940600/layout-0-850/challenge-layout.png`. 최종 레일/합성 강조 보완 전이며, 최종 빌드·두 화면 비율의 결과는 아래에 추가한다.

무과금 진행 계정은 34일차 03628 loadout 완료 후 저장된 상태에서 빌드를 교체한다. 기존 계정을 초기화하거나 준비 화면용 재화를 지급하지 않는다.

## 결과

- 장비 도전 640×850/640×1408: `output/growth-journey/native-1797427586570025700/summary.json`, 두 화면에서 실제 Core 플레이·suspend·cold 재개·보상·영수증·자산 일치 통과.
- 동료 도전 640×850/640×1408: `output/growth-journey/native-1797427656455248200/summary.json`, 같은 항목 통과.
- 긴 화면의 카드 높이·장비 이름·기본 공격력 배치를 보완한 뒤 최종 640×1408 동료 도전 재검사: `output/growth-journey/native-1797427993475870600/summary.json`, checkpoint/resume/final 모두 통과.
- 최종 5단계/2웨이브 준비 화면: `output/growth-journey/native-1797427954577648400/layout-0-1408/challenge-layout.png`.
- 640×850 준비 화면: `output/growth-journey/native-1797427729829607000/layout-0-850/challenge-layout.png` (긴 화면 배치 보완 전이며 850 높이의 배치는 동일).
- 일반 Debug 빌드: `output/journey-presentation-build-final-20261216.log`, 종료 코드 0. 공통 버튼·보상 계약 검사 통과.
- 현재 Classes 전체 소스와 manifest 일치, 일반 Debug/F2P include revision 일치 확인. `output/journey-presentation-build-proof-20261216.json`.

최종 무과금 전용 실행 파일은 `cs.f2p-journey-ui-20261216.exe`, SHA-256 `78617b5b30ba0c6d5537466e1ff8ebc1db263e0d50bfcd684ec5ba5d8b140475`이다. 최신 화면을 같은 장기 진행 계정에 적용한다.

## 아이콘 추가 확대

사용자 후속 지적에 따라 640×850 보드 그림을 56→72px, 다음 카드 그림을 64→80px로 키웠다. 화면 높이에 따라 보드는 최대 108px, 다음 카드는 최대 128px를 사용한다. 카드 면적도 함께 확장하고 합성 정보는 그림 옆/아래로 배치한다. 중간 높이에서는 이름보다 그림 공간을 우선하고, 이름/공격력 추가 행은 충분한 높이에서만 표시한다. 글꼴 역할, 배우 배율, 진형 12칸, 선택/배치/공격 규칙과 저장은 그대로 유지한다.

무과금 계정은 34일차 03633 loadout 완료·저장 후 빌드 교체를 위해 멈췄다. 확대 화면은 별도 격리된 준비 화면으로 확인한다.

- 확대 장비 카드 640×850: `output/growth-journey/native-1797428428448265500/layout-0-850/challenge-layout.png`.
- 640×1170 중간 비율: `output/growth-journey/native-1797428442284267500/layout-0-1170/challenge-layout.png`.
- 640×1408: `output/growth-journey/native-1797428458178572700/layout-0-1408/challenge-layout.png`.
- 확대 동료 카드 640×850: `output/growth-journey/native-1797428468942137900/layout-1-850/challenge-layout.png`.
- 일반 Debug 빌드 `output/journey-large-icons-build-final-20261216.log` 종료 코드 0. 현재 전체 Classes 소스/manifest 및 일반 Debug/F2P include revision 일치를 확인했다.
- 최신 전용 실행 파일 `cs.f2p-journey-icons-20261216.exe`, SHA-256 `b8abf95c60fc8d95782e5b3b4b7a5d0267a349a4bfa5de09738916fe0c3d987d`. `output/journey-large-icons-build-proof-20261216.json`.
