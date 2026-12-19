# 총·부메랑 성장 원화와 점유 칸 (2026-12-19)

사용자 승인: 확정한 검은 유지하고 총도 비슷하게 성장시키며 부메랑은 최대 3×3으로 제작한다.

## 최종 적용

실제 detail ID 순서를 바꾸지 않는다. 두 계열 모두 1~3번은 1×2, 4~20번은 2×2, 21~29번은 2×3이다. 총 30~35번은 2×4, 부메랑 30~35번은 3×3이다. 점유 수는 각각 2→4→6→8, 2→4→6→9로 감소하지 않는다. 부메랑의 원형 구멍은 원화의 투명 영역이며 이 새 점유표에서는 카드의 일부다. 검21의 기존 T자 5칸은 변경하지 않았다.

기존 계열별 35종 디자인과 선장 c0 채색을 참고해 built-in image_gen으로 두 아틀라스를 제작했다. 원본 생성물을 `content/weapons/ranged-growth-20261219/{guns,boomerangs}/source-atlas.png`에 보존했다. 프롬프트는 기존 7열×5행의 정체성과 순서, 어두운 자주색 외곽선·절제된 3단 명암, 초기 소형/중기/후기 웅장한 무기, 투명 배경과 분리된 완전한 실루엣을 요청했다. 총은 위를 향한 총구와 오른쪽 손잡이, 부메랑은 원래 초승달·날개·링·별·십자의 형태를 유지하도록 요청했다. 생성 원화의 제작 목표는 최종 점유표와 별개이며 최종 수치는 manifest/header가 기준이다.

`tools/swords/build_ranged_growth.py`가 실루엣을 분리하고 단일 비율로 원화를 축소해 37 소스 픽셀/칸의 저작 캔버스에 배치한다. 내보내기는 nearest 4배다. 가로·세로를 따로 늘리지 않으며 기존 공통 GearZoom/GearDensity와 카드 UV 클리핑은 그대로다. UI에 따라 배율을 다시 계산하지 않는다. 원형 부메랑은 2×3 단계에서 원형 비율을 유지하므로 위아래 여백이 남는다.

70개 grid asset만 버전 관리된 새 master/무손실 encoding으로 교체했다. 그리드·장착·투척은 기존 shared texture alias를 사용한다. 총의 DianaGunData는 alias의 전체 Legacy 소스 사각형과 새 원화의 불투명 손잡이 좌표를 사용해 잘림을 방지한다. 부메랑도 180도 렌더 방향을 반영한 실제 불투명 부위를 손에 연결한다. 기존 손 위치, HandLowering=18, 후기 costume scale, CMF, 접촉·공격·유료 행동 시계는 수정하지 않았다.

## 검증과 재현

- `python tools/swords/verify_ranged_growth.py`: 70종의 비율, 카드 경계, 단계별 평균 실루엣 면적 증가, 배포 픽셀 일치, 변경된 catalog 항목 정확히 70개, 승인된 검·나무·공통 배율·부메랑 costume 설정 보존.
- `tools\swords\test_ranged_geometry.cmd`: 70종×4회전의 기존 보유 ID/등급/강화/자원 보존, 진행 중 행동의 변경 금지, 안전한 idle 이관과 MR3 round trip. 공간이 부족한 아이템은 기존 tray 경로가 처리한다.
- Win32 Debug 빌드 후 `python tools/swords/verify_ranged_native.py`: 실제 게임의 36장 성장 갤러리, 총 35종×양방향의 전체 CMF 동작 attachment 검사와 70장, 부메랑 35종×양방향 idle/walk/run/throw 70장. 결과는 `output/ranged-growth-20261219/native-final.json`.

격리 QA 계정만 사용한다. 실행 중 F2P/paid campaign을 재시작하거나 보상을 지급하지 않았다. 이 증거는 원화·렌더·저장 이관 검증이며 자연 성장/밸런스 또는 Steam 인증을 뜻하지 않는다.

비교표: `output/ranged-growth-20261219/guns-35-growth-order.png`, `boomerangs-35-growth-order.png`. 원복 기준은 같은 폴더 `before/`에 있다. 생성 원화의 미술적 최종 승인은 사용자에게 남아 있다.
