# 둥글고 굵은 무료 게임 UI 글꼴

사용자 요청: 클래시 로얄 같은 분위기의 무료 글꼴을 찾아 게임 UI를 교체한다.

메이플스토리 Bold를 선택했다. 공식 배포 페이지 https://maplestory.nexon.com/Media/Font 에서 개인/기업 무료 사용과 저작권 안내를 포함한 소프트웨어 번들/임베딩 허용을 확인했다. 수정/편집 및 글꼴 자체 판매는 허용되지 않는다. 공식 TTF ZIP에서 추출한 파일을 바이트 그대로 사용하며, Resources/fonts/Maplestory-LICENSE.txt에 공식 안내와 출처를 포함했다. 전용 슈퍼셀 폰트를 가져오거나 동일한 전용 폰트라고 주장하지 않는다.

GameLocalization::font가 실제 Maplestory cmap을 기준으로 일반 UI 글꼴을 선택한다. 문자열 전체가 지원되면 Maplestory Bold, 그렇지 않으면 기존 Pretendard 또는 다국어 대체 글꼴을 선택한다. 한글 11,172자와 ASCII를 모두 지원한다. 기존 글꼴 파일 및 다국어 대체 파일은 수정하지 않는다. 숫자/공용 버튼의 글자 측정 기준도 새 글꼴에 맞춰 실제 표시와 측정이 일치하도록 변경했다. 전투 HIT/대미지 스프라이트, 턴 이미지, 스튜디오 로고, 공식 로그인 이미지는 일반 UI 글꼴 교체 범위 밖이다.

런타임 소스 허용 범위: GameLocalization.inc, MapleUiFontCoverage.h, Func_Graphics.cpp, UiButtonControls.inc. 리소스 변경: MaplestoryBold.ttf와 Maplestory-LICENSE.txt 두 개 추가 및 content/runtime-assets.json 명시적 등록. 다른 모든 기존 리소스는 해시를 보존한다. 폰트 파일을 부분 추출하거나 합성·수정하지 않는다.

비교 화면은 이전 frozen 실행 파일과 교체 frozen 실행 파일의 동일 native 상점/패스 fixture에서 수집한다. 640×1408 및 640×850에서 다섯 패스/월정액의 상단·하단과 실제 Core 스크롤·뒤로가기를 검증한다. 별도 glyph 검사는 두 TSV의 모든 12개 언어 열을 검사하고, 기존보다 누락 문자가 늘지 않았음을 확인한다.

12개 언어의 실제 메뉴 검증에는 기존 Core 언어 선택/상점/장비/동료/성 메뉴 tour를 사용한다. 첫 도구는 새 로비 진입 애니메이션을 기다리지 않아 설정 타깃을 찾지 못했다. 정지 메뉴 글꼴 검증임을 명시한 QA 전용 모션 고정 옵션으로 수정했다. 두 번째 도구는 동료 메뉴가 해금되지 않은 준비 계정을 사용해 실패했다. 이 계정의 잠금을 바꾸지 않고, 이미 메뉴 해금 값이 저장된 격리 QA 계정을 새 복사본으로 만들어 검증한다. 원본 계정과 연속 QA 계정은 수정하지 않는다. 이 검증은 자연 성장/밸런스의 증거가 아닌 메뉴 글꼴 검증이다.

산출물: output/maple-ui-font-20261225. 공식 원본 ZIP/배포 HTML, 글꼴 비교 이미지, 라이선스, cmap/언어 검사, native 원본 화면과 실행 파일/소스 해시를 함께 보존한다. Android/CDN/서버 배포는 하지 않는다.
