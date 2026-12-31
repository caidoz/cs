from pathlib import Path
import html
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/ui-polish-20261228'
panels=[]
for scene,title in [('lobby','로비'),('battle','전투')]:
    cards=[]
    for folder,label in [('before','변경 전'),('final','미세조정 후')]:
        src=f'{folder}/native-1408/{scene}.png'
        cards.append(f'<figure><a href="{src}"><img src="{src}" alt="{title} {label}"></a><figcaption>{label} · 640×1408</figcaption></figure>')
    panels.append(f'<section id="{scene}"><h2>{title}</h2><div class="pair">'+''.join(cards)+'</div></section>')
page='''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>로비·전투 UI 미세조정</title><style>*{box-sizing:border-box}body{margin:0;background:#111923;color:#f1f4f7;font:16px/1.6 system-ui,sans-serif}main{max-width:1100px;padding:30px 22px;margin:auto}h1{font-size:27px}h2{font-size:23px;margin-top:34px}p{max-width:900px;color:#bccbd4}a{color:#ffdc8a}.pair{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:22px;max-width:830px}figure{margin:0;min-width:0}img{display:block;width:100%;height:auto;border:1px solid #546673}figcaption{padding:8px 0}details{margin:30px 0}summary{cursor:pointer;color:#ffdc8a}</style><main><h1>로비·전투 UI 미세조정</h1><p>생성 시안이 아닌 실제 네이티브 실행 화면입니다. 배경·성·캐릭터 그림은 기존 그대로이며, 버튼과 룰렛·하단 메뉴의 크기·표기·간격을 조정했습니다.</p><p>로비는 전투 시작 400×72, 자원 수령·원정 280×64로 이름과 비용을 버튼 안에 표시합니다. 하단 메뉴는 다섯 이름이 모두 보입니다. 전투는 3개 버튼에 이름을 넣고 공격을 노란색으로 통일했으며, 룰렛만 348→384px로 확대했습니다. 기존 64px 정사각형 셀과 그리드·전장 기준 위치를 유지합니다.</p><p><a href="#lobby">로비</a> · <a href="#battle">전투</a> · <a href="verification.json">네이티브 터치 검증</a> · <a href="../../docs/qa-ui-polish-20261228.md">변경·검증 기록</a></p>'''+''.join(panels)+'''<details><summary>최대 9열×4행 판 · 실제 장비/동료</summary><div class="pair"><figure><img src="final-max/battle-1408/battle.png"><figcaption>9열×4행·64px 셀, 기존 실제 장비 footprint</figcaption></figure></div></details><details><summary>최소 화면 1:1.67 · 640×1069</summary><div class="pair"><figure><img src="final/native-1069/lobby.png"><figcaption>로비</figcaption></figure><figure><img src="final/native-1069/battle.png"><figcaption>전투</figcaption></figure></div></details><p>시각 비교는 별도의 준비된 로컬 QA 계정입니다. 실제 자산 보존과 메뉴/입장 입력은 같은 테스트 계정 안에서 별도로 검증합니다. 현재 자연 F2P 계정은 초기화하지 않았습니다.</p></main></html>'''
(OUT/'index.html').write_text(page,encoding='utf-8')
print('Wrote native before/after gallery')
