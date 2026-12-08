"""Publish exact native-exported shop odds, not the retired rewardBoxData table."""
from pathlib import Path
import argparse,hashlib,html,json
p=argparse.ArgumentParser();p.add_argument('export',type=Path);a=p.parse_args();root=Path(__file__).resolve().parents[2]
assert a.export.resolve().is_relative_to(root/'output/store-review')
data=json.loads(a.export.read_text(encoding='utf-8'));assert [v['hero_mask'] for v in data['profiles']]==[1,3,5,7]
files=['Classes/Func_Gacha.cpp','Classes/Config/ShopConfig.h','Classes/Func_Item.cpp','Classes/Data/MergeTreeData.h','Resources/data/content.pack']
data['source_sha256']={f:hashlib.sha256((root/f).read_bytes()).hexdigest() for f in files}
script=json.dumps(data,ensure_ascii=False,separators=(',',':')).replace('<','\\u003c')
page='''<!doctype html><html lang="ko"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Castle Survivor 보물상자 확률 정보</title><style>body{font:18px/1.6 sans-serif;max-width:1000px;margin:32px auto;padding:20px;color:#222}table{border-collapse:collapse;width:100%}td,th{padding:8px;border:1px solid #aaa;text-align:left}select{font-size:18px;padding:8px}code{overflow-wrap:anywhere}small{color:#555}</style>
<h1>Castle Survivor 보물상자 확률 정보</h1><p>현재 상점과 패스에서 받는 보물상자의 실제 정수 추첨권을 직접 추출한 표입니다. 계정의 획득 히어로에 따라 동료 후보와 확률이 달라집니다. 잠긴 히어로를 선택하면 그 히어로가 해금되는 것은 아닙니다.</p>
<p>상자 안 동료·장비 카드 수는 표시 범위에서 균등 추첨합니다. 각 카드 추첨은 독립이며 중복이 나올 수 있습니다. 골드는 별도 확률로 한 장 추가되고 표시 범위의 정수 금액에서 균등 추첨합니다. 이 상점 상자에는 숨은 천장, 럭키 승급, 중복 제거, 에너지 카드가 없습니다. 전투·출석·일일 무료 보상의 확정 영웅 조각은 이 유료 추첨과 별개입니다.</p>
<label>획득 히어로 <select id="hero"><option value="1">검사</option><option value="3">검사 + 거너</option><option value="5">검사 + 부메랑헌터</option><option value="7">검사 + 거너 + 부메랑헌터</option></select></label>
<label>상자 <select id="tier"></select></label><p id="summary"></p><p><small>카드 1장당 개별 확률입니다. 표시 소수점은 반올림되며, 정확한 비율은 추첨권 수 / 총 추첨권입니다. 여러 장 중 한 개 이상을 얻는 확률은 1−(1−p)^장수입니다.</small></p>
<table><thead><tr><th>이름</th><th>종류/상세 ID</th><th>별</th><th>확률</th><th>추첨권</th></tr></thead><tbody id="rows"></tbody></table><p><a href="privacy.html">개인정보처리방침</a> · <a href="account-deletion.html">계정 삭제</a></p><script id="data" type="application/json">__DATA__</script><script>
const data=JSON.parse(document.getElementById('data').textContent),hero=document.getElementById('hero'),tier=document.getElementById('tier'),names=['브론즈','실버','골드','플래티넘','다이아','레전드'];
names.forEach((name,i)=>{const option=document.createElement('option');option.value=i;option.textContent=name;tier.append(option)});
function draw(){const row=data.profiles.find(v=>v.hero_mask===Number(hero.value)).tiers[Number(tier.value)];document.getElementById('summary').textContent=`동료·장비 카드 ${row.cards_min}~${row.cards_max}장 / 골드 추가 확률 ${row.gold_pct}% (${row.gold_min.toLocaleString()}~${row.gold_max.toLocaleString()}) / 총 추첨권 ${row.total_tickets.toLocaleString()}`;const body=document.getElementById('rows');body.replaceChildren();row.items.forEach(item=>{const tr=document.createElement('tr');[item.name,`${item.type}/${item.detail}`,item.stars,item.percent.toFixed(6)+'%',item.tickets+'/'+row.total_tickets].forEach(value=>{const td=document.createElement('td');td.textContent=value;tr.append(td)});body.append(tr)})}hero.onchange=tier.onchange=draw;draw();</script></html>'''.replace('__DATA__',script)
(root/'server/web/rates.html').write_text(page,encoding='utf-8')
(root/'content/store-odds.json').write_text(json.dumps(data,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print('Generated four hero masks x six exact paid-loot tables from the native draw function.')
