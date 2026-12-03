"""Native chest layout, free-claim idempotency and gem-charge regression."""
import argparse
import os
from pathlib import Path
import subprocess
import time

ROOT=Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='cs.shop-clean.exe')
args=parser.parse_args()
for height in (850,1408):
    dest=ROOT/'output/shop-treasure-review'/str(height)
    dest.mkdir(parents=True,exist_ok=True)
    trace=dest/'phases.log'
    trace.unlink(missing_ok=True)
    env=os.environ.copy()
    env.update(CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_SHOP_TREASURE_REVIEW='1',
               CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
    startup=subprocess.STARTUPINFO()
    startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow=0
    with (dest/'stdout.log').open('w') as log:
        process=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],
                                 cwd=ROOT/'Resources',env=env,stdout=log,stderr=log,startupinfo=startup)
        try:
            deadline=time.monotonic()+45
            while time.monotonic()<deadline:
                text=trace.read_text(encoding='utf-8') if trace.exists() else ''
                if 'FAIL' in text:
                    raise RuntimeError(text)
                if 'DONE treasure shop review' in text:
                    assert text.count('PASS treasure shop capture')==2,text
                    assert 'PASS daily free grants exactly once' in text,text
                    assert 'PASS second chest spends exact gem price' in text,text
                    assert text.count('PASS unsupported ads have no controls')==2,text
                    print(f'PASS {height}: free/gold chest state, three columns and exact gem charge',flush=True)
                    break
                if process.poll() is not None:
                    raise RuntimeError('Review exited')
                time.sleep(.2)
            else:
                raise RuntimeError('Review timeout')
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=15)
