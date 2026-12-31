# 로비 모션 규격과 지역 패널

사용자 요청: 화면 요소의 등장/퇴장에 위치별 규칙을 적용하고, 지역 표시는 지역명과 스테이지 번호 두 줄만 금색 RPG 테두리로 표시한다. `지역 · 1/100 · 01/15` 같은 상세 진행 분모/웨이브 정보를 일반 로비에서 제거한다. 중복 수령 안내 띠는 기존 원천 버튼의 알림 점으로 대체하며 수령 기능은 유지한다.

규격은 Classes/LobbyUiMotion.h의 단일 pose 모델이다. 상단은 위쪽, 하단은 아래쪽, 성 이름은 오른쪽, 지역 패널은 왼쪽을 원점으로 사용하고 퇴장도 동일 방향으로 되돌린다. 양쪽 사이드 아이콘/우편함은 55% 크기에서 28 logical px 올라오며 100%로 정착한다. 모든 그룹은 0.42초 cubic-out/cubic-in, 좌우 같은 행은 같은 지연을 쓴다. 기존 하단 메뉴의 개별 튕김과 상단 바의 별도 스프링은 제거했다.

TitleLobbyMotion.h/Func_Graphics.cpp의 UI 전용 clock과 GotoLobby 진입 호출로 로그인 및 전투 후 복귀에도 같은 진입 규칙을 적용한다. 기존 타이틀-월드 전환 clock과 출정 BaseCamp/전투 진입 시간·비용은 변경하지 않는다. 별도 UI clock은 정착까지 입력을 막고, 실제 이미지/글자/액션의 동일 사각형을 움직인다. 공통 글로벌 그림 offset에 의존하지 않고 각 그룹의 실제 박스를 변환하므로 native atlas/생성 이미지/글꼴이 따로 움직이지 않는다. 정착 후 입력 사각형은 이전과 같다.

상단 지역 패널은 기존 BarUi::Ornate 금색 표면에 지역명과 `스테이지 N`만 그린다. 실시간 에너지 회복 표시 아래에 배치하고, 공사 중 countdown은 그 아래로 분리한다. 전투 HUD의 실제 웨이브/진행 상태나 캠페인 데이터는 수정하지 않는다. 월드 성/철도/구름/영웅/동료/실내/탑승 자산과 배율, 원본 룸 경계 및 실제 전투 규칙은 그대로다.

런타임 허용 범위: LobbyUiMotion.h, TitleLobbyMotion.h, Func_Graphics.cpp, Func_System.cpp, PortraitGameUi.inc, CastleVaultCollect.inc, LobbyLiveOps.inc, MergeBossRaid.inc, MailboxUi.inc, Func_MergeRoulette.cpp, MergeCastleLobbyRebuild.inc. QA 전용 LobbyUiMotionReview.inc와 PhoneViewportCapture.inc. 다른 자원/카탈로그는 바이트 보존한다. 수정 전 baseline.json과 resources.before.json은 output/lobby-ui-motion-20261225에 고정했다.

검증은 실제 일반 native renderer에서 640×1408과 640×850의 진입/정착/퇴장 프레임을 녹화한다. 실제 Core로 전투 시작과 준비 화면의 세팅 완료 버튼을 누르고, 기존 정상 출정이 끝나 에너지 5가 한 번 청구되고 저장된 전투 진입 경계까지 기다린다. 사용자의 실제 계정/중지 파일은 건드리지 않는다. 무자금/무광고의 격리 기본 계정을 사용한다. 영상은 원본 프레임/타임스탬프에서 무음으로 인코딩하며, 이후 실제 유료 진입 저장을 기다리는 시간은 영상 밖에서 보존한다.

순수 motion contract는 방향 반전/타이밍/오버슈트/scale 범위를 검사한다. 별도 정지화면 상점 회귀는 GAMEDEBUG 전용 명시적 CS_FREEZE_LOBBY_UI_MOTION=1과 격리 계정에만 적용한다. 실제 모션 녹화는 이 옵션을 사용하지 않는다. 구형 상점 QA는 그리드가 맨 아래에 있다는 이전 가정을 사용해 실패했고, 최신 상품/그리드 QA 경로로 교체했다. 초기 녹화 도구의 capture 예약이 입력을 굶기는 문제는 입력 프레임 분리로 수정했으며 capture-input-starved-*에 증거를 보존한다.

최종 index.html에는 native 영상과 정착 화면을 제공한다. tested-build.json은 소스·리소스·실행 파일을 고정한다. 전체 기존 리소스 및 성/방 경계 보호 검사와 정확한 소스 scope 검사를 유지한다. Android/CDN 배포는 하지 않는다.

출정 시작은 기존과 같이 즉시 에너지 차감과 입장 저장을 수행한다. 이미 입장한 준비 화면을 표시하기 전에 로비 UI만 0.62초 동안 퇴장시킨다. 입장 비용·저장 처리 및 전투 계산은 그대로다.

최종 검증: 640×1408에서 15개, 640×850에서 21개 실제 native 프레임을 수집했다. 두 크기 모두 진입/퇴장 방향·정착·실제 Core 입력·에너지 5 소모·입장 저장을 통과했다. 리소스 1496개 해시가 모두 이전과 같고, 911개 기준 파일에 대한 명시적 수정 범위 검사도 통과했다. 진입은 0.42초 cubic-out/cubic-in, 퇴장은 그 경로를 역으로 따라가는 cubic-in이다.
