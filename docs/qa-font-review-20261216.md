# UI 글꼴 정리와 후보 비교

- 현재 한글/ASCII 기본 글꼴은 `Resources/fonts/neodgm.ttf`다. 버튼이 굵었던 원인은 다른 TTF가 아니라 `UiControls::outlinedText`에서 주변 8방향에 같은 문자를 2px 간격으로 추가로 그린 외곽선이었다. 일반 버튼의 이 중복 그리기를 제거하고 기본 글꼴 한 번만 그린다. 튜토리얼 전용 강조 외곽선은 별도 경로로 유지한다.
- 실제 사용하는 다국어/등록 닉네임 폴백은 `unifont-16.0.01.otf`다. 이것을 미사용으로 오인해 삭제하지 않는다.
- 미참조 옛 `Resources/fonts/font.ttf`는 `content/fonts/archive-20261216/font.ttf`에 같은 SHA256 보관본을 남기고 런타임 리소스/승인 목록에서 제거했다.
- 게임에서 사용하지 않는 홍보물용 Pretendard Bold와 라이선스는 `content/fonts/promotion/`으로 이동했다. 스토어 빌드/미리보기/과금 아이콘 생성 도구의 입력 경로도 그쪽으로 변경했다. 기존 스토어 후보/수출물은 다시 그리지 않았다.
- 런타임 자산 스테이징 1448개 승인 파일로 빌드 성공. 기존 1451개에서 해당 폰트 3개(폰트 파일 2개+라이선스 1개)가 빠졌다.

## 실제 폰트 파일 비교

`content/font-review-20261216/font-comparison.png`와 `index.html`.

현재 Neo둥근모 외곽선 유/무, 갈무리11/9/14, Noto Sans KR Regular(가변 축 wght=400)를 같은 22/24/28px로 비교했다. 다운로드한 TTF와 라이선스, 출처/해시는 `fonts/`, `manifest.json`에 있다. SIL OFL 파일을 확인했다. 게임 엔진/실물 기기 캡처가 아닌 PIL FreeType 렌더 비교이며, 후보를 기본 글꼴로 자동 적용한 상태가 아니다.

- Galmuri: https://github.com/quiple/galmuri
- NeoDunggeunmo: https://github.com/neodgm/neodgm
- Noto Sans KR: https://github.com/google/fonts/tree/main/ofl/notosanskr

픽셀 인상 유지 후보는 갈무리11/갈무리9, 일반 UI 가독성 비교 기준은 Noto Sans KR Regular다. 최종 교체 시 동일 크기의 실제 Cocos 렌더와 다국어/닉네임 글리프 범위를 재검증해야 한다.
