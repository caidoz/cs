# 동료와 장비 연결

사용자 요청: 배치에 따라 동료 효과를 장비에 연결한다. 공격형은 무기, 체력 회복은 갑옷 인접을 조건으로 한다. 동료 스킬 쿨타임을 없애고 연결 가이드라인을 표시한다.

전투 덱의 실제 점유 칸을 기준으로 상하좌우 접촉을 검사한다. 대각선과 빈 마스크 칸은 연결되지 않는다. 회복·보호·정화는 갑옷, 공병은 장갑, 나머지 공격/지원은 무기에 연결한다. 여러 장비에 닿으면 오른쪽부터, 같은 열에서는 위부터 첫 장비 하나를 선택한다. 무기 다음에 그 무기의 동료들이 각각 행동한다. 고무/표식의 무기 강화는 연결된 무기에만 적용한다. 공유 체력/보호막 회복의 기존 최대값과 상한은 유지한다.

기존 저장의 쿨타임 필드는 호환성을 위해 보존하지만 발동 조건에는 사용하지 않으며 새로운 대기 시간을 예약하지 않는다. 기존 진행 중 공격의 샷 순서와 활성 상태를 그대로 복원한다. 저장 해석은 각 보드 블록과 샷을 일대일로 대응시켜 기존 순서와 새로운 연결 순서를 모두 허용한다.

무기 연결은 금색, 갑옷 연결은 초록색, 장갑 연결은 파란색 선으로 표시한다. 실제로 닿는 두 점유 칸 사이에 짧은 선을 그려 초상화 가림을 줄인다. 유효한 드래그 위치에서는 임시 보드로 예상 연결선을 계산하며 저장 상태를 바꾸지 않는다. 동료 상세, 드래그 안내와 튜토리얼의 기존 순서 기반 설명도 연결 조건으로 수정했다. 튜토리얼은 실제 배치와 스킬 행동을 기다린다.

런타임 범위: `BattleStrategy.h`, `MergeRouletteModel.h`, `Func_MergeRoulette.cpp`, `CompanionDetailStage.inc`, `CrewStrategyTutorial.h`, `CrewStrategyTutorialRuntime.inc`, `MergeTutorialRuntime.inc`, 격리 네이티브 fixture `CrewSkillTurnsReview.inc`. 계정, 경제 시계, 자산, 동료/영웅 스케일과 별도 보스 레이드의 자동전투 시계는 변경하지 않는다.

검증 기록:

- `tools/merge_roulette/test_crew_skill_turns.cmd`: 64종, 쿨타임 필드가 남아 있는 세이브, 매 턴 중복 개체 발동, 인접/대각/마스크/회전, 공유 회복 상한, 단일 무기 강화, 공격 중 저장/복원과 이전 샷 순서 보존 통과.
- `output/crew-links-20261226/scope-baseline.json`: 편집 전 전체 Classes 파일 해시. 위 8개 파일만 허용한 release scope 검사 통과.
- Windows Debug 별도 빌드 `proj.win32/Debug.win32/cs-crew-links-20261226.exe` 성공. 기존 실행 파일을 교체하지 않았다. 최종 실행 파일과 Classes/Resources 전체 해시는 `output/crew-links-20261226/tested-build.json`에 보존했다.
- `python tools/crew/verify_crew_presets.py --exe proj.win32/Debug.win32/cs-crew-links-20261226.exe --cooldowns --height 1408` 통과. 격리된 funded fixture 계정으로 실제 Core 입력과 네이티브 전투를 4턴 실행했다. 연결된 2개체가 연속 발동(실제 피해 55/55), 한 개체를 분리하면 1개체만 발동(피해 37), 재연결하면 바로 2개체 발동(피해 55). 매 턴 예측과 실제 피해가 일치하고 전투 에너지가 정상적으로 1씩 소비되었다. 결과와 금색 연결선/분리 스크린샷은 `output/crew-preset-1798269595309372900/`에 있다. 이 fixture는 자연 F2P 진행 증거가 아니다.
