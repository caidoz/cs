# CMF429 정식 리소스 등록 / 기존 3성 공격 동료 외형 교체

사용자 후속 지시: 마지막 CMF 뒤에 새 리소스를 붙이고, 해당 계열의 기존 동료에 연결해 게임에서 표시한다.

## 적용 결과

- 기존 논리 CMF 0~428을 유지하고 **CMF_NPC_IRON_VANGUARD=429**를 뒤에 추가했다. TOTALCMF=430. 실제 새 소스는 `Classes/Cmf/c429.h`, 실제 승인 리소스는 `Resources/res/c429.png`다.
- 기존 **crew22 / NPC_BUNNYGIRL(372)**의 외형을 CMF64에서 새 CMF429로 변경했다. 화면 이름은 **철갑 전위병 로즈**, 합성표의 직업명은 철갑 전위병이다.
- 기존 공격 역할(3), 성급(3), 소유 영웅 로빈(0), 보유/저장 ID, 1×1 점유, 수치·능력·스킬·합성 관계는 그대로다. 다른 동료를 일괄 기사로 바꾸지 않았다.
- 원래 CMF92와 근위대장 나스는 원본 그대로다. 새 그림은 CMF429의 독립 이미지로 로드된다. 이전 프로토타입의 sprite override는 최종 게임 소스와 이번 검토 실행본에 사용하지 않는다.

새 CMF는 승인된 프로토타입의 16파츠/31포즈 rig를 독립 등록한 것이다. 새 닫힌 투구 2시점과 철색/청록 재질을 포함한다. 전신 새 작화나 새로운 전용 근접 타격 모션을 추가한 것은 아니며, 원래 로즈의 스킬 타임라인과 효과를 그대로 사용한다.

## 변경 범위

정확한 18개 소스/리소스/원본 표 허용 목록은 `output/crew-cmf429-20261222/allowed-files.json`이다. 신규 CMF enum/header/include, 여섯 blob 가족과 slot, CMF 메타 표와 count, 생성 DataList, NPC 외형 연결, 이름/직업/해당 설명과 이미지 이름 등록, 승인 이미지 목록/원본 콘텐츠 표/pack/manifest에 한정한다.

`tools/crew/install_iron_vanguard.py`가 현재 blob을 기준으로 CMF92의 여섯 가족을 각각 뒤에 추가한다. **기존 blob 모든 cell과 429개 slot은 수치 단위로 동일**하며 기존 변종 enum도 이동하지 않는다. cmfHeroLoop에는 변경이 없다. `append-proof.json`과 `verify_installed_vanguard.py`로 확인한다.

이미지 작업은 기존 외부 기획 폴더에서 시작했고, 선택된 최종본만 `asset_library/production/c429.png`로 승격했다. `optimize_images.py --apply`의 lossless encoding 이후 `runtime_assets.py stage`로 배포 트리를 생성했다. `Resources/res`에 직접 원화/중간물을 만들지 않았다. 이전 이미지와 CMF64/92는 삭제하거나 덮어쓰지 않았다.

텍스트의 이미지 배열에서 c428 뒤에 c429를 삽입해, TOTALCMF 증가에 따라 이동하는 후속 장비 이미지 enum과 이름 정렬을 유지한다. 로즈 자신의 직업/설명만 새 외형에 맞추고 용병단 도벨과의 기존 관계는 남겼다.

## 검증

일반 Windows Debug 빌드 성공: `proj.win32/Debug.win32/cs-crew-vanguard-20261222.frozen.exe`.

검토 실행본: `proj.win32/Debug.win32/cs-crew-vanguard-review-20261222.exe`. 일반 프로덕션 렌더러/데이터팩을 사용하며, 차이는 isolated fixture 입력 코드뿐이다. `CS_CREW_DESIGN_ATLAS` 등 외부 그림 대체 경로를 사용하지 않는다.

`python tools/crew/verify_installed_vanguard.py` 통과:

- 여섯 CMF blob의 기존 cell과 기존 429 slot 유지, 새 slot=429의 독립 tail 확인.
- 기존 enemy.tsv 전체 행을 비교해 NPC372의 이름·CMF·기초 pose만 변경되었음을 확인. 다른 NPC는 동일하다.
- 기존 merge_tree.tsv 전체 행 비교: crew22의 직업 title만 변경. role/star/hero/action/trait와 다른 63명 동일.
- AllyBalanceData.h는 이름 하나를 제외하고 기존 파일과 동일. 능력/조건/시너지/수치 불변.
- staged c429의 92×122 RGBA가 선택한 원본과 정확히 동일.
- 640×850 및 640×1408에서 각 4장, 총 **8장 실제 게임 캡처**. 정규 CmfRead로 429/31모션 로드, 정규 이미지 이름 `res/c429.png`, 실제 sprite 존재, 기존 3성 공격/로빈 gating, 원본 CMF92 독립, 3명의 실제 좌석, Core 공격 수락, 기존 스킬 timeline, 행동 후 복귀 및 계정 snapshot 보존 확인.
- 표시 배율은 기존 공통 **0.922397** 그대로다.

`content_table.py enemy verify`, `runtime_assets.py check`, `check_outdoor_companion_scale.py`, `check_native_hit_combo.py` 통과. 새 content.pack은 클라이언트 검사에서 CMF430개로 수락됐다. 동결해 둔 이전 429개 pack은 CMF 고정 메타 표의 count 불일치로 안전하게 거절되는 것을 확인했다. 이를 위해 로더 코드를 추가 변경할 필요는 없었다.

초기 10,247개 파일 해시를 보존하고 exact 18-file allowlist로 `check_release_scope.py`를 실행한다. 기준 갱신이나 포괄 glob은 사용하지 않는다. 소스·pack·그림·실행본·검증 캡처의 최종 지문은 `output/crew-cmf429-20261222/frozen-artifacts.json`에 저장한다. Android 패키지/CDN 배포는 이 요청에서 실행하지 않았다. 기존 계정과 중지된 continuous F2P 캠페인은 건드리지 않았다.

## 보기

루트에서 `powershell -ExecutionPolicy Bypass -File .\preview-crew-vanguard.ps1`를 실행한다. 독립 QA 계정의 실제 3성 공격형 로즈, 원래 근위대장, 기존 암살자와 히어로를 함께 표시한다. 처음 자동 검증 공격을 한 번 실행한 뒤 창을 유지한다. 긴 화면은 `-Tall` 옵션이다.

실제 캡처: `output/crew-cmf429-20261222/native-850/design-01-battle-idle.png` 및 같은 폴더의 cast/combat/settled 이미지. 1408px 버전은 `native-1408` 폴더에 있다.
