"""Accelerated, isolated calendar budget audit, NOT a native combat playthrough.

Prices/rewards are exported from current C++ headers. Combat time, success and
gear acquisition remain explicit scenario inputs; never certify an earned win.
No saves, server clocks or operating-system clocks are opened or modified.
"""
import bisect
import collections
import datetime
import hashlib
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'output/f2p-clock-20261215'
DAY = 86400


class Clock:
    def __init__(self, live, minutes=30, visits=2, speed=1, loss_every=0,
                 reserve=.35, gem_spend=0, days=730, timer_only=False, normal_win_limit=0):
        self.live = live
        self.options = dict(minutes=minutes, visits=visits, encounters_per_minute=speed,
                            lose_every_nth_sortie=loss_every, gold_reserve=reserve,
                            other_gems_per_day=gem_spend, horizon_days=days,
                            timer_only=timer_only, normal_win_limit=normal_win_limit)
        self.now = self.active = self.combat_seconds = 0.
        self.gold = self.gear_bank = self.gems = 0.
        self.energy = live['energy_base']
        self.energy_remainder = self.material_remainder = 0.
        self.material_elapsed = self.gold_elapsed = self.bank = 0.
        self.materials = [0] * 4
        self.stage = self.index = self.wins = self.clears = self.sorties = self.losses = 0
        self.exp = self.account_level = self.active_days = 0
        self.bonuses = live['jobs'][0]['before'][:]
        self.pending = self.run = None
        self.progress = [0, 0, 0]
        self.pass_claims = [0, 0, 0]
        self.journey_claims = set()
        self.fragments = [100, 0, 0]
        self.hero_levels = [1, 1, 1]
        self.hero_days = [None, None]
        self.hero_active_minutes = [None, None]
        self.grid = 0
        self.grid_days = []
        self.grid_reward_coverage = []
        self.ledger = []
        self.days = []
        self.job_rows = []
        self.next_job_since = 0.
        self.sources = collections.Counter()
        self.waits = collections.Counter()
        self.losses_to_caps = collections.Counter()
        self.target_days = days
        self.finish = None
        self.block_reasons = set()

    def event(self, event_type, **values):
        self.ledger.append(dict(day=round(self.now / DAY + 1, 4),
                                active_minutes=round(self.active / 60, 3),
                                kind=event_type, **values))

    def capacity(self):
        return min(199, self.live['energy_base'] + min(9, self.stage) * self.live['energy_castle']
                   + self.account_level + min(self.live['energy_room_max'], self.bonuses[11]))

    def rate_cap(self):
        # Zero owned companions is a conservative income scenario, not a grant
        # of the old model's assumed 2+3*castle-index crew roster.
        rate = (1000 + self.stage * 100) * (100 + self.bonuses[0]) // 100
        return rate, rate * 4 * (100 + self.bonuses[1]) // 100

    def advance(self, seconds, playing=False):
        assert seconds >= -1e-7
        seconds = max(0, seconds)
        rate, cap = self.rate_cap()
        eligible = min(seconds, max(0, self.live['income_max_seconds'] - self.gold_elapsed))
        potential = rate * seconds / 3600
        gained = min(max(0, cap - self.bank), rate * eligible / 3600)
        self.bank += gained
        self.losses_to_caps['uncollected_gold'] += potential - gained
        self.gold_elapsed += seconds
        previous = self.material_elapsed
        self.material_elapsed += seconds
        limit = self.live['material_seconds'] * self.live['material_ticks']
        ticks = int(min(self.material_elapsed, limit) // self.live['material_seconds']) - int(min(previous, limit) // self.live['material_seconds'])
        for i, amount in enumerate((2, 1, 1, 2)):
            self.materials[i] += ticks * amount
        self.sources['material_ticks'] += ticks
        self.losses_to_caps['material_tick_opportunities'] += max(0, int(self.material_elapsed // 600) - max(48, int(previous // 600)))
        if self.energy < self.capacity():
            before_energy = self.energy
            self.energy_remainder += seconds
            ticks = int(self.energy_remainder // self.live['energy_seconds'])
            self.energy = min(self.capacity(), self.energy + ticks * self.live['energy_amount'])
            self.energy_remainder %= self.live['energy_seconds']
            if self.energy >= self.capacity():
                self.energy_remainder = 0
            self.sources['natural_energy'] += self.energy - before_energy
        else:
            self.energy_remainder = 0
        self.now += seconds
        if playing:
            self.active += seconds

    def income(self, source, gold=0, gems=0, energy=0):
        self.gold += gold * (1 - self.options['gold_reserve'])
        self.gear_bank += gold * self.options['gold_reserve']
        self.gems += gems
        self.energy += energy  # reward overflow is preserved
        self.sources[source + '_gold'] += gold
        self.sources[source + '_gems'] += gems
        self.sources[source + '_energy'] += energy

    def collect(self):
        self.income('production', gold=self.bank)
        self.bank = self.gold_elapsed = 0.
        self.material_elapsed %= self.live['material_seconds']

    def target(self):
        if self.fragments[1] < 100:
            return 1
        if self.fragments[2] < 100:
            return 2
        if self.hero_levels[0] < 99:
            return 0
        return min((h for h in range(3) if self.hero_levels[h] < 99),
                   key=lambda h: (self.hero_levels[h], self.fragments[h] - 100), default=-1)

    def fragment(self, source, amount=None):
        hero = self.target()
        if hero < 0:
            return
        quantity = amount if amount is not None else (
            self.live['hero_growth_' + ('daily' if source == 'chest' else 'region')]
            if self.fragments[hero] >= 100 else self.live['fragment_' + source][hero])
        self.fragments[hero] += quantity
        self.sources[source + '_fragments'] += quantity
        if hero and self.fragments[hero] >= 100 and self.hero_days[hero - 1] is None:
            self.hero_days[hero - 1] = round(self.now / DAY + 1, 4)
            self.hero_active_minutes[hero - 1] = round(self.active / 60, 2)
            self.event('hero_unlock', hero=hero, fragments=self.fragments[hero])

    def rewards(self):
        # One chosen owned growth target; the reserve is a subdivision of the
        # same earned wallet, never an extra currency grant.
        hero = 0 if self.hero_levels[0] < 99 else -1
        if hero >= 0 and self.fragments[hero] >= 100:
            while self.hero_levels[hero] < 99:
                fragments, gold = self.live['hero_costs'][self.hero_levels[hero] - 1]
                if self.fragments[hero] - 100 < fragments or self.gear_bank < gold:
                    break
                self.fragments[hero] -= fragments
                self.gear_bank -= gold
                self.sources['hero_gold_spent'] += gold
                self.hero_levels[hero] += 1
                self.event('hero_level', hero=hero, level=self.hero_levels[hero], gold=gold, fragments=fragments)
        for p in (0,):  # collection cards/raid victories are not fabricated
            while self.pass_claims[p] < 20:
                row = self.live['passes'][p][self.pass_claims[p]]
                if self.progress[p] < row['goal']:
                    break
                self.income('free_pass', **{k: row['reward'][k] for k in ('gold', 'gems', 'energy')})
                self.pass_claims[p] += 1
        for n, row in enumerate(self.live['journey']):
            if n not in self.journey_claims and row['gems'] and self.active_days >= row['day']:
                self.income('journey', gems=row['gems'])
                self.journey_claims.add(n)
                self.event('journey_reward', milestone=row['day'], gems=row['gems'])
        while self.grid < 3 and self.gems >= self.live['grid_costs'][self.grid]:
            price = self.live['grid_costs'][self.grid]
            self.gems -= price
            self.grid += 1
            self.grid_days.append(round(self.now / DAY + 1, 4))
            self.event('grid_purchase', cells=16 + self.grid * 4, price=price, remaining_gems=self.gems)

    def settle_job(self):
        if self.pending is None or self.now + 1e-6 < self.pending:
            return
        job = self.live['jobs'][self.index]
        # Completion rebases retained production; it does not collect cash or
        # materials into the wallet while a fight is running.
        self.gold_elapsed = 0.
        self.bonuses = job['after'][:]
        if job['kind'] == 'expansion':
            self.stage += 1
            self.event('castle_expanded', castle=self.stage + 1)
        self.event('job_complete', job=self.index, castle=self.stage + 1,
                   effect=job['effect'], bonus_before=job['before'], bonus_after=job['after'])
        self.index += 1
        self.pending = None
        self.next_job_since = self.now
        self.block_reasons = set()
        if self.index == len(self.live['jobs']):
            self.finish = dict(calendar_days=round(self.now / DAY, 4),
                               active_hours=round(self.active / 3600, 3),
                               combat_hours=round(self.combat_seconds / 3600, 3))

    def try_job(self):
        if self.pending is not None or self.index == len(self.live['jobs']):
            return
        job = self.live['jobs'][self.index]
        reasons = []
        if self.gold + 1e-6 < job['gold']:
            reasons.append('gold')
        if any(a < b for a, b in zip(self.materials, job['materials'])):
            reasons.append('materials')
        if self.options['timer_only']:
            reasons = []
        self.block_reasons.update(reasons)
        if reasons:
            return
        if not self.options['timer_only']:
            self.gold -= job['gold']
            self.materials = [a - b for a, b in zip(self.materials, job['materials'])]
        self.pending = self.now + job['seconds']
        row = dict(index=self.index, castle=job['stage'] + 1, job_kind=job['kind'],
                   gold=job['gold'], materials=job['materials'],
                   resource_wait_hours=round((self.now - self.next_job_since) / 3600, 4),
                   blocked_by=sorted(self.block_reasons), timer_hours=job['seconds'] / 3600,
                   start_day=round(self.now / DAY + 1, 4))
        self.job_rows.append(row)
        self.event('job_start', **row)

    def win(self):
        run = self.run
        self.wins += 1
        self.day_wins += 1
        self.progress[0] += 1
        if not self.day_active:
            self.day_active = True
            self.active_days += 1
        self.income('encounter', gold=self.live['encounter_gold'][run['stage']]
                    + 10 * (run['stage'] + 1) * (10 if run['wave'] in (4, 9, 14) else 1))
        run['wave'] += 1
        if run['wave'] == 15:
            self.clears += 1
            if not self.day_active:
                self.day_active = True
                self.active_days += 1
            self.income('clear_refund', energy=self.live['refund'])
            if self.region_receipts < 3:
                reward_target = self.target()
                self.fragment('region')
                if reward_target > 0 and self.hero_levels[0] < 99:
                    self.fragments[0] += self.live['captain_region_fragments']
                self.region_receipts += 1
            before = self.account_level
            self.exp += 100 + 20 * run['stage']
            self.account_level = min(99, bisect.bisect_right(self.live['account_floors'], self.exp) - 1)
            before_energy = self.energy
            self.energy = max(self.energy, min(self.capacity(), self.energy + 5 * (self.account_level - before)))
            self.sources['account_level_energy'] += self.energy - before_energy
            self.event('region_clear', castle=run['stage'] + 1,
                       fixed_gold=(self.live['encounter_gold'][run['stage']] * 15 + 420 * (run['stage'] + 1)),
                       refund=self.live['refund'], next_job_gold=self.live['jobs'][self.index]['gold'] if self.index < len(self.live['jobs']) else 0)
            self.run = None
        if self.run is None:
            self.rewards()

    def simulate(self):
        minutes, visits = self.options['minutes'], self.options['visits']
        fight_seconds = 60 / self.options['encounters_per_minute']
        for day in range(self.target_days):
            self.region_receipts = 0
            self.day_wins = 0
            self.day_active = False
            epoch = (datetime.date(2026, 12, 15) - datetime.date(2000, 1, 1)).days * DAY
            season = int((epoch + day * DAY - self.live['season_start']) // self.live['season_seconds'])
            if day == 0 or season != previous_season:
                self.progress = [0, 0, 0]
                self.pass_claims = [0, 0, 0]
            previous_season = season
            for visit in range(visits):
                start = day * DAY + visit * DAY / visits
                end = start + minutes * 60 / visits
                self.advance(start - self.now)
                self.collect()
                self.settle_job()
                if visit == 0:
                    reward = self.live['attendance'][day % 30]
                    self.income('attendance', **{k: reward[k] for k in ('gold', 'gems', 'energy')})
                    self.fragment('attendance', reward['fragments'])
                    self.income('daily', **self.live['daily'])
                    self.fragment('chest')
                    expense = min(self.gems, self.options['other_gems_per_day'])
                    self.gems -= expense
                    self.sources['competing_gems_spent'] += expense
                    self.rewards()
                # Explicit menu/claim/loadout budget: 10% of each visit.
                menu = (end - start) * .1
                self.advance(menu, True)
                self.waits['menu_seconds'] += menu
                self.settle_job()
                self.try_job()  # lobby on arrival can precede a saved-run resume
                while self.now < end - 1e-6 and self.finish is None:
                    self.settle_job()
                    if self.run is None:
                        self.collect()
                        self.try_job()
                    reached_limit = self.options['normal_win_limit'] and self.day_wins >= self.options['normal_win_limit']
                    if self.run is None and self.energy >= self.live['entry'] and not reached_limit and not self.options['timer_only']:
                        self.energy -= self.live['entry']
                        self.sorties += 1
                        self.run = dict(stage=self.stage, wave=0, left=fight_seconds,
                                        lose=self.options['lose_every_nth_sortie'] > 0 and
                                        self.sorties % self.options['lose_every_nth_sortie'] == 0)
                    dt = min(60., end - self.now)
                    if self.pending is not None and self.pending > self.now:
                        dt = min(dt, self.pending - self.now)
                    if self.run is not None and not reached_limit:
                        dt = min(dt, self.run['left'])
                        self.run['left'] -= dt
                        self.combat_seconds += dt
                    else:
                        self.waits['builder_focus_seconds' if self.options['timer_only'] else 'other_content_unmodelled_seconds' if reached_limit else 'energy_idle_seconds'] += dt
                    if self.pending is None:
                        for reason in self.block_reasons:
                            self.waits[reason + '_blocked_online_seconds'] += dt
                    self.advance(dt, True)
                    if self.run is not None and self.run['left'] <= 1e-6:
                        if self.run['lose'] and self.run['wave'] == 7:
                            self.losses += 1
                            self.event('assumed_defeat', wave=8, castle=self.run['stage'] + 1)
                            self.run = None
                        else:
                            self.win()
                            if self.run is not None:
                                self.run['left'] = fight_seconds
                    self.settle_job()
                if self.finish:
                    break
            self.days.append(dict(day=day + 1, calendar_elapsed_days=round(self.now / DAY, 4),
                                  active_minutes=round(self.active / 60, 3), wins=self.wins,
                                  clears=self.clears, castle=self.stage + 1, completed_jobs=self.index,
                                  gold=round(self.gold), gear_reserve=round(self.gear_bank),
                                  gems=self.gems, grid_cells=16 + 4 * self.grid,
                                  energy=self.energy, energy_cap=self.capacity(),
                                  hero_fragments=self.fragments[:], active_days=self.active_days))
            self.days[-1]['hero_levels'] = self.hero_levels[:]
            if self.finish:
                break
        earned_gold = sum(v for k, v in self.sources.items() if k.endswith('_gold'))
        job_gold = 0 if self.options['timer_only'] else sum(j['gold'] for j in self.job_rows)
        assert abs(earned_gold - self.gold - self.gear_bank - self.sources['hero_gold_spent'] - job_gold) < .01
        granted_energy = sum(self.sources[k] for k in ('attendance_energy', 'daily_energy', 'free_pass_energy', 'clear_refund_energy', 'natural_energy', 'account_level_energy'))
        assert self.energy == self.live['energy_base'] + granted_energy - self.sorties * self.live['entry']
        if not self.options['timer_only']:
            for i, amount in enumerate((2, 1, 1, 2)):
                spent = sum(j['materials'][i] for j in self.job_rows)
                assert self.sources['material_ticks'] * amount == self.materials[i] + spent
        return dict(options=self.options, complete=self.finish is not None, finish=self.finish,
                    last=self.days[-1], hero_days=self.hero_days,
                    hero_active_minutes=self.hero_active_minutes, grid_days=self.grid_days,
                    sources=dict(self.sources), waits=dict(self.waits),
                    losses_to_caps=dict(self.losses_to_caps), assumed_losses=self.losses,
                    jobs=self.job_rows, ledger=self.ledger, days=self.days)


def main():
    live_path = OUT / 'runtime.json'
    live = json.loads(live_path.read_text(encoding='utf-8'))
    assert len(live['jobs']) == 393
    assert sum(j['seconds'] == 3 for j in live['jobs']) == 1
    assert sum(r['fragments'] for r in live['attendance']) == 30
    scenarios = []
    for minutes in (15, 30, 60):
        for visits in (1, 2, 4):
            scenarios.append(Clock(live, minutes=minutes, visits=visits).simulate())
    for speed in (.5, 2, 3):
        scenarios.append(Clock(live, speed=speed).simulate())
    for loss_every in (10, 4):
        scenarios.append(Clock(live, loss_every=loss_every).simulate())
    scenarios.append(Clock(live, gem_spend=50).simulate())
    scenarios.append(Clock(live, timer_only=True).simulate())
    scenarios.append(Clock(live, normal_win_limit=15).simulate())
    scenarios.append(Clock(live, minutes=240, visits=1, speed=3).simulate())
    scenarios.append(Clock(live, minutes=720, visits=1, speed=3).simulate())
    baseline = scenarios[4]
    assert baseline['options']['minutes'] == 30 and baseline['options']['visits'] == 2
    assert baseline['hero_days'][0] and baseline['hero_days'][1]
    assert baseline['grid_days'][:3] and len(baseline['grid_days']) == 3
    assert all(r['last']['energy'] >= 0 and r['last']['grid_cells'] <= 28 for r in scenarios)
    source_paths = list((ROOT / 'Classes').rglob('*.h')) + [ROOT / 'content/balance.tsv', Path(__file__), ROOT / 'tools/balance/f2p_clock_export.cpp']
    report = dict(status='conditional accelerated calendar/resource scenarios; NOT earned combat completion',
                  start_kst='2026-12-15 00:00:00', runtime_sha256=hashlib.sha256(live_path.read_bytes()).hexdigest(),
                  source_sha256={str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest() for p in source_paths},
                  checks=['All scenarios conserve earned gold, actual energy and produced/consumed materials.',
                          'No cash grid; all 393 costs paid except explicitly labelled timer-only case.'],
                  assumptions=[
                      'Current compiled 393 job costs/durations/room inheritance/bonuses; one builder.',
                      'Natural energy recovery, overflow, account clear EXP, exact daily claims and authored 30-day season resets.',
                      'Repeated 30-claim attendance; real activity-day journey 3000/8000/15000 gems, actual grid spending.',
                      'Zero crew income; 35% earned gold reserved, not spent, for gear/repairs; materials all reserved for castle.',
                      '10% visit time for menus; default one encounter/minute is an assumption, not human measurement.',
                      'Unfinished runs carry wave and time between visits. Failed-sortie scenarios lose at encounter eight by assumption.',
                      'Collect/start new construction only on visit arrival or between sorties, never inside an encounter. Completion rebases retained bank without collecting it.',
                      'Every successful encounter assumed feasible with earned gear. Inventory/equipment RNG/native collision are NOT simulated.',
                      'No ads, purchases, paid 32 cells, raid wins, challenge rewards, collection passes, random chest gold/materials or tutorial supplies.',
                      'No gear grants. Reserved gear budget does not prove that gear can be acquired or a boss defeated.',
                      'Each daily attendance/free chest granted once; regional fragments at most three/day. Owned target captain.',
                      'Timer-only scenario assumes all construction costs available; mathematical lower bound only.',
                      'Run begins Dec 15 (partial first season); seasons use SeasonPass::Start/Duration; attendance never resets on a season boundary.',
                      'Calendar day labels start at 1; elapsed duration starts at zero. No host/server clock changes.'],
                  scenarios=scenarios)
    (OUT / 'scenarios.json').write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding='utf-8')
    summary = []
    for i, r in enumerate(scenarios):
        summary.append(dict(id=i, **r['options'], finish=r['finish'],
                            castle=r['last']['castle'], hero_days=r['hero_days'],
                            grid_days=r['grid_days'], energy_idle_minutes=round(r['waits'].get('energy_idle_seconds', 0) / 60, 2)))
    (OUT / 'summary.json').write_text(json.dumps(summary, indent=2), encoding='utf-8')
    for row in summary:
        print(json.dumps(row))


if __name__ == '__main__':
    main()
