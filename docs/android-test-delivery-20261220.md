# 갤럭시 테스트 설치

최근 갤럭시의 ARM64 환경, Android 7.0(API 24) 이상을 대상으로 한다. 실제 연결 기기의 호환성·실행은 별도로 확인한다. 기존 계정 데이터나 앱을 삭제하지 않는다.

## 파일 생성

저장소의 Android SDK/NDK와 외부 업로드 서명키 설정을 사용한다. 키와 비밀번호를 배포 폴더에 복사하지 않는다.

```powershell
cd proj.android
.\gradlew.bat :cs:assembleRelease -PCS_STANDALONE_APK=true --console=plain
cd ..
python tools/store/package_android_test.py --apk proj.android/app/build/outputs/apk/release/cs-release.apk --output output/android-test-20261220
```

단독 APK 옵션은 승인된 `content/runtime-assets.json`의 리소스를 APK 내부에 넣는다. Google Play 기본 빌드의 install-time asset pack 설정은 유지한다. 공통 ARM64 릴리스 최적화, R8 코드 축소, Android 리소스 축소와 네이티브 심볼 제거를 사용하며, 원본 그림·음원·폰트 품질과 게임 데이터를 바꾸지 않는다. 패키징 도구는 승인 리소스 전체의 바이트 일치, ABI와 디버그 정보 제외를 검사한다.

## USB 설치

1. 휴대폰에서 개발자 옵션과 USB 디버깅을 켜고 노트북에 연결한다.
2. 휴대폰에 표시되는 이 노트북의 디버깅 허용 요청을 확인한다.
3. 배포 폴더의 `install-usb.cmd`를 실행한다. 노트북에 Android SDK platform-tools가 필요하다.

스크립트는 `adb install -r`로 설치한 뒤 게임을 실행한다. 기기가 여러 대면 원하는 기기의 시리얼을 지정해 직접 설치한다. 서명 불일치 등으로 업데이트가 실패해도 기존 앱을 자동 삭제하지 않는다.

## 메신저 전달

`castle-galaxy-arm64.zip`을 파일로 전달하고, 휴대폰에서 내려받아 압축을 푼 뒤 APK를 설치한다. Android가 요청하는 설치 출처 허용은 사용자가 확인한다. ZIP에는 APK 하나만 들어 있다.

카카오톡 일반 파일 전송은 300MB 기준으로 준비한다. 톡클라우드 구독자는 카카오톡 26.7.0 이상에서 최대 1GB까지 채팅방으로 전송할 수 있다. [카카오 고객센터](https://cs.kakao.com/helps_html/1073209424)

## Google Play 테스트 링크

기본 asset-pack 배포 파일은 아래 명령으로 만든다. 단독 APK 옵션을 주지 않는다.

```powershell
cd proj.android
.\gradlew.bat :cs:bundleRelease --console=plain
```

Play Console 계정에서 [내부 앱 공유 업로드](https://play.google.com/apps/publish/internalappsharing)에 AAB 또는 APK를 업로드하면 설치 링크를 만들 수 있다. 내부 앱 공유는 일반 출시 심사 없이 빠르게 공유하는 경로이며 내부 테스트 트랙과는 별도다. 휴대폰의 Play 스토어에서 내부 앱 공유를 활성화해야 한다. 링크 유효기간과 다운로드 인원 등의 조건은 [Google 공식 도움말](https://support.google.com/googleplay/android-developer/answer/9844679?hl=ko)을 따른다.

이 작업 환경에는 Play Console에 업로드하는 연결 도구가 없다. 로컬 빌드나 서명 검증 성공을 콘솔 등록 또는 갤럭시 실기기 실행 성공으로 표시하지 않는다.
