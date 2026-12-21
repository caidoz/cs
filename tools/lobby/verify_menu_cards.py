"""Focused isolated menu presentation, navigation and attendance grant checks."""
from pathlib import Path
import argparse
import json
import os
import subprocess
import time

ROOT = Path(__file__).resolve().parents[2]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe', default='cs-menu-cards-final-20261221.exe')
    parser.add_argument('--height', type=int, action='append')
    parser.add_argument('--before', action='store_true')
    args = parser.parse_args()
    base = ROOT / 'output/menu-cards-final-20261221' / ('before' if args.before else 'qa')
    base = base / str(time.time_ns())
    results = []
    for height in args.height or (850, 1408):
        out = base / str(height)
        account = out / 'account'
        account.mkdir(parents=True)
        env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
        env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_DEBUG_LOCAL_SAVE='1',
                   CS_SOCIAL_REVIEW_URL='', CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
                   CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(height),
                   CS_HIDE_DEBUG='1')
        env['CS_SHOP_TAB_REVIEW' if args.before else 'CS_MENU_CARDS_REVIEW'] = '1'
        startup = subprocess.STARTUPINFO()
        startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
        startup.wShowWindow = 0
        with (out/'native.log').open('w') as log:
            proc = subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/args.exe)],
                                    cwd=ROOT/'Resources', env=env, startupinfo=startup,
                                    stdout=log, stderr=log)
            try:
                deadline = time.monotonic()+100
                while time.monotonic() < deadline:
                    trace = out / ('phases.log' if args.before else 'checks.log')
                    text = trace.read_text(encoding='utf-8') if trace.exists() else ''
                    assert 'FAIL' not in text, (out, text)
                    if ('DONE shop tab review' if args.before else 'DONE menu cards review') in text:
                        if not args.before:
                            assert text.count('PASS capture') == 8, text
                        results.append(dict(height=height, path=out.relative_to(ROOT).as_posix()))
                        print('PASS isolated menu cards', height, out, flush=True)
                        break
                    assert proc.poll() is None, (out, proc.returncode)
                    time.sleep(.1)
                else:
                    raise TimeoutError((out, text))
            finally:
                if proc.poll() is None:
                    proc.terminate()
                proc.wait(timeout=10)
    (base/'summary.json').write_text(json.dumps(results, indent=2), encoding='utf-8')
    print(base, flush=True)


if __name__ == '__main__':
    main()
