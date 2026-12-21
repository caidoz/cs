"""Compare the same native board with legacy and corrected world seat spacing."""
from pathlib import Path
import argparse,importlib.util,re,time,json
root=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('runtime',root/'tools/items/verify_runtime.py')
runtime=importlib.util.module_from_spec(spec);spec.loader.exec_module(runtime)
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs-crew-spacing-20261221.exe');args=p.parse_args()
runtime.EXE=root/'proj.win32/Debug.win32'/args.exe
results=[]
for height in (850,1408):
 comparisons=[]
 for before in (True,False):
  folder=f'crew-spacing-{height}-{"before" if before else "after"}-{time.time_ns()}'
  account=root/'output/item-series/runtime'/folder/'account';account.mkdir(parents=True)
  flags={'CS_CREW_SPACING_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/','CS_DEBUG_LOCAL_SAVE':'1'}
  if before:flags['CS_CREW_SPACING_BEFORE']='1'
  runtime.run(height,flags,folder,'DONE crew spacing review',3)
  log=(account.parent/'checks.log').read_text(encoding='utf-8')
  rows=[dict(sample=int(s),count=int(c),gap=float(g),zoom=float(z)) for s,c,g,z in re.findall(r'SPACING sample=(\d+) count=(\d+) gap=([\d.]+) zoom=([\d.]+)',log)]
  assert len(rows)==3 and log.count('PASS spacing preserves model and account')==3,log
  assert log.count('PASS companions retain shared rail baseline')==3,log
  comparisons.append(rows);results.append(dict(height=height,before=before,folder=folder,rows=rows))
 assert comparisons[0][0]['gap']<8 and comparisons[1][0]['gap']>=51,comparisons
 assert [r['zoom'] for r in comparisons[0]]==[r['zoom'] for r in comparisons[1]],comparisons
 print(f'PASS {height}: reported overlap reproduced, occupied seats separated, identical source-pixel zoom',flush=True)
(root/'output/crew-spacing-results-20261221.json').write_text(json.dumps(results,indent=2))
