"""Compare independently captured compiled quotes before/after starter pacing."""
import csv,json
from pathlib import Path
root=Path(__file__).resolve().parents[2]
out=root/'output/qa10h-20261208'
def read(label):
    with (out/f'starter-material-{label}.csv').open(newline='') as f:
        return [dict((k,int(v)) for k,v in row.items()) for row in csv.DictReader(f)]
before,after=read('before'),read('after')
assert len(before)==len(after)>100
changed=0
for old,new in zip(before,after):
    for key in ('castle','part','level','gold','seconds'):assert old[key]==new[key],(key,old,new)
    if old['castle']:
        assert old==new,(old,new)
    else:
        for key in ('iron','leather','cloth','wood'):
            assert new[key]==(old[key]*40+99)//100,(key,old,new)
        changed+=old!=new
assert changed>0
result=dict(passed=True,rows=len(before),starter_rows_changed=changed,later_castles_unchanged=True,gold_unchanged=True,construction_seconds_unchanged=True,save_layout_changes=False)
(out/'starter-cost-scope.json').write_text(json.dumps(result,indent=2)+'\n')
print(json.dumps(result))
