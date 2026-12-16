"""Capture clean native marketing fixtures in disposable local accounts."""
from pathlib import Path
import argparse,concurrent.futures,hashlib,importlib.util,json,shutil,time
ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser();p.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe');p.add_argument('--only-mode');a=p.parse_args()
spec=importlib.util.spec_from_file_location('runtime_review',ROOT/'tools/items/verify_runtime.py');r=importlib.util.module_from_spec(spec);spec.loader.exec_module(r);r.EXE=(ROOT/a.exe).resolve()
OUT=ROOT/'content/store/ko-KR/service-launch-v2/sources/captures';stamp=str(time.time_ns())
variants=[('android-phone',1068),('ipad-13',850)]
def one(job):
 variant,height,index,mode=job;folder=f'store-final-{stamp}-{variant}-{mode}';account=ROOT/'output/item-series/runtime'/folder/'account';account.mkdir(parents=True)
 r.run(height,{'CS_STORE_CAPTURE_REVIEW':mode,'CS_HIDE_DEBUG':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE store capture',1)
 source=account.parent/'gameplay.png';dest=OUT/variant/f'{index:02d}.png';dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(source,dest)
 return dict(file=dest.relative_to(ROOT).as_posix(),native_size=[640,height],mode=mode,capture_host='Windows Cocos2d-x native game, no OS chrome',fictional_diagnostic_account=True,acquisition_evidence=False,platform_certification=False,executable=r.EXE.relative_to(ROOT).as_posix(),executable_sha256=hashlib.sha256(r.EXE.read_bytes()).hexdigest(),sha256=hashlib.sha256(dest.read_bytes()).hexdigest(),trace=(account.parent/'checks.log').relative_to(ROOT).as_posix())
jobs=[(v,h,i,m) for v,h in variants for i,m in enumerate(('formation','reel','skill','cannon','master-sword','growth','siege','raid','starter','fortress'),1)]
if a.only_mode:jobs=[j for j in jobs if j[3]==a.only_mode]
with concurrent.futures.ThreadPoolExecutor(max_workers=1) as pool:records=list(pool.map(one,jobs))
for row in list(records):
 if '/android-phone/' not in row['file']:continue
 source=ROOT/row['file'];dest=OUT/'iphone-large'/source.name;dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(source,dest)
 records.append(dict(row,file=dest.relative_to(ROOT).as_posix(),same_native_viewport_source=row['file']))
if a.only_mode:
 updated={r['file'] for r in records}
 records=[r for r in json.loads((OUT/'provenance.json').read_text(encoding='utf-8')) if r['file'] not in updated]+records
(OUT/'provenance.json').write_text(json.dumps(records,ensure_ascii=False,indent=2),encoding='utf-8');print('Saved '+str(OUT),flush=True)
