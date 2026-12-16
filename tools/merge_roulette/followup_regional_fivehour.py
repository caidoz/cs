"""Run repaired UI drivers serially after the long native runner releases its game."""
from pathlib import Path
import hashlib,json,shutil,subprocess,sys,time
ROOT=Path(__file__).resolve().parents[2];OUT=ROOT/'output/regional-fivehour-20261215';state=OUT/'state.json'
while True:
 s=json.loads(state.read_text(encoding='utf-8'))
 if s['status']=='window_finished':break
 time.sleep(15)
source=Path(s['natural_account']);account=OUT/'followup-settings-account';shutil.copytree(source,account)
exe='cs.regional-final-cadence.exe';summary=[]
commands=[('settings',['tools/lobby/verify_rail_story.py','--exe',exe,'--height','1408','--label','regionalfivehourfollowup','--resume-account',str(account),'--settings','--timeout','1200']),('practice',['tools/lobby/verify_pvp_play.py','--exe',exe,'--source',str(source),'--height','850','--matches','2','--policy','tactical','--forecast-audit','--timeout','1800','--label','regionalfivehourfollowup'])]
commands.append(('deliberate-supply-loss',['tools/lobby/verify_rail_story.py','--exe',exe,'--height','850','--label','regionalfivehourloss','--resume-account',str(source),'--fork-account','--normal','--lose','--timeout','600']))
commands.append(('raid-auto',['tools/lobby/verify_rail_story.py','--exe',exe,'--height','1408','--label','regionalfivehourraid','--resume-account',str(account),'--raid-party','--raid-auto','--timeout','900']))
for name,args in commands:
 with (OUT/('followup-'+name+'.log')).open('w',encoding='utf-8') as f:r=subprocess.run([sys.executable,*args],cwd=ROOT,stdout=f,stderr=subprocess.STDOUT)
 summary.append(dict(name=name,exit_code=r.returncode,exe=exe,exe_sha256=hashlib.sha256((ROOT/'proj.win32/Debug.win32'/exe).read_bytes()).hexdigest()))
 (OUT/'followup.json').write_text(json.dumps(summary,indent=2),encoding='utf-8')
subprocess.run([sys.executable,'tools/merge_roulette/summarize_regional_fivehour.py'],cwd=ROOT)
print('Follow-up native tests finished',flush=True)
