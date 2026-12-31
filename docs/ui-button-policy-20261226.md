> Current button face/ink colors: [2026-12-28 shared color policy](ui-button-color-policy-20261228.md). This update supersedes the older color hex values below; role and size rules still apply.

# 공통 버튼 규격과 색상

모든 일반 버튼의 face·rim·depth·눌림·글자·아이콘·실제 터치 영역은 기존 `DrawUiActionButton`에서 처리한다. `DrawUiButton`, `DrawUiButtonIcon`, `DrawUiTabButton`, `MenuUi::action`, `ProgressionUi::button`, `ShopSpec::Button`은 기존 호출 어댑터이며 별도 face를 그리지 않는다. 새 배율/크기 전용 렌더러를 만들지 않는다. 사용되지 않던 `ShopSpec::OfferFooter`는 삭제했다.

상점의 일반 구매/보기 버튼은 기존 `PriceSize` + `MediumWidth` 옵션을 사용한다. 공통 `UiAction::Sizing::bounds`가 176×48px face를 슬롯 가운데 놓고 `DrawUiActionButton`이 같은 영역에 입력을 등록한다. 작은 단계 수령은 `SmallWidth`(96×48px), 브론즈 옆 영상은 사용자가 정한 64×48px 슬롯이다. 큰 전투 시작·인증 제공자·전체 폭 무료 선물 등 목적이 다른 기존 규격은 각 옵션과 승인된 크기를 유지한다. 각 호출부에서 176px 크기를 다시 계산하는 코드는 제거했다. 글자 크기 조절은 이미 있는 Button.fontPixels 옵션으로 처리한다.

| 색 | 기본 역할 | 사례 |
| --- | --- | --- |
| 파랑 #229ACF | 보기·이동·취소·뒤로 | 패스 보기, 상품 보기, 보급 보기 |
| 노랑 #FFC400 | 구매 진입·자원 사용·주요 행동 | 가격 버튼, 결제 확인, 건설 확인 |
| 초록 #72BD32 | 수령·저장·일반 확인 | 무료 선물, 단계 받기, 확인/저장/적용 |
| 빨강 #E94F42 | 되돌리기 어려운 행동 | 장비 판매, 전투 포기, 초기화 |
| 회색 | 실제 비활성/잠금/완료 | 미보유 히어로, 미달성 단계, 완료한 보상 |

선택된 탭은 기존 선택 상태의 노랑을 유지한다. 기본 탭과 이동은 파랑이다. 버튼 색은 `DrawUiActionButton`에서 명령 의미와 기존 색상 옵션을 공통 팔레트로 정리한다. 일반 확인 문구는 초록으로 보완하되 파괴적 명령/명시적 빨강이 우선한다. 활성 상태에 무의미한 중성 회색을 사용하지 않는다. `enabled=false` 또는 `locked=true`인 실제 비활성 그림은 기존 grayscale/neutral palette로 그린다. 잠금의 검사 탭은 기존 입력 허용 여부를 유지한다. 공식 Apple/Google/Guest 인증 그림과 텍스트 링크는 이 일반 팔레트로 재색칠하지 않는다.

노란 구매 진입은 결제 성공이나 보유권 지급을 뜻하지 않는다. 패스·성장 패키지의 구매 진입은 누를 수 있어야 하며, 기존 `IapCanPurchase`와 `IapBuy`가 실제 결제 가능 여부 및 영수증 경로를 검증한다. 연결되지 않은 QA 환경에서는 안내만 나오고 재화·보유권·영수증이 바뀌지 않는다. 히어로 미보유나 이미 구매한 상품 같은 실제 게임 조건은 잠금/완료 상태로 구분한다. 기존 직접 checkout 상품의 실제 스토어 미준비 차단도 유지한다.
