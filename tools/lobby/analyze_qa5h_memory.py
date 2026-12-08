"""Observed counters, grouped by finished matches; no leak/retention inference."""
from pathlib import Path
import csv,json,statistics
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207';reports=[]
for label in ('auto5h-asan-soak','auto5h-rebuild-unforced','auto5h-asan-final','auto5h-asan-fallen','auto5h-fallen-unforced'):
 files=sorted((root/'output/rail-story'/('pvp-play-'+label+'-1408')).glob('*/process-metrics.jsonl'))
 if not files:continue
 path=files[-1];rows=[json.loads(line) for line in path.read_text().splitlines() if line.strip()];rows=[r for r in rows if 'private_bytes' in r]
 groups=[]
 for match in sorted({r['completed_matches'] for r in rows}):
  bucket=[r for r in rows if r['completed_matches']==match]
  groups.append(dict(completed_matches=match,samples=len(bucket),median_private_mib=round(statistics.median(r['private_bytes'] for r in bucket)/1048576,2),min_private_mib=round(min(r['private_bytes'] for r in bucket)/1048576,2),max_private_mib=round(max(r['private_bytes'] for r in bucket)/1048576,2),gdi_min=min(r['gdi_handles'] for r in bucket),gdi_max=max(r['gdi_handles'] for r in bucket),user_min=min(r['user_handles'] for r in bucket),user_max=max(r['user_handles'] for r in bucket)))
 with (out/(label+'-memory.csv')).open('w',newline='') as stream:
  writer=csv.DictWriter(stream,fieldnames=list(groups[0]));writer.writeheader();writer.writerows(groups)
 trace=(path.parent/'phases.log').read_text(encoding='utf8',errors='replace')
 report=dict(label=label,source=str(path.relative_to(root)),sample_count=len(rows),completed_matches_at_last_sample=max(r['completed_matches'] for r in rows),completed_matches_in_trace=trace.count('PASS actual PVP match finishes'),groups=groups,scope='Observed Windows process counters; ASAN shadow/quarantine and cached assets are included. Last memory sample can precede final completion. Multiple QA instances run concurrently; not a device performance benchmark or proof of a leak/no leak.')
 reports.append(report)
(out/'memory-observations.json').write_text(json.dumps(reports,indent=2))
for r in reports:print(r['label'],'trace completed',r['completed_matches_in_trace'],'last median MiB',r['groups'][-1]['median_private_mib'],'GDI/user',r['groups'][-1]['gdi_max'],r['groups'][-1]['user_max'])
