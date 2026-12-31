> Superseded: native rendering and QA now target 60 FPS with one update per frame. Final measurements and same-account resume evidence: [qa-native-render-update-60fps-20261229.md](qa-native-render-update-60fps-20261229.md). The earlier 30 FPS findings below are retained as historical evidence.

# FPS 확인 — 2026-12-29

현재 환경에서 60FPS 유지가 확인되지 않았다. 실행 중인 연속 F2P의 QA 모드는 별도로 30FPS 제한을 사용한다. 계정, 실행 파일, 게임 코드, 플레이 진행은 변경하지 않았다.

## 측정 방법과 범위

- 기존 `tools/merge_roulette/profile_render.py`로 640×1408 고정 전투 덱 장면을 측정했다.
- 최초 90프레임 제외 후 각 240프레임의 실제 draw 진입 간격과 CPU 구간 시간을 수집했다.
- 현재 F2P와 동일한 v58 바이너리 및 일반 `cs.exe`를 각각 별도 프로세스로 실행했다. 프로파일 실행에는 `CS_QA_NATIVE_CLOCK`을 주지 않아 QA 30FPS 제한이 적용되지 않는다.
- 0/512는 계측 시작 전 텍스트 캐시 준비 개수다. 서로 다른 실행이므로 그 차이를 텍스트 캐시의 인과 효과로 해석하지 않는다.
- 기존 연속 플레이와 데스크톱 앱이 함께 실행된 환경이다. GPU present 간격을 직접 수집한 결과나 전체 전투/메뉴의 최악 조건 검증은 아니다.

| 실행 파일 / 캐시 | 평균 간격 | 환산 FPS | 최대 간격 | 시뮬레이션 | 월드 | HUD | 전투 덱 | 효과·컨트롤 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| v58 / 0 | 30.924ms | 32.34 | 76.427ms | 0.137ms | 2.283ms | 2.208ms | 10.532ms | 3.487ms |
| v58 / 512 | 35.427ms | 28.23 | 69.982ms | 0.164ms | 2.778ms | 2.659ms | 12.449ms | 4.159ms |
| 일반 / 0 | 34.148ms | 29.28 | 59.478ms | 0.154ms | 2.596ms | 2.624ms | 11.891ms | 3.957ms |
| 일반 / 512 | 30.353ms | 32.95 | 52.453ms | 0.143ms | 2.303ms | 2.319ms | 10.686ms | 3.605ms |

원본: `output/merge-performance/fps-v58-20261229-{0,512}/timing.txt`, `output/merge-performance/fps-normal-20261229-{0,512}/timing.txt`.

## 확인된 비용과 후속 조사 위치

60FPS 예산은 16.67ms다. 일반 실행의 계측 구간 합계만 약 19.1~21.2ms이며 전투 덱이 그중 약 56%다. 전투 계산보다 덱 표시 비용이 먼저 해결할 병목이다.

- `Classes/Func_MergeRoulette.cpp`, `profile.stamp(2)`~`profile.stamp(3)`: 바닥 칸, `run.preview(stats)`, 장비 카드, 연결선, 충돌 표시와 등급 효과를 포함하는 측정 구간. 아직 각각의 비용은 분리하지 않았다.
- 같은 파일의 `drawBlock`: 실제 footprint의 각 점유 칸마다 clip을 바꾸고 동일한 전체 `DrawIllustratedCardFrame`을 다시 호출한다. 칸 수에 따른 반복 비용을 줄일 우선 후보이며 단독 원인으로 확정한 것은 아니다.
- `drawCrewConnections`: 매 프레임 보드 문자열 생성 및 연결 표시 경로도 세부 계측 대상이다.
- 프레임 간격에서 위 CPU 합계를 뺀 약 11~14ms는 Core의 다른 처리, 엔진 렌더 제출, GPU/동기화, 스케줄링 등을 포함한다. GPU 병목으로 단정할 수 없다.

## 현재 연속 플레이의 제한

`tools/balance/qa_native_clock.h`의 `install()`은 실시간 테스트에 `setAnimationInterval(1.f/30.f)`를 적용한다. `FixedDirector::setDelta()` 역시 1/30초이며, 기존 빌드 기록은 화면 한 장당 네이티브 1/60 업데이트 두 번을 명시한다. 따라서 논리 업데이트 60Hz를 화면 60FPS로 보고해서는 안 된다. 이 제한은 위 별도 일반 렌더링 측정의 낮은 FPS를 설명하지는 않는다.

실행 중 계정의 clock-progress 읽기도 시도했으나 해당 관측 구간에 파일이 생성되지 않아 실제 라이브 FPS 값으로 사용하지 않았다. 현재 라이브 화면의 정확한 FPS는 이 기록에서 주장하지 않는다.

## 렌더링 수정 및 최종 재측정

사용자의 후속 수정 요청으로 다음을 적용했다.

