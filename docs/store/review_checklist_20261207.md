# 세 스토어 심사 QA — 2026-12-07 시작, 12-10 검증

자동 확인 51개 통과 / 0개 실패 / 외부 확인 21개 미완료. **제출 승인 상태가 아니다.**

| ID | 대상 | 항목 | 상태 | 근거·검증 범위 |
|---|---|---|---|---|
| SR-001 | 공통 | NET_SKIP_TERMS 출시 우회 차단 | PASS | Classes/Config/NetConfig.h |
| SR-002 | 공통 | NET_SKIP_LOGIN 출시 우회 차단 | PASS | Classes/Config/NetConfig.h |
| SR-003 | 공통 | NET_FORCE_LOGIN_CHOICE_TEST 출시 우회 차단 | PASS | Classes/Config/NetConfig.h |
| SR-004 | 공통 | Release 디버그 메뉴·개발 모드 차단 | PASS | Classes/Config/ReleasePolicy.h; policy-tests.log |
| SR-005 | 공통 | 출시 보스 테스트 상시 개방 차단 | PASS | Classes/Data/BossRaidRules.h; policy-tests.log |
| SR-006 | 구글·원스토어 | 평문 통신 차단 | PASS | AndroidManifest.xml |
| SR-007 | 구글·원스토어 | 계정 키 자동 백업 차단 | PASS | AndroidManifest.xml |
| SR-008 | 구글·원스토어 | 클라우드·기기 이전의 계정 파일 제외 | PASS | data_extraction_rules.xml |
| SR-009 | 구글·원스토어 | 불필요한 민감 권한 없음 | PASS | 소스 매니페스트 검사; 최종 병합 별도 |
| SR-010 | 구글·원스토어 | 알림 재예약 수신기 비공개 | PASS | AndroidManifest.xml |
| SR-011 | 구글 | API 36 이상·게임 카테고리로 세로 게임 정책 적용 | PASS | gradle.properties; AndroidManifest.xml |
| SR-012 | 구글 | 결제 SDK 8·서버 검증 준비 전 신규 결제 차단 | PASS | app/build.gradle; store_capability_test.go |
| SR-013 | 원스토어 | 원스토어에 Play 결제 빌드 오제출 차단 | PASS | app/build.gradle |
| SR-014 | 구글 | Release lint 검사를 생략하지 않음 | PASS | app/build.gradle |
| SR-015 | 구글·원스토어 | 광고 요청 전 UMP 확인 | PASS | AppActivity.java |
| SR-016 | 구글·원스토어 | 광고 개인정보 선택 재진입 | PASS | AppActivity.java; MenuRenewalOptions.inc |
| SR-017 | 구글·원스토어 | 동의 변경 전 진행 중 광고·캐시 무효화 | PASS | AppActivity.java |
| SR-018 | 구글 | 광고 완료 콜백만 보상 | PASS | AppActivity.java; rewarded SDK 실기기 검증 별도 |
| SR-019 | 공통 | 광고 미설정·미지원 제공 숨김 | PASS | ProgressionRuntime.inc |
| SR-020 | 애플 | Apple 식별자·기본 언어·실행 화면 | PASS | ios/Info.plist |
| SR-021 | 애플 | Apple ATS 포괄 예외 없음 | PASS | ios/Info.plist |
| SR-022 | 애플 | Apple 필수 이유 API 선언 | PASS | PrivacyInfo.xcprivacy; 실제 Archive 리포트 별도 |
| SR-023 | 애플 | Apple 패키지에 개인정보 매니페스트 포함 | PASS | ios-stage.log; Xcode 실행 결과가 아닌 패키징 검사 |
| SR-024 | 애플 | Apple 인증서·호스트 검증 및 오류 허용 제거 | PASS | HttpAsynConnection-apple.m; Mac 런타임 검증 별도 |
| SR-025 | 공통 | 게임 내 계정 삭제·취소 UI 연결 | PASS | SocialAuthUi.inc; 실제 SQL/native 결과 별도 |
| SR-026 | 공통 | 삭제 예약 재시도로 유예 기간 연장 금지 | PASS | consent.go; TestStoreReviewAccountDeletion |
| SR-027 | 공통 | 만료 삭제 작업을 서버가 수행 | PASS | main.go; 실제 운영 실행 상태 별도 |
| SR-028 | 공통 | 삭제·차단 계정의 기존 JWT 거절 | PASS | main.go; TestStoreReviewDeletedAccountToken |
| SR-029 | 구글 | 앱 재설치 없이 웹 삭제 요청 수단 | PASS | server/web/account-deletion.html; 공개 배포 별도 |
| SR-030 | 공통 | 보상형 광고·결제의 개인정보 문서 반영 | PASS | server/web/privacy.html; 운영·법적 최종 확인 별도 |
| SR-031 | 공통 | 공개 닉네임 금칙어 검사 | PASS | nickname.go; 필터는 운영 심의를 대체하지 않음 |
| SR-032 | 공통 | 닉네임 신고·차단·해제 경로 | PASS | AsyncSiegeUi.inc; TestStoreReviewPlayerSafety |
| SR-033 | 공통 | 신고·차단은 서버 전용 데이터 | PASS | migration 017; dump.go |
| SR-034 | 공통 | 공개 확률표의 실제 추첨 소스 일치 | PASS | content/store-odds.json; native odds export |
| SR-035 | 공통 | 4 히어로 조합·6 상자 개별 확률 합계 | PASS | content/store-odds.json |
| SR-036 | 공통 | 히어로 해금 시 추첨 캐시 갱신 | PASS | Func_Gacha.cpp; 같은 레벨의 4 조합 native 검사 |
| SR-037 | 공통 | 판매 전 게임 안 개별 확률표 접근 | PASS | Func_Menu.cpp; UI native 별도 |
| SR-038 | 공통 | 원본 저작권 명칭을 공식 모바일판으로 사칭하지 않음 | PASS | 공개 홈페이지 문구 정적 검사; 전체 아트 권리 증빙 별도 |
| SR-039 | 애플 | Apple 1024 아이콘 크기·불투명 | PASS | proj.ios_mac\ios\Images.xcassets\AppIcon.appiconset\AppIcon-1024.png |
| SR-040 | 구글·원스토어 | AAB ELF 및 APK 내 네이티브 16KB 정렬 | PASS | output\qa10h-20261210\version104-build\android\_cs\outputs\bundle\release\cs-release.aab; output\qa10h-20261210\version104-build\android\_cs\outputs\apk\release\cs-release.apk |
| SR-041 | 구글 | 배포 AAB 64비트 전용 및 서명 포함 | PASS | output\qa10h-20261210\version104-build\android\_cs\outputs\bundle\release\cs-release.aab |
| SR-042 | 구글 | 최종 Release 게임 분류·비디버그·백업 차단 | PASS | proj.android\app\build\intermediates\merged_manifests\release\processReleaseManifest\AndroidManifest.xml |
| SR-043 | 공통 | 공개 약관·개인정보·확률표·삭제 페이지의 최신 배포 | PASS | Live HTTPS comparison: output/store-review/public-links.json; cdn.bigpixel.kr/index.html 200 current=True
cdn.bigpixel.kr/terms.html 200 current=True
cdn.bigpixel.kr/privacy.html 200 current=True
cdn.bigpixel.kr/rates.html 200 current=True
cdn.bigpixel.kr/account-deletion.html 200 current=True
cdn.bigpixel.kr/terms.tsv 200 current=True
bigpixel.kr/index.html 200 current=True
bigpixel.kr/terms.html 200 current=True
bigpixel.kr/privacy.html 200 current=True
bigpixel.kr/rates.html 200 current=True
bigpixel.kr/account-deletion.html 200 current=True
bigpixel.kr/terms.tsv 200 current=True
bigpixel.kr/ 200 current=True
www.bigpixel.kr/index.html 200 current=True
www.bigpixel.kr/terms.html 200 current=True
www.bigpixel.kr/privacy.html 200 current=True
www.bigpixel.kr/rates.html 200 current=True
www.bigpixel.kr/account-deletion.html 200 current=True
www.bigpixel.kr/terms.tsv 200 current=True
www.bigpixel.kr/ 200 current=True
health 200 current=n/a |
| SR-044 | 공통 | 스토어별 실제 상품·가격·종류·상태와 등록표 일치 | PENDING | 각 콘솔·테스트 계정 필요. Apple 패스 유형은 별도 설정 |
| SR-045 | 공통 | 실기기 결제 성공·취소·지연·재시작·복구·환불 | PENDING | 단위 테스트의 성공 검증기는 실제 스토어 결제가 아님 |
| SR-046 | 애플 | Apple StoreKit 결제·구매 복원·서버 영수증 검증 | PENDING | 2026-12-20 코드 작성: Classes/NativeInterface.mm(StoreKit), Func_Iap.cpp(iOS 분기), server/go/purchase_apple.go(Go 테스트 통과). Mac 빌드·샌드박스 실기기 결제·구매 복원 화면 버튼 남음. 출시 차단 |
| SR-047 | 원스토어 | 원스토어 SDK V21·서버 검증·복구·PNS | PENDING | 현재 Play 어댑터만 있음. 출시 차단 |
| SR-048 | 애플 | Apple 네이티브 로그인과 동등 로그인 선택 | PENDING | 현 브라우저 인증을 iOS 네이티브 인증으로 인증한 적 없음 |
| SR-049 | 애플 | Apple 로그인 토큰 취소·서버 알림 | PENDING | 2026-12-14 코드·로컬 시험 구현(docs/social-login.md). 운영 마이그레이션 024·배포·Apple 알림 주소 등록·실제 Apple 계정 회수 확인 남음 |
| SR-050 | 애플 | 현행 Xcode 26 이상·iOS 26 SDK Archive·서명·검증 | PENDING | 2026-12-08 공식 안내 재확인. Windows에서 실제 Archive 실행 불가; 최소 OS 설정만으로 SDK 인증하지 않음 |
| SR-051 | 애플 | Apple Archive 개인정보 보고서·SDK 매니페스트 | PENDING | 정적 plist 통과는 Archive 검증 완료가 아님 |
| SR-052 | 구글·원스토어 | API36·16KB OS·노치·백그라운드 실기기 실행 | PENDING | 빌드와 Windows 뷰포트는 실기기 인증이 아님 |
| SR-053 | 구글·원스토어 | 광고 지역 동의·거부·철회·재시도·완료·취소 | PENDING | 실제 AdMob 앱/메시지/단위 설정 및 테스트 기기 필요 |
| SR-054 | 공통 | 개인정보 라벨·Data safety·광고 포함 선언 | PENDING | 서버 수집·보관·SDK 실제 설정과 각 콘솔 응답 일치 필요 |
| SR-055 | 공통 | 판매 국가·연령 등급·확률형 아이템·폭력성 응답 | PENDING | 14세 미만 계정은 현재 차단; 등급 설문·국내 등급분류 별도 |
| SR-056 | 공통 | 심사용 접속 계정·무료 진입·유료 기능 설명 | PENDING | 검수용 실제 계정과 검수 메모를 콘솔에 제공; 허위 계정 금지 |
| SR-057 | 공통 | 개인정보 보관·백업·로그 만료와 문의 운영 | PENDING | 문서의 14일/7일/3개월 등 실제 운영 설정 확인 필요 |
| SR-058 | 공통 | UGC 신고 대응·운영 금칙어 유지·처리 기록 | PENDING | 서버 player_report 공개 신고 큐의 담당 운영자와 처리 절차 필요 |
| SR-059 | 공통 | 이미지·음악·폰트·코드 라이선스 및 홍보 스샷 | PENDING | 전체 자산의 권리 증빙과 실제 플레이를 반영한 등록 이미지 필요 |
| SR-060 | 공통 | 지원 URL·고객센터 회신·사업자 정보 | PENDING | 공개 문서·스토어 설명의 연락처를 실제 운영 가능 여부로 확인 |
| SR-061 | 공통 | 오프라인·서버 장애·점검·계정 충돌 실기기 QA | PENDING | 기존 QA 기록과 최신 Release 앱에서 재확인 |
| SR-062 | 애플 | Apple IPv6 DNS64/NAT64·TLS 실행 | PENDING | 소스 수정은 완료했지만 Mac/iPhone의 거부 인증서·호스트·IPv6 검증 필요 |
| SR-063 | 공통 | Release 패키지 설치와 핵심 게임 1회 완주 | PENDING | 서명된 산출물 설치부터 첫 보상·패스·대전·삭제까지 기기 검사 |
| SR-064 | 공통 | 운영 서버 신규 코드·017 마이그레이션 적용 | PASS | reports\qa10h-owned-account-cleanup.json; reports/production-social-deployment.json; output/social-current-release/manifest.json |
| SR-065 | Apple·Google | 게임 표시 버전과 Android/iOS 빌드 메타데이터 일치 | PASS | tools/store/verify_display_version.py; {"ui": "1.0.4", "android": "1.0.4", "ios": "1.0.4", "matches": true}; AAB native display literal present=True |
| SR-066 | 공통 | 출시 로비의 미구현 행사·제안 상품 노출 차단 | PASS | tools/store/verify_release_catalog.py; {"passed": true, "live_events": 5, "live_product_groups": 7, "development_events": 17, "development_product_groups": 18, "source_sha256": "11ca0fca7684c605a9cf0e1ed1defa281e591682b9844da93fe2daff56fb1452", "scope": "Compiled mapping, release guard and native UI integration; preserves legacy benefit inspection. Physical Release-device review remains separate."} |
| SR-067 | 애플 | iOS 앱 프로젝트 최소 OS 13 이상 | PASS | project.pbxproj; configured targets=15.0,15.0,15.0,15.0 |
| SR-068 | 구글 | Release 병합 매니페스트의 실제 대상 API 36 이상 | PASS | proj.android\app\build\intermediates\merged_manifests\release\processReleaseManifest\AndroidManifest.xml; targetSdkVersion=36 |
| SR-069 | 애플 | iOS 금지 웹뷰 API 제거 및 실제 앱 타깃 WebKit 연결 | PASS | tools/ios/webview_audit.py; {"passed": true, "static_source_passed": true, "source": "cocos2d\\cocos\\ui\\UIWebViewImpl-ios.mm", "webkit_linked": true, "binary_checked": false, "binary_count": 0, "archive_verified": false, "errors": [], "scope": "UIKit class/type/selector scan and parsed actual iOS app build graph. A supplied app scans all Mach-O files including embedded frameworks. This cannot certify Apple SDK compilation, code signing, navigation or device behavior."} |
| SR-070 | 애플 | iOS 실제 바이너리의 옛 웹뷰 심볼·WKWebView 실행 | PENDING | Mac에서 webview_audit.py --bundle 실제cs.app(내장 프레임워크 포함); HTTPS·로컬 HTML·JS 콜백·뒤로/닫기·화면 복귀를 실기기/시뮬레이터에서 확인 |
| SR-071 | 구글·원스토어 | Android 구버전 시작 배경의 실제 래스터 리소스 | PASS | tools/store/check_launch_drawables.py; {"checked": ["@drawable/ic_launcher_foreground"], "errors": []} |
| SR-072 | 공통 | Release 개발용 초기화 단추·실행 차단 | PASS | TitleLoginFlow.inc; release-title-guard-proof.json; actual API36 ARM64 Release UI |

