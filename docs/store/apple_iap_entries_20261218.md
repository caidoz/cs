# Apple 앱 내 구입 입력표 (Castle Survivor, 앱 ID 6846945374)

기준: `play_products_20261206.csv`의 `active` 14개. 제품 ID는 Google Play와 동일하게 쓴다(서버 지급 키). 한 번 쓴 ID는 삭제해도 재사용할 수 없다.

Apple 글자 수 제한(입력창에서 재확인): 표시 이름 30자, 설명 45자. 패스·성장 패키지는 CSV 설명이 길어 짧은 버전을 따로 적었다. 상세 보상은 앱 구매 화면에 표시되어 있어야 한다.

## 상품마다 입력할 항목
1. 유형, 참조 이름, 제품 ID
2. 사용 가능 여부 (국가 선택, 중국 본토 제외)
3. 가격 (대한민국 기준, Apple 가격 단계에서 선택. 같은 금액이 없으면 가장 가까운 단계)
4. 현지화: 한국어 + 영어(미국)의 표시 이름·설명
5. 심사용 스크린샷 (구매 화면 캡처 1장, 전 상품 재사용 가능)
6. 심사 메모 (선택)

## 1. 유형·ID·가격

| # | 제품 ID | 유형 | 가격(원) |
|---|---|---|---|
| 1 | coin_01 | 소모성 | 1,100 |
| 2 | coin_02 | 소모성 | 2,200 |
| 3 | coin_03 | 소모성 | 5,500 |
| 4 | coin_04 | 소모성 | 22,000 |
| 5 | coin_05 | 소모성 | 55,000 |
| 6 | coin_06 | 소모성 | 110,000 |
| 7 | starter | 비소모성 | 1,100 |
| 8 | pass_adventure | 소모성 | 9,900 |
| 9 | pass_collection | 소모성 | 14,900 |
| 10 | pass_boss | 소모성 | 19,900 |
| 11 | growth_robin | 비소모성 | 14,900 |
| 12 | growth_diana | 비소모성 | 14,900 |
| 13 | growth_maxx | 비소모성 | 14,900 |
| 14 | grid | 비소모성 | 19,900 |

패스 3종: 유형은 SR-044 / `product_review_20261213.json`에 따라 Apple에서 별도 확인(비갱신 구독 후보). 구매일이 아니라 고정 시즌 기준이라 Google의 소모성 분류를 그대로 복사하지 말 것.

## 2. 현지화

| ID | 한국어 이름 | 한국어 설명 | 영어 이름 | 영어 설명 |
|---|---|---|---|---|
| coin_01 | 다이아 110 | 다이아 110개 즉시 지급 | 110 Diamonds | 110 Diamonds delivered immediately |
| coin_02 | 다이아 240 | 다이아 240개 즉시 지급 | 240 Diamonds | 240 Diamonds delivered immediately |
| coin_03 | 다이아 750 | 다이아 750개 즉시 지급 | 750 Diamonds | 750 Diamonds delivered immediately |
| coin_04 | 다이아 3,500 | 다이아 3,500개 즉시 지급 | 3,500 Diamonds | 3,500 Diamonds delivered immediately |
| coin_05 | 다이아 10,000 | 다이아 10,000개 즉시 지급 | 10,000 Diamonds | 10,000 Diamonds delivered immediately |
| coin_06 | 다이아 25,000 | 다이아 25,000개 즉시 지급 | 25,000 Diamonds | 25,000 Diamonds delivered immediately |
| starter | 초심자 패키지 | 다이아 2,000개와 에너지 300개 (계정당 1회) | Starter Pack | 2,000 Diamonds, 300 Energy. Once per account. |
| pass_adventure | 모험 돌파 패스 | 30일 시즌 유료 20단계 보상. 전투 300승 달성 | Adventure Pass | 30-day season, 20 paid tiers. 300 battle wins |
| pass_collection | 동료 수집 패스 | 30일 시즌 유료 20단계 보상. 동료 600장 획득 | Companion Collection Pass | 30-day season, 20 paid tiers. 600 cards |
| pass_boss | 보스 토벌 패스 | 30일 시즌 유료 20단계 보상. 보스 20회 격퇴 | Boss Hunt Pass | 30-day season, 20 paid tiers. 20 boss wins |
| growth_robin | 검사 성장 패키지 | 히어로 Lv1/10/20/30 보상, 다이아 6,000 등 (계정당 1회) | Swordsman Growth Pack | Level rewards incl. 6,000 Diamonds (once) |
| growth_diana | 거너 성장 패키지 | 히어로 Lv1/10/20/30 보상, 다이아 6,000 등 (계정당 1회) | Gunner Growth Pack | Level rewards incl. 6,000 Diamonds (once) |
| growth_maxx | 부메랑헌터 성장 패키지 | 히어로 Lv1/10/20/30 보상, 다이아 6,000 등 (계정당 1회) | Boomerang Hunter Growth Pack | Level rewards incl. 6,000 Diamonds (once) |
| grid | 전투 진형 확장 · 36칸 | 전투 진형 32칸→36칸 영구 확장 (+4칸) | Battle Grid Expansion · 36 Slots | Permanently expand battle grid 32 to 36 slots |

## 3. 진행 상태 (2026-12-18)
- 만들어짐: coin_01 (제출 준비 중)
- 남음: 나머지 13개 생성
- 제출 차단 요인: iOS StoreKit 결제 코드 없음(SR-046), iOS 빌드(Mac/클라우드 macOS) 없음. 상품은 앱 버전과 함께 제출한다.
