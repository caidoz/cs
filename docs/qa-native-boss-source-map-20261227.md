# 몬스터 연결 함수와 지속 보조 오브젝트 조사

공격표 수를 최종 패턴 수로 사용하지 않는다. `enemyData → SetEnemy/재생성 override → MoveObj dispatch → 본체 함수 → 지속 자식 함수 → 발사체` 순서로 추적한다. 아래 결과는 코드 연결 조사이며 모든 동작의 구현/검증 완료 보고가 아니다.

| ID | 몬스터 | 표 handler | 초기화 후 부모 handler | 초기화 지속 자식 handler |
|---:|---|---|---|---|
|3|가시껍질달팽이|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|4|늪의 주인|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|5|아이볼|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|6|칠흑의 기사|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|7|사하긴병사|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|8|맹독해파리|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|9|타락한 기사|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|10|슬라임|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|11|평원의 도적|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|12|거친발멧돼지|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|13|분노의 정령|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|14|마성의 불새|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|15|결빙의 석상|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|16|스노우맨|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|17|아이스마스크|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|18|스파크|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|19|다크미스트|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|20|스파크플랜트|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|21|라이트스피릿|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|22|딜루전소울|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|23|스트라이더|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|24|주인잃은 골렘|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|25|그레이트아머|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|26|우로보로스|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|27|탐욕의 살육자|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|28|드래곤좀비|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|29|떠도는 영혼|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|30|무혼의 기사|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|31|어둠의 마도사|SIGNMOVE|SIGNMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|32|공허한 갑주|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|33|안드로볼|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|34|메탈가우스|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|35|토드뮤턴트|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|36|아르곤|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|37|카툼|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|38|고대의 수호자|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|39|이프리트|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|40|프로스트|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|41|라이오너|ENEMYMOVE|MACHINEMOVE / MACHINEMANAGERMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|42|호루스|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|43|마도합성수|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|44|고대의 방주|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|45|아리만|FOGRAMOVE|FOGRAMOVE|FOGRASUBMOVE|
|46|티어맷|ENEMYMOVE|ENEMYMOVE / BAHAMUTBODYMOVE|BAHAMUTHEADMOVE / BAHAMUTNECKMOVE|
|47|죽음의 신|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|48|데브리온|ENEMYMOVE|DEBRIONBODYMOVE|DEBRIONARMMOVE|
|49|엘케인맨티스|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|50|테트라쉐도우|ENEMYMOVE|ENEMYMOVE|FOLLOWMOMMOVE|
|51|다크나이트|ENEMYMOVE|ENEMYMOVE|HANDMOVE|
|52|라베스|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|
|53|엘케인|ENEMYMOVE|ENEMYMOVE|직접 지정 없음; 이동 함수 내 생성 별도 확인|

## 지속 오브젝트 우선 검토

### 우로보로스 — ENEMY_DARKDRAGON

- 구성: 연결된 몸통/추종 부위
- 생명주기: MobiusMove가 연결 오브젝트의 위치/존재를 제어
- 공격 후보: 이동 컨트롤러/추종 부위 접촉을 실제 상태별 확인
- 판정 원칙: 상시 추종과 활성 공격 상태를 구분
- [MobiusMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:5841): 상태 ``; 생성 `직접 AddObject 없음`.

### 라이오너 — ENEMY_MACHINE

- 구성: 매니저/모서리 장치/공격체
- 생명주기: SetEnemy의 슬롯별 override와 매니저 생성 경로를 함께 봐야 함
- 공격 후보: 각 이동 함수의 레이저/이동 공격 상태를 개별 검토
- 판정 원칙: 표의 ENEMYMOVE/THUNDERBOSS_ATTACK 1개로 실제 동작 전체를 설명할 수 없음
- [MachineMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:6750): 상태 `ENEMY`; 생성 `ADDOBJ_MACHINELASERLINE`.
- [MachineManagerMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:6623): 상태 ``; 생성 `ADDOBJ_MACHINELASERLINE, ADDOBJ_MACHINEBOSS`.
- [MachineBossMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:6806): 상태 ``; 생성 `ADDOBJ_BOSSSHOT`.

