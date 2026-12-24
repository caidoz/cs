"""Read native pre-reward encounter evidence without changing the account."""
import json
from pathlib import Path
import re


def write_report(out):
    out = Path(out)
    records = []
    for log in sorted(out.glob('?????-*/phases.log')):
        if log.parent.name.endswith('-opening'):
            continue  # The three scripted onboarding victories are not balance evidence.
        for line in log.read_text(encoding='utf-8', errors='replace').splitlines():
            if 'BALANCE_ENCOUNTER ' not in line:
                continue
            row = {k: int(v) for k, v in re.findall(r'(\w+)=(-?\d+)', line)}
            row['phase'] = log.parent.name
            row['hp_fraction'] = row['hp'] / max(1, row['max_hp'])
            row['close_win'] = bool(row['won'] and row['hp_fraction'] <= .25)
            records.append(row)
    report = dict(threshold='won with HP <=25% before rewards/level-up; guard reported separately',
                  encounters=records, wins=sum(r['won'] for r in records),
                  losses=sum(r['lost'] for r in records),
                  close_wins=sum(r['close_win'] for r in records))
    (out/'close-wins.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
    lines = ['# Native encounter margins', '', report['threshold'], '',
             f"Wins: {report['wins']}; losses: {report['losses']}; close wins: {report['close_wins']}.", '',
             '|Phase|Stage/wave (zero based)|Won/lost|HP|max HP|Guard|max guard|Close win|',
             '|---|---|---|---:|---:|---:|---:|---|']
    for r in records:
        lines.append(f"|{r['phase']}|{r['stage']}/{r['wave']}|{r['won']}/{r['lost']}|{r['hp']}|{r['max_hp']}|{r['guard']}|{r['max_guard']}|{r['close_win']}|")
    (out/'close-wins.md').write_text('\n'.join(lines)+'\n', encoding='utf-8')
    return report


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser()
    parser.add_argument('output', type=Path)
    print(json.dumps(write_report(parser.parse_args().output)))
