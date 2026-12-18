"""Check the confirmed 14-SKU sheet; optionally repair copy without repricing."""
import argparse,csv,hashlib,json,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
SHEET=ROOT/'docs/store/play_products_20261206.csv'
def main():
 parser=argparse.ArgumentParser();parser.add_argument('--fix-copy',action='store_true');args=parser.parse_args()
 rows=list(csv.DictReader(SHEET.open(encoding='utf-8-sig',newline='')));fields=list(rows[0])
 identity=[tuple(r[k] for k in ('product_id','status','type','price_krw','price_usd_anchor','server_grant')) for r in rows]
 if args.fix_copy:
  for r in rows:
   key=r['product_id']
   if key=='starter':
    r['description_ko']='다이아 2,000개와 에너지 300개 즉시 지급. 계정당 1회.'
    r['description_en']='2,000 Diamonds and 300 Energy delivered immediately. Once per account.'
   if key in ('pass_adventure','pass_collection','pass_boss'):
    i=['pass_adventure','pass_collection','pass_boss'].index(key)
    goals=['일반 전투 300승','동료 카드 600장 획득','보스 20회 격퇴'];english=['300 normal wins','600 companion cards','20 boss wins']
    gems=[12000,18000,24000][i];gold=[420000,630000,840000][i];energy=[400,600,800][i];material=[180,240,300][i]
    r['description_ko']=f'공통 30일 시즌. {goals[i]} 시 유료 20단계 총보상: 다이아 {gems:,}·골드 {gold:,}·에너지 {energy}·상자 8·재료 {material}. 무료 보상 별도. 시즌 내 직접 수령하며 종료 시 미달성·미수령 보상은 소멸합니다. 구매일부터 30일이 아닙니다.'
    r['description_en']=f'Fixed 30-day season. {english[i]} unlock 20 paid tiers: {gems:,} Diamonds, {gold:,} Gold, {energy} Energy, 8 chests, {material} materials. Claim before season ends. Not 30 days from purchase.'
   if key in('grid_32','grid'):
    r['description_ko']='전투 진형을 32칸에서 36칸으로 영구 확장합니다(4칸 추가). 기본 20칸에서 24·28·32칸 확장 완료 후 구매할 수 있습니다.'
    r['description_en']='Permanently expands the battle grid from 32 to 36 slots (+4). Requires the 24-, 28- and 32-slot expansions first.'
  assert identity==[tuple(r[k] for k in ('product_id','status','type','price_krw','price_usd_anchor','server_grant')) for r in rows]
  with SHEET.open('w',encoding='utf8',newline='') as f:
   writer=csv.DictWriter(f,fieldnames=fields);writer.writeheader();writer.writerows(rows)
 active=[r for r in rows if r['status']=='active']
 for r in active:
  for lang in ('ko','en'):
   assert len(r[f'title_{lang}'])<=55 and len(r[f'description_{lang}'])<=200
   assert '???' not in r[f'description_{lang}'] and '\ufffd' not in r[f'description_{lang}']
  assert any('\uac00'<=c<='\ud7a3' for c in r['description_ko'])
 subprocess.run([sys.executable,str(ROOT/'tools/balance/review_store_catalog.py')],cwd=ROOT,check=True)
 report=json.loads((ROOT/'output/store-catalog-audit/review.json').read_text(encoding='utf8'))
 report.update(review_date_kst='2026-12-13',user_confirmed_source=['docs/store/play_products_20261206.csv','docs/store/상품보상_개편_20261207.md'],decision='Retain 14 existing prices and reward quantities; repair product copy before dedicated icon production.',metadata_fixes=['English pass descriptions 225/231/220 shortened below 200 characters','Starter hearts renamed Energy','Pass season/manual-claim/expiry clarified','Grid clarified as permanent 28-to-32 (+4) with prerequisites'],registration_sheet_sha256=hashlib.sha256(SHEET.read_bytes()).hexdigest(),completion_scenarios=dict(adventure=[dict(daily_wins=n,days=300/n) for n in (10,15,30)],collection=[dict(daily_cards=n,days=600/n) for n in (10,20,30)],boss=dict(wins=20,cadence_days=3,event_days_per_full_season=10,wins_per_event_day=2,assumed_minutes_per_win=[5,10],minutes_per_event_day=[10,20],scope='Budget only, not measured users. Late joins have fewer windows. The daily three-proof reward limit does not cap actual pass-win progress.')))
 (ROOT/'docs/store/product_review_20261213.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf8')
 lines=['# 과금 상품 검토 — 2026-12-13','','사용자가 확인한 14개 상품을 실제 컴파일한 보상 규칙·Android 조회 ID·앱 가격 견적·서버 지급표와 대조했다. 기존 가격·보상량·ID를 유지할 수 있다. 운영 콘솔 가격이나 실결제 성공을 인증한 결과는 아니다.','','| 상품 | 가격 | 실제 주요 보상/권한 |','|---|---:|---|']
 for r in active:lines.append(f"| {r['title_ko']} (`{r['product_id']}`) | {int(r['price_krw']):,}원 | {r['server_grant']} |")
 lines+=['','## 가격과 보상 판단','','다이아 1개 단가는 10.00 → 9.17 → 7.33 → 6.29 → 5.50 → 4.40원이다. 대용량의 단가 역전은 없다. 초심자 다이아는 기본 1,100원 상품의 18.18배지만 계정당 한 번인 입문 혜택이다. 반복형 기준으로 사용하지 않는다. 첫 출정부터 에너지를 사용하므로 예전 첫 4시간 무료 가정은 폐기한다.','','패스의 다이아만 같은 지출의 최상위 즉시 팩과 비교하면 약 5.3배다. 해당 시즌 플레이와 수령이 필요하다. 성장 패키지는 각 다이아 6,000·골드 120,000·에너지 240을 레벨 1/10/20/30에서 받고 시즌 만료가 없다. 히어로나 조각을 주지 않는다.','','## 달성 조건','','- 모험 300승: 하루 10/15/30승 예산에서 30/20/10일.','- 수집 600장: 하루 10/20/30장 예산에서 60/30/20일. 64종 도감 완성이 아닌 실제 획득 카드 누적이다.','- 보스 20승: 정식 3일 주기의 온전한 시즌 개방일은 10회이므로 평균 2승/개방일이다. 1승 5~10분 가정이면 10~20분/개방일이다. 실제 유저 완주율이 아니며 늦은 참여는 더 부담스럽다. 일일 증표 첫 3회 제한은 패스 승리 집계 제한과 다르다.','- 세 패스는 성장을 앞당기는 유료 혜택이다. 이 정적 검토로 무과금 180일·유료 완주 날짜·매출·리텐션을 보장하지 않는다.','- 32칸은 28칸에 네 칸을 더하는 영구 권한이다. 선행 20·24·28칸 비용 3,000/8,000/15,000 다이아와 기존 현금 전용 정책을 유지한다.','','## 등록표 수정','','- 패스 영문 설명 225/231/220자를 200자 이내로 줄였다. 시즌 내 수령·만료 조건도 명시했다.','- 초심자 하트 300을 게임과 같은 에너지 300으로 고쳤다.','- 진형 확장을 28→32칸, 네 칸 추가로 명시했다.','- 가격·지급량·소비/비소비 구분·상품 ID는 변경하지 않았다. 보류 coin_07과 판매 종료/제외 SKU는 이미지 대상에서 제외한다.','- CSV는 등록 대조표다. 현재 Google은 CSV 직접 가져오기를 종료했으므로 콘솔 또는 Publishing API로 등록한다.','','## 검증과 출처','','`tools/balance/store_catalog_audit.cmd`로 C++ 보상·수령·시즌 경계를 검사했다. `tools/store/review_iap_registration.py`로 14개 ID·KRW/USD 견적·서버 지급량·한국어/영어 길이·UTF-8 텍스트를 검사했다. 전체 통과. 운영 서버와 콘솔은 변경하지 않았다. 수치 기록은 같은 폴더 `product_review_20261213.json`에 있다.','','공식 안내: https://support.google.com/googleplay/android-developer/answer/1153481 및 https://support.google.com/googleplay/android-developer/answer/16430488','','## 전용 아이콘','','다이아 6종·초심자 1종·패스 3종·성장 3종·진형 확장 1종을 새로 제작한다. 실제 상품 정체성에 맞춘 독립 구도이며 문자·가격·할인율·브랜드를 넣지 않는다. 성장 상품이 히어로·조각·장비를 지급하는 것처럼 그리지 않는다. 최종은 512×512 RGBA PNG, 1MB 이하다.']
 (ROOT/'docs/store/과금상품_검토_20261213.md').write_text('\n'.join(lines)+'\n',encoding='utf8')
 print('PASS confirmed 14-SKU review, UTF-8 metadata, copy lengths and preserved economic fields')
if __name__=='__main__':main()
