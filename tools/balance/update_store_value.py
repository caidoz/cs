"""Update the reviewable registration sheet; never accesses store consoles."""
from pathlib import Path
import csv
root=Path(__file__).resolve().parents[2]
path=root/'docs/store/play_products_20261206.csv'
with path.open(encoding='utf-8-sig',newline='') as stream:
 reader=csv.DictReader(stream);fields=reader.fieldnames;rows=list(reader)
amounts=[110,240,750,3500,10000,25000]
for row in rows:
 sku=row['product_id']
 if sku in ['coin_%02d'%i for i in range(1,7)]:
  amount=amounts[int(sku[-2:])-1]
  row.update(title_ko=f'다이아 {amount:,}',title_en=f'{amount:,} Diamonds',description_ko=f'다이아 {amount:,}개 즉시 지급',description_en=f'{amount:,} Diamonds delivered immediately',server_grant=f'coin {amount}',note=f"개당 {int(row['price_krw'])/amount:.2f}원; 수량 보너스 포함 총량")
 elif sku.startswith('pass_') and row['status']=='active':
  p=['pass_adventure','pass_collection','pass_boss'].index(sku)
  gems=[12000,18000,24000][p];gold=[420000,630000,840000][p];energy=[400,600,800][p];material=[180,240,300][p]
  goal=['일반 전투 300승','동료 카드 600장 획득','보스 20회 격퇴'][p]
  goal_en=['300 normal battle wins','600 companion cards acquired','20 boss victories'][p]
  row.update(description_ko=f'공통 30일 시즌의 유료 20단계 총보상: 다이아 {gems:,}개·골드 {gold:,}·에너지 {energy}·상자 8개·재료 {material}개. {goal}로 완주. 무료 보상 별도. 구매일부터 30일 또는 접속만으로 지급되는 상품이 아닙니다.',description_en=f'Paid 20-tier total in the shared 30-day season: {gems:,} Diamonds, {gold:,} Gold, {energy} Energy, 8 chests and {material} materials. Complete with {goal_en}. Free rewards separate. Not 30 days from purchase; gameplay required.',note='시즌 내 미수령 보상만 상향; 기수령 보상 소급·재지급 없음. 종료 시각은 게임 내 표시. 다음 시즌 재구매.')
 elif sku.startswith('growth_'):
  row.update(description_ko='획득한 해당 히어로의 레벨 1/10/20/30 달성 시 총 다이아 6,000개·골드 120,000·에너지 240. 계정당 1회. 히어로 및 조각 미포함.',description_en='At acquired hero levels 1/10/20/30: 6,000 Diamonds, 120,000 Gold and 240 Energy total. Once per account; hero and fragments not included.',note='단계별 다이아 600/1200/1800/2400; 기존 수령 기록 유지; 미수령 단계만 상향')
 elif sku=='starter':row['note']='계정당 1회 입문 혜택 유지; 실제 지급량 변경 없음'
with path.open('w',encoding='utf-8',newline='') as stream:
 writer=csv.DictWriter(stream,fieldnames=fields);writer.writeheader();writer.writerows(rows)
print('Updated 14 active product descriptions; IDs and prices preserved.')
