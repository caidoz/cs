"""Update only the reviewed nickname copy in the two existing locale catalogs."""
from pathlib import Path
from authored_nickname import RULE_ROWS

root=Path(__file__).resolve().parents[2]
assert all(len(row)==12 and all(row) for row in RULE_ROWS)
for name,game in [('ui.tsv',False),('game.tsv',True)]:
    path=root/'content/locales'/name
    lines=path.read_text(encoding='utf-8').splitlines()
    keys={line.split('\t')[0]:i for i,line in enumerate(lines) if line and not line.startswith('#')}
    for row in RULE_ROWS:
        rendered='\t'.join(([row[0]]+row) if game else row)
        if row[0] in keys:lines[keys[row[0]]]=rendered
        else:lines.append(rendered)
    path.write_text('\n'.join(lines)+'\n',encoding='utf-8')
    print(f'Updated {len(RULE_ROWS)} nickname rows in {name}')
registry=root/'content/locales/game-source.json'
import json
inventory=json.loads(registry.read_text(encoding='utf-8'))
keys={entry['source'] for entry in inventory['entries']}
code=(root/'Classes/NicknameUi.inc').read_text(encoding='utf-8').splitlines()
for row in RULE_ROWS:
    if row[0] not in keys:
        inventory['entries'].append(dict(source=row[0],locations=[dict(path='Classes/NicknameUi.inc',line=i) for i,line in enumerate(code,1) if row[0] in line]))
inventory['entries'].sort(key=lambda entry:entry['source'])
registry.write_text(json.dumps(inventory,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
