"""Actual open-boomerang hand/flight/rotation/icon review on isolated accounts."""
import json,time
from build_boomerang_volume import ROOT,OUT,sha
from verify_boomerang_volume import verify
import verify_runtime as runtime
def main():
    report=verify();runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe';reviews=[]
    cases=[('CS_RANGED_ROTATION_REVIEW','DONE ranged rotation native review',70),('CS_BOOMERANG_HAND_REVIEW','DONE boomerang hand review',70),('CS_BOOMERANG_FLIGHT_REVIEW','DONE ranged flight native review',35),('CS_ITEM_SERIES_REVIEW','DONE item series review',10)]
    for flag,done,count in cases:
        folder='boomerang-volume-'+flag.lower()+'-'+str(time.time_ns());account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
        runtime.run(850,{flag:'1','CS_RANGED_AXIS_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,done,count)
        review=dict(flag=flag,folder=folder,captures=count);log=account.parent/'ranged-axes.log'
        if log.exists():
            passed=failed=0
            with log.open() as f:
                for line in f:passed+=line.startswith('PASS ');failed+=line.startswith('FAIL ')
            assert passed>0 and failed==0;review.update(axis_passes=passed,axis_failures=failed)
        reviews.append(review)
    report.update(native_reviews=reviews,exe=str(runtime.EXE.relative_to(ROOT)),exe_sha256=sha(runtime.EXE));(OUT/'native.json').write_text(json.dumps(report,indent=2))
if __name__=='__main__':main()
