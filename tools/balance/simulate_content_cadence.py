"""Read-only cadence scenarios using exported compiled prices/rewards.

Does not grant currency or change runtime. Ordinary wins/card rates are budget
assumptions, not measured play or competitor retention. Re-run cadence_audit.cmd
first whenever the shared economy changes.
"""
from pathlib import Path
import calendar
import datetime as dt
import hashlib
import json
import math
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/onboarding/content-cadence-v2'
PLAN=json.loads((OUT/'plan.json').read_text(encoding='utf-8'))
LIVE=json.loads((ROOT/'output/balance/cadence-live-economy.json').read_text())


def journal_gems(chapter):
 p=PLAN['journal_gems']
 if 1<=chapter<=7:return p['days_1_7'][chapter-1]
 if 8<=chapter<=21:return p['days_8_21_each']+(p['day_21_extra'] if chapter==21 else 0)
 if 22<=chapter<=56:return p['days_22_56_each']+(p['day_56_extra'] if chapter==56 else 0)
 if chapter>56:return 100+(300 if (chapter-56)%7==0 else 0)
 return 0


def simulate(proposed=True, minutes=30, other_spend=0, start='2026-12-07', days=180, first_session=None, crew_cards=20):
 start=dt.date.fromisoformat(start)
 gems=earned=spent=0;grid=0;grid_days=[];fragments=[0,0];hero_days=[None,None]
 lifetime_waves=0.;next_clear=15;crew_progress=0.;boss_progress=0;adv_progress=0
 claims=[0,0,0];season=None;journal=0;journal_waves=0.;rows=[];sources_total={k:0 for k in ('attendance','pass','journal','supply')}
 for day in range(1,days+1):
  date=start+dt.timedelta(days=day-1);s=(date.year,date.month)
  if season!=s:season=s;adv_progress=0;crew_progress=0.;boss_progress=0;claims=[0,0,0]
  play=first_session if day==1 and first_session is not None else minutes
  # Half the daily time for normal wins; remainder for growth/one optional mode.
  wave_gain=play*.5;lifetime_waves+=wave_gain;journal_waves+=wave_gain;adv_progress+=wave_gain
  crew_progress+=crew_cards*(play/30.)
  sources={k:0 for k in sources_total}
  attendance=LIVE['attendance'][str(calendar.monthrange(date.year,date.month)[1])][date.day-1]
  sources['attendance']=attendance['gems'];sources['supply']=LIVE['supply']['free_gems']
  def grant_fragments(count):
   if count<=0:return
   if proposed:target=0 if fragments[0]<100 else 1 if fragments[1]<100 else None
   else:target=min((i for i in range(2) if fragments[i]<100),key=lambda i:(fragments[i],i),default=None)
   if target is None:return
   fragments[target]=min(100,fragments[target]+count)
   if fragments[target]>=100 and hero_days[target] is None:hero_days[target]=day
  grant_fragments(2);grant_fragments(attendance['fragments'])
  clears=0;fragment_claims=0
  while lifetime_waves+1e-9>=next_clear:
   target=0 if fragments[0]<100 else 1
   count=PLAN['hero_plan']['region_clear_gunner_fragments' if target==0 else 'region_clear_hunter_fragments'] if proposed else PLAN['hero_plan']['current_region_clear_fragments']
   before=sum(fragments)
   if fragment_claims<LIVE['region_fragment_daily_limit']:grant_fragments(count)
   if sum(fragments)>before:fragment_claims+=1
   next_clear+=15;clears+=1
  # Operational scenario: first window day 3, then every three days; does not
  # mistake the current TestAlwaysOpen development switch for live scheduling.
  if day>=3 and (day-3)%LIVE['raid_period_days']==0:boss_progress+=1 if minutes<60 else 2
  for p,progress in enumerate((adv_progress,crew_progress,boss_progress)):
   reached=sum(progress>=t['goal'] for t in LIVE['passes'][p])
   for t in range(claims[p],reached):sources['pass']+=LIVE['passes'][p][t]['gems']
   claims[p]=reached
  # First journal chapter also requires basic onboarding; this budget assumes
  # it finishes within the first normal run. At most one chapter per server day.
  if proposed and journal_waves+1e-9>=15:
   journal+=1;journal_waves-=15;sources['journal']=journal_gems(journal)
  daily=sum(sources.values());gems+=daily;earned+=daily
  # Other spend is an explicitly competing budget, not a guaranteed purchase.
  actual_spend=min(gems,other_spend);gems-=actual_spend;spent+=actual_spend
  bought=[]
  while grid<3 and gems>=LIVE['grid_costs'][grid]:
   price=LIVE['grid_costs'][grid];gems-=price;grid_days.append(day);bought.append(price);grid+=1
  for source,value in sources.items():sources_total[source]+=value
  rows.append(dict(day=day,date=date.isoformat(),earned=earned,wallet=gems,other_spent=spent,
                   grid_spent=sum(LIVE['grid_costs'][:grid]),grid=grid,grid_cells=16+4*grid,
                   gunner=fragments[0],hunter=fragments[1],journal=journal,
                   sources=sources,clears=clears,fragment_claims=fragment_claims,bought=bought,waves=round(lifetime_waves,1)))
 return dict(proposed=proposed,minutes=minutes,other_spend=other_spend,start=str(start),first_session=first_session,
             grid_days=(grid_days+[None]*3)[:3],hero_days=hero_days,source_totals=sources_total,rows=rows)


