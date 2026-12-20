# Apple 앱 내 구입 입력표 (Castle Survivor, 앱 ID 6846945374)

기준: `play_products_20261206.csv`의 `active` 14개. 제품 ID는 Google Play와 동일하게 쓴다(서버 지급 키). 한 번 쓴 ID는 삭제해도 재사용할 수 없다. 2026-12-20 확정 반영.

Apple 글자 수 제한(입력창에서 재확인): 표시 이름 30자, 설명 45자.

## 상품마다 입력할 항목
1. 유형, 식별 정보(참조 이름), 제품 ID
2. 사용 가능 여부 (174개 국가, 중국 본토 제외)
3. 가격 일정 (기준 국가 미국 USD, 한국은 같은 단계로 자동 환산되지 않으므로 값을 확인해 맞춘다)
4. 표시 이름 및 설명: 한국어 + 영어(미국)
5. 심사 정보: 스크린샷 1장(`output/iap-review-shots/apple/<제품ID>.png`), 심사용 추가 정보(선택)

## 1. 유형·ID·가격

Apple 한국 가격표에는 14,900원·19,900원 단계가 없다. 가장 가까운 단계로 정했다.

| # | 제품 ID | 유형 | 원화 | 달러 | 상태 |
|---|---|---|---|---|---|
| 1 | coin_01 | 소모품 | 1,100 | $0.99 | 입력함 |
| 2 | coin_02 | 소모품 | 2,200 | $1.99 | 입력함 |
| 3 | coin_03 | 소모품 | 5,500 | $4.99 | 입력함 |
| 4 | coin_04 | 소모품 | 22,000 | $19.99 | 입력함 |
| 5 | coin_05 | 소모품 | 55,000 | $49.99 | 입력함 |
| 6 | coin_06 | 소모품 | 110,000 | $99.99 | 입력함 |
| 7 | starter | 비소모품 | 1,100 | $0.99 | 생성 전 |
| 8 | growth_robin | 비소모품 | 15,000 | $12.99 | 생성 전 |
| 9 | growth_diana | 비소모품 | 15,000 | $12.99 | 생성 전 |
| 10 | growth_maxx | 비소모품 | 15,000 | $12.99 | 생성 전 |
| 11 | grid | 비소모품 | 19,000 | $14.99 | 생성 전 |
| 12 | pass_adventure | 소모품 | 9,900 | $7.99 | 확정 |
| 13 | pass_collection | 소모품 | 15,000 | $12.99 | 생성 전 |
| 14 | pass_boss | 소모품 | 19,000 | $14.99 | 확정 |

패스 3종은 Apple 유형 목록에 비갱신 구독이 없어 소모품으로 등록한다. 고정 시즌이라 심사에서 지적될 수 있으므로 심사용 추가 정보에 영어로 적는다: `This is a fixed-season battle pass. Each season, the player buys it once and the server grants the paid-tier rewards. Purchased again for the next season.`

## 2. 표시 이름 및 설명

| ID | 한국어 이름 | 한국어 설명 | 영어 이름 | 영어 설명 |
|---|---|---|---|---|
| coin_01 | 다이아 110 | 다이아 110개 즉시 지급 | 110 Diamonds | 110 Diamonds delivered immediately |
| coin_02 | 다이아 240 | 다이아 240개 즉시 지급 | 240 Diamonds | 240 Diamonds delivered immediately |
| coin_03 | 다이아 750 | 다이아 750개 즉시 지급 | 750 Diamonds | 750 Diamonds delivered immediately |
| coin_04 | 다이아 3,500 | 다이아 3,500개 즉시 지급 | 3,500 Diamonds | 3,500 Diamonds delivered immediately |
| coin_05 | 다이아 10,000 | 다이아 10,000개 즉시 지급 | 10,000 Diamonds | 10,000 Diamonds delivered immediately |
| coin_06 | 다이아 25,000 | 다이아 25,000개 즉시 지급 | 25,000 Diamonds | 25,000 Diamonds delivered immediately |
| starter | 초심자 패키지 | 다이아 2,000개와 에너지 300개 (계정당 1회) | Starter Pack | 2,000 Diamonds, 300 Energy. Once per account. |
| growth_robin | 검사 성장 패키지 | 히어로 Lv1/10/20/30 보상, 다이아 6,000 등 (계정당 1회) | Swordsman Growth Pack | Level rewards incl. 6,000 Diamonds (once) |
| growth_diana | 거너 성장 패키지 | 히어로 Lv1/10/20/30 보상, 다이아 6,000 등 (계정당 1회) | Gunner Growth Pack | Level rewards incl. 6,000 Diamonds (once) |
| growth_maxx | 부메랑헌터 성장 패키지 | 히어로 Lv1/10/20/30 보상, 다이아 6,000 등 (계정당 1회) | Boomerang Hunter Growth Pack | Level rewards incl. 6,000 Diamonds (once) |
| grid | 전투 진형 확장 · 36칸 | 전투 진형 32칸→36칸 영구 확장 (+4칸) | Battle Grid Expansion · 36 Slots | Permanently expand battle grid 32 to 36 slots |
| pass_adventure | 모험 돌파 패스 | 30일 시즌 유료 20단계 보상. 전투 300승 달성 | Adventure Pass | 30-day season, 20 paid tiers. 300 battle wins |
| pass_collection | 동료 수집 패스 | 30일 시즌 유료 20단계 보상. 동료 600장 획득 | Companion Collection Pass | 30-day season, 20 paid tiers. 600 cards |
| pass_boss | 보스 토벌 패스 | 30일 시즌 유료 20단계 보상. 보스 습격 격퇴 | Boss Hunt Pass | 30-day season, 20 paid tiers. Boss raid wins |

보스 패스의 실제 조건은 승리 10회로 20단계를 채운다(두 단계마다 1승, `BalancePacing::passThreshold`). 스토어 설명에는 숫자를 쓰지 않는다.

## 3. 진행 상태 (2026-12-20)
- 만들어짐: coin_01~06(가격·표시 이름·스크린샷 입력), pass_adventure 가격 확정.
- 남음: starter, growth 3종, grid, pass_collection, pass_boss 생성.
- 스크린샷: `grid`는 진형 32칸까지 연 상태(`grid` 구매 버튼이 보이는 화면)로 다시 캡처해야 한다. 현재 `grid.png`는 첫 단계(20→24칸) 화면이라 쓰지 않는다.
- 진형 확장 단계: 20→24(다이아 3,000)→28(8,000)→32(15,000)→36(현금 `grid`). 가로 5~9열, 세로 4줄.
- 제출 차단 요인: iOS StoreKit 결제·구매 복원 코드 없음(SR-046), iOS 빌드 없음. 상품은 앱 버전과 함께 제출한다.