- `drawBlock`의 점유 셀 클립을 같은 연속 사각형으로 병합한다. 원래 카드 좌표와 UV, 실제 비정형 footprint, 구멍, 회전을 유지한다.
- `CardSurface`의 기존 scanline 사각형을 동일한 순서의 단일 폴리곤으로 제출한다. 원래 모서리 절삭, 클립, 색과 알파를 유지한다.
- `DrawNativeCardScene`의 배경 scanline들도 같은 원본 카드 atlas와 UV를 사용하는 한 메시로 제출한다.
- 정지 타일의 9조각을 기존 중첩 순서 그대로 한 메시로 제출한다. 줌과 경계 클립은 기존 경로를 사용한다. 기본 블렌딩과 grayscale/white shader를 유지한다.
- HUD에서 이미 구한 공격 예측을 같은 draw의 컨트롤에서 재사용한다. 공격 중 기존 예측 경로는 유지한다.
- Core의 프레임 정리에서 실제로 달라진 스프라이트 상태만 복구하고, 기본 shader 조회를 프레임당 한 번으로 줄였다.
- 폴리곤의 culling bounds는 Node API로 지정한다. 중간 빌드에서 Sprite API의 진단 로그가 반복된 문제를 발견해 최종 빌드에서 제거했다.

컴파일을 마친 후 별도 측정을 순차 실행했다. 같은 데스크톱의 자연 F2P 프로세스와 다른 앱은 계속 실행 중이다.

| 최종 비교 | 캐시 | 평균 간격 | 환산 FPS | 덱 CPU | 타일 CPU |
|---|---:|---:|---:|---:|---:|
| 원래 일반 빌드 640×1408 | 0 | 26.575ms | 37.63 | 8.933ms | 세부 계측 없음 |
| 원래 일반 빌드 640×1408 | 512 | 26.465ms | 37.79 | 9.030ms | 세부 계측 없음 |
| 수정 빌드 640×1408 | 0 | 19.103ms | 52.35 | 4.905ms | 0.512ms |
| 수정 빌드 640×1408 | 512 | 18.448ms | 54.21 | 4.665ms | 0.488ms |
| 수정 빌드 640×850 | 0 | 18.653ms | 53.61 | 4.837ms | 0.497ms |

같은 장면에서 덱 CPU는 약 45~48%, 전체 평균 간격은 약 28~30% 줄었다. 여전히 평균 60FPS 예산을 넘는다. 프레임 최대 간격도 41~54ms로 60FPS 고정이나 순간 끊김 해결을 주장하지 않는다. 남은 비용은 카드/캐릭터 그리기 약 3.6~3.8ms, 월드 약 2.1ms, HUD 약 2ms, 효과/액션 약 3.1ms 및 계측 구간 밖의 엔진 처리 등이다.

최종 근거: `output/merge-performance/fps-original-clean-20261229-{0,512}`, `fps-releasefix-clean-20261229-{0,512}`, `fps-releasefix-850-clean-20261229-0`. 초기/중간 수치와 최종 순차 재측정은 구분한다. 빌드 hash와 정확한 소스 hash는 `fps-tested-build-20261229.json`에 기록했다.

최종 640×1408 캡처 비교는 901,120픽셀 중 900,629픽셀이 완전히 같다. 차이가 있는 491픽셀은 최대 채널 차이 19이며 32를 넘는 픽셀은 없다. 픽셀 완전 일치로 표현하지 않는다. 원본 artwork 파일은 변경하지 않았다.

기존 `CS_IRREGULAR_COMBAT_REVIEW`는 수정 전/후 모두 `FAIL irregular Core interlock or free-arrange clock`에서 실패했다. 그 테스트의 오래된 compact 1×2 boot 전제 등은 이번 렌더링 변경에서 수정하지 않았다. 별도 계정과 원본 실패 로그는 `output/item-series/runtime/fps-irregular-{baseline-1408,1408}-20261229`에 보존했다.

진행 중 F2P 계정, supervisor, frozen v58, 30FPS QA 제한, 전투/경제/저장/실제 달력 시계는 변경하지 않았다. 일반 게임의 렌더링 수정과 QA 테스트의 별도 프레임 제한을 혼동하지 않는다.

최종 빌드의 네이티브 stat/turn 표시 검증은 640×1408 및 640×850 모두 통과했다. 총 14개의 실제 캡처와 combat model/ownership 불변 검증을 `output/item-series/runtime/fps-feedback-{1408,850}-20261229`에 보존했다. `profile_render.py` 구문 검사도 통과했다.

테스트한 실행 파일을 일반 `proj.win32/Debug.win32/cs.exe`에 설치하고 SHA256 일치(86768677b7ee245f2bf1f7c3064563b6dff1c54220dc12bc971fde0869d8fb5f)를 검증했다. 기존 실행 파일은 `cs.fps-baseline-20261229.exe`로 보존했다.
