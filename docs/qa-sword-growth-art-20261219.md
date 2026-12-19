# 검 35종의 점진적 크기·채색 통일 — 2026-12-19

사용자가 초반1×2에서 후반2×4까지 그림을 조금씩 키우되 칸에 꽉 채우지 않고, 나무는T자·창형은1×4로 제작하도록 명시적으로 요청했다. 이는 이번 검 원본·점유 모양 변경의 승인이다. 다른 장비·캐릭터의 공통 배율은 바꾸지 않았다.

## 그림과 크기

- 기존35종의 순서와 정체성을 유지하고, 기존 `c0.png` 캐릭터를 채색·픽셀 셰이딩 참고로 built-in `image_gen`에서 새 아틀라스와T자 나무·가는 창 보완 원본을 만들었다. 원본과 프롬프트는 `content/swords/growth-v2-20261219/`에 보관한다.
- 일반 검의 그림 높이는 원본 기준44px부터112px까지 번호당2px씩 증가한다. 창형18·26번은116px, 나무21번은84px 예외다. 너비와 높이는 **같은 배율**로 리샘플링한다. 투명 여백을 점유 칸 크기로 늘이지 않는다.
- 첫 세 검1×2, 짧고 넓은 검2×2, 중간 검2×3, 마지막2×4로 이어진다. 5번은 작은1×2로 정리했다. 18·26번은1×4이고, 27~29번은새 그림 높이에 맞춰2×4로 옮겼다. 15번 닭은2×3이며 그림 높이72px로 최종 검보다 작다.
- 21번 나무는3×3 범위에서`OOO/.O./.O.`의5칸(`0x722`)이다. 아래 네 모서리는 그림도 비어 있다.

## 실제 연결

`build_growth_swords.py`가 native32px 단위 원본과4배 밀도의 grid 텍스처를 같은 픽셀에서 만든다. 게임의 그리드·손에 든 검은 기존 `DrawGridItemInBox`와 `DrawSwordAtHand` 경로를 통해 동일한 `GRID_ITEM_FIRST_IMG+detail` 텍스처를 사용한다. 기존 공통`GearZoom`·`GearDensity`와 캐릭터 크기·동작별 배율은 변경하지 않았다. 손잡이 피벗은 새 원본의 실제 불투명 손잡이 안에서 잡는다.

35개 runtime 호환 ID를 유지하고 새 마스터는 별도 `asset_library/production/sword-growth-v2/`에 보관한다. 원래 리소스 파일은 남아 있으며 변경 전 헤더·카탈로그·마스터 해시는 `output/sword-growth-20261219/before/`에 기록한다. 최신 카탈로그는 lossless 인코딩을 거쳐 같은 runtime 이름으로 연결한다.

그림용 칸 수를 구형 전투 재사용 시간에 그대로 사용하던 `StageSwordCooldown`은 변경 전 행 수를 별도 `swordLegacyCooldownRows`로 유지한다. 따라서 새 그림 때문에 기존 공격 시계가 바뀌지 않는다. 공격 트랙·모션·접촉 데이터는 변경하지 않았다. 보유 아이템을 재지급하거나 계정을 초기화하지 않는다. 이미 저장된 전투 보드 모양은 기존 MR3의 대기 행동 보존·안전한 유휴 복원 경로를 따른다.

옛 `build_remodeled_swords.ps1` 진입점은 새 빌더로 연결해 예전 가로세로 별도 늘이기가 복원되지 않게 했다. `build_cells.py`도 투명 여백을 새 구멍으로 추측하지 않고 승인된 모양을 사용한다.

## 검증

- `python tools/swords/verify_growth_swords.py --assets-only`:35개 원본과 runtime 디코딩 픽셀 일치, 점진적 크기, 실제 손잡이 피벗, T자 빈칸, 창형1×4, 변경 전 재사용 시간 비교.
- `tools/merge_roulette/test_irregular_footprints.cmd`:128가지 불규칙 드롭·회전·빈칸·합성·자원/쿨타임·저장 왕복과225개 모양 검사.
- `python tools/swords/verify_growth_swords.py`: 별도 로컬 QA 계정에서 실제 native 렌더러로35개 검의 전투 보드·검사 대기·공격 모습을18장 캡처한다. 창 크기나 무기별로 캐릭터를 줄이지 않는다.

원본 크기 비교판: `output/sword-growth-20261219/all-35-grid-progression.png`. native 결과 경로와 최종 상태는 같은 폴더의`completion.json`에 기록한다. 이 검사는 준비된 격리 자산 검증이며 자연 진행·실제 전투 완주 또는 모바일 인증 결과가 아니다. 진행 중인 F2P 계정은 이 작업의 실행 대상으로 열지 않는다.


?? ?? ??: Debug Win32 ??, ??/??? ????? ??,128? ??/225? ?? ?? ??,640?850?640?1408?? ??18?(?36?)?35? ? native ??. ?? ???`output/item-series/runtime/sword-growth-850-1797649198342365900/`?`output/item-series/runtime/sword-growth-1408-1797649233630680500/`??. ???? ????35? runtime ID??? ?? ? ???35? ??? ????. ??6?? ?? ??? ????`output/sword-growth-20261219/native-grid-and-held-comparison.png`?.


## Latest user corrections: original tree and card boundaries

- Tree21 is restored from the EXACT previous runtime entry and image, with the old normalized grip (47.5,88.5 on96x96). Its5-cell mask0x722 remains; the new AI tree is archived and never used. Earlier claims that its art lower corners are empty no longer apply: the user explicitly kept the original artwork.
- Polearms18/26 remain blades mounted on a staff, with sturdy visible shafts and grips. They use112px authored height inside1x4; discarded needle-thin and ordinary-sword variants are not published.
- Grid art can touch but cannot cross card edges. All120 non-weapon cards use one shared0.59 multiplier, calibrated to the widest alpha extent, leaving at least1px horizontal clearance in a64px-wide cell. Weapons keep their common scale; companions are unchanged. Card-local UV intersection also bounds scrolling, dragging and rotated artwork without stretching.
- This supersedes the previous0.85 non-weapon overflow direction. `verify_card_boundaries.py` checks all120 actual alpha bounds, then native225 designs?4 rotations. Existing original-tree pixels/pivot and34 other revised sword identities are independently verified.
- The currently visible account is the explicitly funded paid-survival campaign, not the natural F2P campaign. Its visual-build handoff is allowed only after a complete phase, no game process remains, and the exact saved checkpoint has been archived. Resumption must begin with identical before.dat bytes; do not reset/regrant/relabel it as natural progression.
