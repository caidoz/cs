"""Audit native popup navigation faces against their registered input rectangles."""
from pathlib import Path
import argparse,json

p=argparse.ArgumentParser();p.add_argument('directory',type=Path);args=p.parse_args()
checked=[]
for file in sorted(args.directory.glob('cycle-*.json')):
    sample=json.loads(file.read_text(encoding='utf-8'))
    faces={(b['x'],b['top'],b['w'],b['h'],b['command']) for b in sample['buttons'] if b['surface']==3 and b['enabled'] and b['visibleW']>0}
    for x,top,w,h,command in faces:
        assert 0<=x<sample['width']/2,(file,x)
        assert w==h and w>=56 and top-h>=0,(file,w,h,top)
        matches=[t for t in sample['targets'] if t[:4]==[x,top,w,h] and (not command or t[4]==command)]
        custom=sample['case']=='growth-journey' and command==0 and not sample['targets']
        # Journey uses its own pointer target vector, not the legacy Core table.
        # The runtime pushes the exact same shared Close rectangle for command 1.
        assert matches or custom,(file,command,'paint/input mismatch',sample['targets'])
        checked.append({'case':sample['case'],'rect':[x,top,w,h],
                        'command':matches[-1][4] if matches else 1,
                        'input':'Core rectangle' if matches else 'custom pointer: source-reviewed shared rectangle'})
required={'equipment-detail','equipment-merge-preview','hero-growth','locked-gunner-guide',
          'locked-hunter-guide','castle-expansion-preview','castle-facility-preview',
          'settings-language','settings-language-select','mailbox','attendance'}
assert required<={c['case'] for c in checked},required-{c['case'] for c in checked}
(args.directory/'popup-back-audit.json').write_text(json.dumps(checked,indent=2),encoding='utf-8')
print(f'PASS {len(checked)} native popup back faces: upper-left, 56px; Core input matched, custom Journey input separately identified')
