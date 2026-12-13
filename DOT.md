# MacBook / iPhone 인계 — 2026-12-13

## 홍보 영상 v6 — 보스 레이드 전체 성 / 포탄 실제 명중

최신 가로본은 `content/store/ko-KR/service-launch-v2/videos/google/gameplay-1920x1080-dynamic-v6.mp4`다. 마지막 9초를 교체했다. 성 안 동료 24명의 실제 투사체 공격은 12초 원본을 6초로 줄인 2배속이며, 마지막 3초는 실제 그리핀 복합포의 미사일·포탄 비행·최종 명중·피해 숫자와 보스 체력 감소를 정상 배속으로 보여 준다. 준비된 최고 6성 검/최대 망치·포탑 강화와 동료 구매 코인을 사용하는 격리 촬영이다. 숫자/피해/체력 바를 편집으로 만들지 않는다. `videos/layout-v6/README.md`와 `videos/sources/v6/proof.json`을 읽는다. 도구는 `tools/store/build_promo_v6.py`다. 일반 게임 화면·밸런스를 바꾼 것이 아니며 Apple은 실제 iOS 촬영이 여전히 필요하다.

## 홍보 영상 v5 — 장면별 아트 / 자막 정합

최신 가로 검토본은 `content/store/ko-KR/service-launch-v2/videos/google/gameplay-1920x1080-dynamic-v5.mp4`다. 원경을 조용하게 낮추고 장비 제작·증축·성 대 성 공성전의 주변 아트를 별도로 사용한다. 실제 공성전은 동료 12명을 배치한 격리 촬영으로 교체한다. 주변 아트의 성 안 병사 교전과 실제 성 앞 진형 전투를 혼동하지 않는다. 자세한 출처와 재현은 `videos/layout-v5/README.md`, 대표 컷은 `layout-v5/layout-samples.png`다. 일반 공격에 포격 문구를 붙이던 부분을 제거했다. 아래 v4/v3는 이전 편집이다.

## 홍보 영상 v4 — 가변 구도 우선

현재 가로 홍보 검토본은 `content/store/ko-KR/service-launch-v2/videos/google/gameplay-1920x1080-dynamic-v4.mp4`다. 금색 프레임을 제거하고 전체 세로 화면의 좌우 배치, 장비 확대, 성 증축, 전투·포격·레이드 전체 화면을 9컷/30초로 편집했다. 샘플은 `videos/layout-v4/layout-samples.png`, 재생성은 `python tools/store/build_promo_dynamic.py`다. 주변 배경만 승인 구도의 생성 홍보 아트이며 실제 게임 부분은 기존 네이티브 촬영본이다. v3 및 Apple 검토본은 보존하며, Apple은 여전히 실제 iOS 촬영 교체가 필요하다.

## 홍보 영상 v3 정정

현재 홍보본은 중앙 세로 플레이 + 양옆의 상황별 게임 아트 + 별도 굵은 홍보 문구를 사용하는 **30초** 편집이다. 기본 편집 도구는 `tools/store/build_promo_30.py`, 샘플은 `content/store/ko-KR/service-launch-v2/videos/layout-v3/layout-samples.png`다. 아래의 90초 안내는 원본 촬영과 이전 편집을 설명한다. 기본 드래곤은 원본 CMF 43이며 몸통/목 3개/머리의 다섯 파트를 유지한다. 기본 색상 촬영 설정은 지역 블루 변종을 만드는 makeLook 경로와 구분했다. 성장 촬영의 전체 성 보기에서는 레일·인물도 함께 이동하고 하단 메뉴와 겹치지 않도록 기존 월드 전용 보기를 사용한다. 모두 촬영용 격리 계정이며 실제 iOS 기기 검증은 별도다.

## 추가 홍보 이미지와 영상

`content/store/ko-KR/service-launch-v2/영상_이미지_구성.md`를 먼저 읽는다. 이미지 수는 Google 휴대전화 8장, Apple iPhone/iPad 각각 10장으로 확대했다. 아래의 이전 4장 안내보다 이 수량이 우선한다. 영상은 1:1.67의 온전한 게임 화면을 사용한 세로·가로 편집본과 30초 Apple 검토본이다. 로비 모든 방의 공사 → 증축 완성 → 큰 성 공개를 마지막 성까지 반복하는 시간 압축 장면을 포함한다. 실제 시간/자연 획득/실제 유저 대전의 증거로 소개하지 않는다.

Windows 촬영은 Apple 제출 인증이 아니다. Mac에서 `CS_HIDE_DEBUG=1`로 개발 표시를 숨긴 실제 iOS 화면을 촬영하고, 같은 편집 순서로 교체한다. 실제 게임 버튼을 지우지 않는다. 녹화와 인코딩은 한 번에 하나씩 실행한다. Google은 YouTube URL 하나를 등록하므로 가로 또는 세로 하나를 선택한다.