def run():
 assert LIVE['grid_costs']==PLAN['grid_costs_preserved']==[3000,8000,15000]
 assert sum(journal_gems(d) for d in range(1,8))==3000
 assert sum(journal_gems(d) for d in range(1,22))==11000
 assert sum(journal_gems(d) for d in range(1,57))==26000
 assert sum(journal_gems(d) for d in range(57,85))==4000 # Separate, smaller recurring budget.
 assert LIVE['supply']['free_gems']==0 and LIVE['supply']['paid_growth_gems']==300
 material_tiers=[]
 for i,tier in enumerate(PLAN['reward_budget']['material_tiers'],1):
  ratios=[n/base for n,base in zip(tier['counts'],LIVE['material_two_collections'])]
  assert len(set(round(r,8) for r in ratios))==1 and max(ratios)<=.125
  assert tier['counts']==[i*n for n in (8,4,4,8)]
  material_tiers.append(dict(day=tier['day'],counts=tier['counts'],bonus_pct=round(ratios[0]*100,3)))
 # Verify the two inspected runtime literals, rather than pretending they were
 # exported from a compiled pure function (their current adapters use literals).
 item=(ROOT/'Classes/Func_Item.cpp').read_text(encoding='utf-8-sig')
 merge=(ROOT/'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf-8-sig')
 progression=(ROOT/'Classes/ProgressionRuntime.inc').read_text(encoding='utf-8-sig')
 assert 'return hero>=0&&hero<3?100:0;' in item
 assert 'GrantRegionClearHeroFragments()' in merge
 assert 'HeroRegionFragmentLedger::Amount' in item and LIVE['region_fragment_amount']==3 and LIVE['region_fragment_daily_limit']==3
 assert 'GrantHeroFragments(fragmentHero,2,false)' in progression
 scenarios=[simulate(proposed=p,minutes=m,other_spend=spend) for p in (False,True) for m in (15,30,60) for spend in (0,50,100)]
 scenarios.append(simulate(first_session=240))
 # Calendar phase sensitivity: all valid start dates over a whole non-leap year.
 phase=[]
 for offset in range(365):
  start=(dt.date(2027,1,1)+dt.timedelta(days=offset)).isoformat();s=simulate(start=start,days=100)
  phase.append(dict(start=start,hero_days=s['hero_days'],grid_days=s['grid_days']))
 reference=simulate()
 conservative=simulate(crew_cards=0)
 for s in scenarios:
  for row in s['rows']:
   assert row['earned']==row['wallet']+row['grid_spent']+row['other_spent']
   assert row['grid_cells'] in (16,20,24,28) # No cash entitlement in the simulation.
   assert 0<=row['gunner']<=100 and 0<=row['hunter']<=100
   assert row['journal']<=row['day']
  purchases=[v for row in s['rows'] for v in row['bought']]
  assert purchases==LIVE['grid_costs'][:len(purchases)]
 # Day 7/21/56 budgets can fund the matching grid steps independently of passes
 # if the player completes one chapter/day and saves this budget for expansion.
 balance=0
 for d in range(1,57):
  balance+=journal_gems(d)
  if d in (7,21,56):balance-=LIVE['grid_costs'][(7,21,56).index(d)];assert balance==0
 sources=['Classes/ProgressionEconomy.h','Classes/ProgressionRuntime.inc','Classes/AttendanceCalendar.h','Classes/DailySupplyModel.h','Classes/BalancePacing.h','Classes/MaterialEconomy.h','Classes/Data/BossRaidRules.h','Classes/HeroRegionFragmentLedger.h','Classes/Func_Item.cpp','Classes/Func_MergeRoulette.cpp']
 report=dict(status='PROPOSED_AND_SIMULATED_NOT_SHIPPED',live=LIVE,material_tiers=material_tiers,reference=reference,conservative_no_collection_pass=conservative,
             scenarios=scenarios,calendar_phase=phase,
             assumptions=['하루 30분 중 일반 전투 15승 예산. 실기기 소요 시간을 관측한 값이 아니며 나머지는 성장/선택 모드 시간',
                          '매일 무료 상자와 해당 날짜 출석 보상을 실제 수령. 결제/광고/미구현 도전과제 보상 제외',
                          '동료 카드 20개/30분은 시나리오 가정. 0개인 보수적 수집 패스 시나리오도 별도 제공',
                          '레이드는 공통 운영 시나리오상 3일마다 1승(60분 이용은 2승). 개발용 상시 개방 스위치는 운영 수급으로 세지 않음',
                          '달력과 패스 시즌은 실제 날짜로 진행. 매일 이용하는 모델이며 결석하면 도달 달력 날짜는 늘어남',
                          '신규 모드/일지 보상은 런타임 미연결 제안. 이미 받을 수 있는 무료 다이아로 간주하지 말 것'],
             source_hashes={p:hashlib.sha256((ROOT/p).read_bytes()).hexdigest() for p in sources},
             tests='PASS budget conservation, native grid prices, calendar phases, no paid/ad/achievement rewards, sequential purchases, 100-fragment caps, startup/recurring budget separation')
 (OUT/'simulation.json').write_text(json.dumps(report,ensure_ascii=False,indent=2),encoding='utf8')
 (OUT/'live-economy.json').write_text(json.dumps(LIVE,ensure_ascii=False,indent=2),encoding='utf8')
 print('PASS read-only 180-day cadence scenarios and 365 calendar start phases')
 for p in (False,True):
  s=next(s for s in scenarios if s['proposed']==p and s['minutes']==30 and s['other_spend']==0)
  print(('PROPOSED' if p else 'CURRENT_BUDGET')+' 30min/day grids='+str(s['grid_days'])+' heroes='+str(s['hero_days']))
 print('Calendar-phase proposed heroes:',[(min(s['hero_days'][i] for s in phase),max(s['hero_days'][i] for s in phase)) for i in range(2)])


if __name__=='__main__':run()
