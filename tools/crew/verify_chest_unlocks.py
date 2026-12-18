"""Native desktop chest gating and expansion reveal; isolated funded fixture."""
import argparse
import json
import os
from pathlib import Path
import subprocess
import time

root = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', default='proj.win32/Debug.win32/cs.exe')
p.add_argument('--height', type=int, default=850)
a = p.parse_args()
dest = root / 'output' / ('crew-chest-unlocks-native-' + str(time.time_ns()))
(dest / 'account').mkdir(parents=True)
env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1', CS_QA_ACCOUNT_PATH=(dest / 'account').as_posix()+'/',
           CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/', CS_BATTLE_MENU_REVIEW='1',
           CS_BATTLE_MENU_HEIGHT=str(a.height), CS_CREW_CHEST_UNLOCK_REVIEW='1', CS_SOCIAL_REVIEW_URL='')
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
with (dest / 'stdout.log').open('w', encoding='utf-8') as log:
    proc = subprocess.Popen([str(root / a.exe)], cwd=root / 'Resources', env=env,
                            startupinfo=startup, stdout=log, stderr=log)
    try:
        deadline = time.monotonic()+180
        while True:
            trace_path = dest / 'phases.log'
            trace = trace_path.read_text(encoding='utf-8') if trace_path.exists() else ''
            if 'FAIL' in trace:
                raise RuntimeError(trace)
            if 'DONE crew chest unlock native review' in trace:
                break
            if proc.poll() is not None:
                raise RuntimeError(f'Unexpected exit {proc.returncode}: {dest}')
            if time.monotonic() > deadline:
                raise TimeoutError(str(dest))
            time.sleep(.25)
    finally:
        if proc.poll() is None:
            proc.terminate()
        proc.wait(timeout=20)
result = dict(status='passed', evidence=str(dest), height=a.height,
              scope='Native Windows desktop; actual chest rolls and Core confirmation. Funded expansion fixture; not natural acquisition or device certification.')
(dest / 'summary.json').write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding='utf-8')
print(json.dumps(result, ensure_ascii=False))
