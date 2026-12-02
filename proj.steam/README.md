# Castle Survivor · Steam PC 작업 경로

현재 결과물은 **Windows x86 Release 기반 PC 미리보기**입니다. 기존 Windows/모바일 빌드와 출력 폴더를 분리했습니다. 현재 Cocos2d-x 및 외부 DLL이 x86이므로 x64라고 표시하거나 임의로 혼합하지 않습니다.

## 폴더

```text
proj.steam/
  SteamBuild.props             # 기존 프로젝트에 opt-in으로 추가하는 PC 프로필
  steam-config.example.json    # 실제 App ID / Depot ID 입력 전의 예제
  scripts/*.vdf.in             # SteamPipe Preview 빌드 템플릿
  runtime/win32/uv.dll         # 디버그 CRT 의존성을 제거한 동일 버전 libuv
  runtime/win32/LICENSE-libuv.txt
tools/steam/
  build.ps1                   # Windows Release 빌드
  build_libuv.ps1             # 공식 소스의 고정 리비전으로 DLL 재현
  package.py                  # PE 의존성 + 허용 리소스만 패키징
  smoke_test.py               # 다른 작업 폴더에서 패키지 실행/입력 검증
  make_vdf.py                 # SteamPipe 설정 생성, 업로드하지 않음
  render_mockup.py            # 기존 아트로 PC 화면 시안 구성
  verify_mockup.py            # 시안 화면과 상호작용 검증
output/steam/                 # 실행 파일, 중간 결과, 검증 로그, 시안, 로컬 패키지
```

## 빌드와 로컬 실행

