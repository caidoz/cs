# iPhone 화면 비율 비교

7개 해상도 × 타이틀·로비·일반 전투 = 21장. index.html을 열어 비교한다.

Actual Windows native renderer at Apple full-rectangle aspect ratios. Not iOS, device, notch, safe-area or provider certification. Full-resolution PNGs are nearest-neighbor resizes of the retained 640-wide native captures.

기본 성과 동일한 샘플 재화, 전투에는 동료 카드 2장을 준비한 배치 검토 픽스처다. 게임 화면을 직접 다시 그리거나 개별 UI를 이미지 편집으로 옮기지 않았다.

| 대표 기기 | 해상도 | Apple 규격 |
|---|---|---|
| iPhone SE 3 | 750 × 1334 | [규격](https://support.apple.com/en-us/111866) |
| iPhone 13 mini | 1080 × 2340 | [규격](https://support.apple.com/en-us/111873) |
| iPhone 13 / 14 | 1170 × 2532 | [규격](https://support.apple.com/en-us/111872) |
| iPhone 15 / 16 | 1179 × 2556 | [규격](https://support.apple.com/en-us/111831) |
| iPhone 14 Plus | 1284 × 2778 | [규격](https://support.apple.com/en-us/111854) |
| iPhone 16 Pro | 1206 × 2622 | [규격](https://support.apple.com/en-us/121031) |
| iPhone 16 Pro Max | 1320 × 2868 | [규격](https://support.apple.com/en-us/121032) |

각 폴더의 `*-native.png`가 실행 캡처 원본이다. `title.png/lobby.png/battle.png`는 지정 해상도로 크기를 맞춘 파일이다. 네이티브 논리 높이 반올림에 따른 1픽셀 이내 비율 오차가 있다.

재생성: `python tools/ui/capture_iphone_viewports.py`. 먼저 별도 Debug 실행 파일 `cs.iphone-capture.exe`를 빌드한다.

## 폴더블 추가

Fold6·Fold7 각각 커버/펼침 세로/펼침 가로, Flip6 펼침을 추가했다. 총 14개 크기 × 3장 = 42장. index.html에서 아이폰과 함께 비교한다.

- Z Fold6 커버: 968 × 2376 · [삼성 규격](https://samsungmobilepress.com/media-assets/galaxy-z-fold6?tab=specs)
- Z Fold6 펼침·세로: 1856 × 2160 · [삼성 규격](https://samsungmobilepress.com/media-assets/galaxy-z-fold6?tab=specs)
- Z Fold6 펼침·가로: 2160 × 1856 · [삼성 규격](https://samsungmobilepress.com/media-assets/galaxy-z-fold6?tab=specs)
- Z Fold7 커버: 1080 × 2520 · [삼성 규격](https://www.samsungmobilepress.com/articles/samsung-galaxy-z-fold7-raising-the-bar-for-smartphones)
- Z Fold7 펼침·세로: 1968 × 2184 · [삼성 규격](https://www.samsungmobilepress.com/articles/samsung-galaxy-z-fold7-raising-the-bar-for-smartphones)
- Z Fold7 펼침·가로: 2184 × 1968 · [삼성 규격](https://www.samsungmobilepress.com/articles/samsung-galaxy-z-fold7-raising-the-bar-for-smartphones)
- Z Flip6 펼침: 1080 × 2640 · [삼성 규격](https://samsungmobilepress.com/media-assets/galaxy-z-flip6?tab=specs)

펼침 화면의 캡처 창은 비율 검토용으로 정규화한 크기이며 기기의 실제 dp 값이나 OS inset 측정값이 아니다. 기존 아이폰 ZIP은 앞선 21장, phone-foldable-screenshots.zip은 추가 화면을 포함한다.

전투 조작 분리 화면은 그리드 중심을 패널 세로 중앙에 둔다. 룰렛·보급력·행동 버튼은 그 아래에 일정 간격으로 이어지며, 낮은 창에서는 버튼이 화면 밖으로 나가지 않도록 셀 크기를 제한한다. 일반폰 배치와 전장 바닥/충돌 좌표는 유지한다.

전투 배경·선로는 전체 화면에 이어지고 조작 UI가 그 위에 놓인다. 수치 바는 그리드 위로, 룰렛과 행동 버튼은 아래로 간격을 벌린다. 배경 범위와 배우·충돌 좌표는 서로 독립적이다.

기본 전투 배치는 왼쪽 조작부 / 오른쪽 전장이다. 몬스터와 공격 방향을 반전하지 않는다. 그리드는 가로·세로 정중앙, 상태바는 상단, 룰렛·게이지·세 행동 버튼은 하단에 분산하고 전투 진행 표시는 기존보다 내려 배치한다.