실제 iPhone을 연결해 QuickTime Player의 새 동영상 녹화에서 해당 iPhone을 선택해 촬영한다. Xcode 실행은 Scheme → Run → Arguments → Environment Variables에 `CS_HIDE_DEBUG=1`을 넣는다. 편집한 15~30초 소스를 `python3 tools/store/import_ios_store_video.py --iphone <영상.mov> --ipad <영상.mov>`로 변환하면 `videos/apple/*-IOS.mp4`와 출처 해시가 나온다. iPad 입력은 실제 iPad 영상으로 준비한다. 변환은 iOS 빌드·서명·기기 검증을 대신하지 않는다.

이 문서를 Mac의 터미널 Codex에서 명시적으로 읽고 이어서 진행한다. 저장소 규칙은 먼저 `AGENTS.md`를 따른다. Windows에서 한 빌드/QA를 Apple SDK 빌드·서명·실기기 성공으로 간주하지 않는다.

## 2026-12-13 이미지와 게임 수정 인계

- 등록용 이미지의 기준 폴더는 `content/store/ko-KR/service-launch-v2/`다. **그 안의 README.md를 먼저 읽는다.** Google 아이콘/피처 그래픽/휴대폰 4장과 Apple 아이콘/iPhone 4장/iPad 4장, 실제 게임 캡처 원본, HTML 문구 원본, 폰트 라이선스, 검증 도구를 함께 커밋했다.
- 승인 V24 사자 부조 성 아이콘을 Android와 iOS AppIcon에도 설치했다. 예전 `pixel-launch-v1`은 이전 자료이므로 최종 등록 이미지와 섞지 않는다.
- 현재 게임 캡처는 Windows 네이티브 렌더러의 명시적 격리 fixture다. 실제 iOS 빌드 캡처나 실기기 인증으로 표시하지 않는다. Mac에서 최종 iPhone/iPad 4장씩을 가져와 `tools/store/build_store_release.py --ios-captures <폴더> --ipad-captures <폴더>`로 교체하고 `validate_store_release.py --submission apple`로 검사한다. 상세 명령은 이미지 폴더 README에 있다.
- 최근 수정: 30회 순차 출석, 첫 저장소 폴더 생성/거리 설정 null 방어, 전투 배우 +8px와 같은 열 동료 간격/버리기 상자, 동료 호출 지연과 성장 공격력 갱신, 누적 연타 숫자, 실제 아이콘 연결, 화염방사와 에어헌트 실명중 수정. 스킬 검증은 329개 상황/434회 동작, 별도 렌더링 19개 사례/78캡처를 통과했다. 재생 방법은 `docs/QA_스킬_검증.md`다.
- App Store 심사 제출은 아직 하지 않았다. 이미지 파일 완성과 iOS SDK 빌드·서명·결제 연결·안전 영역 QA는 구분한다. 구매 어댑터 stub 및 광고 플랫폼 차이에 대한 아래 인계도 유지한다.

## 받을 브랜치

- 저장소: `https://github.com/caidoz/cs.git`
- 브랜치: `feature/portrait-lobby-battle-redesign`
- 이번 인계 문서와 변경을 함께 커밋/푸시한다. 실제 수신한 커밋은 `git log -1 --oneline`으로 확인한다.

기존 Mac 작업 폴더에서 변경을 먼저 확인한다. 로컬 수정이 있다면 보존한 뒤 갱신하며 `reset --hard`, `clean -fd`로 지우지 않는다.

```sh
cd /내/Mac의/cs
git status --short
git fetch origin
git switch feature/portrait-lobby-battle-redesign
git pull --ff-only origin feature/portrait-lobby-battle-redesign
codex
```

아직 복제하지 않았다면:

```sh
git clone --branch feature/portrait-lobby-battle-redesign --single-branch https://github.com/caidoz/cs.git
cd cs
codex
```

### Codex에 붙여 넣을 요청

> AGENTS.md와 DOT.md를 먼저 읽어줘. Windows에서 인계한 최신 변경을 보존하면서 Mac/Xcode에서 iPhone 실기기 빌드와 설치까지 진행해줘. cocos2d 엔진과 외부 라이브러리의 존재/버전을 먼저 확인하고, prepare_engine.py와 Apple TLS 패치를 적용한 뒤 실제 Apple SDK 기기 빌드 오류를 해결해줘. 서명은 기존 Bundle ID와 올바른 Apple Team을 유지해 확인하고, 승인 목록 밖 리소스를 앱에 섞지 마. 이미 배포된 운영 서버/DB를 초기화하거나 다시 배포할 필요는 없어. 완료한 검사와 미확인 실기기 항목을 구분해서 기록해줘.

