"""Summarize completed audits without relabeling misses or interrupted runs."""
from pathlib import Path
import csv,hashlib,json,html
ROOT=Path(__file__).resolve().parents[2]
out=ROOT/'output/native-motion-audit-20261226'
def read(name):
 p=out/name
 return json.loads(p.read_text(encoding='utf-8')) if p.exists() else None
full=read('verified-full/results.json');area=read('verified-area/results.json');tables=read('verified-tables/results.json')
issues=full.get('issues',[]) if full else []
unique={(r['captain'],r['case'],r['shot']):r for r in issues}
summary=dict(tables=tables,full=None if not full else dict(cases=full['cases'],actions=full['actions'],failed_actions=len(unique),issue_entries=len(issues)),area=None if not area else dict(cases=area['cases'],passed=area['passed'],issues=area['issues']),completed=bool(full and area and tables),unresolved=list(unique.values()))
(out/'audit-summary.json').write_text(json.dumps(summary,ensure_ascii=False,indent=2),encoding='utf-8')
rows=[]
for r in unique.values():
 rows.append('|'+ '|'.join(str(r.get(k,'')) for k in ('captain','case','crew','request','skill','contacts','damage','expected_damage','icon','effect_ok','motion_ok'))+'|')
text='# Native state audit result\n\n'+json.dumps({k:v for k,v in summary.items() if k!='unresolved'},ensure_ascii=False,indent=2)+'\n\n'
text+='## Unresolved native combat cases\n\n|Hero|Case|Crew|Request|Skill|Contacts|Damage|Quoted|Icon|Effect|Motion|\n|---|---|---|---|---|---|---|---|---|---|---|\n'+'\n'.join(rows)+'\n'
text+='\nZero-contact offensive actions remain issues. Matching a model quote of zero does not certify a useful skill. Prior interrupted runs remain in their original directories.\n'
(out/'audit-summary.md').write_text(text,encoding='utf-8')
body='<h1>Native state and motion audit</h1><pre>'+html.escape(text)+'</pre>'
body+='<p><a href="completed-tables/status-motion.tsv">Native status rows</a> · <a href="completed-tables/hero-ranges.tsv">Hero ranges</a> · <a href="completed-tables/boomerang-motion.tsv">Boomerang paths</a></p>'
body+='<p><a href="verified-full/results.json">Full combat audit</a> · <a href="verified-area/results.json">Three-target audit</a></p>'
(out/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>Native motion audit</title><style>body{background:#111b27;color:#e7eef8;font:15px/1.5 system-ui;margin:32px}a{color:#80c8ff}pre{white-space:pre-wrap}</style>'+body,encoding='utf-8')
print(json.dumps({k:v for k,v in summary.items() if k!='unresolved'},ensure_ascii=False,indent=2))
