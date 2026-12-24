"""Run isolated native menu fixtures; never touch the continuous QA account."""
from pathlib import Path
import argparse, hashlib, json, os, subprocess, time
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'output/menu-redesign-20261224'
p = argparse.ArgumentParser()
p.add_argument('--exe', required=True)
p.add_argument('--tag', required=True)
p.add_argument('--height', type=int, default=1408)
p.add_argument('--cases', nargs='+', default=['shop', 'details', 'crew'])
a = p.parse_args()
fixtures = {
    'shop': ({'CS_SHOP_STOREFRONT_REVIEW': '1'}, 'DONE unified shop storefront review'),
    'details': ({'CS_MERGE_REVIEW': '1', 'CS_CASTLE_INTERIOR_PARTS_REVIEW': '1',
                 'CS_RETRO_UI_REVIEW': '1', 'CS_DETAIL_SHEET_REVIEW': '1'}, 'DONE retro UI review'),
    'crew': ({'CS_CREW_DETAIL_REVIEW': '1', 'CS_CREW_ROOM_REVIEW': '1',
              'CS_CREW_CARD_REDESIGN_REVIEW': '1'}, 'DONE crew card redesign review'),
}
exe = ROOT / 'proj.win32/Debug.win32' / a.exe
results = []
for case in a.cases:
    flags, done = fixtures[case]
    dest = OUT / a.tag / f'{case}-{a.height}'
    account = dest / 'account'
    account.mkdir(parents=True, exist_ok=True)
    trace = dest / 'phases.log'
    trace.write_text('', encoding='utf-8')
    env = {k: v for k, v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_DEBUG_LOCAL_SAVE='1',
               CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/', CS_QA_NET_POINTER_BOOT='1',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(a.height),
               CS_MERGE_REVIEW_HEIGHT=str(a.height), CS_SOCIAL_REVIEW_URL='',
               CS_HIDE_DEBUG='1', ALSOFT_DRIVERS='null', **flags)
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest/'native.log').open('w', encoding='utf-8') as log:
        proc = subprocess.Popen([str(exe)], cwd=ROOT/'Resources', env=env,
                                startupinfo=startup, stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+240
            while time.monotonic() < deadline:
                text = trace.read_text(encoding='utf-8')
                if 'FAIL' in text:
                    raise RuntimeError(text)
                if done in text:
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'Native exit {proc.returncode}: {dest}')
                time.sleep(.2)
            else:
                raise TimeoutError(f'{dest}\n{text}')
            shots = sorted(dest.glob('*.png'))
            assert len(shots) >= {'shop':9, 'details':24, 'crew':4}[case], shots
            for shot in shots:
                with Image.open(shot) as im:
                    assert im.size == (640, a.height), (shot, im.size)
            result = dict(case=case, height=a.height, passed=True,
                          captures=len(shots), checks=text.splitlines())
            (dest/'results.json').write_text(json.dumps(result, indent=2), encoding='utf-8')
            results.append(result)
            print(f'PASS {a.tag} {case} {a.height}: {len(shots)} native captures', flush=True)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=20)
(OUT/a.tag/f'results-{a.height}.json').write_text(json.dumps(dict(
    executable=str(exe), sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),
    results=results), indent=2), encoding='utf-8')
