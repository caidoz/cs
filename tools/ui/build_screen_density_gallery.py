from pathlib import Path
import html

ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'output/screen-density-20261227'
panels=[
 ('battle-1069/battle.png','전투 · 1:1.67 · 최대 판','9×4 판과 64px 셀은 이미 가로를 채웁니다. 전장 주체의 크기와 중앙의 시선 집중을 먼저 검토합니다.'),
 ('battle-1216/battle.png','전투 · 1:1.9 전체 캡처','이 화면은 현재 내부 안전 여백이 포함된 기준 캡처입니다. 순수 구성 영역 수정본은 위의 별도 링크에서 비교합니다.'),
 ('menus-1069/dock-page-1.png','장비 · 실제 소유량이 적은 계정','목록이 한 장뿐인 상태입니다. 긴 빈 스크롤 영역과 멀리 떨어진 합성 액션이 허전함을 키웁니다.'),
 ('populated-1069/cycle-000-01-equipment.png','장비 · 준비된 다수 소유 계정','아이템이 많으면 목록 밀도는 충분합니다. 단순히 모든 카드와 버튼을 크게 만드는 방식은 적합하지 않습니다.'),
 ('populated-1069/cycle-000-08-crew.png','동료 · 준비된 64종 소유 계정','카드 안 캐릭터/무기 비중을 높이고, 카드 아래 이름과 다음 행까지의 간격을 상태별로 정리할 후보입니다.'),
 ('menus-1069/dock-page-2.png','동료 · 미소유 상태','그레이 카드와 빈 상단 방이 화면을 채웁니다. 실제 소유와 배치 상태를 유지하면서 주제가 보이는 구성이 필요합니다.'),
 ('populated-1069/cycle-000-09-crew-detail.png','동료 상세','캐릭터·기술 그림의 비중을 늘리고 수치·기술·강화가 이어지는 길이를 줄일 후보입니다.'),
 ('menus-1069/dock-page-3.png','성 · 초반 시설 2개','소형 성과 시설 2개 아래 큰 여백이 남습니다. 성/시설 그림의 비중과 콘텐츠 높이에 맞는 배치를 검토합니다.'),
 ('menus-1069/dock-page-0.png','상점 · 재화','상대적으로 상품 그림과 가격이 잘 채웁니다. 기존 공통 가격 버튼 크기를 유지하고 개별 간격만 검토합니다.'),
 ('reference/store-4.png','템빨용사 · 공식 홍보 스크린샷','광고 문구와 확대 캐릭터 오버레이가 포함되어 있습니다. 실제 전투 부분의 도트 주체 비중을 참고하며 실플레이 전체 검증으로 취급하지 않습니다.'),
]
cards=[]
for src,title,body in panels:
 if (OUT/src).exists():
  cards.append(f'<figure><a href="{html.escape(src)}"><img src="{html.escape(src)}" loading="lazy"></a><figcaption><strong>{html.escape(title)}</strong><p>{html.escape(body)}</p></figcaption></figure>')
page='''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>전투·메뉴 화면 밀도 검토</title><style>*{box-sizing:border-box}body{margin:0;background:#101821;color:#edf3f7;font:16px/1.65 system-ui,sans-serif}main{max-width:1400px;margin:auto;padding:28px}h1{font-size:28px}header p{max-width:1000px;color:#b9c8d5}a{color:#ffd58a}.grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:30px}figure{margin:0;min-width:0}img{display:block;width:100%;height:auto;border:1px solid #536273}figcaption{padding:12px 0}figcaption p{font-size:14px;color:#b9c8d5;margin-top:5px}@media(max-width:900px){.grid{grid-template-columns:repeat(2,minmax(0,1fr))}}@media(max-width:560px){.grid{grid-template-columns:1fr}}</style><main><header><h1>전투·메뉴 화면 밀도 검토</h1><p>9열×4행 · 셀 64px 유지. 도트 캐릭터·장비·시설이 차지하는 비중을 늘려, 실제 플레이 내용이 풍부하게 보이는 방향을 검토했습니다.</p><p>격리된 네이티브 화면입니다. 소유량이 적은 계정과 준비된 다수 소유 fixture를 구별했습니다. 전투는 준비된 최대 판이며 자연 획득·전체 전투 연출 검증이 아닙니다. 아래는 현재 화면과 수정 방향이며, 메뉴 재배치를 적용한 결과물은 아닙니다.</p><p><a href="../portrait-19-corrected-20261227/index.html">안전 영역 중복을 제거한 1:1.9 구성 비교</a> · <a href="../../docs/qa-screen-density-20261227.md">관찰·검증 기록</a> · <a href="https://play.google.com/store/apps/details?hl=ko&amp;id=com.fiveminlab.overgeared.hero.backpack.merge">템빨용사 공식 이미지 출처</a></p></header><div class="grid">'''+''.join(cards)+'''</div><p>주요 메뉴 2개 높이에서 각 6장 캡처 완료. 추가 all-menu 탐색은 전투 덱 진입 검사에서 실패했으며 기록을 보존했습니다. 개별 화면의 시각 검토를 전체 탐색 테스트 통과로 표기하지 않습니다.</p></main></html>'''
(OUT/'index.html').write_text(page,encoding='utf-8')
print(f'Wrote {len(cards)} reviewed screen panels')
