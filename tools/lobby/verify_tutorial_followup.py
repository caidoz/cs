"""Run isolated native onboarding follow-ups at the canonical phone aspect."""
from pathlib import Path
import argparse, hashlib, json, os, subprocess, time
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', required=True)
p.add_argument('--scenario', choices=('staged', 'room'), required=True)
p.add_argument('--height', type=int, default=1408)
a = p.parse_args()
out = ROOT/'output/tutorial-tabs-flow-20261225'/f'{a.scenario}-{a.height}-{time.time_ns()}'
account = out/'account'
account.mkdir(parents=True)
(account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n', encoding='utf-8')
flag, marker, minimum = (
    ('CS_QA_STAGED_FEATURES', 'DONE staged feature review', 5)
    if a.scenario == 'staged' else
    ('CS_QA_NAMED_ROOM_GUIDE', 'DONE named room guide review', 3))
env = {k:v for k,v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
env.update(CS_RAIL_STORY_REVIEW='1', CS_TUTORIAL_REVIEW='1',
           CS_DEBUG_LOCAL_SAVE='1', CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
           CS_CASTLE_REVIEW_PATH=out.as_posix()+'/', CS_BATTLE_MENU_REVIEW='1',
           CS_BATTLE_MENU_HEIGHT=str(a.height), CS_SOCIAL_REVIEW_URL='',
           CS_QA_NET_POINTER_BOOT='1', CS_HIDE_DEBUG='1', ALSOFT_DRIVERS='null')
env[flag] = '1'
si = subprocess.STARTUPINFO()
si.dwFlags |= subprocess.STARTF_USESHOWWINDOW
si.wShowWindow = 0
exe = ROOT/'proj.win32/Debug.win32'/a.exe
with (out/'stdout.log').open('w', encoding='utf-8') as log:
    proc = subprocess.Popen([str(exe)], cwd=ROOT/'Resources', env=env,
                            startupinfo=si, stdout=log, stderr=log)
    try:
        deadline = time.monotonic()+240
        while time.monotonic() < deadline:
            trace = out/'phases.log'
            text = trace.read_text(encoding='utf-8') if trace.exists() else ''
            assert 'FAIL' not in text, text
            if marker in text:
                shots = list(out.glob('*.png'))
                assert len(shots) >= minimum, shots
                for shot in shots:
                    with Image.open(shot) as im:
                        assert im.size == (640, a.height), shot
                        im.verify()
                if a.scenario == 'staged':
                    for check in ('first fourteen native encounter receipts keep features locked',
                                  'fifteenth native boss receipt unlocks both features',
                                  'recruitment receipt is granted once',
                                  'acquired companion is registered through Core slot and card input',
                                  'delayed crew guide returns to lobby without repeating equipment tutorial',
                                  'staged hints and companion preset survive table serialization'):
                        assert 'PASS '+check in text, check
                result = dict(passed=True, scenario=a.scenario, height=a.height,
                              captures=len(shots), checks=text.splitlines(),
                              exe_sha256=hashlib.sha256(exe.read_bytes()).hexdigest())
                (out/'results.json').write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding='utf-8')
                print('PASS', a.scenario, a.height, out, flush=True)
                break
            assert proc.poll() is None, f'Native exit {proc.returncode}: {out}'
            time.sleep(.2)
        else:
            raise TimeoutError(f'{out}\n{text}')
    finally:
        if proc.poll() is None:
            proc.terminate()
        proc.wait(timeout=20)
