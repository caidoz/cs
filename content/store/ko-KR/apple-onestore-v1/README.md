# 애플 앱스토어 · 원스토어 이미지

승인된 사자 부조 성 아이콘과 실제 네이티브 게임 화면을 사용한 한국어 홍보 이미지다. 화면을 늘이거나 가상의 게임 UI를 만들지 않았다. 기존 Google용 결과물은 유지한다.

| 폴더 | 규격 | 수량 |
|---|---|---|
| apple/iphone-medium | 1206×2622 RGB PNG | 10장 |
| apple/iphone-large | 1320×2868 RGB PNG | 10장 |
| apple/ipad-13 | 2064×2752 RGB PNG | 10장 |
| apple/app-icon-1024.png | 1024×1024 RGB PNG | 1장 |
| onestore/phone | 720×1280 RGB PNG | 8장 |
| onestore/app-icon-512.png | 512×512 RGB PNG | 1장 |

`apple-images.zip`, `onestore-images.zip`에는 해당 플랫폼 이미지와 이 안내만 담는다. `reference`는 검토용이며 업로드하지 않는다. 01부터 순서대로 사용한다.

## 원본 상태와 Mac 인계

현재 게임 화면은 Windows 네이티브 진단 계정의 캡처다. iOS 기기 캡처가 아니므로 애플 제출 전 실제 iPhone/iPad 실행 화면으로 교체한다. 지원 장비와 진행을 준비한 계정이며 자연 성장 속도를 증명하는 자료가 아니다. 공성전 캡처는 AI 연습 대전이다. `platform_submission_verified=false`를 유지한다.

Mac에서 기존 `DOT.md`에 따라 iOS 빌드를 실행하고 동일 장면 10장을 촬영한다. 이 패키지의 `sources/iphone-large/01.png`~`10.png`, `sources/ipad-13/01.png`~`10.png`를 각각 교체한 후 아래 명령으로 다시 출력한다. 원스토어도 Android 최종 빌드 화면으로 `sources/android-phone/01.png`~`08.png`를 교체할 수 있다. 원본 비율은 유지된다.

```sh
python3 -m pip install pillow playwright
python3 -m playwright install chromium
python3 tools/store/build_apple_onestore.py
```

캡처 교체 후에도 자동으로 플랫폼 검증 완료라고 표시하지 않는다. 최종 빌드 UI/안전 영역/상점별 입력 슬롯을 확인한다. 앱이나 콘솔에는 자동 업로드하지 않는다.

## 등록 위치와 규격 출처

- Apple App Store Connect → 해당 버전 → 미리보기 및 스크린샷. iPhone medium/large 및 iPad 13형 세트를 대응 슬롯에 넣는다. 아이콘은 Xcode AppIcon에도 기존 승인본이 적용되어 있다.
- ONEconsole → 상품 → 상세정보 → 대표 아이콘·스크린샷. 8장 전체를 순서대로 넣는다. 720×1280은 호환용 출력이며 콘솔의 현재 해상도/용량 제한을 마지막으로 확인한다. 선택형 그래픽 슬롯의 규격은 공개 안내의 첨부파일에 있어 이 패키지에서 추측해 만들지 않았다.
- [Apple 스크린샷 규격](https://developer.apple.com/help/app-store-connect/reference/app-information/screenshot-specifications): 기기별 최대 10장, 알파 없는 이미지.
- [Apple 화면 내용 원칙](https://developer.apple.com/help/app-review/guideline-reference/2-3-3-screenshots/)
- [원스토어 FAQ](https://onestore-dev.gitbook.io/dev/help/faq/apps): 최소 2장, 최대 8장.
- [원스토어 이미지 가이드](https://onestore-dev.gitbook.io/dev/tools/icon-guide)

문구/배치는 `layouts` HTML과 `tools/store/build_apple_onestore.py`에서 수정한다. 픽셀 폰트는 Neo둥근모이며 OFL 라이선스를 `sources`에 포함한다.
