"""Apply only reviewed grid labels; reuse every other shipped translation unchanged."""
import json
from pathlib import Path
from authored_grid_catalog import rows
from authored_growth_journey import rows as journey_rows
root=Path(__file__).resolve().parents[2];path=root/'content/locales/game.tsv'
lines=path.read_text(encoding='utf-8').splitlines();header=lines[0]
def escaped(value):return value.replace('\\','\\\\').replace('\n','\\n').replace('\r','\\r').replace('\t','\\t')
existing={line.split('\t')[0]:line for line in lines if line and not line.startswith('#')}
sources=[e['source'] for e in json.loads((root/'content/locales/game-source.json').read_text(encoding='utf-8'))['entries']]
reviewed=rows()
for key,row in journey_rows().items():
    if key.startswith('매일 1회 · '):reviewed[key]=row
missing={s for s in sources if escaped(s) not in existing and s not in reviewed}
assert not missing,sorted(missing)
result=[]
for source in sources:
    if source in reviewed:result.append('\t'.join(escaped(v) for v in [source]+reviewed[source]))
    else:result.append(existing[escaped(source)])
path.write_text(header+'\n'+'\n'.join(result)+'\n',encoding='utf-8')
print(json.dumps(dict(entries=len(result),reviewed_labels=len(reviewed),other_translations_unchanged=True)))
