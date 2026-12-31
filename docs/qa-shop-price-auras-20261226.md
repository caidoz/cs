# 상점 가격 버튼과 고급 상품 오라

사용자 요청은 전투 덱의 다이아 가격을 19,900원과 같은 글자 크기로 맞추고, 가격 버튼 폭을 약 2/3로 줄이는 것이다. 브론즈 구매 버튼도 다른 상자와 같은 폭으로 맞추되 영상 버튼은 키운다. 기존 작은 반짝임이 거의 보이지 않으므로 로열·레전드 상자와 최고 36칸 덱 뒤에는 확실한 배경 효과, 아케인 뒤에는 약한 효과를 추가한다.

덱 구매 버튼 4종은 모두 중앙 176×48px, 가격 및 구매 완료 글씨는 22px이다. 기존 272px 폭의 64.7%로 약 2/3이며, 아이콘+15,000과 19,900원 모두 들어간다. 브론즈는 다른 상자와 같은 176px 구매 폭과 64×48px 영상 버튼, 8px 간격을 갖는다. 기존 영상 버튼 52px보다 커지며 두 터치 영역은 겹치지 않는다. 일반 무료 브론즈 상태는 기존 176px 무료 버튼을 유지한다.

공유 Button에 기본값 0인 선택적 fontPixels를 추가해 덱 4종에서만 22px로 지정한다. 공유 렌더러의 폭 계산과 실제 글자 그리기가 같은 override를 사용한다. 지정하지 않은 모든 기존 버튼은 기존 글꼴 크기를 그대로 쓴다. 상품 가격·화폐·명령 ID·구입 가능 조건은 유지한다.

오라는 원본 그림 이전에 additive DrawNode로 그리며, 아케인은 약한 보라빛과 느린 호흡, 로열은 금빛 후광과 8개 회전 광선, 레전드와 36칸 덱은 더 밝은 금색/보라색 변화와 12개 광선이다. 기존 앞쪽 금빛 반짝임도 유지한다. 그림 안쪽 불투명 영역은 오라 위에 그려져 실제 덱 칸과 상자를 가리지 않는다. 삼각형/볼록 다각형을 그림 주변·상점 viewport 경계에 실제로 자르므로 제목·가격·이웃 상품으로 번지지 않는다. 풀링한 DrawNode와 게임 시계에서 분리된 monotonic presentation time을 사용한다. 음악·음향은 추가하지 않는다.

허용 런타임 파일은 정확히 아래 7개다.

- Classes/Func_Graphics.cpp
- Classes/Func_Graphics.h
- Classes/UiActionButton.h
- Classes/UiButtonControls.inc
- Classes/Func_Menu.cpp
- Classes/GridExpansionView.inc
- Classes/BattleDeckProductsReview.inc

기준은 직전 확정 `output/deck-castle-richer-20261226/tested-build.json`의 검증된 해시와 그 부모 baseline이다. 이들을 보존해 다음 작업의 기준을 만들었으며 임의 실제 해시로 실패를 덮지 않는다. 최종 검사는 일반 버튼의 기본 동작, GridExpansionView의 거래 부분, Func_Menu의 나머지 전체가 이전과 같은지까지 확인한다. 이미지, 폰트, runtime catalog와 Resources 전체의 파일 목록/바이트 해시는 바꾸지 않는다. 성 원본 19개·방 192개·레벨 프레임 960개의 경계 보호도 유지한다.

실제 native 640×1408 및 640×850에서 준비된 격리 fixture로 검사한다. 브론즈의 이미 일일 무료분을 수령한 상태는 QA 준비 상태이며 실제 수령/광고 시청을 하지 않는다. 실제 Core 입력의 브론즈/실버 구매 버튼 폭 176, 별도 영상 폭 64, 8px 간격과 덱 가격 터치 폭 176×48을 검증한다. 아케인 16프레임과 로열·레전드·32칸·36칸 영역 60프레임의 실제 픽셀 변화, 애니메이션 중 자산 불변을 확인하고 실제 캡처 시각 간격으로 무음 영상을 만든다. 기존 상위 덱 직접 구매·차감/저장·하위 포함·중복 방지·최대 보유·단일 뒤로 가기도 검사한다. 이는 자연 무과금 계정이나 실제 현금 결제 성공 증거가 아니다.

첫 실제 캡처 `1408/`, `850/`에서는 오라가 여전히 약했다. 이 엔진의 DrawNode vertex shader는 RGB에 alpha를 이미 곱하므로 SRC_ALPHA/ONE 혼합이 alpha를 다시 적용하고 있었다. 공유 엔진은 바꾸지 않고 이 오라 노드만 ONE/ONE 가산 혼합으로 수정했다. 첫 증거를 보존하고 조정 후 `final-1408/`, `final-850/`에서 새로 검증한다.

최종 증거: `output/shop-price-auras-20261226/index.html`, `tested-build.json`, 각 final 화면 높이의 `phases.log` 및 `results.json`, `final-1408/effects-results.json`, `final-1408/arcane-effects-results.json`과 native 영상. 사용자 계정, 연속 F2P pointer/STOP, 실제 광고·영수증·유료 시계는 변경하지 않는다.

최종 두 native 높이의 구매·저장·176px/64px 터치 영역 검사가 통과했다. 로열·레전드·36칸은 60프레임 모두 실제 픽셀 변화가 있었고, 아케인의 약한 오라도 별도 16프레임에서 확인했다. 동일 동결 실행 파일을 기본 `proj.win32/Debug.win32/cs.exe`에 설치했다. 이전 실행 파일은 `cs-before-price-aura-install.exe`로 보존했고 계정 파일은 변경하지 않았다. 설치 해시는 `installed-build.json`에 기록했다.

설치 시 사용자 게임 PID 14172가 실행 중이었다. 종료하거나 초기화하지 않고, 이미 로드된 이전 실행 파일을 같은 Debug.win32 폴더의 고유한 previous 파일명으로 보존한 뒤 검증된 새 파일을 cs.exe에 배치했다. 실행 중인 프로세스는 이전 mapped image로 계속 동작하며 다음 실행부터 새 빌드를 사용한다. `installed-build.json`의 running_process_preserved 및 restart_required가 이를 기록한다.
