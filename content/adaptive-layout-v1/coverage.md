# 화면 구성 범위

이 목록은 실제 메뉴군을 기준으로 만든 배치 시안이다. 실행 코드의 모든 분기나 서버 응답을 재현한 기능 테스트 목록은 아니다.

| 화면군 | 화면 | 시안 | 기존 구현 참고 |
|---|---|---|---|
| 시작 | 타이틀 | [열기](index.html#title) · [이미지](previews/title.jpg) | Classes/NicknameUi.inc, Classes/StartupEventPopup.inc |
| 시작 | 로그인 | [열기](index.html#login) · [이미지](previews/login.jpg) | Classes/NicknameUi.inc, Classes/StartupEventPopup.inc |
| 시작 | 성주 이름 | [열기](index.html#nickname) · [이미지](previews/nickname.jpg) | Classes/NicknameUi.inc, Classes/StartupEventPopup.inc |
| 시작 | 프롤로그 | [열기](index.html#prologue) · [이미지](previews/prologue.jpg) | Classes/NicknameUi.inc, Classes/StartupEventPopup.inc |
| 시작 | 튜토리얼 | [열기](index.html#tutorial) · [이미지](previews/tutorial.jpg) | Classes/NicknameUi.inc, Classes/StartupEventPopup.inc |
| 로비 | 로비 | [열기](index.html#lobby) · [이미지](previews/lobby.jpg) | Classes/Func_Menu.cpp, Classes/StartupEventPopup.inc |
| 로비 | 시작 이벤트 | [열기](index.html#news) · [이미지](previews/news.jpg) | Classes/Func_Menu.cpp, Classes/StartupEventPopup.inc |
| 전투 | 전투 준비 | [열기](index.html#prepare) · [이미지](previews/prepare.jpg) | Classes/Func_Menu.cpp, Classes/RewardPopup.inc |
| 전투 | 일반 전투 | [열기](index.html#battle) · [이미지](previews/battle.jpg) | Classes/Func_Menu.cpp, Classes/RewardPopup.inc |
| 전투 | 전투 승리 | [열기](index.html#victory) · [이미지](previews/victory.jpg) | Classes/Func_Menu.cpp, Classes/RewardPopup.inc |
| 전투 | 상자 보상 | [열기](index.html#reward) · [이미지](previews/reward.jpg) | Classes/Func_Menu.cpp, Classes/RewardPopup.inc |
| 전투 | 보급 기습 | [열기](index.html#expedition) · [이미지](previews/expedition.jpg) | Classes/Func_Menu.cpp, Classes/RewardPopup.inc |
| 전투 | 일시정지 | [열기](index.html#pause) · [이미지](previews/pause.jpg) | Classes/Func_Menu.cpp, Classes/RewardPopup.inc |
| 장비·영웅 | 장비 보관함 | [열기](index.html#equipment) · [이미지](previews/equipment.jpg) | Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc |
| 장비·영웅 | 장비 상세 | [열기](index.html#gear-detail) · [이미지](previews/gear-detail.jpg) | Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc |
| 장비·영웅 | 일괄 합성 | [열기](index.html#merge) · [이미지](previews/merge.jpg) | Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc |
| 장비·영웅 | 장비 강화 | [열기](index.html#enhance) · [이미지](previews/enhance.jpg) | Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc |
| 장비·영웅 | 장비 분해 | [열기](index.html#salvage) · [이미지](previews/salvage.jpg) | Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc |
| 장비·영웅 | 히어로 | [열기](index.html#heroes) · [이미지](previews/heroes.jpg) | Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc |
| 장비·영웅 | 히어로 조각 강화 | [열기](index.html#hero-growth) · [이미지](previews/hero-growth.jpg) | Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc |
| 장비·영웅 | 새 히어로 | [열기](index.html#hero-unlock) · [이미지](previews/hero-unlock.jpg) | Classes/EquipmentMenuV2.inc, Classes/EquipmentMergeModal.inc, Classes/EquipmentSalvageUi.inc |
| 동료 | 동료 보관함 | [열기](index.html#companions) · [이미지](previews/companions.jpg) | Classes/Func_Menu.cpp |
| 동료 | 동료 상세·성장 | [열기](index.html#crew-detail) · [이미지](previews/crew-detail.jpg) | Classes/Func_Menu.cpp |
| 성 관리 | 성 관리 | [열기](index.html#castle) · [이미지](previews/castle.jpg) | Classes/CastleMenuRuntime.inc, Classes/CastleMenuFinal.inc |
| 성 관리 | 시설 목록 | [열기](index.html#rooms) · [이미지](previews/rooms.jpg) | Classes/CastleMenuRuntime.inc, Classes/CastleMenuFinal.inc |
| 성 관리 | 방 업그레이드 | [열기](index.html#room) · [이미지](previews/room.jpg) | Classes/CastleMenuRuntime.inc, Classes/CastleMenuFinal.inc |
| 성 관리 | 건설 진행 | [열기](index.html#construction) · [이미지](previews/construction.jpg) | Classes/CastleMenuRuntime.inc, Classes/CastleMenuFinal.inc |
| 성 관리 | 성 증축 | [열기](index.html#expansion) · [이미지](previews/expansion.jpg) | Classes/CastleMenuRuntime.inc, Classes/CastleMenuFinal.inc |
| 성 관리 | 완공·줌 연출 | [열기](index.html#celebration) · [이미지](previews/celebration.jpg) | Classes/CastleMenuRuntime.inc, Classes/CastleMenuFinal.inc |
| 성 관리 | 파손·수리 | [열기](index.html#repair) · [이미지](previews/repair.jpg) | Classes/CastleMenuRuntime.inc, Classes/CastleMenuFinal.inc |
| 상점 | 보물 상점 | [열기](index.html#shop) · [이미지](previews/shop.jpg) | Classes/ShopRuntime.inc |
| 상점 | 패키지 | [열기](index.html#packages) · [이미지](previews/packages.jpg) | Classes/ShopRuntime.inc |
| 상점 | 상품 상세 | [열기](index.html#product) · [이미지](previews/product.jpg) | Classes/ShopRuntime.inc |
| 상점 | 전투 진형 확장 | [열기](index.html#grid) · [이미지](previews/grid.jpg) | Classes/ShopRuntime.inc |
| 이벤트 | 30일 출석 | [열기](index.html#attendance) · [이미지](previews/attendance.jpg) | Classes/ProgressionRuntime.inc, Classes/ProgressionPassView.inc |
| 이벤트 | 시즌 패스 | [열기](index.html#pass) · [이미지](previews/pass.jpg) | Classes/ProgressionRuntime.inc, Classes/ProgressionPassView.inc |
| 이벤트 | 성장 여정 | [열기](index.html#journey) · [이미지](previews/journey.jpg) | Classes/ProgressionRuntime.inc, Classes/ProgressionPassView.inc |
| 이벤트 | 도전 모드 | [열기](index.html#challenge) · [이미지](previews/challenge.jpg) | Classes/ProgressionRuntime.inc, Classes/ProgressionPassView.inc |
| 공성전 | 공성전 메뉴 | [열기](index.html#siege-home) · [이미지](previews/siege-home.jpg) | Classes/AsyncSiegeUi.inc, docs/기획_공성전_약탈.md |
| 공성전 | 상대 추첨 | [열기](index.html#match) · [이미지](previews/match.jpg) | Classes/AsyncSiegeUi.inc, docs/기획_공성전_약탈.md |
| 공성전 | 방어 진형 | [열기](index.html#defense) · [이미지](previews/defense.jpg) | Classes/AsyncSiegeUi.inc, docs/기획_공성전_약탈.md |
| 공성전 | 공성전 전투 | [열기](index.html#siege) · [이미지](previews/siege.jpg) | Classes/AsyncSiegeUi.inc, docs/기획_공성전_약탈.md |
| 공성전 | 공성전 결과 | [열기](index.html#siege-result) · [이미지](previews/siege-result.jpg) | Classes/AsyncSiegeUi.inc, docs/기획_공성전_약탈.md |
| 보스 레이드 | 레이드 준비 | [열기](index.html#raid-home) · [이미지](previews/raid-home.jpg) | Classes/Func_Menu.cpp |
| 보스 레이드 | 보스 레이드 전투 | [열기](index.html#raid) · [이미지](previews/raid.jpg) | Classes/Func_Menu.cpp |
| 보스 레이드 | 레이드 결과 | [열기](index.html#raid-result) · [이미지](previews/raid-result.jpg) | Classes/Func_Menu.cpp |
| 소셜 | 친구·검색 | [열기](index.html#friends) · [이미지](previews/friends.jpg) | Classes/SocialHubUi.inc, Classes/MailboxUi.inc |
| 소셜 | 길드·도움 | [열기](index.html#guild) · [이미지](previews/guild.jpg) | Classes/SocialHubUi.inc, Classes/MailboxUi.inc |
| 소셜 | 랭킹 | [열기](index.html#ranking) · [이미지](previews/ranking.jpg) | Classes/SocialHubUi.inc, Classes/MailboxUi.inc |
| 소셜 | 우편함 | [열기](index.html#mail) · [이미지](previews/mail.jpg) | Classes/SocialHubUi.inc, Classes/MailboxUi.inc |
| 소셜 | 우편 상세 | [열기](index.html#mail-detail) · [이미지](previews/mail-detail.jpg) | Classes/SocialHubUi.inc, Classes/MailboxUi.inc |
| 설정·오류 | 설정 | [열기](index.html#settings) · [이미지](previews/settings.jpg) | Classes/Func_Menu.cpp, Classes/GameLocalization.inc |
| 설정·오류 | 언어 선택 | [열기](index.html#language) · [이미지](previews/language.jpg) | Classes/Func_Menu.cpp, Classes/GameLocalization.inc |
| 설정·오류 | 공용 네트워크 오류 | [열기](index.html#network) · [이미지](previews/network.jpg) | Classes/Func_Menu.cpp, Classes/GameLocalization.inc |
| 설정·오류 | 서버 점검 | [열기](index.html#maintenance) · [이미지](previews/maintenance.jpg) | Classes/Func_Menu.cpp, Classes/GameLocalization.inc |
| 설정·오류 | 계정 삭제 확인 | [열기](index.html#delete) · [이미지](previews/delete.jpg) | Classes/Func_Menu.cpp, Classes/GameLocalization.inc |

## 공통 배치로 다루는 하위 화면

- 골드 교환·다이아·일일/월간 보급은 상점/패키지/상품 상세의 목록·가격·보상 틀을 공유한다. 개별 상품 전체의 별도 시안은 만들지 않았다.
- 패스 종류별 보상은 패스의 고정 보상 타일과 스크롤 틀을 공유한다. 언어별 번역과 장문 넘침 검증은 실제 구현 단계에 한다.
- 친구 검색/프로필, 길드 구성원/도움/선물은 소셜의 목록·상세·확인 틀을 따른다. 각 서버 상태 전체를 재현하지 않았다.
- 16/20/24/28/32칸 진형은 진형 확장 화면에서 바꿔 본다. 실제 소유권이나 과금 권한을 부여하지 않는다.
- 최고 단계·빈 목록·네트워크 실패·처리 중은 상단 상태 선택으로 해당 화면에서 확인한다.

## 검증의 경계

HTML 56개 경로 × 대형 창 4종에서 가로 넘침과 영역 경계를 검사했다. 좌우 교체 중 확인창 유지, 선택·스크롤 유지, 작은 창 3종의 일반 모드도 검사했다. 결과는 review-checks.json에 있다.
모바일 실기기, 접힘 센서, 안전 영역, 터치 좌표, 전투 충돌, 구매·저장·보상 처리와 네이티브 리사이즈는 이 검증에 포함되지 않는다.
