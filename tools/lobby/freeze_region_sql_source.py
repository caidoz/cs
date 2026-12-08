from pathlib import Path
import hashlib,json,shutil
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
summary=json.loads((root/'output/rail-story/auto5h-region-third-final-crash-850/summary.json').read_text())
source=Path(summary['account']);dest=out/'region-sql-earned-source'
assert not dest.exists();shutil.copytree(source,dest)
(dest/'snapshot.json').write_text(json.dumps(dict(source=str(source),sha256=hashlib.sha256((dest/'serverdb.dat').read_bytes()).hexdigest(),actual_third_region_clear=True,extra_funding=False),indent=2))
print(dest)
