# 플레이 영상

## 최신 가로 검토본 — 30초 v6

`google/gameplay-1920x1080-dynamic-v6.mp4`가 우선이다. 성 전체와 방에 배치된 동료 24명의 실제 보스 공격을 2배속으로 보여 준 뒤, 포탄 발사부터 명중과 실제 피해/보스 HP 감소까지 정상 배속으로 이어 간다. `layout-v6/README.md`에 격리 촬영 조건과 재편집 방법, `sources/v6/proof.json`에 실제 명중 기록이 있다. 아래 v5 이하 문서는 이전 편집이다. Apple DRAFT는 실제 iOS 촬영으로 교체해야 한다.

## 최신 가로 검토본 — 30초 v5

`google/gameplay-1920x1080-dynamic-v5.mp4`가 우선이다. 조용한 원경과 장면별 3종 홍보 아트를 사용한다. 공성전은 진입 후 촬영용 진형에 동료 12명을 배치해 네이티브 공격을 다시 촬영했다. 실제 동료는 성 앞에서 공격하며, 성 안 병사들의 교전은 주변 홍보 아트다. `layout-v5/README.md`에 출처와 재편집 방법, `layout-v5/layout-samples.png`에 9컷 샘플을 보관한다. 공격 장면에 포격 자막을 붙이던 부분도 제거했다. Apple DRAFT는 별도이며 실제 iOS 촬영 교체가 필요하다.

## 현재 가로 검토본 — 30초 v4

`google/gameplay-1920x1080-dynamic-v4.mp4`를 우선 확인한다. 고정 중앙 프레임을 없애고 9컷으로 좌우 전체 화면, 무기 확대, 성 증축, 전투·포격·보스 확대를 교차한다. `layout-v4/layout-samples.png`에서 여섯 대표 구도를 볼 수 있다. 원본 게임 영상을 늘이거나 새 액션을 생성하지 않고 영역을 잘라 확대한다. 성 증축 영역은 레일과 캐릭터가 포함되도록 유지한다. 배경 아트는 승인된 시안에서 생성한 홍보용 아트이며 인게임 화면과 구분된다.

재생성: `python tools/store/build_promo_dynamic.py`. 기존 `sources/native-30.mp4`와 검증된 30초 음원을 사용한다. 결과의 900프레임/30초/1920×1080과 전체 디코딩을 확인하고 `layout-v4/manifest.json`에 해시와 컷 구성을 기록한다. v3 세로본과 Apple DRAFT는 변경하지 않는다. 실제 유저 대전이나 정상 성장 시간의 증거로 사용하지 않는다.

## 현재 선택본 — 30초 v3

`google/gameplay-1920x1080.mp4`는 중앙에 온전한 1:1.67 플레이 화면을 두고 양옆에 실제 성·영웅·적 군단 아트와 별도 홍보 문구를 배치한 30초 광고다. 중복된 확대 플레이 창은 사용하지 않는다. 세로본과 Apple 검토본도 30초로 맞춘다. 아래의 이전 90초 안내는 촬영 소스와 v2 편집 이력이다.

순서는 합성 5초 → 성장 전투 6초 → 성의 방 공사와 증축 8초 → 공성전 5초 → 보스 레이드 6초다. 모든 성 단계의 방 공사와 증축은 시간을 압축한 편집이며, 정상 획득 속도를 뜻하지 않는다. 성장 촬영에서는 성만 옮기지 않고 레일과 인물까지 같은 카메라로 이동하며 기존 월드 전용 보기를 사용한다.

드래곤은 `BahamutReady`/`BahamutNeckMove`에 맞춘 목 3개와 머리 1개다. 사이를 메우던 추가 목 조각을 제거하고 원본 -10 X 부착 계산을 복구했다. 홍보용 보스는 기본 NPC/CMF 43을 사용한다. 실제 게임의 별도 블루 변종이나 지역 선택 규칙을 삭제한 것이 아니다.

레이아웃 샘플은 `layout-v3/layout-samples.png`, 편집 도구는 `tools/store/build_promo_30.py`다. `build_store_video.py`도 기본 실행은 이 30초 도구로 연결하며, 이전 90초 편집은 `--legacy-90`으로만 실행한다. 영상 밖 문구는 Pretendard Bold, 실제 플레이 UI는 기존 글꼴을 유지한다. 폰트의 OFL 라이선스를 함께 보관한다.

```sh
python tools/store/sample_promo_layout.py
python tools/store/build_promo_30.py
```

실제 게임 렌더러로 만든 홍보 편집본이다. 인게임 일러스트를 새로 그리지 않고 캐릭터·장비·성·대포·몬스터를 그대로 사용한다. 디버그 버튼, FPS, QA 안내, Windows 창 테두리는 제외한다.

## 파일

