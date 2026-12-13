# 과금 상품 전용 아이콘 14종

2026-12-13. 사용자 확인 목록 `docs/store/play_products_20261206.csv`와 12월 7일 보상 개편표를 실제 코드와 대조한 뒤 제작했다. 가격·지급량·상품 ID는 유지했고 설명의 시즌 만료, 직접 수령, 선행 확장 조건을 수정했다. 검토 결과는 `docs/store/과금상품_검토_20261213.md`에 있다.

- `review/all-products.png`: 이름·가격을 붙인 전체 검토표. 등록 이미지가 아니다.
- `review/at-64px.png`: 작은 노출 크기 확인표.
- `google-play/`: 상품 ID별 등록용 PNG 14장. 512×512, 8비트 RGBA(32비트 PNG), 불투명, 각 1MB 미만. 문구·가격·로고 없음.
- `google-play-product-icons.zip`: 등록용 PNG 14장만 포함.
- `index.csv`: 상품 ID, 이름, 가격, 파일 연결표.
- `masters/`, `source-prompts.json`: 새로 생성한 원본과 제작 지시 보관. 인게임 리소스는 교체하지 않았다.
- `manifest.json`: 파일 해시, 규격 검사, 육안 검토 결과. 운영 콘솔 업로드는 수행하지 않았다.

파란 다이아만 프리미엄 재화로 표현했다. 성장 상품의 초상은 상품 분류이며 히어로 해금이나 조각 지급을 뜻하지 않는다. 진형 확장은 4행×8열 중 오른쪽 4칸을 금색으로 표시했다. 보류 상품 coin_07과 폐기 상품은 포함하지 않았다.

재생성·검사: 저장소 루트에서 `python tools/store/review_iap_registration.py`, `python tools/store/build_billing_icons.py --reviewed`. 원본이 저장소에 있으므로 Mac에서도 실행할 수 있다(Python과 Pillow 필요). 기본 imports 파일이 없으면 저장된 masters를 사용한다.

Google 공식 규격: https://support.google.com/googleplay/android-developer/answer/1153481 및 https://support.google.com/googleplay/android-developer/answer/16430488 . CSV는 등록 참고표이며 현재 직접 가져오기 파일로 간주하지 않는다. 실제 콘솔의 상품 ID에 맞춰 개별 이미지를 등록한다.
