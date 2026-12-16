> Latest 2026-12-16 correction: final sprite zoom is ordinary 1.2 / boss 1.5, without multiplying legacy species zoom. Combat UI stays rendered during the temporary pan. See [current camera and UI verification](qa-boss-focus-20261216.md). Earlier scale/capture records below are historical.

> 2026-12-16 latest rule: ordinary species zoom x1.2, boss leader x1.5; boss-only roster exclusion and per-turn pattern cycles supersede the equal-scale rule below. See [latest verification](qa-boss-roster-patterns-20261216.md).

# 몬스터 고정 줌 수정

**2026-12-16 수정으로 아래 보스 단계 확대 규칙은 폐기됐다. 최신 기준은 `qa-fogra-fixed-scale-20261216.md`의 종별 원본 줌이며 같은 종은 일반·보스 모두 같은 크기다. 아래는 이전 변경 기록이다.**

- 기존에는 2마리 0.78배, 3마리 0.62배로 줄였다. 일반 몬스터는 화면의 남은 높이, 대형 보스는 리그 전체 너비·높이에 맞춰 크기를 다시 계산했다.
- 개체 수 배율은 항상 1이다. 640 논리 폭 기준 일반 줌 1.3365, 5/10/15번째 보스 줌은 일반의 1.2/1.4/1.6배다. 화면 높이·개체 수·스프라이트 경계는 줌 입력이 아니다. 화면 논리 배율만 적용한다.
- 화면 끝으로부터 스프라이트 폭을 빼 위치를 당기는 보정과 가용 폭에 따른 간격 압축도 제거했다. 집단의 기준 X는 기존 일반 기준인 화면 폭 85%, 간격은 86 논리 픽셀이다. 기존 단독 근접 전투 앵커와 발·레일 기준선은 유지한다.
- 렌더링과 네이티브 충돌 예측은 같은 monsterZoom 및 개체 수 배율을 사용한다. 겹침이나 잘림을 막으려고 크기·기준선을 재조정하지 않는다.
- 지역 모델 회귀: 개체 수에 따른 크기 불변, 보스 단계별 증가, 전체 285개 웨이브/15개 지역 통과. 별도 Windows Debug 빌드 `cs.f2p-fixed-monster-zoom.exe` 성공. 실제 화면·기기 검증 완료를 뜻하지 않는다.
- 진행 중이던 무과금 캠페인은 이전 실행 파일로 유지 중이다. 이 수정의 화면 증거로 기존 캡처를 사용하지 않는다.
