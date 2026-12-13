# 캐슬 서바이버 스토어 이미지

승인된 **V24 사자 부조 성 아이콘**과 인게임 리소스를 사용한 한국어 등록용 이미지 묶음이다. 새 캐릭터 일러스트는 사용하지 않는다. 이전 검토안과 혼동하지 않도록 아래 파일만 선택한다.

| 용도 | 최종 파일 | 크기 |
|---|---|---|
| Google Play 아이콘 | `google/app-icon-512.png` | 512×512, RGBA PNG |
| Google Play 피처 그래픽 | `google/feature-1024x500.png` | 1024×500, RGB PNG |
| Google Play 휴대폰 | `google/phone/01.png` ~ `08.png` | 1080×1920, RGB PNG, 최대 8장 |
| App Store 아이콘 | `apple/app-icon-1024.png` | 1024×1024, RGB PNG |
| iPhone 큰 Dynamic Island 화면 | `apple/iphone-large/01.png` ~ `10.png` | 1320×2868, RGB PNG, 최대 10장 |
| iPad 13형 | `apple/ipad-13/01.png` ~ `10.png` | 2064×2752, RGB PNG, 최대 10장 |

순서는 생존 진형 → 룰렛·합성 → 동료 스킬 → 대포 → 최고 단계 검 → 성 성장 → 공성전 → 보스 레이드 → 첫 성 → 마지막 성이다. Google은 앞의 8장을 쓴다. 자세한 문구와 영상 구성은 [영상_이미지_구성.md](영상_이미지_구성.md)에 있다. `reference/contact-sheet.png`는 검토용이며 업로드하지 않는다. `manifest.json`에는 이미지 해시·원본·규격 출처가 있다.

## 영상

`videos/google/`에 **30초** 세로 1080×1920과 가로 1920×1080 편집본을 보관한다. 가로본은 중앙에 약 1:1.67 플레이 화면, 양옆에 상황별 성·영웅·적 군단 아트와 별도 홍보 문구를 둔다. 레이아웃 샘플은 `videos/layout-v3/layout-samples.png`다. Google은 YouTube URL 하나만 등록하므로 두 파일 중 하나를 선택한다. 공개/일부 공개, 임베드 허용, 수익 창출 해제가 필요하다. 도구는 YouTube에 게시하지 않는다.

`videos/apple/`의 30초 `DRAFT` 파일은 Windows 네이티브 소스 검토본이다. 실제 iOS 촬영본으로 교체한 뒤 제출한다. `tools/store/record_store_gameplay.py`는 Windows에서 격리 계정의 90초 원본을 촬영하고, `build_promo_30.py`는 주요 장면을 30초로 압축해 소리와 홍보 레이아웃을 적용한다. 녹화·인코딩·다른 캡처는 동시에 돌리지 않는다.

아이콘은 Android 밀도별 아이콘/적응형 전경과 iOS AppIcon asset catalog에도 반영했다. iOS의 1024 아이콘은 앱 Archive에 포함되며, PNG에 알파 채널이 없다. 앱의 시작 화면은 이번 작업에서 교체하지 않았다.

## 원본과 완료 범위

- `castle-icon-lion-relief-v24-source.png`: 사용자가 승인한 아이콘 원본.
- `crowd-inputs/`, `crowd-sources.json`: 최고 단계 성 안의 동료, 최상위 코스튬 영웅 3명, 왼쪽을 보는 기본 몬스터 51종의 배너 구성 자료. 배너는 실제 게임의 한 프레임이라고 주장하지 않는 홍보 합성이다.
- `sources/captures/`: 최신 Windows 네이티브 게임을 실행해 캡처한 온전한 게임 화면. 창 테두리/OS UI/QA 설명은 들어 있지 않다. 명시적 진단 계정의 진행·장비·영웅을 사용했으며 실제 획득/성장 속도를 증명하지 않는다.
- `sources/neodgm-LICENSE.txt`: 사용한 픽셀 폰트의 OFL 라이선스.
- `layouts/`: 문구와 화면 배치를 수정할 수 있는 HTML 원본. 실제 게임 UI를 다시 그리거나 화면의 비율을 늘이지 않는다.

