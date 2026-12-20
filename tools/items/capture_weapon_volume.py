"""Review actual material colors on standard-build gear, actors and icon atlases."""
import json,time
from build_weapon_volume import ROOT,OUT,sha
from verify_weapon_volume import verify
import verify_runtime as runtime
def main():
    report=verify();runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe';reviews=[]
    for flag,done,count in [('CS_SHARED_SWORD_REVIEW','DONE shared sword review',7),('CS_GUN_HAND_REVIEW','DONE gun hand review',6),('CS_ITEM_SERIES_REVIEW','DONE item series review',10)]:
        folder='weapon-volume-'+flag.lower()+'-'+str(time.time_ns());account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
        runtime.run(850,{flag:'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,done,count)
        reviews.append(dict(flag=flag,folder=folder,captures=count))
    report.update(native_reviews=reviews,exe=str(runtime.EXE.relative_to(ROOT)),exe_sha256=sha(runtime.EXE));(OUT/'native.json').write_text(json.dumps(report,indent=2))
if __name__=='__main__':main()
