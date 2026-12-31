# 전투 그리드 상품: 실제 격자와 바깥 장식 합성

최신 사용자 정정: 확장량/칸 수는 기획에 따라 바뀔 수 있으므로 이미지에 특정 칸 수나 한 열 추가 장면을 고정하지 않는다. 기본 인게임 격자를 합성하고, 생성 이미지는 그것을 감싸는 장식만 담당한다. 최초 고정 격자 배너/아이콘은 미적용 초안이다. 실제 승인/런타임에는 가운데가 빈 장식 프레임 하나만 사용한다.

최종 asset_library/work/grid-expansion-art-20261225/grid-merchandise-frame-v1.png는 내장 image_gen으로 제작했다. 칸·숫자·화살표가 없으며, 보수적 중앙 aperture 영역은 알파 최대 1/255를 확인했다. 원본/전체 프롬프트를 보존하고 정확한 RGBA 무손실 인코딩을 등록했다. 기존 res/product-grid-32.png 호환 ID만 이 프레임으로 교체한다. 다른 승인 리소스는 바이트 그대로 유지하고 이미지 한도도 유지한다. 원본 및 이전 grid 상품 art는 제작 폴더에 그대로 남긴다.

허용 런타임 범위: Classes/Func_Graphics.h, Func_Graphics.cpp, Func_MergeRoulette.cpp, Func_Menu.cpp, GridExpansionView.inc 및 content/runtime-assets.json. QA 전용 ShopStorefrontReview.inc. 소스 기준과 전체 리소스 해시는 output/grid-expansion-art-20261225에 수정 전 고정했다.

AccountBattleGridCapacity와 DrawAccountBattleGridPreview는 실제 전투에서 사용하는 MergeRoulette::BattleShape(robin.castle,expansion)의 width/height/contains를 읽는다. 그리기는 원래 portraitTile/inset의 재질을 그대로 사용한다. 추가 공간 강조도 이전/현재 Shape의 실제 contains 차이로 계산한다. 4줄·5열·+4칸 등의 수식을 상점 측에 복사하지 않는다. 그림과 문구가 같은 모델을 사용하므로 기획의 기본 행·열·셀 마스크가 바뀌면 표시도 따라간다.

DrawBattleGridProductArtwork는 빈 장식 프레임과 그 안에 실제 셀을 합성하며, 상품 아이콘 및 상점 배너/상세 헤더에서 공유한다. 첫 탭의 전투 그리드 상품은 다른 상품과 같은 좌측 제목/특징, 우측 그림, 하단 용량/기존 비용/기존 보기 동작으로 배치한다. 기존 상세의 실제 미리보기와 단계/비용 조건은 유지한다.

경제·상품 ID·가격·소유권·영수증·진행 중 전투·계정·시계 및 BattleShape 정의 자체는 바꾸지 않는다. 실제 전투/행동 코드에는 손대지 않고 모델을 읽는 상품 표시 함수만 추가한다. 원래 DrawFormationGridPreview 호환 함수도 보존한다. 연속 플레이 계정과 STOP은 건드리지 않는다.

검증: 640×1408 및 640×850에서 기존 5패스/4패키지/재화/튜토리얼 흐름을 확인하고, 첫 탭의 새 합성 상품 및 각 확장 단계 상세를 실제 Core로 연다. 서로 다른 단계에서도 같은 프레임 안에 해당 실제 격자가 그려지는 것을 캡처한다. 지갑/인벤토리/영수증/소유권 및 미구매 공간 불변을 확인한다. 새 프레임 텍스처 로딩, 비정상 구매 비활성, 뒤로가기/스크롤 복원도 확인한다. 고정 칸 수 수식을 상점 UI에 남기지 않는 정적 확인, 전체 기존 리소스 바이트 보존, 소스 범위 및 성/방 보호 검사를 유지한다.

출력: output/grid-expansion-art-20261225/index.html 및 tested-build.json. Android/CDN 배포는 하지 않는다. 이전 기획의 칸 수/4칸 설명은 현재 모델의 한 예시이며 장식 이미지 계약이 아니다.
