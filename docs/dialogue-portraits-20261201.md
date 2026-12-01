# 대화용 초상화와 궁정대신 튜토리얼

Mos5의 `Game Resource/illustor/face0.png`부터 `face11.png`까지를 인물·의상·표정·방향의 기준으로 삼았다. 기본 image_gen으로 각 얼굴을 개별 변환했으며, 기존 프로모션 캐릭터와 같은 굵은 픽셀·단순한 명암의 투명 96×96 RGBA로 정리했다. 배경이나 장식 프레임은 이미지에 포함하지 않는다.

- 최종 원본: `asset_library/production/dialogue-face0.png` ~ `dialogue-face11.png`
- 런타임: `res/dialogue-face0.png` ~ `res/dialogue-face11.png`
- 생성 프롬프트: [전체 기록](dialogue-face-prompts-20261201.json)
- 원본 생성물·검토표: `asset_library/work/dialogue-faces-20261201/`

대화는 `DrawDialoguePortrait(face, x, top, size)`로 0~11번 얼굴을 선택한다. 종횡비와 투명도를 유지하고 최근접 샘플링으로 그린다. 화자 이름과 본문은 이미지와 분리한다.

현재 튜토리얼 화자는 **6번 궁정대신**이다. 일반 전투·공성전·보스 습격 안내에 같은 초상화와 화자 이름을 표시하고, 성주에게 설명하는 존댓말로 통일했다. 나머지 얼굴은 이후 대화에서 같은 인덱스로 사용할 수 있다. 튜토리얼 완료·재접속·진행 및 보상 규칙은 바꾸지 않는다.

안내 카드는 왼쪽 96px 초상화와 오른쪽 제목·본문을 분리한다. 본문 높이는 실제 줄바꿈으로 계산하고, 조작 대상과 겹침이 가장 적은 위치를 선택하는 기존 방식을 유지한다. 건너뛰기 버튼은 공통 버튼 렌더러로 표시한다.
