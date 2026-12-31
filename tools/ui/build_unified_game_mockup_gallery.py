"""Present generated concept art and attributed reference-screen observations."""
from pathlib import Path
import html,json

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/unified-game-mockup-20261227'
refs=json.loads((OUT/'references/manifest.json').read_text(encoding='utf-8'))
selected=[
 ('guardian-tales-01.png','가디언 테일즈 · 로비','성·길·시설이 화면 가장자리까지 이어집니다. 버튼이 별도의 큰 면을 차지하지 않고 세계 위에 놓입니다. 우리 로비에는 성 주변의 근경·중경·원경을 연결하는 구도로 참고합니다.'),
 ('guardian-tales-06.png','가디언 테일즈 · 전투','캐릭터가 없는 바닥도 전장의 일부이며, 공격 범위와 지형 정보가 이어집니다. 배경을 단색 여백처럼 남기지 않는 점을 참고합니다.'),
 ('crusaders-quest-06.png','크루세이더 퀘스트 · 로비','건물·주민·길이 한 장면을 이루고 메뉴는 그 위와 아래에 밀착합니다. 화면에 실제 게임 세계가 넓게 보입니다. 현재 성의 외형을 유지하면서 구도와 UI 배치를 참고합니다.'),
 ('crusaders-quest-07.png','크루세이더 퀘스트 · 전투','영웅과 보스, 공격이 크게 읽히며 하단 스킬 조작부가 전장과 가깝습니다. 교전 주체와 접촉 순간의 비중을 참고합니다.'),
 ('king-god-castle-05.png','킹갓캐슬 · 편성/수집 홍보 이미지','단순한 바닥과 작은 캐릭터만으로도 대상이 촘촘히 보입니다. 별도의 큰 카드 여백보다 캐릭터·장비 자체의 점유율이 높습니다. 아래 광고 문구가 포함된 홍보 이미지로 구분합니다.'),
 ('king-god-castle-04.png','킹갓캐슬 · 전투 홍보 이미지','전투가 포함된 홍보 이미지입니다. 확대 캐릭터와 문구가 포함되어 실플레이 전체 비율의 근거로 사용하지 않습니다.'),
]
cards=[]
for file,title,note in selected:
    row=next(r for r in refs if r['file']==file)
    cards.append(f'''<figure><a href="references/{file}"><img loading="lazy" src="references/{file}" alt="{html.escape(title)}"></a><figcaption><h3>{html.escape(title)}</h3><p>{html.escape(note)}</p><a href="{html.escape(row['source'])}">공식 스토어 출처</a></figcaption></figure>''')
page='''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>1:2.2 픽셀 게임 화면 시안</title><style>
*{box-sizing:border-box}body{margin:0;background:#111922;color:#eef3f6;font:16px/1.65 system-ui,sans-serif}main{max-width:1360px;margin:auto;padding:30px 24px}h1{font-size:28px}h2{font-size:22px;margin-top:40px}h3{font-size:17px;margin:8px 0}p{max-width:1000px;color:#b9c7d1}a{color:#ffd58a}.concept{display:block;width:100%;height:auto}.reference-grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:28px}.reference-grid figure{margin:0;min-width:0;background:#19232e;padding:14px}.reference-grid img{width:100%;height:auto;max-height:600px;object-fit:contain;object-position:top;background:#0a1016}figcaption p{font-size:14px}.comparison{display:flex;gap:24px;align-items:start;overflow-x:auto}.comparison figure{margin:0;flex:0 0 320px}.comparison img{display:block;width:320px;height:auto}.old-phone{width:320px;height:704px;background:#080b10}.old-phone:before{content:'';display:block;height:56px}.old-phone:after{content:'';display:block;height:40px}.tag{color:#ffdc8c;font-size:14px}details{margin:24px 0}summary{cursor:pointer;color:#ffd58a}@media(max-width:700px){main{padding:20px 12px}.reference-grid{grid-template-columns:1fr}}
</style><main><h1>1:2.2 폰 · 로비와 전투 시안</h1><p class="tag">640×1408 화면 기준 · 내부 구성 640×1216 · 전투판 9열×4행·64px 기준</p><p>목표는 도트 세계와 캐릭터가 화면을 채우고, 로비·전투·버튼이 같은 게임으로 보이도록 하는 것입니다. 위·아래 안전 영역은 한 번만 제외하고 배경은 화면 끝까지 이어줍니다.</p><p>이미지 생성 도구로 만든 디자인 시안입니다. 실제 게임 적용본이나 픽셀 단위의 구현 검증 자료가 아닙니다. 칸 수·기존 아이템 형태·한글·수치는 구현 단계에서 원본 데이터로 구성해야 합니다. 시안의 배치·소유량은 예시이며 계정이나 보상을 변경하지 않았습니다.</p>
<p><a href="phone22.html">640×1408 실제 프레임 비교 열기</a> · <a href="verified-layout.json">출력 크기·안전 영역·36칸 검증</a></p><img class="concept" src="lobby-battle-22-verified.png" alt="각각 640×1408로 검증한 로비와 전투 통합 디자인 시안">
<h2>구성에서 바꾼 점</h2><p>로비는 원래 바퀴 달린 성과 주민을 중심으로 근경·중경·원경을 이어줍니다. 전투는 영웅·적·공격과 판·룰렛·조작부를 한 흐름으로 붙입니다. 버튼은 같은 외곽선·윗면·아랫면 규칙을 사용합니다. 큰 빈 패널을 늘리는 대신 실제 도트 콘텐츠가 보이는 면적을 높이는 방향입니다.</p>
<h2 id="references">확인한 다른 게임의 로비·전투</h2><p>아래는 공식 스토어에서 확인한 화면입니다. 가디언 테일즈와 크루세이더 퀘스트는 가로 화면이므로 구도와 세계/UI의 연결 방식을 참고했습니다. 킹갓캐슬 이미지는 홍보 문구·확대 그림의 포함 여부를 구별했습니다. 외부 그림을 우리 게임 리소스로 사용하지 않았습니다.</p><div class="reference-grid">'''+''.join(cards)+'''</div>
<h2>현재 화면 비교</h2><div class="comparison"><figure><div class="old-phone"><img src="../portrait-19-corrected-20261227/native-1216/lobby.png"></div><figcaption>현재 로비 · 1:2.2 안에 1:1.9 구성</figcaption></figure><figure><div class="old-phone"><img src="../portrait-19-corrected-20261227/native-1216/battle.png"></div><figcaption>현재 전투 · 1:2.2 안에 1:1.9 구성</figcaption></figure></div>
<p><a href="prompt-final.txt">최종 생성 프롬프트</a> · <a href="references/all.html">수집한 참고 이미지 전체</a> · <a href="../screen-density-20261227/index.html">기존 네이티브 전투·메뉴 검토</a></p></main></html>'''
(OUT/'index.html').write_text(page,encoding='utf-8')
print('Wrote 1:2.2 concept gallery and six attributed reference panels')
