"""Core locked guide -> actual free chest unlock -> fireworks -> hero menu -> cold boot."""
import argparse
import hashlib
import json
import os
import re
from pathlib import Path
import subprocess
import time
from PIL import Image

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.exe')
p.add_argument('--hero',type=int,choices=(1,2),required=True)
p.add_argument('--height',type=int,choices=(850,1408),required=True)
a=p.parse_args()
root=Path(__file__).resolve().parents[2]
out=root/'output/rail-story'/f'hero-acquisition-{a.hero}-{a.height}'/('run-'+str(time.time_ns()))
out.mkdir(parents=True)
account=out/('debug-hero-'+str(a.hero));account.mkdir()
# This is a threshold/celebration fixture, not a consent test. Consent itself
# is exercised through real Android UI separately. Drive the current title
# guest button through Core, and keep every synthetic account offline.
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf8',newline='\n')
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_QA_HERO_ACQUISITION=str(a.hero),CS_RAIL_STORY_REVIEW='1',CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),CS_CASTLE_REVIEW_PATH=out.as_posix()+'/')
env.update(CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL='')
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
exe_path=root/'proj.win32/Debug.win32'/a.exe
exe_sha256=hashlib.sha256(exe_path.read_bytes()).hexdigest()
observed=None
for reload in (False,True):
    if reload:env['CS_QA_HERO_FLOW_RELOAD']='1'
    trace=out/'phases.log';trace.write_text('')
    with (out/('cold.log' if reload else 'native.log')).open('w',encoding='utf-8') as log:
        proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            end=time.monotonic()+150
            while time.monotonic()<end:
                checks=trace.read_text()
                if 'FAIL' in checks:raise RuntimeError(checks)
                if 'DONE rail story review' in checks:
                    expected='PASS cold hero acquisition flow' if reload else 'PASS complete hero acquisition flow'
                    assert expected in checks,checks
                    if not reload:
                        match=re.search(r'OBS hero acquisition hero=(\d+) before=(\d+) grant=(\d+) after=(\d+)',checks)
                        assert match,'No actual configured fragment grant observation'
                        hero,before,grant,after=map(int,match.groups())
                        assert hero==a.hero and before==99 and grant>0 and after==before+grant
                        observed=dict(threshold_fixture=before,actual_core_chest_fragments=grant,final_fragments=after)
                        for name in ('hero-fragment-routes','new-hero-fireworks','acquired-hero-menu'):
                            with Image.open(out/(name+'.png')) as picture:assert picture.size==(640,a.height);picture.verify()
                    (out/('cold-checks.log' if reload else 'checks.log')).write_text(checks,encoding='utf-8')
                    print(checks,flush=True)
                    break
                if proc.poll() is not None:raise RuntimeError(f'Native exit {proc.returncode}')
                time.sleep(.1)
            else:raise TimeoutError(checks)
        finally:
            if proc.poll() is None:proc.terminate()
            proc.wait(timeout=5)
assert observed is not None
assert hashlib.sha256(exe_path.read_bytes()).hexdigest()==exe_sha256,'Native binary changed during the acquisition flow'
(out/'summary.json').write_text(json.dumps(dict(hero=a.hero,height=a.height,exe=a.exe,exe_sha256=exe_sha256,**observed,hero_menu_opens=True,cold_acknowledgement_preserved=True),indent=2))
print('PASS full hero acquisition and cold restart',out,flush=True)
