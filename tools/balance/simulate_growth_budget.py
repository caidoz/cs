"""Time-aware mean-resource scenarios from compiled runtime job quotes.

This estimates budgets, not acquisition RNG, actual player speed or retention.
No account files are opened or changed. Builder work starts only during visits.
"""
import argparse
import csv
import hashlib
import json
from pathlib import Path

MATERIALS = ('iron', 'leather', 'cloth', 'wood')
DAY = 86400


def scenario(jobs, economy, daily_free, minutes, visits, throughput, noncombat,
             raid_minutes, constants, timer_only=False):
    # Same declared event-season time averaging as report.py, rather than
    # counting raids and normal encounters against separate daily budgets.
    raids = min(3, minutes // 15)
    normal_minutes = minutes - noncombat - raids * raid_minutes * 10 / 30
    assert normal_minutes >= 0
    gold = 0.0
    materials = {key: 0 for key in MATERIALS}
    bank = epoch = material_clock = now = 0.0
    rate, cap = jobs[0]['before_rate'], jobs[0]['before_cap']
    index = 0
    pending = None
    stages = []
    blocked_gold = blocked_material = active_idle = 0.0
    spent = 0

    def accrue(until, playing):
        nonlocal now, bank, epoch, gold
        elapsed = until - now
        assert elapsed >= 0
        eligible = max(0, min(elapsed, constants['gold_income_max_seconds'] - epoch))
        bank += min(max(0, cap - bank), rate * eligible / 3600)
        epoch += elapsed
        if playing and not timer_only:
            stage = jobs[min(index, len(jobs) - 1)]['stage']
            row = economy[stage]
            kills = elapsed / 60 * normal_minutes / minutes * throughput
            gold += kills * (row['encounter_gold'] + row['clear_gold'] / 15) * .65
        now = until

    def collect():
        nonlocal bank, epoch, gold, material_clock
        gold += bank * .65
        bank = epoch = 0.0
        period = constants['material_seconds']
        ticks = min(constants['material_ticks'], int((now - material_clock) // period))
        if ticks:
            for key, amount in zip(MATERIALS, constants['material_rates']):
                materials[key] += ticks * amount
            material_clock = now - (now - material_clock) % period

    def settle():
        nonlocal pending, index, rate, cap, epoch
        if pending is None or pending > now:
            return
        job = jobs[index]
        rate, cap = job['after_rate'], job['after_cap']
        # Actual completion processing rebases earned old-rate production;
        # it cannot start another job while the application is offline.
        epoch = 0.0
        if job['kind'] == 'expansion':
            stages.append(dict(castle=job['stage'] + 2, day=round(now / DAY, 3)))
        index += 1
        pending = None

    for day in range(3000):
        for visit in range(visits):
            start = day * DAY + visit * DAY / visits
            end = start + minutes * 60 / visits
            accrue(start, False)
            collect()
            settle()
            if not timer_only:
                gold += daily_free * .65 / visits
            while now < end and index < len(jobs):
                collect()
                settle()
                if index == len(jobs):
                    break
                job = jobs[index]
                enough_gold = timer_only or gold + 1e-8 >= job['gold']
                enough_material = timer_only or all(materials[k] >= job[k] for k in MATERIALS)
                if pending is None and enough_gold and enough_material:
                    if not timer_only:
                        gold -= job['gold']
                        for key in MATERIALS:
                            materials[key] -= job[key]
                    spent += job['gold']
                    pending = now + job['seconds']
                until = min(end, now + 60, pending if pending is not None else end)
                assert until > now
                if pending is None:
                    active_idle += until - now
                    blocked_gold += (until - now) * (not enough_gold)
                    blocked_material += (until - now) * (not enough_material)
                accrue(until, True)
                settle()
            collect()
            if index == len(jobs):
                assert spent == sum(job['gold'] for job in jobs)
                return dict(minutes_per_day=minutes, visits_per_day=visits,
                            normal_minutes_season_average=round(normal_minutes, 3),
                            fully_upgraded_final_castle_days=round(now / DAY, 3),
                            calendar_days_with_visits=day + 1, jobs=index,
                            castle_gold_spent=spent, castle_budget_gold_left=round(gold),
                            materials_left=materials, expansion_completions=stages,
                            active_builder_idle_minutes=round(active_idle / 60, 1),
                            gold_blocked_minutes=round(blocked_gold / 60, 1),
                            material_blocked_minutes=round(blocked_material / 60, 1))
    raise AssertionError('Scenario did not finish within 3000 daily budgets')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--jobs', type=Path, required=True)
    parser.add_argument('--economy', type=Path, required=True)
    parser.add_argument('--constants', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--encounters-per-minute', type=float, default=1)
    parser.add_argument('--noncombat-minutes', type=float, default=0)
    parser.add_argument('--raid-minutes-per-run', type=float, default=0)
    parser.add_argument('--timer-only', action='store_true')
    args = parser.parse_args()
    constants = json.loads(args.constants.read_text(encoding='utf8'))
    assert constants['material_seconds'] > 0 and constants['material_ticks'] > 0
    assert constants['gold_income_max_seconds'] > 0 and len(constants['material_rates']) == 4
    assert args.encounters_per_minute > 0
    assert 0 <= args.noncombat_minutes < 15 and args.raid_minutes_per_run >= 0
    jobs = [{k: (v if k == 'kind' else int(v)) for k, v in row.items()}
            for row in csv.DictReader(args.jobs.open(encoding='utf8'))]
    assert len(jobs) == 393 and sum(j['seconds'] == 3 for j in jobs) == 1
    lines = args.economy.read_text(encoding='utf8').splitlines()
    economy = [{key: int(value) for key, value in row.items()}
               for row in csv.DictReader(lines[:20])]
    base_daily = float(next(line.split(',')[1] for line in lines if line.startswith('base_daily,')))
    pass_tiers = [tuple(map(int, line.split(',')[1:])) for line in lines if line.startswith('pass_tier,')]
    rows = []
    for minutes in (15, 30, 60):
        raids = min(3, minutes // 15)
        assert args.noncombat_minutes + raids * args.raid_minutes_per_run <= minutes
        kills = (minutes - args.noncombat_minutes - raids * args.raid_minutes_per_run / 3) * args.encounters_per_minute
        progress = (kills * 30, 50 * minutes, raids * 10)
        daily_free = base_daily + sum(gold / 30 for p, tier, goal, gold in pass_tiers if progress[p] >= goal)
        for visits in (1, 2, 4):
            rows.append(scenario(jobs, economy, daily_free, minutes, visits,
                                 args.encounters_per_minute, args.noncombat_minutes,
                                 args.raid_minutes_per_run, constants, args.timer_only))
    report = dict(status='mean budget scenarios; not observed acquisition or retention',
                  timer_only=args.timer_only,
                  compiled_constants=constants,
                  inputs_sha256={str(path): hashlib.sha256(path.read_bytes()).hexdigest()
                                 for path in (args.jobs, args.economy, args.constants)},
                  parameters=dict(encounters_per_minute=args.encounters_per_minute,
                                  noncombat_minutes=args.noncombat_minutes,
                                  raid_minutes_per_run=args.raid_minutes_per_run),
                  assumptions=[
                      'Compiled per-job costs, inherited room levels, durations and partial income bonuses.',
                      'One builder; completion and next start require an actual visit.',
                      'Evenly spaced daily visits; total active time stays 15/30/60 minutes.',
                      'Mean daily free/pass gold and normal encounters, not random or exact dated claims.',
                      '35% gold reserved for equipment/repairs; no paid rewards, ads or material drops.',
                      'Materials are budgeted for castle jobs only; equipment material spending is not reserved.',
                      'Owned companion income scenario: 2 + 3 * castle index, capped at 64.',
                      'Compiled material ticks/rates and gold bank window; active collecting at minute/job boundaries.',
                      'Budget inputs do not certify combat wins, entry-energy sufficiency or human input speed.',
                      'Fixed authored room order; zero extra builder UI delay beyond reserved noncombat budget.',
                      'Timer-only explicitly assumes all costs immediately available; never an account grant.'],
                  scenarios=rows)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2), encoding='utf8')
    for row in rows:
        print(row['minutes_per_day'], 'min/day,', row['visits_per_day'], 'visits:',
              row['fully_upgraded_final_castle_days'], 'days')


if __name__ == '__main__':
    main()
