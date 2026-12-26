"""Assemble a local review from native captures and the shared tuning report."""
from pathlib import Path
import html, json, shutil

ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'output/deck-links-rebalance-20261226'
for lesson in ('equipment','multi-link','heal'):
 src=ROOT/'output/item-series/runtime'/f'crew-strategy-{lesson}-1408'
 dst=out/'tutorials'/lesson;dst.mkdir(parents=True,exist_ok=True)
 for name in ('crew-lesson-first.png','crew-lesson-ready.png','checks.log'):
  if (src/name).exists():shutil.copy2(src/name,dst/name)
def picture(path,caption):
 return f'<figure><a href="{path}"><img loading="lazy" src="{path}" alt="{html.escape(caption)}"></a><figcaption>{caption}</figcaption></figure>'
def gallery(items):return '<div class="gallery">'+''.join(picture(*item) for item in items)+'</div>'
gear=('무기','갑옷','신발','투구','장갑','바지')
body='''<h1>전투 덱 · 연결과 보조 장비</h1>
<p class="intro">동료는 닿은 주 장비 전부에 스킬을 연결합니다. 보조 장비는 단독 기여를 줄이고, 인접 지원을 강화했습니다.</p>
<p class="note">640×1408 네이티브 캡처 · 검증용으로 준비한 편성입니다. 이미지를 누르면 원본을 볼 수 있습니다.</p>
<h2>한 동료 → 두 무기</h2><p>실제 2칸 무기 두 개와 장갑을 배치했습니다. 금색 연결부와 수신 효과 아이콘을 확인하세요.</p>'''
body+=gallery([(f'native-links/deck-links-01-{state}.png',caption) for state,caption in [('ready','배치 완료 · 닿은 두 무기 강조'),('transfer','실제 행동 · 공급자에서 장비로 전달'),('result','각 무기 스킬의 실제 피해 정산')]])
body+='<h2>갑옷 · 회복 · 방어</h2><p>신발은 회복량, 투구는 방어막 보충, 바지는 피해 경감을 지원합니다. 공용 회복·보호막에는 상한을 적용합니다.</p>'
body+=gallery([('native-links/deck-links-02-ready.png','회복 동료와 신발·투구·바지 연결'),('native-links/deck-links-02-result.png','회복과 방어의 실제 정산'),('native-links/deck-links-03-result.png','보호 동료와 갑옷의 실제 정산')])
body+='<h2>겹침은 등급색과 구분</h2><p>붉은 등급 테두리와 달리 실제 겹침에는 빗금과 ‘겹침’ 배지가 나옵니다. 공격·포격·돌리기·턴 넘기기를 막고 에너지를 소모하지 않습니다.</p>'
body+=gallery([('native-links/deck-links-04-ready.png','실제 겹침 · 빗금과 경고 배지'),('native-links/deck-links-04-blocked.png','세 행동을 눌러도 배치·에너지 유지')])
body+='''<h2>1차 수치</h2><table><thead><tr><th>장비</th><th>단독 기여</th><th>인접 효과 · 1~6성</th></tr></thead><tbody>
<tr><td>무기 / 갑옷</td><td>주 장비의 기본값 유지</td><td>동료·보조 장비 효과 수신</td></tr>
<tr><td>장갑</td><td>교체 공격 증가분의 20%</td><td>무기 피해 +12~32% · 합계 최대 60%</td></tr>
<tr><td>투구</td><td>장비 방어값의 20%</td><td>갑옷 보충량 +15~40% · 합계 최대 60%</td></tr>
<tr><td>바지</td><td>방어값 20% / 체력 +1~6%, 합계 10%</td><td>갑옷의 피해 경감 4~14% · 최대 20%</td></tr>
<tr><td>신발</td><td>교체 체력 증가분의 20%</td><td>갑옷의 동료 회복량 +15~40% · 합계 최대 50%</td></tr></tbody></table>
<p>동료 스킬은 기존 위력 차이와 소유 강화를 유지하며 예산을 65%로 조정했습니다. 1개 연결은 예산의 100%, 2개는 각각 65%, 3개는 각각 50%입니다. 총 회복은 턴당 최대 체력의 8%, 동료 보호막은 10%까지입니다.</p>
<h2>6부위 실제 상세보기</h2>'''
body+=gallery([(f'native-details/retro-{i:02d}.png',name+' · 단독/인접 효과와 상한') for i,name in enumerate(gear)])
body+='<h2>동료 상세 · 실제 연결 효능</h2><p>위력 견적과 별도로 연결 대상, 강화율, 쿨타임 없음과 다중 연결 배율을 표시합니다.</p>'
body+=gallery([('native-companions/retro-13.png','무기 고무 +9% · 호출 기술과 함께 표시'),('native-companions/retro-14.png','반격 약화 · 턴 봉쇄 대신 피해 감소'),('native-companions/retro-17.png','고성급 동료 · 연결 효능과 레이드 구분')])
for lesson,title in [('equipment','보조 장비 연결'),('multi-link','한 동료로 여러 장비 지원'),('heal','회복과 갑옷 연결')]:
 body+=f'<h2>튜토리얼 · {title}</h2><p>확인은 설명만 닫습니다. 실제 배치와 행동이 끝난 뒤 완료합니다.</p>'
 body+=gallery([(f'tutorials/{lesson}/crew-lesson-first.png','설명과 이동 안내'),(f'tutorials/{lesson}/crew-lesson-ready.png','실제 드래그 후 행동 안내')])
body+='''<details><summary>검증 기록</summary><p>64종 × 연결 수 1~6개인 384개 배치와 장비 6단계의 계산·상한·저장 복원 검사를 통과했습니다. 상세 검증 상태는 아래 원본 기록에 있습니다.</p><ul><li><a href="balance-audit.csv">연결별 수치 검사 CSV</a></li><li><a href="native-links/checks.log">네이티브 연결·회복·겹침 검사</a></li><li><a href="native-all-complete/results.json">전체 스킬 네이티브 검사 결과</a></li><li><a href="../../docs/qa-deck-links-rebalance-20261226.md">규칙·수치·검증 문서</a></li></ul></details>'''
css='''*{box-sizing:border-box}body{margin:0;background:#101821;color:#edf2f5;font:17px/1.65 system-ui,sans-serif}main{max-width:1220px;margin:auto;padding:36px 24px 80px}h1{font-size:36px;margin:0}h2{font-size:25px;margin-top:46px}p{max-width:900px;color:#cdd9e0}.intro{font-size:21px}.note{font-size:14px;color:#96adb9}.gallery{display:grid;grid-template-columns:repeat(auto-fit,minmax(250px,1fr));gap:20px}figure{margin:0;background:#1a2833;border:1px solid #334b58;border-radius:10px;overflow:hidden}img{width:100%;height:auto;display:block}figcaption{padding:12px 16px;font-size:15px}a{color:#92d9ff}table{width:100%;border-collapse:collapse;font-size:16px}td,th{text-align:left;padding:13px;border-bottom:1px solid #334b58}th{background:#203542}details{margin-top:50px;padding:20px;background:#1a2833}summary{cursor:pointer}@media(max-width:650px){main{padding:24px 14px}.gallery{grid-template-columns:1fr}h1{font-size:28px}table{font-size:13px}td,th{padding:8px}}'''
(out/'index.html').write_text('<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>전투 덱 연결 시안</title><style>'+css+'</style><main>'+body+'</main></html>',encoding='utf-8')
print(out/'index.html')
