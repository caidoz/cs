"""Launch the packaged EXE from an unrelated CWD with isolated saves and real menu input."""
from pathlib import Path
import argparse
import os
import subprocess
import time
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent))
from package import ROOT,verify

def main():
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('package',type=Path);a=p.parse_args()
    package=a.package.resolve();verify(package)
    dest=ROOT/'output/steam/native-smoke';dest.mkdir(parents=True,exist_ok=True)
    trace=dest/'phases.log';trace.write_text('')
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_ENTRY_CHOICE_REVIEW='1',
               CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='850')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (dest/'run.log').open('w') as log:
        process=subprocess.Popen([str(package/'CastleSurvivor.exe')],cwd=dest,env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+75
            while time.monotonic()<deadline:
                checks=trace.read_text()
                if 'FAIL' in checks:raise AssertionError(checks)
                if 'DONE entry choice review' in checks:
                    assert checks.count('PASS entry choice input and accounting')>=7,checks
                    print('PASS packaged Release boots from unrelated CWD, loads approved assets, handles battle/expedition input and preserves isolated saves')
                    return
                if process.poll() is not None:raise RuntimeError(f'Packaged game exited early: {process.returncode}')
                time.sleep(.2)
            raise TimeoutError(checks)
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=10)

if __name__=='__main__':main()
