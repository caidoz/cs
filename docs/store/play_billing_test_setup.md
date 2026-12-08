# Google Play 결제 테스트 준비 (2026-12-07)

코드는 연결돼 있다. 아래 콘솔 작업을 하면 폰에서 테스트 결제가 된다.

## 코드 쪽 구성
| 자리 | 파일 |
| --- | --- |
| Play 결제 어댑터 | `proj.android/app/src/org/cocos2dx/cpp/PlayBilling.java` (Billing Library 8.0.0) |
| 게임 쪽 다리 | `Classes/Func_Iap.cpp` (Android 분기: buy / poll / finish / info) |
| 서버 영수증 검증 | `server/go/purchase_google.go` (`purchases.productsv2` 조회) |
| 판매 스위치 | `Classes/Config/ShopConfig.h` — Android만 `SHOP_STORE_CONNECTED/SHOP_RECEIPTS_VERIFIED=1`, Win32·iOS는 0 |

- 가격·이름은 Play가 준 값만 쓴다. 상품이 Play에 등록·활성화되지 않으면 가격이 비어 있어 **판매 단추가 열리지 않는다**(안전한 기본값).
- 소비: `coin_*`, `pass_*`는 소비(재구매 가능). `starter`, `growth_*`, `grid_32`는 승인만(1회).
- 서버가 지급을 끝내기 전에는 소비·승인하지 않는다. 앱이 죽어도 Play가 다음 실행에 같은 구매를 다시 내놓고, 서버는 같은 거래를 한 번만 지급한다.

## 해야 할 콘솔 작업
1. **Play Console 상품 등록**: `docs/store/play_products_20261206.csv`의 `active` 14개. 상품 ID는 CSV 그대로(변경 불가), 모두 **활성화**.
2. **AAB 업로드**: 내부 테스트 트랙에 이 빌드(versionCode를 올려서)를 올린다.
3. **라이선스 테스터**: 설정 → 라이선스 테스트에 테스트용 Gmail 추가. 테스트 트랙 테스터 목록에도 같은 계정 추가.
4. **서비스 계정(서버가 Google에 영수증을 물어볼 때 쓴다)**
   - Google Cloud(프로젝트 insamnam) → IAM → 서비스 계정 만들기 → 키(JSON) 발급.
   - 같은 프로젝트에서 **Google Play Android Developer API** 사용 설정.
   - Play Console → 사용자 및 권한 → 새 사용자 초대 → 서비스 계정 이메일 입력 → 앱 권한에 `캐슬 서바이버`, 계정 권한 **주문 및 구독 관리**(재무 데이터 보기 포함).
   - 권한 반영에 최대 수 시간이 걸린다.
5. **서버 환경 변수**(JSON 키는 채팅에 붙이지 말고 서버에 직접 올린다)
   - `GOOGLE_PLAY_SA_FILE=/opt/insam/play-sa.json` (파일 권한 600)
   - `GOOGLE_PLAY_PACKAGE=kr.bigpixel.cs` (기본값과 같음)
   - 서버 재시작 후 로그에 `Google Play 영수증 검증 켜짐`이 나와야 한다. 안 나오면 검증은 꺼진 채이고 결제는 503으로 보류된다(장부에 남아 있다가 나중에 지급).

## 폰 테스트 순서
1. 내부 테스트 링크로 **Play 스토어에서 설치**(APK 직접 설치는 결제가 안 될 수 있다).
2. 폰의 Play 스토어 계정 = 라이선스 테스터 계정.
3. 게임 로그인 후 상점 → 재화 탭에서 `다이아 110`(1,100원) 구매 → 테스트 카드 안내가 뜨면 승인.
4. 확인: 다이아 +110, 같은 계정 재설치 후 `starter`가 다시 안 팔림, 결제 직후 앱을 강제 종료했다가 켜도 지급됨.

## 출시 전에 남은 것
- 현재 가격 글자는 Play가 준 현지화 값이다. 단, 상품 설명·약관·확률 표시 영문본은 별도.
- `NET_FORCE_LOGIN_CHOICE_TEST`를 0으로 돌릴 것.
- iOS는 어댑터가 없다(`SHOP_STORE_CONNECTED=0`).
- 환불(Voided purchases) 처리는 아직 없다.
