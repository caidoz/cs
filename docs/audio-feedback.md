# 사운드 연결 점검 (2026-12-07)

리소스 폴더의 파일은 작업 전 96개, 작업 후 102개다. 최종 구성은 OGG 원음 51개(BGM 10종, 효과음 41종), iOS BGM용 M4A 10개, iOS 효과음용 WAV 41개다. 플랫폼 변환본을 별도 곡으로 세지 않는다. 원래 효과음 38종은 보존했다.

| 동작 | 공통 효과음 | 처리 기준 |
| --- | --- | --- |
| 선택·이동 | `M_SELECT` / `sfx-menu-navigate.ogg` | 선택·목록 탐색 |
| 일반 버튼 | `M_BUTTON` / `sfx-ui-click.ogg` | 직접 처리한 명령에 별도 결과음이 없는 경우 한 번 |
| 결정 완료 | `M_UI_CONFIRM` / `sfx-ui-confirm.ogg` | 성 공사 비용 지불 성공, 닉네임 저장 성공, 영웅·성 공개·보상 확인, 장비 분해 성공, 출정·저장 전투 결정 |
| 뒤로·닫기 | `M_CLOSEWINDOW` / `sfx-panel-close.ogg` | 공통 팝업, 성 확인창 취소, 상세 설명 닫기, 우편 뒤로가기·닫기, 닉네임 나중에 |
| 실패 | `M_ERROR` / `sfx-ui-denied.ogg` | 잔액·조건 변경으로 성 공사 실패, 닉네임 검증·중복·통신 실패, 분해 대상 변경·실패 및 기존 게임 실패 경로 |

기존 뒤로가기와 경고음 파일은 있었다. 성 공사 확인·취소, 닉네임, 우편·상세 설명의 일부 경로에는 전용 피드백이 없거나 일반 클릭음이 섞였다. 직접 처리하는 명령은 결과음이 있으면 일반 클릭음을 추가하지 않는다. `systemKey`로 지연 처리하는 명령은 결과 처리 전 선행 클릭음을 내지 않으며 실제 release dispatch가 끝날 때 별도 결과음이 없는 경우에만 일반 클릭음을 보충한다. 기존 보상 등장·강화·획득음은 해당 성공 효과음으로 유지한다. 누를 수 없어 터치 대상 자체가 없는 비활성 버튼에는 별도 입력 경로를 추가하지 않는다.

새 음원은 `tools/audio/compose_ui_celebration.py`가 고정 시드로 합성한 축포, 군중의 “우”와 박수 형태의 환호, 상승하는 짧은 결정음 3종이다. 외부 녹음이나 특정인의 목소리를 사용하지 않았다. 작업 WAV·중간물은 `asset_library/work/ui-celebration-20261207/`에 두고 최종 OGG 및 Apple PCM만 production과 명시적 런타임 카탈로그로 승격했다. iOS는 기존 `PlatformAudioPath`로 대응하는 WAV를 사용한다.

성 전체 증축은 커튼 공개 시점 12.00초에 첫 축포, 12.12초에 환호를 재생한다. 이후 축포는 12.99, 13.98, 14.97초에 추가한다. 방·포탑 강화와 수리는 확대 화면 반짝임의 1.00초에 축포, 1.12초에 환호를 한 번씩 재생한다. 기존 완료 팡파르는 보존했다. NEW HERO의 첫 불꽃은 연출 12프레임에 맞추고 확인 시 결정음을 재생한다. 타이머는 연출 시간만 사용하며 저장·보상·공사 기한을 바꾸지 않는다. 다시 그리기로 효과음을 반복하지 않으며 효과음 음소거 중 지나간 이벤트는 나중에 재생하지 않는다. BGM, 독립 음소거와 최대 12개 효과음 보이스 규칙을 유지한다.

검증 명령:

```powershell
tools/audio/test_celebration.cmd
python tools/audio/verify_sfx.py --native --exe cs.exe
python tools/castles/verify_facility_completion.py --exe cs.exe --height 850
python tools/castles/verify_construction.py --exe cs.exe --height 1408 --output-root output/celebration-construction
python tools/assets/runtime_assets.py check
```

네이티브 검증은 Windows 데스크톱에서 수행한다. 시설·증축 검사는 격리된 완공·재화 fixture이며 정상 획득 속도의 증거가 아니다. iOS 실기기 청취를 인증하지 않는다.
