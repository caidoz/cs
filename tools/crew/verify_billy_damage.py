"""Native Billy damage/growth and cumulative-number checks; isolated saves only."""
from pathlib import Path
import argparse, importlib.util, time, re, json
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('review',ROOT/'tools/items/verify_runtime.py')
review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
parser=argparse.ArgumentParser();parser.add_argument('--exe',default=str(ROOT/'proj.win32/Debug.win32/cs.damage-accumulate.exe'));args=parser.parse_args()
review.EXE=Path(args.exe).resolve()
results=[]
for height in (850,1408):
 folder=f'billy-damage-{height}-{time.time_ns()}'
 account=ROOT/'output/item-series/runtime'/folder/'account';account.mkdir(parents=True)
 review.run(height,{'CS_CREW_SKILL_SAMPLE':'hero','CS_BILLY_REVIEW':'1','CS_CONTACT_SHARE_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE Billy skill review',3)
 text=(account.parent/'checks.log').read_text(encoding='utf-8')
 assert 'PASS landed captain weapon refreshes Billy skill power' in text,text
 assert 'PASS Billy skill delivers full queued damage exactly once' in text,text
 assert 'PASS ten physical damage shares keep one cumulative number 10 through 100' in text,text
 ms=float(re.search(r'NATIVE_PLAN .*?ms=([0-9.]+)',text)[1])
 results.append({'height':height,'planning_ms':ms,'evidence':str(account.parent)})
 print(text,flush=True)
print(json.dumps(results,indent=2))
