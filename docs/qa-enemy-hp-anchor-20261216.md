# Latest correction ? 2026-12-16

Current rule: 48?8 logical pixels, centred on each own shadow; 8px above the currently drawn body. The body top comes from actual CMF image commands, excluding padded motion metadata. Latest native barrage log confirms width 48, height 8 and rounded gap 7?8px. Camera framing failed separately and is being retested.

Historical verification below uses the superseded 32px / 16px neutral-pose rule.

# 적 개체 HP바 기준

2026-12-16 사용자 요청 반영.

- 640 논리 픽셀 기준 그림자 중심 X−16에서 시작, 폭 32, 높이 8.
- 개체의 기본자세 그림 상단과 HP바 하단 사이 간격 16. 위로 증가하는 게임 좌표에서 바의 위쪽은 기본자세 상단+24다.
- 일반/보스/호위/소환 벌레/레이드 잡몹의 기존 머리 위 HP바에 공통 치수를 사용한다. 기존 표시 조건과 하단 수치 HUD는 유지한다.
- 호위마다 자기 CMF 기본자세와 자기 그림자 앵커를 사용한다. 복합 몬스터는 기본자세 부위들의 실제 상단을 합산한다. 공격 동작이나 전체 공격 범위를 기준으로 높이를 바꾸지 않는다.
- 바의 치수와 여백에는 화면 논리 배율만 적용한다. 몬스터 크기/마릿수/화면 여백에 맞춰 줄이지 않는다. 레일과 캐릭터 위치를 옮기지 않는다.

네이티브 Core 전투에서 실제 그린 바의 좌표를 기록하고 그림자 X−16, 32×8, 기본자세 상단과 하단 간격 16(정수 좌표 반올림 오차 1 미만), 개체별 서로 다른 상단을 확인한다. 격리된 준비 계정이며 무과금 획득/플레이 시간 결과로 합산하지 않는다.

검증 통과: `output/monster-attack-audit-1797383875929776400/hp-bar-proof.json`. 실제 아틀란티스 편성의 포그라와 일반 호위가 서로 다른 기본자세 상단을 사용했고, 24개 렌더 기록이 X/폭/높이/간격 검사를 통과했다. 같은 Core 전투에서 에너지 5→4, 실제 반격 HP 100000→99812 및 포그라 상공 레이저/위성 발사를 확인했다. 준비/레이저/정산 캡처를 함께 보존했다.

레이드의 소환 벌레도 부모 보스의 몸통 앵커를 가져오지 않고, 실제 벌레 그림자가 놓이는 바닥과 벌레의 기본 그림을 기준으로 삼는다.
