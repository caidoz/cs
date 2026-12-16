"""Audit actual registered/manual targets retained with the native screenshots."""
from pathlib import Path
import json

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/iphone-layout-review-20261214'
profiles = ('fold6-open', 'fold6-landscape', 'fold7-open', 'fold7-landscape')
rows = []
failures = []
for profile in profiles:
    for scene in ('title', 'lobby', 'battle'):
        data = json.loads((OUT / profile / (scene + '-touch.json')).read_text())
        targets = data['targets']
        small = [t for t in targets if min(t['widthDp'], t['heightDp']) < 47.9]
        overlaps = []
        for i, a in enumerate(targets):
            for b in targets[i + 1:]:
                dx = min(a['x'] + a['w'], b['x'] + b['w']) - max(a['x'], b['x'])
                dy = min(a['top'], b['top']) - max(a['top'] - a['h'], b['top'] - b['h'])
                if dx > 1 and dy > 1:
                    overlaps.append([a['name'], a['command'], b['name'], b['command']])
        row = dict(profile=profile, scene=scene, targets=len(targets),
                   minimumDp=min((min(t['widthDp'], t['heightDp']) for t in targets), default=0),
                   smallTargets=small, overlappingTargets=overlaps)
        rows.append(row)
        if small or overlaps:
            failures.append(row)

result = dict(
    scope='Actual Windows native title/lobby/battle target geometry. Desktop dp mapping; not physical-device certification. The compiled model separately checks 600–1024dp windows with runtime density conversion.',
    thresholdDp=48, profiles=len(profiles), scenes=len(rows),
    targets=sum(r['targets'] for r in rows), failures=failures, checks=rows)
(OUT / 'touch-target-checks.json').write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding='utf-8')
print(json.dumps({k: result[k] for k in ('profiles', 'scenes', 'targets', 'failures')}, ensure_ascii=False))
assert not failures, 'See touch-target-checks.json'
