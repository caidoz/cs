# 무료 패스 진입·간결한 패키지·단계 구분

사용자는 시즌 패스를 먼저 열어 무료 진행을 하고 안에서 유료 구매하는 구조를 요청했다. 재화 이름·반복 수령 설명·무료+프리미엄 총 구성 문구를 없애고, 버튼을 보물/전투 덱과 같은 폭으로 맞추며, 성장 패키지는 단계마다 경계를 두고 구매 진입을 회색으로 오해하지 않게 해야 한다. 버튼은 기존 공통 함수를 사용하고 별도 배율/크기 함수는 남기지 않는다.

목록 패널은 296×420에서 296×240으로 낮아졌고 행 pitch도 436에서 256으로 줄었다. 배너 아래는 아이콘+수량과 176×48px 파란 보기 버튼만 남겼다. 패스는 ‘패스 보기’, 나머지는 ‘상품 보기’로 실제 기존 상세 화면을 열며 목록에서 결제하지 않는다. 기존 30일 시즌과 20단계 보상·가격·무료/유료 합계는 변경하지 않았다. 새 단문 5개와 시즌 패스 제목의 번역을 기존 13열 번역표에 맞췄고, 한국어 렌더링은 키와 같은 값으로 유지한다.

패스 내부는 기존 왼쪽 무료/오른쪽 프리미엄, 실제 시즌 시계와 수령 규칙을 유지한다. 구매 진입은 가격만 있는 176×48 노랑이다. 성장 패키지의 레벨 1/10/20/30은 각각 96px 높이 패널과 8px 간격으로 구분한다. 부분적으로 스크롤된 내용의 글자/아이콘/행동은 목록 경계를 넘지 않게 완전히 보일 때 그린다. 성장 패키지의 ‘조각으로 …’, ‘현재 Lv … 전체 단계 총보상’ 같은 중복 문구를 덜어내고 Lv만 남겼다. 실제 미보유 히어로는 회색 잠금, 이미 보유한 패키지의 수령 가능 행은 초록이다.

구매 진입 버튼이 스토어 연결 상태 때문에 항상 회색이던 조건을 실제 진입 가능 상태와 분리했다. `ProgressionUi::buy`는 여전히 `IapCanPurchase`를 통과할 때만 기존 `IapBuy`를 호출한다. 미연결 상태는 짧은 안내이고 실제 결제, 가격, 보유권, paid claims, 영수증 journal을 가정하거나 지급하지 않는다. `ProgressionTouch`, 실제 grant 함수, SeasonPass/Progression 모델, Func_Iap, 서버는 그대로다.

공통 크기는 기존 PriceSize/MediumWidth, 작은 수령은 SmallWidth 옵션을 사용한다. MenuUi::action과 ProgressionUi::button의 기존 인자에 옵션만 추가했고, 공통 DrawUiActionButton의 그리기/크기/터치 구현은 그대로다. 사용하지 않던 크기 전용 OfferFooter를 삭제하고 재화/전투 덱의 반복 수동 폭 계산을 공통 옵션으로 치환했다. 색상 규정은 [ui-button-policy-20261226.md](ui-button-policy-20261226.md)에 있다.

정확한 허용 소스: ShopRuntime.inc, ProgressionRuntime.inc, ProgressionPassView.inc, MenuVisualStyle.h, UiButtonControls.inc, Func_Menu.cpp, GridExpansionView.inc, ShopStorefrontReview.inc, content/locales/game.tsv. 직전 검증 해시와 부모 baseline을 보존하고, 임의 실제 해시로 실패를 덮지 않는다. 이미지·폰트·runtime catalog는 같은 바이트를 유지한다. Resources 변경은 해당 번역표와 manifest뿐이다. 성 19개·방 192개·레벨 프레임 960개의 보호 경계도 그대로다.

실제 native 640×1408 및 640×850에서 Core로 목록→미구매 패스 진입→실제 무료 보상 수령→구매 진입 시도→상세 뒤로→히어로/초심자 상세를 검사한다. 실제 IAP 미연결 상태에서 구매 진입을 눌러도 자산·보유권·영수증 개수가 바뀌지 않음을 확인한다. 별도의 기존 소유자 표시는 격리된 준비 fixture이며 실제 checkout 성공이 아니다. 파랑/노랑/초록/회색은 화면의 실제 버튼 픽셀을 채집해 공통 팔레트 RGB와 비교한다. 같은 실행 파일로 재화 15종 공통 폭과 골드/에너지 구매·완료 저장, 상위 덱 직접 구매·하위 포함·중복 차감 방지도 재검증한다.

증거는 output/pass-package-buttons-20261226의 index.html, tested-build.json, final-1408/final-850의 results.json·phases.log 및 9종 실제 화면, neighbor-currency-1408 및 neighbor-deck-1408에 있다. 새 번역표 출판 후 한국어 문구 불변을 확인하고 final 높이에서 다시 실행했다. 사용자 계정·연속 F2P pointer/STOP·유료 시계는 변경하지 않는다.

최종 두 높이의 실제 Core/수령/결제 차단/그룹 경계 검사와 파랑·노랑·초록·회색 버튼 픽셀 검사가 통과했다. 동일 실행 파일의 재화 및 전투 덱 회귀 검사도 통과했다. 기본 cs.exe에 동일 동결 빌드를 설치하고 이전 image를 보존하며, 실행 중인 사용자 게임은 종료하지 않는다. 설치 해시와 재시작 필요 여부는 installed-build.json에 기록한다.
