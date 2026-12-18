"""Read-only progression cadence from native campaign evidence, never projected wins."""
import argparse
import json
import re
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--campaign', type=Path, default=ROOT/'output/rail-story/f2p-native-full-20261215')
parser.add_argument('--watch', type=int, default=0, help='Refresh interval in wall seconds; 0 means one report.')
args = parser.parse_args()
cache = {}


def refresh():
    state = json.loads((args.campaign/'state.json').read_text(encoding='utf-8'))
    events, failures, growth = [], [], []
    daily = {}
    for row in state['phases']:
        day = daily.setdefault(row['day'], dict(day=row['day'], wins=0, losses=0, new_encounters=0,
                                               repeated_wins=0, admission_gates=0, castle=int(row['castle_after'])+1))
        day['castle'] = int(row['castle_after'])+1
        if row['status'] != 'complete':
            failures.append(dict(day=row['day'], phase=row['path'], status=row['status']))
            continue
        if row['kind'] not in ('combat', 'growth', 'merge', 'extras'):
            continue
        path = ROOT/row['path']/'phases.log'
        if row['path'] not in cache:
            text = path.read_text(encoding='utf-8', errors='replace')
            cache[row['path']] = text
        text = cache[row['path']]
        if row['kind'] != 'combat':
            if any(word in text for word in ('OBS actual captain fragment upgrade', 'OBS actual production collection', 'OBS expansion preview', 'PASS actual equipment merge')):
                growth.append(dict(day=row['day'], phase=row['path'], kind=row['kind']))
            continue
        # The castle selects the authored region. A repeated win in an already
        # cleared region is farming, not another frontier breakthrough.
        for line in text.splitlines():
            win = re.match(r'OBS normal confirmed wave=(\d+)', line)
            loss = re.match(r'OBS first normal encounter lost wave=(\d+) hp=(\d+)/(\d+) energy=(\d+)', line)
            if not win and not loss:
                continue
            event = dict(day=row['day'], visit=row['visit'], phase=row['path'],
                         region=int(row['castle_before']), wave=int((win or loss)[1]),
                         clock=row['game_clock_after'], build=row.get('executable_sha256'),
                         result='win' if win else 'loss')
            if loss:
                event.update(cause='action_supply_exhausted' if int(loss[4])==0 and int(loss[2])>0 else 'hp_depleted' if int(loss[2])==0 else 'other_combat_loss',
                             hp=int(loss[2]), hp_max=int(loss[3]), action_energy=int(loss[4]))
            events.append(event)

    frontier = (-1, -1)
    episodes, active, new_wins = [], None, []
    repeat_losses = []
    for event in events:
        key = (event['region'], event['wave'])
        day = daily[event['day']]
        if event['result'] == 'win':
            day['wins'] += 1
            if key > frontier:
                day['new_encounters'] += 1
                new_wins.append(event)
                if active and key >= (active['blocked']['region'], active['blocked']['wave']):
                    active['breakthrough'] = event
                    active['observed_wait_hours'] = round((event['clock']-active['blocked']['clock'])/3600, 2)
                    active['calendar_days'] = event['day']-active['blocked']['day']
                    active = None
                frontier = key
            else:
                day['repeated_wins'] += 1
        else:
            day['losses'] += 1
            if key <= frontier:
                repeat_losses.append(event)
                continue
            if active is None:
                active = dict(blocked=event, breakthrough=None, losses=0)
                episodes.append(active)
            active['losses'] += 1

    for index, episode in enumerate(episodes):
        start = episode.get('breakthrough')
        next_block = episodes[index+1]['blocked'] if index+1<len(episodes) else None
        episode['new_encounters_before_next_block'] = sum(1 for event in new_wins if start and event['clock']>=start['clock'] and (not next_block or event['clock']<next_block['clock']))
        episode['next_block_observed'] = next_block is not None
        episode['builds_changed_during_wait'] = bool(start and start['build']!=episode['blocked']['build'])
        episode['growth_observations_during_wait'] = sum(1 for g in growth if episode['blocked']['day']<=g['day']<=(start or {'day':state['day']})['day'])

    for gate in state.get('observed_gates', []):
        if gate.get('type')=='actual admission energy' and gate['day'] in daily:
            daily[gate['day']]['admission_gates'] += 1
    spans = []
    for day in daily.values():
        if not spans or spans[-1]['castle'] != day['castle']:
            spans.append(dict(castle=day['castle'], first_day=day['day'], last_day=day['day']))
        else:
            spans[-1]['last_day'] = day['day']
    farming_stretches, stretch = [], None
    for day in daily.values():
        if not day['new_encounters'] and day['repeated_wins']:
            if stretch is None:
                stretch = dict(first_day=day['day'], last_day=day['day'], repeated_wins=0,
                               resumed_day=None, new_clears_on_resume_day=None)
                farming_stretches.append(stretch)
            stretch['last_day'] = day['day']
            stretch['repeated_wins'] += day['repeated_wins']
        elif day['new_encounters'] and stretch:
            stretch.update(resumed_day=day['day'], new_clears_on_resume_day=day['new_encounters'])
            stretch = None
    report = dict(status=state['status'], day=state['day'], phases=len(state['phases']),
                  target='Repeated frontier block -> free growth -> breakthrough -> several new encounter clears -> next block; late-game recovery should require at least one day.',
                  scope='Observed native campaign only. Clock intervals are phase-boundary observations, not exact minimum required grind. Multiple balance builds and changing input policies are retained; one account cannot establish population balance.',
                  late_game_verdict='not_established; late-region cycles require separate review',
                  frontier=dict(region=frontier[0]+1, encounter=frontier[1]+1),
                  episodes=episodes, repeated_content_losses=repeat_losses, daily=list(daily.values()),
                  castle_stays=spans, farming_stretches=farming_stretches, harness_failures=failures)
    output = args.campaign/'progression-cadence.json'
    temp = output.with_suffix('.tmp')
    temp.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding='utf-8')
    temp.replace(output)
    lines = ['# 무과금 막힘·성장·재돌파 주기', '',
             f"현재 테스트 {state['day']}일차 · {state['status']}", '',
             '목표: 막힘 → 무료 성장 → 재돌파 → 여러 신규 조우 연속 클리어 → 다시 막힘. 후반 재돌파에는 최소 하루의 성장이 필요해야 한다.', '',
             '실측 대기 시간은 관찰 간격이며 반드시 필요했던 최소 성장 시간으로 단정하지 않는다. 여러 밸런스 빌드와 조작 정책이 섞인 단일 계정이다. 후반 적정성은 아직 판정할 수 없다.', '',
             '| 막힌 지역/조우 | 첫 패배일 | 원인 | 재돌파일 | 관찰 간격 | 이후 신규 클리어 | 다음 막힘 |',
             '|---|---:|---|---:|---:|---:|---|']
    for episode in episodes:
        blocked, cleared = episode['blocked'], episode['breakthrough']
        lines.append(f"| {blocked['region']+1}/{blocked['wave']+1} | {blocked['day']} | {blocked['cause']} | {cleared['day'] if cleared else '미관찰'} | {str(episode.get('observed_wait_hours','?'))+'시간'} | {episode['new_encounters_before_next_block']} | {'관찰' if episode['next_block_observed'] else '미관찰'} |")
    lines += ['', '## 신규 돌파 없이 반복 전투한 날짜', '',
              '아래 기간은 실제 반복 승리가 있었지만 신규 조우를 돌파하지 않은 날짜다. 전투력 부족이 필수 원인이었다는 증거와는 구분한다. 재돌파일의 신규 클리어 수는 그날 관찰된 값이다.', '',
              '| 반복 구간 | 반복 승리 | 다음 신규 돌파일 | 해당일 신규 클리어 |',
              '|---|---:|---:|---:|']
    lines += [f"| {g['first_day']}~{g['last_day']}일차 | {g['repeated_wins']} | {g['resumed_day'] or '미관찰'} | {g['new_clears_on_resume_day'] or '미관찰'} |" for g in farming_stretches]
    lines += ['', '## 요새 단계 체류', '',
              '요새 체류는 자원·시설 선행 조건·공사 대기도 포함한다. 전투 패배로 막힌 시간과 합치지 않는다.', '']
    lines += [f"- 요새 {span['castle']}단계: {span['first_day']}~{span['last_day']}일차 관찰" for span in spans]
    lines += ['', f"입력 도구 등 비정상 중단 {len(failures)}건은 전투 난이도에서 제외했다. 이미 돌파한 구간의 재도전 패배 {len(repeat_losses)}건도 신규 진행 정체와 구분했다.", '',
              '근거: `output/rail-story/f2p-native-full-20261215/progression-cadence.json` 및 각 단계의 실제 `phases.log`.']
    (ROOT/'docs/qa-f2p-progression-cadence-20261217.md').write_text('\n'.join(lines)+'\n', encoding='utf-8')
    print(json.dumps(dict(status=state['status'], day=state['day'], episodes=len(episodes), frontier=report['frontier'], report=str(output)), ensure_ascii=True), flush=True)


while True:
    refresh()
    if not args.watch:
        break
    time.sleep(max(10, args.watch))
