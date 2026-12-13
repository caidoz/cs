"""Index the review pages and create a portable authoring-only bundle."""
from pathlib import Path
import json
import zipfile

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/adaptive-layout-v1'
sources = {
    'start': 'Classes/NicknameUi.inc, Classes/StartupEventPopup.inc',
    'home': 'Classes/Func_Menu.cpp, Classes/StartupEventPopup.inc',
    'battle': 'Classes/Func_Menu.cpp, Classes/RewardPopup.inc',
    'gear': 'Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc',
    'crew': 'Classes/Func_Menu.cpp',
    'castle': 'Classes/CastleMenuRuntime.inc, Classes/CastleMenuFinal.inc',
    'shop': 'Classes/ShopRuntime.inc',
    'event': 'Classes/ProgressionRuntime.inc, Classes/ProgressionPassView.inc',
    'siege': 'Classes/AsyncSiegeUi.inc, docs/기획_공성전_약탈.md',
    'raid': 'Classes/Func_Menu.cpp',
    'social': 'Classes/SocialHubUi.inc, Classes/MailboxUi.inc',
    'system': 'Classes/Func_Menu.cpp, Classes/GameLocalization.inc',
}
pages = json.loads((OUT / 'screens.json').read_text(encoding='utf-8'))['pages']
lines = ['# 화면 구성 범위', '',
    '이 목록은 실제 메뉴군을 기준으로 만든 배치 시안이다. 실행 코드의 모든 분기나 서버 응답을 재현한 기능 테스트 목록은 아니다.', '',
    '| 화면군 | 화면 | 시안 | 기존 구현 참고 |', '|---|---|---|---|']
for p in pages:
    lines.append(f"| {p['groupLabel']} | {p['title']} | [열기](index.html#{p['id']}) · [이미지](previews/{p['id']}.jpg) | {sources[p['group']]} |")
lines += ['', '## 공통 배치로 다루는 하위 화면', '',
    '- 골드 교환·다이아·일일/월간 보급은 상점/패키지/상품 상세의 목록·가격·보상 틀을 공유한다. 개별 상품 전체의 별도 시안은 만들지 않았다.',
    '- 패스 종류별 보상은 패스의 고정 보상 타일과 스크롤 틀을 공유한다. 언어별 번역과 장문 넘침 검증은 실제 구현 단계에 한다.',
    '- 친구 검색/프로필, 길드 구성원/도움/선물은 소셜의 목록·상세·확인 틀을 따른다. 각 서버 상태 전체를 재현하지 않았다.',
    '- 16/20/24/28/32칸 진형은 진형 확장 화면에서 바꿔 본다. 실제 소유권이나 과금 권한을 부여하지 않는다.',
    '- 최고 단계·빈 목록·네트워크 실패·처리 중은 상단 상태 선택으로 해당 화면에서 확인한다.', '',
    '## 검증의 경계', '',
    'HTML 56개 경로 × 대형 창 4종에서 가로 넘침과 영역 경계를 검사했다. 좌우 교체 중 확인창 유지, 선택·스크롤 유지, 작은 창 3종의 일반 모드도 검사했다. 결과는 review-checks.json에 있다.',
    '모바일 실기기, 접힘 센서, 안전 영역, 터치 좌표, 전투 충돌, 구매·저장·보상 처리와 네이티브 리사이즈는 이 검증에 포함되지 않는다.', '']
(OUT / 'coverage.md').write_text('\n'.join(lines), encoding='utf-8')
archive = OUT / 'adaptive-layout-review.zip'
with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED) as z:
    for path in sorted(OUT.rglob('*')):
        if path.is_file() and path != archive:
            z.write(path, path.relative_to(OUT))
print(f'{len(pages)} pages indexed; portable bundle {archive.stat().st_size:,} bytes')