Visual Studio 2022의 Desktop C++ 도구와 CMake 도구가 필요합니다. 현재 엔진의 Release 라이브러리는 `proj.win32/Release.win32`에서 참조합니다. 게임의 오브젝트와 실행 파일은 별도 `output/steam/build/win32`에 생성됩니다.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tools/steam/build.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File tools/steam/build_libuv.ps1
python tools/steam/package.py --output output/steam/packages/windows-x86-local
python tools/steam/smoke_test.py output/steam/packages/windows-x86-local
```

패키지 안의 `CastleSurvivor.exe`를 실행합니다. 바로가기나 다른 작업 폴더에서 시작해도 EXE 옆 `Resources`를 찾습니다. 게임 저장은 Cocos의 사용자 쓰기 폴더를 사용하며, 개발용 `cs.exe`와 실행 파일 이름을 분리합니다. 테스트는 별도 저장 경로를 강제하므로 기존 플레이어 데이터를 읽거나 초기화하지 않습니다.

게임은 1280×720의 크기 조절 가능한 PC 창에서 시작합니다. **현재 네이티브 화면은 기존 640×850 논리 화면을 중앙에 보존하는 호환 배치**입니다. 가로형 전장/그리드 재배치는 `content/steam/pc-layout.html`의 시안이며 아직 실제 플레이 화면으로 교체하지 않았습니다. 세로 UI를 가로로 늘려 찌그러뜨리거나 아래쪽 그리드를 잘라내지 않습니다.

PC 프로필은 개발 메뉴와 타이틀 Reset 버튼을 숨깁니다. 내부 `GAMEDEBUG` 이름에는 현재 성의 공통 렌더러까지 묶여 있어 이 매크로 자체를 제거하지 않습니다. 이를 정리하지 않은 상태에서 "디버그 코드 완전 제거"로 표기하지 않습니다. 게임 로직/저장 데이터는 모바일과 공유합니다.

## 패키징 원칙

- EXE와 DLL은 x86 PE를 검사합니다. DLL은 실제 import 목록을 따라 필요한 것만 복사합니다.
- 원래 제공된 `uv.dll`의 `vcruntime140d.dll` / `ucrtbased.dll` 의존성이 확인되어, 엔진 헤더와 같은 libuv 1.23.1을 공식 리비전 `d2282b3d67821dc53c907c2155fa8c5c6ce25180`에서 Release로 재빌드했습니다. 다른 플랫폼용 엔진 DLL은 변경하지 않았습니다.
- `content/runtime-assets.json`의 허용 리소스만 `Resources`로 스테이징합니다. 소스, 저장 파일, 로그, PDB/OBJ, 테스트용 `steam_appid.txt`는 제외합니다.
- 패키지 파일 해시와 빌드 정보는 디포 밖의 형제 `.manifest.json`, `.build-info.json`에 둡니다. `licenses`의 제3자 고지는 배포에 포함합니다.
- 새 패키지 경로만 사용합니다. 기존 디포를 재귀 삭제하거나 덮어쓰지 않습니다.

## Steamworks 연결

실제 App ID와 Windows Depot ID가 정해지면 예제 설정을 `proj.steam/steam-config.local.json`으로 복사해 입력합니다. 예제의 `0`은 업로드 가능한 ID가 아니며 생성기가 이를 거부합니다.

```powershell
python tools/steam/make_vdf.py --config proj.steam/steam-config.local.json --content output/steam/packages/windows-x86-local --output output/steam/steampipe
```

생성되는 AppBuild는 `Preview=1`이고 `SetLive`가 없습니다. 이 작업에서는 Steam 로그인, 업로드, 브랜치 공개를 수행하지 않습니다. 실제 업로드는 Steamworks SDK ContentBuilder와 파트너 계정에서 진행합니다.

Steamworks 설정에 등록할 기본 실행 파일은 `CastleSurvivor.exe`, OS는 Windows, 현재 아키텍처는 32-bit입니다. 필요한 VC++ 재배포 패키지는 Steamworks의 Common Redistributables에서 설정합니다. 시스템 폴더에서 임의의 CRT DLL을 복사해 배포하지 않습니다.

Steam API SDK 연동은 아직 하지 않았습니다. Steam 로그인/SteamID별 계정 연결, 구매 영수증, 도전과제 및 Cloud 저장 동기화는 App ID 확정 후 별도 연결이 필요합니다. 현재 모바일 상품/에너지/광고 정책을 Steam 상품으로 자동 전환했다고 간주하지 않습니다. Auto-Cloud에 개발/로컬 서버 DB 폴더 전체를 등록하지 않습니다.

공식 근거:
- SDK와 선택적 기능: https://partner.steamgames.com/doc/sdk
- SteamPipe 및 업로드: https://partner.steamgames.com/doc/sdk/uploading
- 개발용 App ID 파일 제외: https://partner.steamgames.com/doc/sdk/api
- 공통 재배포 패키지: https://partner.steamgames.com/doc/features/common_redist
- 저장 동기화 설정: https://partner.steamgames.com/doc/features/cloud
- libuv 원본: https://github.com/libuv/libuv/tree/v1.23.1

## PC 화면 시안

`python tools/steam/render_mockup.py`로 `output/steam/pc-layout-sample.html`을 생성합니다. 캐릭터/성/배경/화폐/카드 배경/픽셀 폰트는 현재 리소스를 재사용합니다. 렌더러가 읽는 네이티브 몬스터 검수 캡처는 `output/raid-monster-audit/monster-003.png`, `monster-004.png`입니다. 시안에만 쓰는 자르기/축소 결과는 빌드 리소스로 추가하지 않습니다.

- **상단 전투·하단 조작** (추천): 전투 중 메뉴 레일을 숨겨 전장을 가로 전체로 채우고, 아래 별도 띠에 8×2 그리드와 룰렛·공격을 모읍니다. 전투 장면과 조작계가 서로 겹치지 않습니다.
- **전투·우측 조작**: 전투 중 메뉴 레일을 숨기고, 넓은 전장 오른쪽 독립 패널에 4×4 그리드·룰렛·공격을 배치합니다.
- 로비는 성/동료 장면, 오른쪽 목표와 출석/패스/공성/보스 진입, 하단 독립 전투·원정 버튼으로 정리합니다.
- 일반 전투·공성전·보스레이드 상태 전환과 모의 공격/룰렛을 눌러볼 수 있습니다. 안내된 키 조작과 실제 드래그 합성은 시안의 제안이며 네이티브 PC 입력 구현 완료를 뜻하지 않습니다.

네이티브 가로 레이아웃, 키보드 단축키/패드, Steam Overlay/도전과제 등은 이 초기 폴더/패키징 단계와 구분합니다.
