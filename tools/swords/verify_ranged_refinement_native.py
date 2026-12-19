"""Serial real Debug renderer verification, always on isolated accounts."""
from pathlib import Path
import argparse,hashlib,json,sys,time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
def main(flight_only=False):
    reviews=[];out=ROOT/'output/ranged-refine-v2-20261219'
    jobs=[('CS_RANGED_GROWTH_REVIEW','DONE ranged growth native review',36),('CS_RANGED_ROTATION_REVIEW','DONE ranged rotation native review',70),('CS_GUN_HAND_ALL_REVIEW','DONE all gun hand review',70),('CS_BOOMERANG_HAND_REVIEW','DONE boomerang hand review',70),('CS_BOOMERANG_FLIGHT_REVIEW','DONE ranged flight native review',35)]
    if flight_only:
        prior=json.loads((out/'native-review.json').read_text());reviews=prior['reviews']
        for review in reviews:review.setdefault('exe_sha256',prior['exe_sha256'])
        if len(reviews)==3:
            # The earlier hand fixture completed; its final assertion correctly
            # exposed missing flight coverage. Retain that valid held/throw proof
            # and add an explicit airborne replay, rather than relabel it flight.
            dest=max((ROOT/'output/item-series/runtime').glob('ranged-v2-cs_boomerang_hand_review-*'),key=lambda p:p.stat().st_mtime)
            checks=(dest/'checks.log').read_text();lines=(dest/'ranged-axes.log').read_text().splitlines()
            assert 'DONE boomerang hand review' in checks and checks.count('PASS capture ')==70 and 'FAIL' not in checks
            assert lines and all(l.startswith('PASS ') for l in lines)
            reviews.append(dict(flag='CS_BOOMERANG_HAND_REVIEW',folder=dest.name,captures=70,axis_checks=len(lines),exe_sha256=prior['exe_sha256'],scope='held/movement/throw poses; airborne covered separately'))
        assert len(reviews)==4
        jobs=jobs[-1:]
    for flag,done,count in jobs:
        folder='ranged-v2-'+flag.lower()+'-'+str(time.time_ns());dest=ROOT/'output/item-series/runtime'/folder;account=dest/'isolated-account';account.mkdir(parents=True)
        runtime.run(850,{flag:'1','CS_RANGED_AXIS_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,done,count)
        axis=dest/'ranged-axes.log';lines=axis.read_text().splitlines() if axis.exists() else []
        if flag!='CS_RANGED_ROTATION_REVIEW':assert lines and all(l.startswith('PASS ') for l in lines)
        if flag=='CS_BOOMERANG_FLIGHT_REVIEW':assert any('route=axis-draw' in l for l in lines),'No actual airborne artwork path sampled'
        gun=dest/'gun-render.log'
        if gun.exists():assert all(l.startswith('PASS ') for l in gun.read_text().splitlines())
        exe_hash=hashlib.sha256(runtime.EXE.read_bytes()).hexdigest()
        reviews.append(dict(flag=flag,folder=folder,captures=count,axis_checks=len(lines),exe_sha256=exe_hash))
        (out/'native-review.json').write_text(json.dumps(dict(complete=len(reviews)==5,reviews=reviews,exe_sha256=exe_hash,scope='isolated real renderer; no natural campaign changes; final build adds QA-only airborne replay'),indent=2))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--flight-only',action='store_true');main(p.parse_args().flight_only)