### 고대의 방주 — ENEMY_SHIP

- 구성: 본체 + 개별 포대
- 생명주기: SetEnemy의 주석 처리된 경로와 RegenMove의 실제 생성 경로를 구분
- 공격 후보: 포대 포격 / 본체 레이저/가이드/약점 단계
- 판정 원칙: 현재 지역 편성 미사용; 표의 중립 대체로 공격 없음이라고 단정할 수 없음
- [ShipMainMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7205): 상태 `SHIP_NEUTRAL, SHIP_CANNONATTACK, SHIP_APPEARWEAK, SHIP_LASER, SHIP_GUIDESHOT, SHIP_CLOSEWEAK, SHIP_MOVEOUT, SHIP_MOVEIN, SHIP_WEAKMOVE, SHIP_WEAK, SHIP_MOVE`; 생성 `ADDOBJ_SHIPGUIDE, ADDOBJ_SHIPLASER`.
- [ShipSubMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7468): 상태 `SHIP_CANNONATTACK, SHIP_MOVE, SHIP_NEUTRAL, SHIP_CANNONBREAK`; 생성 `ADDOBJ_SHIPCANNONSHOT`.
- [RegenMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:11997): 상태 `SKILL_DIANA8`; 생성 `직접 AddObject 없음`.

### 아리만 — ENEMY_FOGRA

- 구성: 위성 2개
- 생명주기: SetEnemy에서 memcpy 생성, mom으로 부모 연결; 소멸성 탄환과 별개로 계속 공전. 공전 반경 95*_2X*zoom, 각속도 호출당 5/8도. 원본 발사 진입은 mainFrame>=720 && Random(100)>95, 공격 상태는 frame>=5에서 기본 상태로 복귀.
- 공격 후보: 본체 레이저 / 본체 방사탄 / 위성 3방향 발사
- 판정 원칙: 위성 기본 공전에는 공격 판정 없음; 공격 상태가 생성한 탄환에만 판정
- [FograMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7776): 상태 `FOGRA_NEUTRAL, FOGRA_BULLET, FOGRA_MOVE, FOGRA_LASER`; 생성 `ADDOBJ_FOGRABULLET`.
- [FograSubMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7903): 상태 `FOGRA_SUBFOGRA, FOGRA_SUBFOGRA_ATTACK`; 생성 `ADDOBJ_FOGRASUBBULLET`.

### 티어맷 — ENEMY_BAHAMUT

- 구성: 목 3개 + 머리 1개
- 생명주기: BahamutReady가 생성하고 부모/목 연결을 유지
- 공격 후보: 머리 화염 / 머리 탄환 / 머리 물리 공격
- 판정 원칙: 목의 추종 동작 자체를 별도 공격으로 세지 않음
- [BahamutReady](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7171): 상태 ``; 생성 `직접 AddObject 없음`.
- [BahamutBodyMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7123): 상태 `BAHAMUT_NEUTRAL, BAHAMUT_FIRE, BAHAMUT_BULLET, BAHAMUT_ATTACK`; 생성 `직접 AddObject 없음`.
- [BahamutNeckMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7095): 상태 ``; 생성 `직접 AddObject 없음`.
- [BahamutHeadMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:6956): 상태 `BAHAMUT_HEAD_NEUTRAL, BAHAMUT_HEAD_FIRE, BAHAMUT_HEAD_BULLET, BAHAMUT_HEAD_ATTACK`; 생성 `ADDOBJ_BAHAMUTFIRE, ADDOBJ_BAHAMUTBULLET`.

### 데브리온 — ENEMY_CASTLE_BOSS1

