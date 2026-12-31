# 장비 판매 제거

사용자 요청에 따라 영구 보유 장비를 판매하지 못하게 한다. 장비 화면의 판매 버튼과 터치 영역을 제거하고 일괄 합성을 기존 하단 영역 너비로 배치한다. 구 장비 화면도 합성만 남긴다.

`EquipmentCanSell`, `EquipmentSaleUnitGold`, `EquipmentSaleQuote`, `SellNormalItems`는 기존 호출 호환성을 유지하되 판매 불가/0을 반환한다. 판매 명령은 확인창을 열지 않으며, 과거 확인창 터치 명령은 창만 닫는다. 인벤토리, 골드, 저장 형식과 합성 처리는 변경하지 않는다. 전투 중 임시 런 복사본의 기존 휴지통 처리는 이번 영구 인벤토리 판매 수정 범위에 포함하지 않는다.

허용 런타임 파일은 `Classes/Func_Item.cpp`, `Classes/EquipmentMenuV2.inc`, `Classes/Func_Menu.cpp`, `Classes/Func_Input.cpp` 및 격리된 GAMEDEBUG 검증용 `Classes/AllMenuLayoutReview.inc`다. 변경 전 전체 Classes 해시와 해당 파일 원본은 `output/equipment-no-sale-20261226`에 보존한다. 기존 계정과 연속 QA 캠페인을 건드리지 않고 별도의 menu-qa 계정에서 검사한다.

네이티브 검사 범위는 640×1408/640×850의 동일 장비 화면 전후 캡처, 판매 터치 영역 부재, 판매 가능/견적/지급 0, 구 명령 실행 전후 자산 스냅샷 불변, 장비 상세 및 일괄 합성 미리보기 진입이다. 실행 결과와 화면은 해당 output 디렉터리의 before/after 높이별 하위 디렉터리에 기록한다.

두 높이의 실제 네이티브 검증이 모두 통과했다. Windows 빌드 및 19개 성/192개 방/960개 프레임 보호 검사도 통과했다. 동결 실행 파일과 전체 Classes 해시는 tested-build.json에 기록했고, 검증한 동일 바이너리를 기본 cs.exe에 적용했다. 이전 실행 파일은 보존했으며 사용자 계정과 연속 플레이 포인터는 변경하지 않았다. 설치 당시 실행 중인 기본 게임은 없었다.