## 사용 서비스와 공식 기준

- Apple: [심사 지침](https://developer.apple.com/app-store/review/guidelines/), [계정 삭제](https://developer.apple.com/help/app-review/guideline-reference/5-1-1-account-deletion), [필수 이유 API](https://developer.apple.com/documentation/bundleresources/describing-use-of-required-reason-api), [SDK 제출 요구](https://developer.apple.com/support/upcoming-requirements/).
- Google Play: [사용자 데이터](https://support.google.com/googleplay/android-developer/answer/10144311), [계정 삭제](https://support.google.com/googleplay/android-developer/answer/13327111), [API 대상](https://support.google.com/googleplay/android-developer/answer/11926878), [16KB](https://developer.android.com/guide/practices/page-sizes).
- 광고: [AdMob UMP 동의와 개인정보 선택](https://developers.google.com/admob/android/privacy).
- 원스토어: [검증 기준](https://onestore-dev.gitbook.io/dev/docs/review/one-store-review-guideline), [검증 요청](https://onestore-dev.gitbook.io/dev/docs/apps/request-for-review), [결제 SDK V21](https://onestore-dev.gitbook.io/dev/tools/billing/v21).

서비스 범위: 게스트·Google·Apple 계정, 저장·삭제, 결제·복원, AdMob·UMP, 알림, 확률형 상자, 닉네임·비동기 대전, CDN·공개 문서. 실시간 채팅·구독 자동 갱신·현금 환전·위치/연락처/카메라/마이크 서비스는 현재 구현에 없으며 해당 기능을 추가하면 재검토한다.

금칙어 필터는 초기 방어이며 모든 언어의 유해 표현을 판정하는 인증이 아니다. 신고 확인은 player_report의 open 큐에서 원문·대상·처리 상태를 확인하고 필요 시 nickname·account 차단 정책으로 처리한다. 게임 화면과 개인정보 안내도 변경 시 함께 갱신한다.


## 2026-12-08 제출 최소 버전 재확인

Google Play 신규 앱·업데이트는 대상 API 36 이상이 현재 최소 요건이다. 소스 설정뿐 아니라 Release 병합 결과도 SR-068에서 확인한다. [공식 API 안내](https://support.google.com/googleplay/android-developer/answer/11926878?hl=en-en).
Apple의 현행 업로드 최소 요건은 Xcode 26 이상과 iOS 26 SDK 이상이며, iOS 앱의 최소 지원 OS는 13 이상이다. 현재 앱 프로젝트는 15.0으로 설정돼 있지만 실제 SDK·서명·Archive 검증은 SR-050에 보류한다. [SDK 요건](https://developer.apple.com/support/upcoming-requirements/?id=02032026a), [최소 지원 OS](https://developer.apple.com/support/upcoming-requirements/requirement-20260909a/).
2027년 4월부터는 iOS 27 SDK 이상·최소 지원 iOS 15 이상 요건이 예정돼 있다. 그 이후 제출할 때 다시 대조한다. [Apple 제출 안내](https://developer.apple.com/app-store/submitting/).
