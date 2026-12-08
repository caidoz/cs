from pathlib import Path
import csv,io
root=Path(__file__).resolve().parents[2]
lines=[line for line in (root/'content/merge_tree.tsv').read_text(encoding='utf-8').splitlines() if line and not line.startswith('#')]
rows=list(csv.DictReader(io.StringIO('\n'.join(lines)),delimiter='\t'))
assert len(rows)==64 and [int(row['crew']) for row in rows]==list(range(64))
text='// Generated from content/merge_tree.tsv. No runtime client inventory is granted.\npackage main\n'
for name,key in [('Owner','hero'),('Role','role'),('Star','star')]:text+='var asyncCrew'+name+' = [64]int{'+','.join(row[key] for row in rows)+'}\n'
(root/'server/go/async_siege_catalog.go').write_text(text,encoding='utf-8')
schema=root/'server/schema.sql';body=schema.read_text(encoding='utf-8')
if 'CREATE TABLE IF NOT EXISTS async_siege_defense' not in body:
 schema.write_text(body+'\n'+(root/'server/migrations/015_async_siege.sql').read_text(encoding='utf-8'),encoding='utf-8')
print('Generated shared crew ownership/role/star validation and server-only schema extension.')
