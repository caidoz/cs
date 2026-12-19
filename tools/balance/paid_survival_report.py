"""Explicit paid-fixture provenance and incoming-risk schedule; no save editing."""
from pathlib import Path
import random
import json
import csv

ROOT = Path(__file__).resolve().parents[2]


def exposure(state):
    day = state['day']
    latest = state.get('latest', state['initial'])
    unlocked = int(latest['player'].get('lv', 0)) >= 9
    completed = [d for d in state['days'][-7:]]
    observed = [sum(r['kind'] == 'combat' and not r.get('run_before')
                    for r in state['phases'] if r['day'] == d['day']) for d in completed]
    # Prior natural campaign days61..67: 1,2,3,3,3,2,2 departures/day.
    # Replaced by this paid account's observations as soon as a day completes.
    departures = sum(observed) / len(observed) if observed else 16 / 7
    mean = departures * .15
    rng = random.Random(20261219 + day)
    # Poisson incoming population pressure; scheduling seed never touches combat RNG.
    probability = 2.718281828459045 ** -mean
    draw = rng.random()
    attacks = 0
    total = probability
    while draw > total and attacks < 5:
        attacks += 1
        probability *= mean / attacks
        total += probability
    shields = min(3, state.get('paid_shields', 0) + 1) if unlocked else 0
    initial_stress = unlocked and not any(e.get('initial_one_room_stress') for e in state.get('paid_exposures', []))
    if not unlocked:
        attacks = 0
    if initial_stress:
        # User explicitly requested a destroyed room. Keep this forced initial
        # stress separate from the population-derived normal incoming schedule.
        attacks = max(attacks, shields + 1)
    blocked = min(shields, attacks)
    losses = min(3, attacks - blocked)
    state['paid_shields'] = shields - blocked
    return dict(day=day, unlocked=unlocked, mean_outgoing_departures=departures,
                expected_incoming_attempts=mean, source='paid rolling7 completed days' if observed else 'natural F2P observed days61..67',
                attempts=attacks, shielded=blocked, damaging_losses=losses,
                initial_one_room_stress=initial_stress,
                assumption='All attackers win; different opponents, attacks spaced over1h; no revenge or purchased shields.')


