"""Read-only grid merchandise at all selected native sizes/locales, on isolated earned forks."""
from pathlib import Path
import argparse,hashlib,json,os,shutil,subprocess,sys,time
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',required=True);p.add_argument('--source',type=Path,required=True)
p.add_argument('--languages',type=int,nargs='+',default=list(range(12)));p.add_argument('--heights',type=int,nargs='+',default=[850,1408]);a=p.parse_args()
assert all(0<=n<12 for n in a.languages) and all(n in (850,1408) for n in a.heights)
root=Path(__file__).resolve().parents[2];source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest();tag=str(time.time_ns())
out=root/'output/qa10h-20261208'/f'grid-locales-{tag}';out.mkdir();results=[]
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env['PYTHONIOENCODING']='utf-8'
for height in a.heights:
 for language in a.languages:
  account=out/f'account-{height}-{language}';shutil.copytree(source,account);label=f'qa10h-grid-{tag}-l{language}'
  command=[sys.executable,'tools/lobby/verify_rail_story.py','--exe',a.exe,'--height',str(height),'--label',label,'--pointer-boot','--qa-consent','--resume-account',str(account),'--grid-catalog','--grid-language',str(language),'--timeout','600']
  with (out/f'{height}-{language}.log').open('w',encoding='utf-8') as log:result=subprocess.run(command,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=650)
  catalog=root/'proj.win32/Debug.win32/Resources/locales/game.tsv'
  row=dict(height=height,language=language,exit_code=result.returncode,trace=f'output/rail-story/{label}-{height}/phases.log',runtime_catalog_sha256=hashlib.sha256(catalog.read_bytes()).hexdigest());results.append(row);print(json.dumps(row),flush=True)
  assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest,'Frozen source changed'
  (out/'summary.json').write_text(json.dumps(dict(source_sha256=digest,source=str(source.relative_to(root)),funding=False,results=results),indent=2)+'\n')
  assert result.returncode==0,row
print(out/'summary.json',flush=True)
