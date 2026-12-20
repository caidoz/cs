"""Read-only metrics for the isolated, matched real-time package comparison."""
from pathlib import Path
import json
import time

ROOT=Path(__file__).resolve().parents[2]

def packed(state,kind,index):
    flags=state.get('flags',{}).get(str(kind),state.get('flags',{}).get(kind,{}))
    return sum(int(flags.get(str(index*4+b),flags.get(index*4+b,0)))<<(8*b) for b in range(4))

def metrics(state):
    last=state.get('latest',state.get('initial',{}));p=last.get('player',{});rows=state.get('phases',[])
    clears=[(int(r.get('castle_before',0))+1,int(w)+1) for r in rows for w in r.get('won_waves',[])]
    return dict(status=state.get('status','starting'),phases=len(rows),
        native_minutes=round(state.get('simulated_active_seconds',0)/60,2),
        waiting_minutes=round(state.get('comparison_idle_seconds',0)/60,2),
        wins=sum(r.get('victories',0) for r in rows),losses=sum(r.get('defeats',0) for r in rows),
        errors=sum(r.get('status')!='complete' for r in rows),
        castle=int(p.get('castle',0))+1,account_level=int(p.get('lv',0))+1,
        gold=int(p.get('gold',0)),gems=int(p.get('coin',0)),energy=int(p.get('heart',0)),
        inventory_rows=len(last.get('inventory',[])),board_cells=20+4*min(4,packed(last,12,0)),
        frontier=max(clears) if clears else None,
        passes=[int(p.get('own_'+x,0)) for x in ('adventure','collection','boss')],
        max_grid_entitlement=int(p.get('own_grid32',0)),
        active=state.get('active'),waiting_for_energy=bool(state.get('waiting_for_energy')))

def write_lane(state,out):
    from qa_state_io import write_json
    m=metrics(state);write_json(Path(out)/'comparison-metrics.json',m)
    title='스타터 + 주장 성장 팩' if state.get('paid_survival') else '무과금'
    lines=[f'# {title} — 실제 시간 비교', '',f"상태: `{m['status']}`",'',
        f"실제 완료 전투: {m['wins']}승 / {m['losses']}패. 검사 오류: {m['errors']}.",
        f"성 {m['castle']}, 계정 Lv.{m['account_level']}, 골드 {m['gold']:,}, 다이아 {m['gems']:,}, 에너지 {m['energy']}.",
        f"전투 보드 {m['board_cells']}칸. 인벤토리 항목 {m['inventory_rows']}개.",
        f"네이티브 진행 프레임으로 측정한 시간 {m['native_minutes']:.2f}분. 에너지 대기 {m['waiting_minutes']:.2f}분.",'',
        '화면 읽기와 입력은 자동화했다. 프로세스 로딩 시간을 별도로 포함하는 실제 관찰 시간과 게임 진행 프레임 시간을 구분한다.',
        '기존 저장과 운영 계정은 사용하지 않는다. 실결제, 패스 지급, 최대 보드 지급, 강제 습격, 시설 파괴, 일일 시간 건너뛰기 없음.',
        '최종 대기 구간을 종료할 때 네이티브 읽기 전용 재접속으로 실제 자연 회복을 정산한다.']
    (Path(out)/'comparison-report.md').write_text('\n'.join(lines)+'\n',encoding='utf-8')

def study_report(study):
    from qa_state_io import write_json
    out=Path(study['output']);now=time.time();data={}
    for lane,folder in study['lanes'].items():
        path=ROOT/folder/'state.json'
        if path.exists():
            try:data[lane]=metrics(json.loads(path.read_text(encoding='utf-8')))
            except (ValueError,OSError):continue
    elapsed=max(0,now-study['started_unix']);study['latest']=data
    study['elapsed_wall_minutes']=round(elapsed/60,2)
    write_json(out/'study.json',study)
    fields=[('상태','status'),('계정 레벨','account_level'),('성 단계','castle'),
        ('실제 일반 전투 승리','wins'),('실제 일반 전투 패배','losses'),('검사 오류','errors'),
        ('완료한 가장 높은 성/웨이브','frontier'),('전투 보드 칸','board_cells'),
        ('인벤토리 항목','inventory_rows'),('골드','gold'),('다이아','gems'),('에너지','energy'),
        ('네이티브 진행 시간(분)','native_minutes'),('에너지 대기(분)','waiting_minutes')]
    lines=['# 변경 밸런스 — 무과금 / 스타터·주장 성장 팩 비교','',
        f"상태: `{study['status']}` · 실제 경과 {elapsed/60:.1f}분 / 목표 {study['hours']*60:.0f}분",'',
        '두 신규 계정을 같은 실제 시각과 같은 게임 밸런스로 시작한다. 각 계정은 30fps 네이티브 렌더러와 실제 전투·입력·보상·성장 트랜잭션으로 진행한다.',
        '과금 가정: 스타터 팩(다이아 2,000 + 에너지 300), 주장 성장 팩(실제로 도달한 레벨 보상만 수령). 실결제는 하지 않는다.',
        '유료 패스·최대 보드·선행 확장비 보조·강제 습격 없음. 무료/과금 모두 무료 수령·합성·장착·성장 우선순위를 공유한다.',
        '두 창은 캡처 없이 동시에 실행한다. 동일한 실제 시간에 관찰하며, 게임 캘린더도 실제 시간에 맞춘다. 프로세스 재시작 준비 시간은 진행 프레임에 포함하지 않는다.','',
        '| 항목 | 무과금 | 스타터 + 주장 성장 팩 |','|---|---:|---:|']
    for title,key in fields:
        values=[data.get(lane,{}).get(key,'준비 중') for lane in ('free','paid')]
        lines.append(f'| {title} | {values[0]} | {values[1]} |')
    lines+=['','전투 패배와 검사 도구 오류를 별도로 센다. 오류가 난 계정은 정상 3시간 완주 결과로 해석하지 않는다.',
        '웨이브 표시는 완료·확인된 일반 전투만 반영한다. 현재 전투 중인 데이터는 마지막 완료 단계 이후일 수 있다.',
        '한 쌍의 관찰 계정이므로 드롭 운을 통제한 통계적 과금 효과 추정은 아니다. 자동 입력 속도는 사람의 평균 플레이 속도와 같지 않다.','',
        '## 저장과 증거','']
    lines += [f'- {lane}: `{folder}/state.json` 및 각 단계의 전후 저장·로그' for lane,folder in study['lanes'].items()]
    (out/'comparison.md').write_text('\n'.join(lines)+'\n',encoding='utf-8')
    return data
