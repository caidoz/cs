> Updated by the latest user correction: all menu captions, including yellow/green/disabled button text and prices, use white (#FFFFFF), one black native glyph-pixel outline and the existing subtle lower shadow. Button role fills, sizes and touch bounds remain unchanged. This supersedes dark-caption and face-only contrast rules below.

# 공통 버튼 색상 원칙

색상은 행동의 역할을 구분하고, 글자색은 실제 버튼 바탕과 충분한 명도 차이를 갖도록 정한다. 글자뿐 아니라 가격·수량·버튼 안의 보조 문구에도 같은 원칙을 적용한다.

| 역할 | 버튼 바탕 | 글자 | 적용 예 |
| --- | --- | --- | --- |
| 주요 행동·구매·자원 사용 | 노랑 `#FFC400` | 짙은 남색 `#142536` | 전투 시작, 구매, 건설 |
| 수령·확인·적용 | 밝은 초록 `#72BD32` | 짙은 남색 `#142536` | 자원 수령, 무료 보상, 확인 |
| 이동·보기·취소 | 파랑 `#1976AC` | 흰색 `#FFFFFF` | 상세 보기, 히어로 강화 화면 열기, 뒤로 |
| 삭제·포기·초기화 | 빨강 `#C84337` | 흰색 `#FFFFFF` | 전투 포기, 초기화 |
| 실제 비활성·잠금·완료 | 회색 `#393939` | 밝은 회색 `#D0D4DA` | 부족한 비용, 미해금, 수령 완료 |

선택된 메뉴 탭은 노랑 바탕과 남색 글자를 사용한다. 로비 하단 선택 메뉴의 보라색 바탕·금색 테두리는 유지하며 글자는 흰색이다. 활성 버튼을 회색으로 꾸미지 않으며, 비활성을 글자색만으로 표시하지 않는다.

버튼 안 글자와 가격 숫자는 같은 색이다. 일반 설명·헤더·버튼 밖 제목은 기존 기본 흰색을 유지한다. 기존 메이플스토리 글꼴과 다국어 fallback, 얕은 하단 그림자를 유지하고 새 외곽선을 추가하지 않는다. Apple·Google 공식 버튼 이미지는 수정하지 않는다. Guest 버튼은 기존 어두운 바탕과 흰색 글자, 글자만 아래 4픽셀 보정을 유지한다.

색상 쌍의 대비는 기본 4.5:1 이상이며, 비활성 글자는 7:1 이상이다. 노랑/남색은 9.76:1, 초록/남색은 6.71:1, 파랑/흰색은 4.97:1, 빨강/흰색은 4.87:1이다. 사용자 지정 바탕이 생기면 실제 바탕과 더 높은 대비를 만드는 흰색/남색을 공통 정책에서 고른다.

구현은 `UiButtonColorPolicy.h`의 색상·대비 규칙, `RaisedButtonStyle.h`의 공통 팔레트, `DrawUiActionButton`의 모든 메뉴 경로가 담당한다. `PixelTextStyle::CaptionInkScope`는 버튼 글자를 그리는 동안에만 글자색을 지정하고 원래 상태를 복원한다. 전역 일반 UI를 흰색으로 그리는 기존 동작이 버튼 지정색까지 덮어쓰던 문제를 이 범위 안에서 해결한다.

이 문서는 2026-12-26의 버튼 역할·크기 정책을 유지하면서 색상 값과 버튼 글자색만 갱신한다. 이전의 ‘모든 버튼 흰색 글자’ 지시는 이 공통 버튼 규칙으로 대체한다. 터치 영역·가격·보상·계정·저장·시계는 변경하지 않는다.