def live_report(state, out):
    rows = state['phases']
    latest = state.get('latest', state['initial'])
    player = latest['player']
    flags = latest['flags'].get(13, latest['flags'].get('13', {}))
    def byte(i):
        return int(flags.get(i, flags.get(str(i), 0)))
    damage = [byte(32+i) for i in range(25)]
    damaged = sum(d > 0 for d in damage)
    repairs = sum(int.from_bytes(bytes(byte(57+i*8+b) for b in range(8)), 'little', signed=True) > state['clock'] for i in range(25))
    traces = []
    for row in rows:
        if row['kind'] == 'paid':
            p = ROOT / row['path'] / 'phases.log'
            if p.exists():
                traces.extend(line for line in p.read_text(encoding='utf-8', errors='replace').splitlines()
                              if any(k in line for k in ('incoming defeat', 'repair started', 'repair gold gate', 'premium reward transaction', 'growth package claim')))
    lines = ['# Paid progression and incoming siege survival — 2026-12-19', '',
             f"Status: **{state['status']}**, calendar day {state['day']}, visit {state['visit']+1}.", '',
             'Isolated Windows native account. Catalog-purchase assumptions, not real payments or verified store receipts. Original natural F2P account is untouched.', '',
             f"Current daily opportunity budget: {state['requested']['minutes_per_day']} minutes / {state['requested']['visits_per_day']} visits. This is an available-play budget, not measured play time; ordinary energy/loss/construction gates remain active.", '',
             '- Three passes purchased for the current common season only, starter2000 gems/300 energy, captain growth pack (claim only at earned levels), maximum36 cells.',
             '- Maximum grid includes assumed prepayment of the prerequisite26,000 gems. This is external scenario spend, never additional wallet income.',
             '- No assumed native victories, combat stats, shortened repair/construction timers or production rewards.',
             '- Paid/growth rewards use existing eligibility/receipt/grant functions with native reveal; QA navigates directly to these claim pages. Normal combat and growth automation use existing Core input.',
             '- Incoming defeats are explicit modeled events, not actual multiplayer battles. Damage mirrors server damageSiege100%; loot10% capped1500*(castle+1); repairs use CastleStartRepair and original deadlines.',
             '- Rate follows actual outgoing departures x15%, assuming equal population inflow/outflow. Seeded Poisson scheduling is independent of combat RNG. First unlocked exposure deliberately forces one destroyed room after shields, separately labeled stress.',
             '- Incoming attacks are spaced over an hour; the native phase applies pending offline damage at login. Actual room downtime between visits is not directly measured. Daily shields are scenario-side; no purchased shields or revenge.', '',
             f"Native ordinary victories: {sum(r['victories'] for r in rows)}; defeats: {sum(r['defeats'] for r in rows)}.",
             f"Castle: {int(player.get('castle',0))+1}; gold: {player.get('gold','?')}; gems: {player.get('coin','?')}; energy: {player.get('heart','?')}.",
             f"Measured native active minutes: {state['simulated_active_seconds']/60:.2f}.", '',
             f"Current damaged facilities: {damaged}; active repair: {repairs}; expansion blocked by outstanding damage: {bool(damaged)}.", '',
             f"Native applied room-destruction events: {sum('incoming defeat room=' in line for line in traces)}; repair starts: {sum('actual repair started' in line for line in traces)}; observed repair gold gates: {sum('repair gold gate' in line for line in traces)}.", '',
             '| Day | Outgoing/day mean | Expected incoming | Attempts | Shielded | Scheduled damaging defeats | Initial forced stress |',
             '|---:|---:|---:|---:|---:|---:|---|']
    for e in state.get('paid_exposures', []):
        lines.append(f"| {e['day']} | {e['mean_outgoing_departures']:.2f} | {e['expected_incoming_attempts']:.3f} | {e['attempts']} | {e['shielded']} | {e['damaging_losses']} | {e['initial_one_room_stress']} |")
    lines += ['', '## Actual incoming/repair/paid-claim observations', '', '```text', *traces[-50:], '```', '',
              '## Latest phases', '', '| Day | Phase | Status | Wins/losses | Gold before/after |', '|---:|---|---|---:|---:|']
    for r in rows[-20:]:
        lines.append(f"| {r['day']} | {r['kind']} | {r['status']} | {r['victories']}/{r['defeats']} | {r['gold_before']}/{r['gold_after']} |")
    lines += ['', 'No long-term survival/completion claim until the corresponding native observations finish.', '',
              'Evidence: `' + str(out.relative_to(ROOT)) + '/state.json`; per-phase before/after dumps, clock and native trace.']
    sensitivity = ROOT / 'output/paid-survival-repair/sensitivity.csv'
    if sensitivity.exists():
        lines += ['', '## Separate authoritative repair stress audit', '',
                  'This table is a sensitivity calculation, not native campaign income. All facility effects start at zero in the baseline income assumption; actual production losses and combat earnings must be observed separately. Wallet100,000; capped10% loot each time; repair spending occurs between sequential defeats.8h passive collection uses two visits with a4h baseline storage cap. No claim that every castle can have3 damaged rooms.', '',
                  '| Castle | Facility Lv | Rooms destroyed | Repair gold | Serial repair minutes | Loot | Baseline8h income | Income minus loot/repairs |',
                  '|---:|---:|---:|---:|---:|---:|---:|---:|']
        with sensitivity.open() as source:
            for r in csv.DictReader(source):
                if r['castle'] in ('1','10','19') and r['facility_level']=='5' and r['damaged_rooms'] in ('1','3'):
                    lines.append('| '+' | '.join([r['castle'],r['facility_level'],r['damaged_rooms'],r['repair_gold'],f"{int(r['serial_repair_seconds'])/60:.0f}",r['quoted_loot_at_100k'],r['baseline_8h_income'],r['net_after_loot_and_repairs']])+' |')
    target = ROOT / 'docs/qa-paid-survival-20261219.md'
    target.write_text('\n'.join(lines)+'\n', encoding='utf-8')
    (out / 'purchase-assumptions.json').write_text(json.dumps(state['purchase_assumptions'], indent=2), encoding='utf-8')
