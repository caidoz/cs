"""Isolated native FPS checks on copies of the account, never its live files."""
import argparse
import json
import os
from pathlib import Path
import shutil
import subprocess
import time

ROOT = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--output', type=Path, required=True)
p.add_argument('--height', type=int, default=1408)
p.add_argument('--build-manifest', type=Path)
p.add_argument('--exe',type=Path,help='Explicit diagnostic executable; does not replace the reviewed build')
p.add_argument('--capture', action='store_true')
p.add_argument('--no-art-cache', action='store_true')
p.add_argument('--details', action='store_true',help='Intrusive per-section disk tracing; keep off for achieved-FPS checks')
p.add_argument('--phase', choices=('inspect','merge','loadout','growth'),default='inspect')
p.add_argument('--account-source',type=Path,help='Existing archived account for isolated diagnostic input')
p.add_argument('--stacks',action='store_true',help='Intrusive native main-thread stack sampling')
p.add_argument('--audit-draws',action='store_true',help='Verify opt-in texture audit remains functional')
p.add_argument('--no-vao',action='store_true',help='Compare the engine ordinary VBO upload path')
p.add_argument('--hold',type=int,default=0,help='Native idle frames in each equipment list/detail screen; transitions remain measured separately')
a = p.parse_args()
control = json.loads((ROOT/'output/balance/continuous-f2p-current.json').read_text())
source = Path(control['output'])
state = json.loads((source/'state.json').read_text())
manifest = a.build_manifest or Path(json.loads((source/'supervisor.json').read_text())['build_manifest'])
build = json.loads(manifest.read_text())
dest = a.output.resolve()
assert dest.is_relative_to(ROOT/'output/rail-story') and dest.name.startswith('f2p-native-60fps-inspect-')
assert not dest.exists(), 'Retain existing diagnostic evidence'
dest.mkdir(parents=True)
shutil.copytree(a.account_source or source/'account', dest/'account')
clock = state['base_epoch'] + max(0., time.time()-control['wall_start_unix'])
(dest/'clock.txt').write_text(str(int(clock)))
env = {k:v for k,v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_SOCIAL_REVIEW_URL='',CS_RAIL_STORY_REVIEW='1',
    CS_TUTORIAL_REVIEW='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(a.height),
    CS_QA_ACCOUNT_PATH=(dest/'account').as_posix()+'/',CS_QA_RESUME='1',CS_QA_NET_POINTER_BOOT='1',
    CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_QA_NATIVE_CLOCK=(dest/'clock.txt').as_posix(),
    CS_QA_NATIVE_CLOCK_PROGRESS=(dest/'clock-progress.txt').as_posix(),
    CS_QA_FRAME_PROFILE=(dest/'frame-profile.json').as_posix(),CS_QA_INSPECT='1',CS_QA_NO_CAPTURE='1',
    CS_QA_INSPECT_FRAMES='1800',
    CS_QA_NATIVE_REALTIME_START_UNIX=str(control['wall_start_unix']),
    CS_QA_NATIVE_REALTIME_EPOCH=str(state['base_epoch']),ALSOFT_DRIVERS='null')
if a.capture:
    env.pop('CS_QA_NO_CAPTURE',None)
    env['CS_QA_CAPTURE_MENUS']='1'
env['CS_UI_CACHE_PROFILE']=(dest/'startup-cache.txt').as_posix()
if a.no_art_cache:
    env['CS_UI_NO_ART_CACHE']='1'
if a.no_vao:env['CS_NATIVE_NO_VAO']='1'
if a.hold:env['CS_QA_EQUIPMENT_HOLD_FRAMES']=str(a.hold)
if a.details:
    env['CS_UI_PROFILE_PATH']=(dest/'core-timing.txt').as_posix()
    env['CS_NATIVE_LOOP_PROFILE']=(dest/'loop-timing.txt').as_posix()
if a.audit_draws:
    env['CS_ASSET_DRAW_AUDIT']=(dest/'drawn.tsv').as_posix()
    env['CS_ASSET_AUDIT']=(dest/'loaded.tsv').as_posix()
if a.phase!='inspect':
    env.pop('CS_QA_INSPECT',None)
    if a.phase=='merge':env.update(CS_QA_MENUS='1',CS_QA_EXECUTE_MERGE='1')
    elif a.phase=='loadout':env['CS_QA_EARNED_LOADOUT']='1'
    elif a.phase=='growth':env.update(CS_QA_GROWTH='1',CS_QA_GROWTH_START_ONLY='1',CS_QA_EARNED_EXPANSION='1')
si = subprocess.STARTUPINFO()
si.dwFlags |= subprocess.STARTF_USESHOWWINDOW
si.wShowWindow = 5
with (dest/'stdout.log').open('w',encoding='utf-8') as log:
    proc = subprocess.Popen([str(a.exe.resolve() if a.exe else ROOT/build['exe'])],cwd=ROOT/'Resources',env=env,
        startupinfo=si,stdout=log,stderr=subprocess.STDOUT)
    sampler=None
    if a.stacks:
        time.sleep(12) # Separate first-use image decoding from the actual menu tour.
        sampler=subprocess.Popen([str(ROOT/'output/profile_native_stacks.exe'),str(proc.pid),'8',str(dest/'stacks.txt')],cwd=ROOT,stdout=log,stderr=subprocess.STDOUT)
    try:
        deadline = time.monotonic()+120
        windows=[];profile_stamp=None
        while time.monotonic()<deadline:
            trace = (dest/'phases.log').read_text(encoding='utf-8') if (dest/'phases.log').exists() else ''
            profile_path=dest/'frame-profile.json'
            if profile_path.exists() and profile_path.stat().st_mtime_ns!=profile_stamp:
                profile_stamp=profile_path.stat().st_mtime_ns
                try:windows.append(dict(json.loads(profile_path.read_text()),last_native_trace=trace.splitlines()[-1] if trace else ''))
                except (OSError,ValueError):pass
            assert 'FAIL' not in trace, trace
            if 'DONE rail story review' in trace:
                break
            if proc.poll() is not None:
                raise RuntimeError(f'Native inspection exited {proc.returncode}')
            time.sleep(.2)
        else:
            raise RuntimeError('Read-only inspection timed out')
        result = json.loads((dest/'frame-profile.json').read_text())
        (dest/'frame-windows.json').write_text(json.dumps(windows,indent=2)+'\n')
        if not a.no_art_cache:
            assert 'equipment startup_entries=36 ' in (dest/'startup-cache.txt').read_text(), 'Fixed equipment buffers were not prepared during startup'
        assert result['render_frames']==result['clock_updates']==300, result
        intrusive=a.details or a.stacks or a.capture or a.audit_draws
        if not intrusive:assert result['fps']>=58, result
        assert result['target_fps']==60 and abs(result['fixed_delta']-1/60)<1e-8, result
        print(('DIAGNOSTIC (intrusive; not an achieved-FPS check)' if intrusive else 'PASS isolated native '+a.phase+' render/update 60Hz')+': '+json.dumps(result),flush=True)
    finally:
        if proc.poll() is None:
            proc.terminate()
        proc.wait(timeout=10)
        if sampler:sampler.wait(timeout=20)