- 구성: 팔 4개
- 생명주기: SetEnemy가 4개 팔을 별도 OBJECT로 생성, 상/하 및 좌/우 별도 상태
- 공격 후보: 본체 폭탄 / 본체 탄환 / 상단 팔 이동/탄환 / 하단 팔 이동/탄환
- 판정 원칙: 팔 기본/이동/사망 상태와 발사 상태를 구분해야 함
- [DebrionBodyMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7550): 상태 `CASTLEBOSS1_BODY_BOMB, CASTLEBOSS1_BODY_MOVEWAIT, CASTLEBOSS1_BODY_BULLET, CASTLEBOSS1_BODY_NEUTRAL`; 생성 `ADDOBJ_DEBRIONBOMB, ADDOBJ_DEBRIONBULLET`.
- [DebrionArmMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:7643): 상태 `CASTLEBOSS1_DARM_DIE, CASTLEBOSS1_UARM_DIE, CASTLEBOSS1_DARM_MOVE, CASTLEBOSS1_UARM_MOVE, CASTLEBOSS1_DARM_BULLET, CASTLEBOSS1_UARM_BULLET, CASTLEBOSS1_DARM_NEUTRAL, CASTLEBOSS1_UARM_NEUTRAL`; 생성 `ADDOBJ_DEBRIONBULLET`.

### 테트라쉐도우 — ENEMY_CASTLE_BOSS3

- 구성: 상/하 껍질 2개 + 생성 벌레
- 생명주기: SetEnemy에서 FOLLOWMOMMOVE 껍질 생성; 별도 벌레 생성 경로도 존재
- 공격 후보: 본체 원본 공격표 / 생성 벌레/폭탄/가시 경로
- 판정 원칙: 껍질 표시/추종은 공격 패턴과 분리
- [FollowMomMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:9132): 상태 ``; 생성 `직접 AddObject 없음`.
- [EnemyMove_AddObj](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:9587): 상태 ``; 생성 `ADDOBJ_BOSS3BUG, ADDOBJ_BOSS3BOMB, ADDOBJ_BOSS3IMPALE`.

### 다크나이트 — ENEMY_CASTLE_BOSS4

- 구성: 손 2개
- 생명주기: SetEnemy가 HANDMOVE 손을 생성, mom 및 서로의 tileX1 연결 유지
- 공격 후보: 손 내려찍기/공격 / 손 붙잡기 계열
- 판정 원칙: HAND_NEUTRAL/RETURN 추종을 공격으로 처리하면 안 됨
- [HandMove](/C:/Users/polyp/Desktop/CP/cs/Classes\Func_Movement.cpp:9138): 상태 `CASTLEBOSS4_HAND_NEUTRAL, CASTLEBOSS4_HAND_MOVE, CASTLEBOSS4_HAND_DOWN, CASTLEBOSS4_HAND_ATTACK, CASTLEBOSS4_HAND_RETURN, CASTLEBOSS4_HAND_GRABMOVE, CASTLEBOSS4_HAND_GRAB, CASTLEBOSS4_HAND_MOMMOVE`; 생성 `직접 AddObject 없음`.

## 제한과 다음 검증

- 단순 탄환은 자신의 수명/충돌 뒤 소멸하고, 위성/손/목/포대/껍질 같은 지속 객체는 별도 상태 머신을 갖는다. 후자의 기본 상태는 무공격이며 공격 상태에서만 생성/활성화한 판정을 써야 한다.
- `SetEnemy`에 없다는 이유만으로 자식 없음으로 판정하지 않는다. 이동 함수 내부 생성, `RegenMove`, `BahamutReady`, CMF 모션 이벤트와 `AddObject` 정의도 확인한다.
- 여러 중립/이동/복귀 상태를 공격 패턴으로 각각 세지 않는다. 하나의 준비→공격→회복 경로를 묶고, 지속 자식이 독립적으로 발사/돌진하면 그 경로도 턴 패턴으로 등록한다.
- 원본 방/타일/전역 ao[] 컨트롤러를 아레나에서 무작정 실행하지 않는다. 실제 생성·이동·발사 조건을 지역 전투 좌표로 옮기고, 동일한 화면 경로/충돌/HP 감소로 검증한다.
