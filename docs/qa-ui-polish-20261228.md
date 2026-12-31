# 첨부 시안 기준 로비·전투 UI 미세조정

요청: 현재 UI를 첨부한 시안처럼 미세조정한다. 배경은 수정하지 않는다. 기본 실기 검토 크기는 640×1408(1:2.2), 최소 화면은 640×1069(약 1:1.67)이며 최대 전투판은 9열×4행, 정사각형 셀 64px을 유지한다.

## 적용

- 로비 전투 시작은 400×72의 노란색 공통 버튼으로 표시한다. 이름·기존 검 아이콘·실제 에너지 비용을 버튼 내부에 함께 배치한다.
- 자원 수령과 원정은 각각 280×64, 가운데 16px 간격으로 같은 줄에 둔다. 기존 수령/원정 핸들러와 잠금·수령 가능 상태는 유지한다.
- 공통 DrawUiActionButton에 opt-in inlineTitle을 추가했다. 기존 호출은 위쪽 제목을 유지한다. 긴 금액은 같은 버튼 안에서 제목과 아이콘/금액을 두 줄로 배치하며 금액을 줄여 쓰지 않는다.
- 하단 로비 메뉴는 다섯 이름을 모두 표시한다. 기존 원본 아이콘, 실제 선택 상태의 보라색/금색, 선택 항목 5:4 가중 너비와 공통 하단 안전 경계를 유지한다.
- 좌우 이벤트/패키지 레일의 실제 그리기·터치 사각형을 휴대폰 화면 안쪽으로 맞춰 잘리던 오른쪽 캡션을 정리했다. 상품 ID·목적지·수령 조건은 그대로다.
- 전투의 대포/공격/돌리기에 이름을 함께 표시한다. 대포는 파란색, 공격과 돌리기는 노란색이다. 세 버튼 높이는 72px이다.
- 룰렛 폭은 348→384px로 약 10.3% 확대했다. 원본 종횡비를 유지하고 기존 위·아래 간격을 사용한다. 640px 기준 그리드·전장·레일 기준 위치는 유지한다. 최대 판은 계속 576×256px이다.

런타임 소스: UiActionButton.h, UiButtonSizing.h, UiButtonControls.inc, PortraitGameLayout.h, MergeCastleLobbyRebuild.inc, Func_MergeRoulette.cpp, CastleVaultCollect.inc, LobbyLiveOps.inc. 기존 Func_MergeRoulette.cpp의 격리된 최종 보상 UI 위치 검사도 새 실제 치수로 갱신했다. UI 검증용 UiPolishReview.inc와 PhoneViewportCapture.inc의 GAMEDEBUG opt-in hook은 일반 플레이에서 실행되지 않는다.

## 검증과 증거

실제 실행 파일은 proj.win32/Debug.win32/cs-ui-polish-20261228.exe. 전후 화면은 output/ui-polish-20261228/index.html. 변경 전은 cs.f2p-shop-navigation-v46-20261228.exe로 고정했다. 네이티브 캡처는 final/native-1408, final/native-1069, 최종 최대 판은 final-max/battle-1408에 있다. 로비는 실제 일반 렌더링에서 진입 애니메이션 완료 후의 프레임을 사용했다. 전후 시각 fixture의 새 계정 난수에 따른 장비 수치를 밸런스 변경으로 해석하지 않는다.

UiPolishNativeReview는 별도 새 로컬 테스트 계정에서 실제 Core::onTouchBegan/onTouchEnded를 호출한다. 두 해상도 모두 상점·장비·동료·성 메뉴 진입, 도크 숨김, 뒤로 가기, 도크 복원, 메뉴 열람 중 자산 보존, 정확한 로비 버튼 paint/touch 사각형과 비중첩, 정상 전투 준비 입장을 확인한다. 전투 시작 에너지는 실제 35→30, 표시 비용 5와 일치한다. 실제 유료 영수증 대기나 생산 시계를 앞당기지 않았다. 자연 F2P 캠페인은 초기화하거나 변경하지 않았다.

초기 검사에서 CS_MERGE_REVIEW가 MergeRouletteBegin의 기존 테스트 에너지 20 고정을 활성화하여 에너지 차감 검사가 실패했다. 해당 실패 로그를 core-*/interaction-first-attempt.log, interaction-second-attempt.log로 보존했다. 실제 입장 검사에서는 이 플래그를 제거했으며 정상 차감을 확인했다. 스크린샷 저장 중 프로세스를 끝내던 검증 도구의 대기도 PNG 전체 디코딩 완료를 기다리도록 고쳤다. 640×1408은 이미 통과한 결과를 유지하고, 불완전 PNG가 발생했던 640×1069만 다시 검증했다.

check_button_contract.py 및 기존 portrait_layout_tests 통과. 후자는 정사각형 셀, 다양한 판 너비, 하단 스택의 안전 영역 이동, 종횡비, 레일 간격과 조립 연출을 확인한다. 보호 목록은 protected-before.json이며 배경/런타임 그림/모델 등 1,493개 입력 파일의 SHA-256이 동일하다. 최종 검증 결과는 verification.json, 실행 파일 설치 기록은 install.json에 둔다.
