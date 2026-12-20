"""Review installed body textures and icons using isolated native accounts."""
import json,time
from verify_body_volume import verify,ROOT,OUT,sha
import verify_runtime as runtime
def main():
    report=verify();runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe';reviews=[]
    for flag,done,count in [('CS_GRID_ITEM_REVIEW','DONE grid item review',8),('CS_ITEM_SERIES_REVIEW','DONE item series review',10)]:
        folder='body-volume-'+flag.lower()+'-'+str(time.time_ns());account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
        runtime.run(850,{flag:'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,done,count)
        reviews.append(dict(flag=flag,folder=folder,captures=count))
    report.update(native_reviews=reviews,exe=str(runtime.EXE.relative_to(ROOT)),exe_sha256=sha(runtime.EXE));(OUT/'native.json').write_text(json.dumps(report,indent=2))
if __name__=='__main__':main()
