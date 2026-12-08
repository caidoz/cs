"""Rebuild the default target after the source-matched endpoint run releases it."""
from pathlib import Path
import datetime,json,os,subprocess,sys,time
root=Path(__file__).resolve().parents[2];out=root/'output/qa-autonomous-5h-20261207'
deadline=datetime.datetime(2026,12,6,23,20,tzinfo=datetime.timezone.utc).timestamp()
while True:
 query="Get-CimInstance Win32_Process -Filter \"Name='cs.exe'\" | Select-Object -ExpandProperty ProcessId"
 active=subprocess.check_output(['powershell','-NoProfile','-Command',query],text=True,timeout=20).strip()
 if not active:break
 if time.time()>deadline:raise TimeoutError('Default executable remains in use; no process was terminated')
 time.sleep(10)
msbuild=r'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe'
with (root/'reports/qa5h-default-frozen-build.log').open('w',encoding='utf8') as log:
 r=subprocess.run([msbuild,'proj.win32/cs.vcxproj','/p:Configuration=Debug','/p:Platform=Win32','/p:BuildProjectReferences=false','/m:2','/v:minimal'],cwd=root,stdout=log,stderr=subprocess.STDOUT,timeout=600)
assert r.returncode==0
env=os.environ.copy();env['PYTHONIOENCODING']='utf-8';results=[]
for label,args in [('synthetic-rebuild',[sys.executable,'tools/merge_roulette/verify_siege_rebuild.py','--exe','cs.exe']),('fallen-public-recovery',[sys.executable,'tools/lobby/verify_pvp_fallen.py','--exe','cs.exe']),('delivery',[sys.executable,'tools/lobby/refresh_qa5h_delivery.py'])]:
 with (out/('frozen-'+label+'.log')).open('w',encoding='utf8') as log:r=subprocess.run(args,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=600)
 results.append(dict(name=label,exit_code=r.returncode))
 (out/'frozen-native-checks.json').write_text(json.dumps(results,indent=2));print(label,r.returncode,flush=True)
assert all(r['exit_code']==0 for r in results)
