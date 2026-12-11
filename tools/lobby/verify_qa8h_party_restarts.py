"""Correct acquired-hero fixture for automatic-party restart boundaries."""
from pathlib import Path
import hashlib,json,os,subprocess,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa8h-20261209'
state=json.loads((out/'state.json').read_text());source=root/'output/qa-continuation-20261207/continuation-decline-1796611387946080100/account'
assert (source/'serverdb.dat').exists()
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))};env['PYTHONIOENCODING']='utf-8'
results=[]
for height,boundary in [(850,'boomerang'),(1408,'gunner'),(1408,'boomerang')]:
 name=f'acquired-{boundary}-{height}';log=out/(name+'.log');label=state['label']+'-'+name
 cmd=[sys.executable,'tools/lobby/verify_attack_restart.py','--exe',state['exe'],'--account',str(source),'--height',str(height),'--boundary',boundary,'--repeat-suspend','--label',label]
 print('START',name,flush=True);began=time.time()
 with log.open('w',encoding='utf8') as stream:r=subprocess.run(cmd,cwd=root,env=env,stdout=stream,stderr=subprocess.STDOUT,timeout=1200)
 results.append(dict(name=name,exit_code=r.returncode,seconds=round(time.time()-began,2),source=str(source),source_sha256=digest,scope='existing funded maximum-castle account with previously acquired three heroes; never natural acquisition evidence',repeat_production_suspend=True,log=str(log),command=cmd))
 (out/'party-restart-results.json').write_text(json.dumps(results,indent=2),encoding='utf8')
 assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
 print('END',name,r.returncode,flush=True)
 assert r.returncode==0,name
