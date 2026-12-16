"""Read-only findings from completed real-game phases; no extrapolated wins."""
import json
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'output/rail-story/f2p-native-full-20261215'
state = json.loads((OUT / 'state.json').read_text(encoding='utf-8'))


def load(row, when):
    return json.loads((ROOT / row['path'] / (when + '.json')).read_text(encoding='utf-8'))


def materials(data):
    return {label: sum(int(i['cnt']) for i in data['inventory']
                       if int(i['item_type']) == kind and int(i['detail']) == 0 and int(i['cnt']) > 0)
            for kind, label in ((22, 'iron'), (23, 'leather'), (24, 'cloth'), (25, 'wood'))}


def job(data):
    flags = data['flags'].get('16', {})
    raw = bytes(flags.get(str(n), 0) for n in range(44))
    values = struct.unpack('<6i2qi', raw)
    return dict(zip(('version', 'kind', 'castle', 'part', 'level', 'gold', 'started', 'until', 'committed'), values))


gates, paid, clears, losses = [], [], [], []
for row in state['phases']:
    folder = ROOT / row['path']
    text = (folder / 'phases.log').read_text(encoding='utf-8', errors='replace')
    if row['kind'] == 'growth' and 'OBS no further affordable castle upgrade' in text:
        gates.append(dict(phase=row['path'], game_minute=(row['game_clock_before'] - state['base_epoch']) / 60,
                          wallet=int(load(row, 'before')['player']['gold']), materials=materials(load(row, 'before'))))
    if row['kind'] == 'growth' and row['status'] == 'complete':
        before, after = job(load(row, 'before')), job(load(row, 'after'))
        if after['version'] == 1 and after != before and row['game_clock_before'] - 1 <= after['started'] <= row['game_clock_after']:
            paid.append(dict(phase=row['path'], game_minute=(after['started'] - state['base_epoch']) / 60,
                             **after, duration=after['until'] - after['started'],
                             materials_after=materials(load(row, 'after'))))
    if row['kind'] == 'combat' and 'OBS normal confirmed wave=14' in text:
        clears.append(dict(phase=row['path'], game_minute=(row['game_clock_after'] - state['base_epoch']) / 60))
    for line in text.splitlines():
        if line.startswith('OBS first normal encounter lost'):
            losses.append(dict(phase=row['path'], event=line, game_clock=row['game_clock_after']))

first_clear = clears[0] if clears else None
end = state['phases'].index(next(r for r in state['phases'] if first_clear and r['path'] == first_clear['phase'])) if first_clear else 0
first_battles = [r for r in state['phases'][:end + 1] if r['kind'] == 'combat']
findings = dict(status=state['status'], actual_victories=sum(r['victories'] for r in state['phases']),
                actual_defeats=losses, observed_unaffordable_growth=gates, actual_paid_jobs=paid,
                actual_region_clears=clears,
                first_region_game_minutes=first_clear['game_minute'] if first_clear else None,
                first_region_combat_phase_minutes=sum(r['game_seconds'] for r in first_battles) / 60,
                first_region_combat_gold=sum(r['gold_after'] - r['gold_before'] for r in first_battles),
                scope='Native phase receipts only. Availability between observations and later wins are not invented.')
(OUT / 'findings.json').write_text(json.dumps(findings, ensure_ascii=False, indent=2), encoding='utf-8')
lines = ['# 실제 무과금 진행 관찰 — 첫 막힘과 해소', '',
         f"분석 시점의 실제 일반전 {findings['actual_victories']}승. 완주·장기 기간은 아직 판정하지 않았다. 실행 중인 최신 수치는 `qa-f2p-native-20261215.md`에서 계속 갱신된다.", '',
         '## 첫 시설 강화 대기', '']
if gates:
    first = gates[0]
    lines += [f"게임 시간 {first['game_minute']:.2f}분에 시설 강화를 시도했으나 시작할 수 없었다. 골드 {first['wallet']:,}, 실제 기본 재료 {first['materials']}였다.", '',
              '골드가 있어도 재료가 없으면 진행하지 못하는 구간이다. 이 상태에서도 일반 전투는 실제로 계속할 수 있었다. 최초 생산 가능 시각 자체를 직접 누른 것은 아니므로, 관찰 사이의 대기 시간을 정확한 막힘 길이로 단정하지 않는다.', '']
if paid:
    first = paid[0]
    lines += [f"게임 시간 {first['game_minute']:.2f}분에 실제 공사를 시작했다. 골드 {first['gold']:,}를 지불했고 공사 영수증의 기간은 {first['duration']}초였다. 영수증의 기간을 줄이지 않았다. 결제 후 실제 기본 재료는 {first['materials_after']}다.", '',
              '공사 시작은 해소 증거이며, 공사 완료와 능력치 변화는 별도 확인 대상이다.', '']
if first_clear:
    lines += ['## 첫 지역 보상', '',
              f"튜토리얼·무료 수령·메뉴 조작을 포함해 게임 시간 {first_clear['game_minute']:.2f}분에 첫 지역을 실제 완주했다. 이 15개 일반전 단계의 게임 시간 합계는 {findings['first_region_combat_phase_minutes']:.2f}분, 실제 획득 골드는 {findings['first_region_combat_gold']:,}다.", '',
              '각 조우의 차이를 기록한 값이며 모든 지역에 같은 전투 시간을 적용하지 않는다. 전투 단계에는 실제 입장·이어하기·보상 확인 시간이 포함되고 테스트 프로세스 부팅 시간은 제외된다.', '']
lines += ['## 실제 패배', '']
lines += ['- ' + r['phase'] + ': ' + r['event'] for r in losses] if losses else ['현재까지 확인된 실제 일반전 패배는 없다. 이후 패배를 승리로 바꾸거나 미리 성공으로 채우지 않는다.']
if state.get('recoveries'):
    lines += ['', '## 검사 도구 복구 이력', '',
              '일일 수령 도구의 출정 포기 입력으로 미완료 기록이 지워져 보존 검사가 중단했다. 동일 계정의 직전 실제 MR3 기록(kind 9)만 체크포인트에서 복구했다. 새로 수령한 무료 보상과 지갑·아이템·장착·다른 영수증은 그대로 보존했으며, 출정비 환불이나 승리를 부여하지 않았다.', '',
              '복구된 실제 다음 전투(0부터 세는 wave 4)를 정상 입력으로 이어서 승리했음을 확인했다. 수정한 진행기는 미완료 출정을 먼저 실제로 마친 뒤 보상 메뉴에 들어간다. 해당 복구가 포함된 검사이며 오류 없는 연속 플레이로 표시하지 않는다.', '',
              '정확한 전후 저장과 검증은 `harness-repair-00031/account-before.dat`, `account-after.dat`, `repair.json`에 있다.']
lines += ['', '근거: 각 단계의 `before.json`, `after.json`, `phases.log` 및 `output/rail-story/f2p-native-full-20261215/findings.json`.', '']
(ROOT / 'docs/qa-f2p-native-findings-20261215.md').write_text('\n'.join(lines), encoding='utf-8')
print(json.dumps({key: value for key, value in findings.items() if key not in ('observed_unaffordable_growth', 'actual_paid_jobs', 'actual_region_clears')}, ensure_ascii=False))
