"""Read-only price/value review. Never activates SKUs or changes grants."""
from pathlib import Path
import csv,json,re
from decimal import Decimal
root=Path(__file__).resolve().parents[2];out=root/'output/store-catalog-audit';out.mkdir(exist_ok=True,parents=True)
expected=['coin_01','coin_02','coin_03','coin_04','coin_05','coin_06','starter','pass_adventure','pass_collection','pass_boss','growth_robin','growth_diana','growth_maxx','grid_32']
prices=[1100,2200,5500,22000,55000,110000,1100,9900,14900,19900,14900,14900,14900,19900]
usd=['0.99','1.99','4.99','19.99','49.99','99.99','0.99','8.99','12.99','17.99','12.99','12.99','12.99','17.99']
rows=list(csv.DictReader((root/'docs/store/play_products_20261206.csv').open(encoding='utf-8-sig',newline='')))
active=[r for r in rows if r['status']=='active'];assert [r['product_id'] for r in active]==expected
for row in active:
 for lang in ('ko','en'):
  assert len(row[f'title_{lang}'])<=55,(row['product_id'],lang,'title')
  assert len(row[f'description_{lang}'])<=200,(row['product_id'],lang,'description')
java=(root/'proj.android/app/src/org/cocos2dx/cpp/PlayBilling.java').read_text(encoding='utf-8')
ids=re.findall(r'"([a-z0-9_]+)"',re.search(r'String\[\] IDS = \{(.*?)\};',java,re.S)[1]);assert ids==expected
config=(root/'Classes/Config/IapConfig.h').read_text(encoding='utf-8-sig')
cpp_ids=re.findall(r'^\s*X\(\s*\w+,\s*"([a-z0-9_]+)"',config,re.M)
fallback=re.search(r'static const char\* prices\[\]=\{(.*?)\};',config,re.S)[1]
fallback_prices=[int(v.replace(',','')) for v in re.findall(r'u8"([0-9,]+)원"',fallback)];assert len(cpp_ids)==len(fallback_prices)
planned=dict(zip(cpp_ids,fallback_prices));catalog=(root/'server/catalog.sql').read_text(encoding='utf-8-sig')
grants={}
for product,seq,kind,amount in re.findall(r"\('([^']+)',(\d+),'([^']+)',(\d+)\)",catalog):grants.setdefault(product,{})[kind]=int(amount)
for r,price,anchor in zip(active,prices,usd):
 assert int(r['price_krw'])==price==planned[r['product_id']]
 assert Decimal(r['price_usd_anchor'])==Decimal(anchor)
currency=[]
for r,amount in zip(active[:6],[110,240,750,3500,10000,25000]):
 assert grants[r['product_id']]['coin']==amount
 assert r['server_grant']==f'coin {amount}'
 assert f'{amount:,}' in r['title_en'] and f'{amount:,}' in r['title_ko']
 price=int(r['price_krw']);currency.append(dict(id=r['product_id'],diamonds=amount,krw=price,krw_per_diamond=round(price/amount,4),extra_vs_coin01_pct=round((amount/(price/10)-1)*100,2)))
assert grants['starter']==dict(coin=2000,heart=300)
compiled=json.loads((out/'compiled.json').read_text())
assert compiled['hero_growth']==dict(levels=[1,10,20,30],gold=120000,diamonds=6000,energy=240)
for p,row in enumerate(compiled['passes']):
 assert row['paid_only_diamonds']==[12000,18000,24000][p] and row['paid_only_gold']==[420000,630000,840000][p]
 assert row['completion_goal']==[300,600,20][p] and row['chests']==8
 assert row['paid_only_energy']==[400,600,800][p] and row['material_quantity']==[180,240,300][p]
assert all(currency[i]['krw_per_diamond']>currency[i+1]['krw_per_diamond'] for i in range(5))
report=dict(status='locally_verified_not_live_store_approval',product_ids_preserved=True,active_proposal_count=14,google_consumable_count=9,google_nonconsumable_count=5,
 id_and_price_match=['docs/store/play_products_20261206.csv','native planned KRW prices','Android queried IDs','server currency and starter grants'],
 currency=currency,starter=dict(krw=1100,diamonds=2000,energy=300,once=True,diamond_multiple_vs_coin01=2000/110),compiled_rewards=compiled,
 findings=[
  dict(priority='info',topic='hero_growth_value',actual='14900 KRW buys 6000 diamonds, 120000 gold and 240 energy across levels 1/10/20/30; hero acquisition and fragments are not included.'),
  dict(priority='info',topic='pass_completion',actual='Adventure 300 wins, collection 600 companion cards, boss 20 wins per global 30-day season.',budget='At 15 normal wins/day adventure finishes in 20 play days. At 20 companion cards/day collection takes 30 days. Boss needs 20 actual victories; the test always-open switch is not a release-calendar completion proof. No observed retention or universal completion claim.'),
  dict(priority='high',topic='pass_duration_and_platform_type',actual='Fixed global season, not 30 days from payment. Apple HIG uses battle passes as a non-renewing subscription example; do not blindly copy Google consumable classification.'),
  dict(priority='medium',topic='starter_anchor',actual='2000 diamonds plus 300 energy at 1100 KRW. A deliberate one-time introductory offer, over 18x the coin_01 diamond amount.',recommendation='Keep as a once-per-account welcome offer, not a repeatable price anchor. Since the 2026-12-12 correction, normal entry costs five energy from the first sortie; the old four-hour free-entry assumption is obsolete.'),
  dict(priority='medium',topic='grid32',actual='Permanent 32-cell entitlement requires the earlier three steps; grants four extra cells over 28.',recommendation='19900 KRW is consistent with current design; certify free 28-cell endgame viability separately. Funded endpoint QA is not a natural acquisition proof.'),
  dict(priority='medium',topic='launch_catalog_size',recommendation='14 is sufficient for initial launch. Do not revive excluded heart/cash/bag/monthly products or add another diamond tier before demonstrated need.'),
  dict(priority='medium',topic='store_readiness',actual='Read-only review did not access live consoles, activate products, verify live prices or perform actual paid device purchases. Existing app integration is Google Play focused; iOS is disabled and ONE store integration was not established by this review.'),
 ],changed='This review preserves current prices, IDs and grant rules. Registration descriptions are clarified and checked against title/description length limits. No live store activation or production migration.',
 sources=['Classes/ProgressionEconomy.h','Classes/SeasonPass.h','Classes/Config/IapConfig.h','server/catalog.sql','server/go/season_pass.go','proj.android/app/src/org/cocos2dx/cpp/PlayBilling.java','docs/store/play_products_20261206.csv'])
(out/'review.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
print('PASS 14 fixed IDs, KRW/USD proposal values, native planned prices, Android catalog, server diamond/starter grants and compiled pass/growth rewards')
print(out/'review.json')