**Windows 캡처를 실제 iOS/Android 기기 캡처로 표시하지 않는다.** 이미지 파일/편집 원본은 준비됐지만 각 플랫폼 최종 빌드의 안전 영역·폰트·화면 일치는 등록 전에 확인한다. 현재 manifest의 `platform_submission_verified`는 false다. 외부 콘솔 업로드/앱 심사 제출은 수행하지 않았다.

## Mac에서 이미지 재생성

저장소 루트에서:

```sh
python3 -m venv .venv-store
. .venv-store/bin/activate
python3 -m pip install pillow playwright
python3 -m playwright install chromium
python3 tools/store/build_store_release.py
python3 tools/store/validate_store_release.py
```

기존 원본으로 규격별 이미지를 다시 만든다. 앱 아이콘까지 다시 설치하려면 `--install-icons`를 추가한다. 이 스크립트는 시작 화면이나 서버를 수정하지 않는다.

### iOS 최종 캡처 교체

`DOT.md`를 따라 Mac에서 실제 Apple SDK 빌드·실행·서명을 확인한다. iPhone과 iPad에서 같은 10개 장면을 캡처하고 각각 `01.png`~`10.png`로 저장한다. 게임에 없는 장면이나 UI를 그려 넣지 않는다. 시뮬레이터 예:

```sh
xcrun simctl list devices booted
# 실제로 부팅된 해당 iPhone의 UDID를 사용한다. 여러 기기가 켜졌다면 booted 대신 UDID를 지정한다.
xcrun simctl io '<IPHONE_UDID>' screenshot ~/Desktop/store-captures/iphone/01.png
```

장면을 바꿔 02~10, iPad에서도 동일하게 캡처한다. 전체 캡처를 받아 문구 레이아웃만 다시 적용한다:

```sh
python3 tools/store/build_store_release.py \
  --ios-captures ~/Desktop/store-captures/iphone \
  --ipad-captures ~/Desktop/store-captures/ipad
python3 tools/store/validate_store_release.py --submission apple
```

실제 플랫폼 캡처를 가져오기 전에는 `--submission apple` 검사가 원본 교체 필요를 알린다. 교체 후 기본 빌드를 다시 돌려도 가져온 플랫폼 캡처를 유지한다. 제출 검사 통과도 Apple SDK 빌드/서명/실기기 QA를 대신하지 않는다. Android 캡처도 같은 구조로 `--android-captures <8장 폴더>`를 사용할 수 있다.

## 콘솔에 넣는 곳

- Google Play Console → 스토어 등록정보 → 그래픽 → 앱 아이콘/피처 그래픽/휴대폰 스크린샷.
- App Store Connect → 해당 iOS 버전 → 미리보기 및 스크린샷 → 큰 Dynamic Island iPhone와 iPad 13형 슬롯. 프로젝트는 iPad도 지원하므로 iPad 세트를 빠뜨리지 않는다.
- Xcode Product → Archive → Organizer에서 서명·검증·업로드 후 App Store Connect의 버전에 해당 빌드를 연결한다. 현재 Bundle ID `kr.bigpixel.cs`와 Apple Team을 확인하고 기존 앱과 다른 ID로 임의 변경하지 않는다.
- 결제 어댑터/영수증 검증, 개인정보·수집 항목, 연령 등급은 기존 등록 문서와 실제 빌드를 기준으로 확인한다. 현재 iOS 구매 어댑터의 stub 상태 등은 `DOT.md`와 `tools/ios/project_audit.py`의 결과를 확인한다. 이미지 완성이 앱 제출 준비 전체의 완료를 뜻하지 않는다.

확인한 공식 규격: [Google 미리보기 이미지](https://support.google.com/googleplay/android-developer/answer/9866151?hl=en), [Apple 스크린샷 크기](https://developer.apple.com/help/app-store-connect/reference/app-information/screenshot-specifications), [Apple 실제 앱 화면·메타데이터 원칙](https://developer.apple.com/app-store/review/guidelines/#accurate-metadata).