다른 컴퓨터의 기존 대화 세션에 의존하지 않고 Git의 코드·이 문서·QA 문서로 문맥을 전달한다. `DOT.md`는 Codex가 자동으로 읽는 파일명이 아니므로 위 요청처럼 읽으라고 명시한다. 프로젝트의 `AGENTS.md`는 기본 지침 파일이다.

## 엔진/의존성 — 가장 먼저 확인

- 이 프로젝트의 엔진은 **Cocos2d-x 3.17.2**, 경로는 저장소 루트의 `cocos2d/`다.
- `.gitignore` 때문에 엔진과 외부 바이너리는 이 push에 포함되지 않는다. 기존 Mac 작업 폴더에 준비한 엔진/라이브러리는 그대로 보존한다.
- 새 clone에 엔진이 없다면 동일 3.17.2 엔진과 필요한 외부 의존성을 별도로 준비해야 한다. `git clone`만으로 Xcode 빌드 준비가 끝났다고 보지 않는다. 최소 `cocos2d/build/cocos2d_libs.xcodeproj/project.pbxproj`가 존재해야 한다.
- 무관한 최신 엔진으로 교체하거나 외부 정적 라이브러리의 기기/시뮬레이터 플랫폼을 CPU arm64만 보고 같다고 판단하지 않는다. 공급 라이브러리의 arm64 시뮬레이터 지원은 별도 확인이 필요하므로 **우선 실제 iPhone용 iphoneos 빌드**를 사용한다.

## Mac에서 먼저 할 검사

전체 Xcode와 명령행 도구가 설치/선택된 상태에서 저장소 루트에서 실행한다.

```sh
xcodebuild -version
python3 tools/ios/prepare_engine.py --write
python3 tools/store/apply_apple_tls_fix.py
python3 tools/ios/project_audit.py
python3 tools/ios/webview_audit.py
python3 tools/assets/runtime_assets.py check
sh tools/ios/build.sh --device
```

`build.sh --device`는 `iphoneos`, `cs-mobile`, Debug, `CODE_SIGNING_ALLOWED=NO`를 사용하는 **서명 없는 빌드 검사**다. 이것만으로 iPhone에 설치되는 것은 아니다. 결과는 `output/ios-native/iphoneos/`에 생성한다. WebView/TLS 패치는 Git에서 제외된 엔진에 적용하는 재현 가능한 스크립트이며, 검증을 통과한 Windows 엔진 폴더가 Mac으로 자동 전달된다고 가정하지 않는다.

## 실제 iPhone에 설치

```sh
open proj.ios_mac/cs.xcodeproj
```

1. Scheme을 **`cs-mobile`**로 선택한다.
2. iPhone을 연결하고 Xcode의 실행 대상으로 해당 iPhone을 선택한다. 기기 신뢰/개발자 모드 등 Xcode가 요구하는 준비를 완료한다.
3. Xcode의 Apple Account와 Signing & Capabilities에서 실제 사용 가능한 Team과 개발 서명을 확인한다. 현재 Bundle ID는 **`kr.bigpixel.cs`**다. 기존 앱과 다른 ID나 Team으로 무작정 바꾸지 않는다.
4. **Product → Run**으로 서명된 앱을 빌드/설치한다. 프로비저닝 또는 기기 등록이 필요하면 Xcode에서 처리한다. Windows 실행 파일이나 서명 없는 `.app`을 iPhone에 복사해서 설치하는 방식이 아니다.
5. 새 iOS 컴파일/링크 오류가 있으면 첫 실패부터 해결하고 실제 수정 내용을 커밋한다. 빌드 로그만으로 기기에서 정상 실행된 것으로 기록하지 않는다.

Apple 공식 안내: https://developer.apple.com/documentation/xcode/running-your-app-on-simulated-or-physical-devices

## 이번 작업의 주요 변경

