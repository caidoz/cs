# 동료·장비 상세 및 장비 카드 표시

- 동료 상세: 모드별 피해, 실제 호출 기술, 턴 주기, 범위, 효과 지속과 갱신 규칙을 기존 리소스 아이콘으로 표시한다. 레이드 주기는 별도의 초 단위 영역에 둔다. 회복·정화·방어 지원은 직접 피해와 구분한다.
- 작은 화면에서는 상세 창이 상단 HUD 아래에 들어가도록 크기와 위치를 조정한다.
- 장비 그림: 목록의 기존 카드 폭 76%를 보상 카드와 같은 160/240(66.67%)로 변경한다. 착용 슬롯에도 같은 비율을 사용한다. 공통 비율은 `EquipmentCardPresentation.h`에 둔다.
- 장비 강화: 실제 인스턴스의 `cooldown`을 `+N`으로 표시한다. 새 보상 장비는 `+0`. 동료와 히어로의 실제 레벨 `Lv.N`은 유지한다. 배지는 작은 여백과 반투명 배경을 사용한다.
- 저장, 소유권, 비용, 전투 수치와 보상 지급 로직은 변경하지 않는다.

검증은 격리된 Windows Debug 계정의 실제 메뉴와 캡처를 사용한다. 실물 휴대폰 인증은 아니다.

```powershell
python tools/crew/verify_crew_presets.py --detail --crew 0 --height 850
python tools/crew/verify_crew_presets.py --detail --crew 13 --height 850
python tools/crew/verify_crew_presets.py --detail --crew 45 --height 1408
python tools/lobby/verify_equipment_stats.py --exe cs.exe
python tools/merge_roulette/verify_reward_reveal.py --exe cs.exe
```

장비 상세 검증의 기존 고정 행 수는 속성 행 추가를 반영하여 기본 수치·속성 아이콘을 확인하도록 수정했다. 동일 장비의 별도 인스턴스 장착·강화, 스크롤과 실제 터치 검증은 유지한다.

확인 결과:

- 장비: 640×850 / 640×1408 모두 실제 입력 7건, 캡처 6장 통과. `output/equipment-stats/{850,1408}/phases.log` 및 `equipment-main.png`, `stats.png`.
- 동료: 공격(0), 정화(13), 방어막(1), 독(15), 회복(45), 냉기(51) 상세 캡처 통과. 앞의 세 유형은 높이 850, 나머지는 1408로 확인.
- 짧은 화면에서 제목·닫기·강화 버튼이 모두 표시되고, 장비 목록과 착용 슬롯의 `+0`/`+1` 배지와 그림 여백을 육안 확인했다.
- 독은 실제 전투 상태 아이콘 아틀라스를, 출혈은 기존 원본 스킬 아이콘을 사용한다.
- 최종 빌드: `output/detail-icon-renewal-status-20261216.log` 성공. 독 아이콘 수정 후 높이 850 재캡처도 통과(`output/crew-preset-1797414008862069500/crew-detail.png`).
- 보상 공개: 높이 850/1408에서 각각 16/15장 캡처와 1/3/12/30장 카드, 뒤집기·순차 공개·스크롤·확인 동작 통과. `output/item-series/runtime/reward-reveal-{850,1408}/checks.log`. 실제 보상 카드의 새 장비 `+0`와 그림 여백도 육안 확인했다.
