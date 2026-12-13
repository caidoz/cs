"""Check authored Bahamut part counts through the native multipart audit."""
from pathlib import Path
import csv,importlib.util,json,time
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('native_review',ROOT/'tools/items/verify_runtime.py')
review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
review.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
folder='bahamut-rig-'+str(time.time_ns());out=ROOT/'output/item-series/runtime'/folder
account=out/'account';account.mkdir(parents=True)
review.run(850,dict(CS_COMPLEX_MONSTER_REVIEW='1',CS_HIDE_DEBUG='1',CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/'),folder,'DONE complex monster audit',85)
rows=list(csv.DictReader((out/'motion-checks.csv').open(encoding='utf-8')))
assert len(rows)==714 and all(r['result']=='PASS' for r in rows)
bahamut=[r for r in rows if int(r['npc']) in [46+51*p for p in range(7)]]
assert len(bahamut)==14 and all(int(r['parts'])==5 for r in bahamut),bahamut
assert [r for r in bahamut if r['npc']=='46' and r['mode']=='turn'][0]['cmf']=='43'
report=dict(source='BahamutReady: body + three neck objects + head; BahamutNeckMove head attachment uses -10 X offset',native_monster_checks=714,bahamut_checks=bahamut,base_cmf=43,generated_neck_fillers=0,native_captures=85,pass_all=True,output=out.relative_to(ROOT).as_posix(),fixture=True,device_certification=False)
(ROOT/'reports/bahamut-rig-20261213.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
print('PASS native audit: 7 Bahamut palettes, 3 necks + 1 head + body, 714 motion checks')
