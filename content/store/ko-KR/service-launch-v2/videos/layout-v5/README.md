# 장면별 아트와 실제 행동에 맞춘 30초 편집

우선 검토: `../google/gameplay-1920x1080-dynamic-v5.mp4`. `layout-samples.png`는 9컷 모두의 중간 프레임이다. 이전 v4 결과는 보존한다.

주변 홍보 배경은 세 장으로 교체된다: 장비 제작(merge), 방 건설과 증축(growth), 병사들이 성 내부와 발코니에서 교전하는 공성전(siege). 먼 배경은 낮은 대비의 실루엣과 작은 달로 제한했다. built-in image_gen으로 승인 v4 아트를 참고해 만들었으며 실제 인게임 화면을 뜻하지 않는다.

실제 공성전은 기존 규칙대로 성 앞 진형의 동료가 공격한다. 격리 촬영에서 공성전 진입 후 28칸 진형에 동료 12명을 배치해 다시 촬영했다. 소유권/유료 32칸/밸런스/실제 계정은 바꾸지 않는다. 성 안의 병사가 공격하는 모습은 홍보 아트이며 게임 전투 기능을 추가한 것이 아니다. 실제 유저 대전으로 표현하지 않는다.

기존 컷의 마지막 2초는 일반 공격인데 포격 자막을 사용하고 있었다. v5에서는 공성전 공격 전체를 5초로 편집하고 공성전을 설명하는 문구로 바꿨다. 일반 성장 전투는 공격과 포격이 섞여 있어 행동을 단정하지 않는 성장 문구를 쓴다. 합성 컷도 최종 성급을 전설 등급으로 단정하지 않는다. 음원은 새 촬영의 실제 요청 효과음 로그에 맞춰 다시 구성한다.

재생성: `python tools/store/build_promo_v5.py`. 네이티브 재촬영 자료는 기본적으로 `output/promo-v5-capture/sources`에서 읽으며, 결과와 재편집에 필요한 10초 공성전 영상/30초 소스/음원/로그는 `../sources/v5/`에 보관한다. 배포 영상은 1920×1080/30fps/900프레임/30초, 전체 디코딩 및 해시를 검사한다. Apple 제출용은 실제 iOS 촬영 교체가 필요하다.

## 이미지 생성 프롬프트

공통: Create a 16:9 wide promotional background plate for Castle Survivor, matching this reference's detailed pixel art and purple/gold mobile castle identity. No text, logos, borders, phone mockups or gameplay windows. Important correction: background scenery must be QUIET: flat deep navy moonlit sky, only two subtle distant silhouettes, muted small moon. No waterfalls, dramatic mountains, busy cloud banks, distant lit cities, or competing architecture. Concentrate detail in near foreground subjects. Leave middle 40 percent relatively quiet to receive separately composited actual gameplay. Never create fake UI.

Merge: This plate is for equipment merging. Left foreground: purple-gold castle armory wall, a wooden rack with a simple wooden club, steel sword and brilliant emerald blade arranged as a readable progression, original medieval pixel game aesthetic. Right foreground: three small heroes with weapons at an anvil, a few warm forging sparks and golden mechanical roulette gears near bottom. Strong orange-gold accents, low noise, no armies. Make weapons and workshop the key subject, not scenery.

Growth: This plate is for castle room construction and expansion. Left foreground a smaller purple/gold rail castle with open workshop rooms, visible ladders, timber scaffolds and three small builders working; right foreground a much larger finished ornate rail castle with warm lit rooms and short thick front cannon. Show readable small-to-large growth story. Keep structures on railway, humans tiny relative to castles, controlled warm window light. No fighting or monster army.

Siege: This plate is for a castle siege. Two enormous mobile purple-gold castles confront each other at left and right frame edges across a quiet railway gap. Many small pixel soldiers populate the exposed rooms, balconies and battlements, humans scaled tiny to the huge structures. Soldiers in varied clear attack poses with bows, guns and staffs, controlled volleys of a few arrows and magic projectiles traveling between castles across lower mid area. Both front cannons point toward each other. A dense believable garrison fills the CASTLES, not just a few big heroes on the ground. Quiet navy background, no distant busy scenery. This is promotional illustration, not gameplay.
