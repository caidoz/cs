# 개체별 동료 스킬과 쿨타임

사용자 지시: 노인이 둘이면 각자 준비된 스킬을 사용해야 하며, 이 규칙을 모든 동료 스킬에 적용한다. 기존 종류별 중복 발동 차단과 공유 쿨타임을 대체한다.

런타임 허용 범위는 `Classes/MergeRouletteModel.h`, `Classes/Func_MergeRoulette.cpp`, 네이티브 검사 fixture인 `Classes/CrewSkillTurnsReview.inc`이다. 원본 아트, 스킬 수치/주기, 계정과 유료 시계는 변경하지 않는다. 연속 F2P 계정과 STOP은 건드리지 않는다.

각 Block에 독립적인 남은 쿨타임을 저장한다. 기존 세이브의 종류별 대기 시간은 최초 사용 전까지 그대로 읽고, 이후 실제 사용한 개체에만 새 쿨타임을 예약한다. 공격 종류별 사용 마스크는 기존 저장 필드로 유지하되, 두 번째 개체의 발동을 막는 조건으로 사용하지 않는다. 이동은 개체 값을 유지하고, 합성 결과는 재료 두 개의 대기 시간 중 긴 값을 받으며 다른 동일 종류 개체에는 영향을 주지 않는다. 카드의 충전 표시도 배치된 카드별로 계산한다.

`INSTANCECOOLDOWN1` 확장에 보드/트레이의 개별 대기 시간을 기록한다. 이전 MR3 저장을 계속 읽고, 진행 중인 공격의 기존 활성/비활성 샷을 그대로 복원한다. HP/방어막의 공용 회복 집계와 상한, 기존 단일 대상 버프 수신자는 유지한다.

검증 및 증거:

- `tools/merge_roulette/test_crew_skill_turns.cmd`: 64종 각각의 주기, 두 개체 동시 발동, 서로 다른 대기 시간, 공격 중 저장/복원, 이동, 겹친 배치, 합성 승계/다른 개체 분리, 턴 넘기기/포격 차감 통과.
- `test_combat.cmd`, `test_enemy_multihit.cmd` 통과.
- 전체 `test_model.cmd`는 기존 468행 수치 기대값에서 실패한다. 수정 전 HEAD의 모델을 별도 복사해 같은 테스트를 컴파일/실행해도 같은 468행에서 실패했다. 이번 변경으로 발생한 실패가 아니며 기대값을 임의로 수정하지 않았다.
- 같은 640×1408 네이티브 fixture 수정 전: `output/crew-preset-1798114279143715700/`, 수정 후: `output/crew-preset-1798114690341638900/`. 전후 모두 실제 Core 입력, 네이티브 공격/접촉, 저장 복원과 유료 행동 차감을 검사한다. 1/3턴 활성 개체 수가 1→2, 총 실제 피해가 37→55로 바뀌며 예측과 일치한다. 2/4턴은 양쪽 모두 비활성, 피해 19로 동일하다.
- 실제 촌장 두 명의 개별 발동은 전체 네이티브 검사 hero-0의 case 35에서 shot-0/shot-1 스킬·접촉 캡처로 확인했다.
- `verify_skill_area.py --hero 1 --pilot-cases 8`: 640×1408 적 3개체 fixture 8건 통과. 살아 있는 적/죽은 적 변형, 접촉마다 각 적 HP와 실제 그려진 피해/HIT, 공용 아군 풀 적용과 수신자 검사를 포함한다. 증거는 `native-area-pilot/results.json`에 있다. 전체 210건 실행으로 주장하지 않는다.
- 별도 빌드 `proj.win32/Debug.win32/cs-instance-skills.exe`를 사용해 기존 디버거 실행을 보존했다. 전체 네이티브 스킬 검사는 341개 편성/452개 실제 행동, 오류 0건으로 완료했다. 출력은 `output/crew-instance-skills-20261224/native-all-final/results.json`에 기록했다. 공격/지원 액티브 41개, 동료 64종×3밴드, 64종 각각의 중복 편성과 혼합 편성을 포함한다. 실제 피해·네이티브 접촉·효과·소환·재생된 사운드를 검증했다.
- 빌드/범위 증거는 `output/crew-instance-skills-20261224/`의 `scope-baseline.json`, `tested-build.json`, `build-isolated.log`에 보존한다. `check_release_scope.py`는 위 3개 파일만 허용해 통과했다.

재현:

```text
python tools/crew/verify_crew_presets.py --exe proj.win32/Debug.win32/cs-instance-skills.exe --cooldowns
python tools/crew/verify_full_skill_audit.py --exe proj.win32/Debug.win32/cs-instance-skills.exe --strength --output output/crew-instance-skills-20261224/native-all-final
```

전체 검사에서는 동료 64종의 3개 스킬 밴드, 각 동료의 실제 성급 중복 편성, 세 히어로의 공격/지원 액티브와 중복 호출, 혼합 편성을 검증한다. 중복 호출을 모두 실제 실행하므로 기존의 347개 행동 기대값을 452개로 변경했다. 완료 판정에는 각 행동의 피해, 접촉, 효과, 소환 수와 사운드 검사를 포함한다. 이 실행은 presentation 모드의 프레임별 카메라/HIT 검사를 별도로 주장하지 않는다.
