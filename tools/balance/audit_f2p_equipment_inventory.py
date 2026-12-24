"""Read native save snapshots; distinguish physical gear from board cards and crew."""
from collections import Counter, defaultdict
import json
from pathlib import Path
from run_f2p_native_campaign import ROOT

import argparse
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--output',type=Path,default=ROOT/'output/rail-story/f2p-native-full-20261215')
out=parser.parse_args().output.resolve()
assert out.is_relative_to((ROOT/'output/rail-story').resolve())
state=json.loads((out/'state.json').read_text(encoding='utf-8'))
def count(data):
    owned=[i for i in data['inventory'] if int(i['cnt'])>0]
    gear=[i for i in owned if 0<=int(i['item_type'])<20]
    return dict(gear_instances=len(gear),gear_quantity=sum(int(i['cnt']) for i in gear),
                occupied_rows=len(owned),saved_capacity=int(data['player'].get('max_inven',0)))
rows=[];daily=defaultdict(list);merge_rows=[]
for phase in state['phases']:
    folder=ROOT/phase['path'];before=json.loads((folder/'before.json').read_text(encoding='utf-8'));after=json.loads((folder/'after.json').read_text(encoding='utf-8'))
    b,e=count(before),count(after)
    row=dict(path=phase['path'],kind=phase['kind'],day=phase['day'],before=b,after=e,
             gear_delta=e['gear_instances']-b['gear_instances'])
    if phase['kind']=='merge':
        trace=(folder/'phases.log').read_text(encoding='utf-8',errors='replace')
        row.update(actual_merge_confirmed='PASS earned inventory merge matches quoted costs and complete sequential outputs' in trace,
                   no_affordable_merge='OBS actual owned equipment has no affordable merge' in trace,
                   gold_spent=int(before['player']['gold'])-int(after['player']['gold']))
        merge_rows.append(row)
    rows.append(row);daily[phase['day']].append(row)
latest=state['latest'];groups=Counter()
for i in latest['inventory']:
    if 0<=int(i['item_type'])<20 and int(i['cnt'])>0:
        groups[(int(i['item_type']),int(i['detail']),int(i['grade']))]+=1
days=[dict(day=d,peak=max(r['after']['gear_instances'] for r in rs),end=rs[-1]['after']['gear_instances']) for d,rs in sorted(daily.items())]
summary=dict(status=state['status'],through_phase=len(rows),latest=count(latest),peak=max((r['after']['gear_instances'] for r in rows),default=0),
             confirmed_merge_visits=sum(r['actual_merge_confirmed'] for r in merge_rows),
             confirmed_merge_reduction=sum(-r['gear_delta'] for r in merge_rows if r['actual_merge_confirmed']),
             confirmed_merge_gold=sum(r['gold_spent'] for r in merge_rows if r['actual_merge_confirmed']),
             no_affordable_merge_visits=sum(r['no_affordable_merge'] for r in merge_rows),
             days=days,largest_groups=[dict(type=k[0],detail=k[1],grade=k[2],instances=v) for k,v in groups.most_common(12)],
             scope='Positive-count physical equipment rows only; worn gear included, board cards and crew excluded. Duplicate keys are not proof of merge eligibility; locks/costs/max tier require the native quote.',merge_visits=merge_rows)
(out/'equipment-inventory-audit.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2),encoding='utf-8')
lines=['# 무과금 실제 장비 인벤토리·합성 검사','',f"집계 단계 {len(rows)} / 상태 {state['status']}",'',
       f"- 현재 물리 장비 {summary['latest']['gear_instances']}개, 관측 최고 {summary['peak']}개. 착용 장비 포함, 전투 보드 카드와 동료 제외.",
       f"- 실제 합성 성공 {summary['confirmed_merge_visits']}회, 순 장비 감소 {summary['confirmed_merge_reduction']}개, 지출 {summary['confirmed_merge_gold']:,}골드.",
       f"- 실제 견적에서 가능한 합성이 없었던 방문 {summary['no_affordable_merge_visits']}회. 재료/골드 부족과 조합 없음은 후속 네이티브 견적으로 구분한다.",'',
       '| 예정 일차 | 장비 최고 | 마지막 장비 수 |','|---|---:|---:|']
lines += [f"| {d['day']} | {d['peak']} | {d['end']} |" for d in days]
lines += ['', '같은 종류·단계·등급의 중복 수만으로 합성 가능하다고 판정하지 않는다. 원본 영수증·전후 저장과 실제 Core 합성 결과를 기준으로 한다. 장기 안정성과 인벤토리 포화 여부는 관측 기간 이후로 외삽하지 않는다.']
(out/'equipment-inventory-audit.md').write_text('\n'.join(lines)+'\n',encoding='utf-8')
print(json.dumps({k:v for k,v in summary.items() if k not in ('merge_visits','largest_groups')},ensure_ascii=False))