- `google/gameplay-1920x1080.mp4`: 가로 홍보 편집본. 온전한 세로 플레이 화면 옆에 문구와 같은 프레임의 합성/전투/건설 확대 화면을 배치한다. 확대임을 표시하며 게임 자체가 가로 모드를 지원한다는 뜻이 아니다.
- `google/gameplay-1080x1920.mp4`: 세로 홍보 편집본. 게임 화면은 640×1068의 비율을 유지한다.
- `apple/app-preview-iphone-886x1920-DRAFT.mp4`: 30초 미리보기 검토본.
- `apple/app-preview-ipad-1200x1600-DRAFT.mp4`: 같은 편집을 담은 iPad 규격 검토본. 현재 소스는 전화 레이아웃이므로 실제 iPad 촬영으로 바꾼다.
- `review/*-poster.png`: 영상 확인용 정지 이미지. 스토어 스크린샷으로 등록하지 않는다.

90초 전체 영상의 순서: 최고 단계 검 합성 → 약 10단계의 전투 성장 → 로비 방 공사와 성 증축 반복 → 공성전 → 보스 레이드. Apple은 같은 흐름을 30초로 압축한다. 실제 시간보다 빠른 성장 장면이며 정상 획득 속도의 증거가 아니다.

## 녹화와 재생성

Windows 최신 Debug 실행 파일을 빌드한 뒤 저장소 루트에서 실행한다. 녹화와 다른 렌더링 작업을 동시에 실행하지 않는다.

```sh
python tools/store/record_store_gameplay.py --profile phone
python tools/store/remix_store_audio.py
python tools/store/build_store_video.py
```

필요 도구는 Python, numpy, Pillow, ffmpeg/ffprobe다. `.gitignore`로 중간 인코딩 조각은 제외하고 최종 MP4·소스 MP4/FLAC·타임라인·이벤트 기록·검토 포스터를 보관한다. `manifest.json`의 파일 규격과 출처를 확인한다.

촬영 중인 게임만 낮은 우선순위와 CPU 두 개로 제한한다. 실제 사용 중인 게임이나 Visual Studio는 종료하지 않는다. 검증된 이전 구간을 재사용하려면 `--resume-work <출력폴더> --start-frame 240`처럼 컷 경계에서 이어 붙인다. 혼합 구간은 모두 실제 네이티브 캡처이며 서로 다른 시간의 성장을 연결한 편집이다.

촬영용 격리 계정에서 재료, 영웅 해금 확인 상태와 공사 전제 조건을 준비한다. 최고 검 합성은 28칸의 촬영용 진형을 사용하며 계정의 유료 32칸 권리를 부여하지 않는다. 방 공사는 순차적으로 보여주고 기존 완성 연출로 다음 성을 공개한다. 공성전 상대는 연습 AI다. 실제 이용자와 싸운 영상으로 표시하지 않는다.

음원은 기존 게임 BGM의 장면별 편집과 실제 효과음 요청 로그의 믹스다. 장면별 음악은 0.75초 교차 페이드하고, 효과음은 기록된 프레임에 맞춘다. 마이크나 다른 앱의 소리는 녹음하지 않는다. 최종 파일은 H.264/AAC, 30fps, 스테레오 48kHz다.

## Mac / iOS

Windows 캡처는 실제 iOS 캡처가 아니다. `DRAFT` 파일을 그대로 제출 완료로 처리하지 않는다. `DOT.md`를 읽고 실제 Apple SDK 빌드·서명·실행을 확인한 뒤 iPhone과 iPad에서 같은 장면을 녹화한다. `CS_HIDE_DEBUG=1`은 개발 표시만 숨긴다. 실제 게임 버튼을 지우거나 게임에 없는 UI를 추가하지 않는다.

App Store 미리보기는 15~30초이므로 전체 90초 영상을 그대로 업로드하지 않는다. iOS 촬영본으로 교체한 30초 파일을 쓴다. Google 등록 정보에는 YouTube URL 하나만 넣는다. 가로·세로 중 하나를 공개 또는 일부 공개로 업로드하고 임베드 허용/광고 해제를 확인한다. 이 저장소의 도구는 스토어·YouTube에 게시하지 않는다.

실제 iOS 영상을 15~30초로 편집한 뒤 Mac에서 규격 변환한다:

```sh
brew install ffmpeg
python3 tools/store/import_ios_store_video.py --iphone ~/Desktop/iphone-preview.mov --ipad ~/Desktop/ipad-preview.mov
```

`apple/*-IOS.mp4`가 새 출력이다. 원본 영상은 건드리지 않고 해시와 변환 기록을 `ios-import.json`에 남긴다. `DRAFT`와 구분해 실제 iOS 출력을 선택한다. 변환 도구가 촬영 기기나 SDK 빌드를 자동 인증하지는 않는다.
