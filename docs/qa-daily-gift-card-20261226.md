# 오늘의 무료 선물 카드

사용자는 재화 상점의 '매일 무료 보급'과 실제로 지급하지 않는 장식 상자, 분리된 재화 아이콘의 의미가 불분명하다고 지적하고 다른 게임 사례를 참고한 수정을 요청했다.

실제 DailySupply 기본 보상은 매일 1회 골드 300과 에너지 5다. 무료 브론즈 상자 상품과는 다른 지급 경로이며 상자를 열지 않는다. 보상 모델, 실제 수령 함수, 일일 초기화/중복 영수증, 수량과 월정액 시계는 바꾸지 않았다.

참고: [Clash Royale 공식 Shop Offers / Daily Deals](https://support.clashroyale.com/hc/en-us/articles/49484889956251-Shop-Offers)는 상점 일일 상품의 첫 슬롯을 로그인 선물로 설명하며 매일 수령하는 보상을 명확히 구분한다. [Brawl Stars 공식 Daily Freebie](https://support.supercell.com/brawl-stars/en/articles/daily-deals-3.html)와 [상점 UI 분석의 실제 스크린샷](https://medium.com/2ndpotion-blog/level-up-why-brawl-stars-shop-is-so-good-7583a6b366ec)도 무료 보상의 내용과 무료 가격/받기 액션을 하나의 상품으로 보여준다. 외부 게임의 그림·로고·에셋은 가져오지 않았다.

상점의 섹션 제목은 '오늘의 무료 선물' / Daily Gift로 바꾸고, 내부 중복 제목과 지급되지 않는 장식 상자를 제거했다. 원래 재화 아이콘에 골드/에너지 이름과 실제 수량을 붙여 한 카드의 보상 내용으로 묶었다. 카드 아래 전체 폭의 '무료로 받기' 액션, 짧은 일일 갱신 안내, 수령 후 고정 위치의 비활성 '수령 완료' 상태를 사용한다. 기존 월정액 보유자는 추가 보상 포함 여부와 보너스만 남은 상태를 구분하며 기존 수령 경로를 유지한다. 보유자가 아닌 사용자에게 해당 추가 안내는 노출하지 않는다.

허용 런타임 범위는 Classes/ShopRuntime.inc의 DailySupplyOffer와 재화 섹션 제목뿐이다. QA 범위는 ShopStorefrontReview.inc의 디스패치와 DailyGiftCardReview.inc다. 6개 새 문구는 content/locales/game.tsv 원본 및 Resources/locales/game.tsv에 12개 언어로 반영한다. 모델, 수령 함수, 영수증·구매·자산·시계와 외부 이미지는 변경하지 않는다.

640×1408과 640×850 실제 Core 입력으로 카드의 단일 큰 터치 영역, 보상 미리보기의 비액션 영역, 정확한 기본 지급 300/5, 중복 방지, 같은 자리 완료 상태, 상점 뒤로 가기, 기존 월정액 추가 지급 700골드/300다이아/10에너지를 검증했다. 마지막 월정액 상태는 독립된 기존 보유자 UI fixture이며 실제 결제/구매 기록이나 자연 무과금 진행으로 주장하지 않는다. 캡처·해시는 output/daily-gift-card-20261226에 보존한다.

기존 연속 무과금 계정은 초기화하거나 중단하지 않았다. 기존 QA free-claim 드라이버가 로비 진입 애니메이션 동안 출석 바로가기 미노출을 즉시 실패 처리하던 부분은 전용 QA 빌드 overlay에서만 제한된 재시도로 바꿨다. 실제 보이는 포인터 대상으로만 입력하고, 보상을 직접 지급하거나 수령을 건너뛰지 않는다. 테스트 도구 변경의 증거는 tools/balance/build_f2p_native.py 및 캠페인의 rebuild/phase 로그에 남는다.
