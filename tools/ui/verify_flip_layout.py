"""Native Flip posture fixture. Injected desktop posture, not device certification."""
from pathlib import Path
import argparse, json, os, subprocess, time

ROOT = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs.flip-final-qa.exe')
a = p.parse_args()
out = ROOT / 'output' / ('flip-layout-' + str(time.time_ns()))
out.mkdir()
for name, width, height, fold in [('flip-half', 384, 832, '.5'), ('flip-flat', 384, 832, ''), ('flip-offset', 412, 915, '.46')]:
    dest = out / name
    (dest / 'account').mkdir(parents=True)
    env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_DEBUG_LOCAL_SAVE='1', CS_QA_ACCOUNT_PATH=(dest / 'account').as_posix()+'/',
               CS_PHONE_CAPTURE_PATH=dest.as_posix()+'/', CS_MERGE_REVIEW='1',
               CS_PREVIEW_ADAPTIVE='1',CS_ADAPTIVE_WIDTH=str(width), CS_ADAPTIVE_HEIGHT=str(height),
               CS_MERGE_REVIEW_HEIGHT=str(round(640*height/width)), CS_HIDE_DEBUG='1',
               CS_PHONE_MAX_CASTLE='1', CS_GRID_PROJECTION_REVIEW='1', CS_SOCIAL_REVIEW_URL='')
    if fold:
        env['CS_ADAPTIVE_HORIZONTAL_FOLD'] = fold
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest / 'native.log').open('w', encoding='utf-8') as log:
        proc = subprocess.Popen([str(ROOT / 'proj.win32/Debug.win32' / a.exe)], cwd=ROOT / 'Resources',
                                env=env, startupinfo=startup, stdout=log, stderr=log,
                                creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
        try:
            deadline = time.monotonic()+120
            while time.monotonic() < deadline:
                trace = dest / 'capture.log'
                text = trace.read_text(encoding='utf-8') if trace.exists() else ''
                if 'DONE phone viewport captures' in text:
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'{name}: native exit {proc.returncode}')
                time.sleep(.2)
            else:
                raise TimeoutError(name)
            for filename in ['capture.log', 'grid-input.log', 'tabletop-checks.log']:
                f = dest / filename
                if f.exists() and 'FAIL' in f.read_text(encoding='utf-8'):
                    raise AssertionError(f.read_text(encoding='utf-8'))
            if fold:
                assert (dest / 'tabletop-checks.log').exists()
            print(name+' PASS '+str(dest), flush=True)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=10)
(out/'index.html').write_text('<!doctype html><meta charset="utf-8"><title>Flip layout</title>'
    '<style>body{background:#101925;color:white;font-family:system-ui}main{display:flex;gap:20px}img{width:340px}</style>'
    '<h1>Flip: half / flat / offset hinge</h1><p>Actual Windows renderer, injected posture. Not Android device certification.</p><main>'+
    ''.join(f'<article><h2>{name}</h2><a href="{name}/battle.png"><img src="{name}/battle.png"></a></article>'
            for name in ['flip-half','flip-flat','flip-offset'])+'</main>', encoding='utf-8')
print(out, flush=True)
