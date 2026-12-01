# face3~face10 전신 일러스트

외형을 추정해서 인물을 연결하지 않고 원본 Mos5 `Core.c`의 `movie.face` 분기(약 3975~4025행)를 확인했다. 그 코드가 사용하는 CMF 상수를 현재 `Classes/Def/CmfDef.h`의 c번호와 대조했다.

| 얼굴 | 현재 CMF | 캐릭터 |
|---|---|---|
| face3 | c96 / CMF_NPC_LORA | 로라 공주 |
| face4 | c112 / CMF_NPC_EVAN | 에반 |
| face5 | c84 / CMF_NPC_LUISE | 루이제 |
| face6 | c93 / CMF_NPC_SEBASTIAN | 세바스찬·궁정대신 |
| face7 | c111 / CMF_NPC_ELEIN | 엘레인 |
| face8 | c95 / CMF_NPC_DELPIOS | 델피오스 |
| face9 | c110 / CMF_NPC_ELKEIN | 엘케인·검사 |
| face10 | c109 / CMF_NPC_LABETH | 라베스 |

얼굴은 기존 `dialogue-faceN.png`, 의상·전신 구조·장비는 해당 `cN.png` 파츠 시트를 기준으로 한다. 부유하는 탄·광선·공격 잔상은 장비로 잘못 그리지 않는다. 맥스의 전신 일러스트를 픽셀 밀도와 재질 스타일의 기준으로 삼는다.

엘케인(face9 / c110)은 **검사**다. c110에 있는 긴 검을 들며, 부메랑·지팡이로 바꾸지 않는다. 맥스는 픽셀 스타일만 참고하며 맥스의 부메랑을 다른 캐릭터에게 복사하지 않는다.

엘케인의 검은 날·가드·손잡이가 한 직선 축에 놓이는 직검이다. 검을 든 팔은 어깨에서 자연스럽게 내려오고 손목을 꺾지 않는다. 옆에서 검 끝을 위로 향하게 세워, 칼날과 몸 사이의 간격을 확보한다.

기본 image_gen으로 한 캐릭터씩 제작하고, 최종 파일은 투명 96×96 RGBA 픽셀아트로 저장한다. 전신과 신발이 모두 보이고, 배경과 프레임은 없다. 기존 대화용 얼굴과 전투 CMF 파츠를 덮어쓰지 않는 별도 전신 일러스트다.

최종 파일: `asset_library/production/npc-fullbody-face3.png` ~ `npc-fullbody-face10.png`.
생성 원본과 검토표: `asset_library/work/npc-fullbody-20261201/`.
프롬프트: `docs/npc-fullbody-prompts-20261201.json`.

현재 요청은 전신 일러스트 제작이다. 화면에서 사용처가 정해지면 선택된 최종 파일만 런타임 카탈로그에 승격한다. 사용하지 않는 이미지의 런타임 등록이나 프리로드는 하지 않는다.