- 튜토리얼을 NPC/세바스찬 대화 대신 실제 게임 위의 직접 안내로 변경. 큰 글자·튜토리얼 전용 흐르는 외곽선/안내판, 덜 어두운 스포트라이트, 장비 장착 후 수치 반응, 실제 공사 대기/완료 연출을 유지한다. 신규 요소별 안내도 유지한다.
- 프롤로그는 낡은 이동 성에 의지해 두려워도 생존 물자를 찾는 흐름이다. 초기부터 약탈 성주처럼 말하지 않는다. 레일 아래 한 칸을 줄이되 캐릭터가 성 앞으로 내려오는 공간을 유지한다.
- 상자별 보상 수/등급 규칙, 첫 보상·일일 무료 상자, 지역 클리어 조각 지급을 검증/정리했다. 이미 지급된 보상을 연출에서 다시 지급하지 않는다.
- 건설용 망치/톱/먼지, 포 충전·권양기·레이저 지속음, 서정적인 로비 BGM, 동료 투사체 톤, 점검 화면·시작 이벤트 팝업을 반영했다. **iOS용 m4a/wav 최종 파일과 승인 목록**도 함께 받는다.
- 닉네임은 지원 글자·숫자·`_ . -`로 2~15자, 공백·이모지 제외. 이름은 서버 확인 후 필수 등록한다. 서버에 연결할 수 없으면 입력창 대신 공용 재시도 창을 띄운다. 무조건 이름 창을 열거나 로컬 임시 이름으로 필수 등록을 우회하지 않는다.
- 장비/성/히어로/전투 상태·밸런스와 관련된 함께 진행한 수정·회귀 검사는 `docs/qa-bug-report.md`, `docs/기획_전투_상태이상.md`, `docs/기획_일반전투_복수적.md`를 확인한다.
- 56개 퍼널 관측, 계정/하루 묶음 저장, 60초 배치, 읽기 전용 관리자 대시보드를 추가했다. 운영 데이터와 QA 예시를 섞지 않는다. 상세는 `docs/기획_퍼널.md`, `docs/관리자_대시보드.md`다.

## 서버 상태 — 다시 배포할 필요 없음

- **2026-12-12 16:33 KST 운영 반영 완료**, DB schema **21**.
- 주소: `https://api.bigpixel.kr/admin/`.
- 관리자 아이디 `admin`, 기존 서버 관리자 비밀번호 사용. 비밀번호/SSH 키/계정 토큰은 Git과 이 문서에 넣지 않는다.
- 리텐션: **활동·리텐션**, ARPU·ARPPU: **상점·결제**.
- 관리자 HTML과 KPI/퍼널/수집 상태는 인증 후 실제 HTTPS 200, 인증 전 401을 확인했다. `/healthz`, `/v1/status` 정상이다.
- 로컬 Debug/VS는 운영 퍼널 집계 제외다. 정식 클라이언트 관측이 도달하기 전 신규 퍼널이 비어 있을 수 있으며, 과거 행동을 생성해 채우지 않는다.
- Windows의 마지막 연결 오류는 실행 중인 VS 프로젝트가 `CS_DEBUG_LOCAL_SAVE=1`의 예전 설정을 유지한 것이 원인이었다. 열린 VC 프로젝트 설정까지 수정했고 기존 로컬 저장은 보존했다. 이 Windows 전용 환경 변수를 Mac에 설정하지 않는다.

## iPhone에서 확인할 것

- 게스트 로그인/서버 연결 → 프롤로그 → 이름 등록 → 룰렛·합성·공격·상자·대포 안내.
- 한글/일본어 등 실제 IME 입력, 키보드 겹침, 이름 등록 재시도와 입력 보존.
- 노치/안전 영역·팝업·튜토리얼 터치 영역, 글자 크기와 윤곽선, 성 하차/전면 공간.
- 장비 장착 수치 반응, 3초 첫 공사, 망치/톱/먼지·효과음, 완공 카메라/효과.
- iOS BGM/충전·발사·지속음, 음소거 독립성, 앱 백그라운드/복귀와 저장 유지.
- 신규 요소/히어로 안내, 시작 팝업 순서, 실제 점검/네트워크 상태와 일반 게임의 입력 차단.

기존 iOS 결제 어댑터 스텁과 광고 플랫폼 차이, 시뮬레이터 라이브러리 준비는 실기기 일반 플레이 성공과 별도 항목이다. 해결했다고 가정하지 않는다. 개발 빌드 설치 성공과 App Store 제출 가능 판정을 구분한다.

## 여기서 완료한 검증과 남은 경계

- Windows Debug 빌드와 실제 Core 입력 기반 관련 회귀 검사.
- 승인 리소스 1,450개(약 197.2 MiB), iOS 프로젝트 그래프/WebKit 정적 검사와 사전 검사.
- 큐/카탈로그/Go 테스트, 실제 격리 MariaDB 동시성·관리자 인증/캐시 검사, 실제 Chromium PC/모바일 관리자 화면 검사.
- **아직 이 Windows 환경에서 수행하지 못한 것:** Apple SDK 실제 빌드/링크, iOS 서명, 실제 iPhone 설치·실행·IME/안전 영역 검사.

Codex 공식 문서: https://developers.openai.com/codex/cli/ , https://developers.openai.com/codex/guides/agents-md/
