"""Record genuine native game frames and source-cue audio in disposable accounts."""
from pathlib import Path
import argparse
import csv
import ctypes
import hashlib
import json
import os
import shutil
import subprocess
import time
import wave
import numpy as np

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'content/store/ko-KR/service-launch-v2/videos'
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='proj.win32/Debug.win32/cs.exe')
parser.add_argument('--profile', choices=('phone', 'tablet', 'all'), default='all')
parser.add_argument('--resume-work', type=Path)
parser.add_argument('--start-frame', type=int, choices=(0,240,840,1740,2040,2460), default=0)
parser.add_argument('--end-frame',type=int,choices=(1740,2040,2700),default=2700)
parser.add_argument('--output-root',type=Path,help='Separate versioned export root; preserves previously reviewed masters')
parser.add_argument('--raid-overview',action='store_true',help='Isolated full-castle raid and complete shell-impact tail')
args = parser.parse_args()
if args.output_root:OUT=args.output_root.resolve()
FFMPEG = shutil.which('ffmpeg')
assert FFMPEG, 'Install ffmpeg first'
for folder in ('sources', 'review', 'google', 'apple'):
    (OUT / folder).mkdir(parents=True, exist_ok=True)

def command(cmd, **kwargs):
    subprocess.run(cmd, check=True, creationflags=subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0, **kwargs)

def decode(path):
    data = subprocess.check_output([FFMPEG, '-v', 'error', '-i', str(path), '-f', 'f32le', '-ac', '2', '-ar', '48000', '-'], creationflags=subprocess.CREATE_NO_WINDOW if os.name == 'nt' else 0)
    return np.frombuffer(data, dtype='<f4').reshape(-1, 2)

for profile in (('phone', 'tablet') if args.profile == 'all' else (args.profile,)):
    height = 1068 if profile == 'phone' else 854
    work = ROOT / 'output/store-video' / f'{profile}-{time.time_ns()}'
    work.mkdir(parents=True)
    account = work / 'account'
    account.mkdir()
    (work / 'audio.tsv').write_text('frame\tgain\tpath\n', encoding='utf-8')
    if args.start_frame:
        assert args.resume_work and args.profile!='all'
        prior=args.resume_work.resolve()
        for index in range(args.start_frame):
            shutil.copy2(prior/f'frame-{index:06d}.png',work/f'frame-{index:06d}.png')
        old_events=list(csv.DictReader((prior/'audio.tsv').open(),delimiter='\t'))
        with (work/'audio.tsv').open('w',newline='') as f:
            writer=csv.DictWriter(f,fieldnames=['frame','gain','path'],delimiter='\t');writer.writeheader()
            writer.writerows(e for e in old_events if int(e['frame'])<args.start_frame)
        prefix=[]
        for line in (prior/'checks.log').read_text().splitlines():
            if line.startswith(f'VIDEO_SCENE frame={args.start_frame} '):break
            prefix.append(line.replace(prior.as_posix(),work.as_posix()))
        (work/'checks.log').write_text('\n'.join(prefix)+'\n')
    env = {key: value for key, value in os.environ.items() if not key.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1', CS_MERGE_REVIEW_HEIGHT=str(height), CS_MERGE_REVIEW_PATH=work.as_posix()+'/', CS_STORE_VIDEO_REVIEW='1', CS_HIDE_DEBUG='1', CS_DEBUG_LOCAL_SAVE='1', CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_SOCIAL_REVIEW_URL='')
    env['CS_STORE_VIDEO_START']=str(args.start_frame)
    env['CS_STORE_VIDEO_END']=str(args.end_frame)
    if args.raid_overview:env['CS_STORE_RAID_OVERVIEW']='1'
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    with (work / 'game.log').open('w') as log:
        game = subprocess.Popen([str((ROOT / args.exe).resolve())], cwd=ROOT / 'Resources', env=env, startupinfo=startup, stdout=log, stderr=log, creationflags=subprocess.IDLE_PRIORITY_CLASS)
        ctypes.windll.kernel32.SetProcessAffinityMask(int(game._handle), 3)
        try:
            deadline = time.monotonic() + 1500
            last_print = 0
            while time.monotonic() < deadline:
                trace = (work / 'checks.log').read_text(encoding='utf-8') if (work / 'checks.log').exists() else ''
                if 'FAIL' in trace:
                    raise RuntimeError(trace[-3000:])
                frames = trace.count('PASS capture ')
                if time.monotonic() - last_print > 15:
                    print(f'{profile}: {frames}/2700 actual game frames', flush=True)
                    last_print = time.monotonic()
                if 'DONE store gameplay video' in trace and frames == args.end_frame:
                    break
                if game.poll() is not None:
                    raise RuntimeError(f'Native game exited {game.returncode}: {work}')
                time.sleep(.1)
            else:
                raise TimeoutError(f'Native capture timed out: {work}')
        finally:
            if game.poll() is None:
                game.terminate()
            game.wait(timeout=20)
    if args.end_frame<2700:
        assert args.resume_work
        prior=args.resume_work.resolve()
        for index in range(args.end_frame,2700):
            shutil.copy2(prior/f'frame-{index:06d}.png',work/f'frame-{index:06d}.png')
        with (work/'audio.tsv').open('a',newline='') as f:
            writer=csv.DictWriter(f,fieldnames=['frame','gain','path'],delimiter='\t')
            writer.writerows(e for e in csv.DictReader((prior/'audio.tsv').open(),delimiter='\t') if int(e['frame'])>=args.end_frame)
        tail=(prior/'checks.log').read_text().split(f'VIDEO_SCENE frame={args.end_frame} ',1)[1]
        with (work/'checks.log').open('a') as f:f.write(f'VIDEO_SCENE frame={args.end_frame} '+tail.replace(prior.as_posix(),work.as_posix()))
    pngs = sorted(work.glob('frame-*.png'))
    assert len(pngs) == 2700
    for index, frame in enumerate(pngs):
        assert frame.name == f'frame-{index:06d}.png'
    master = OUT / f'sources/native-{profile}.mp4'
    command([FFMPEG, '-v', 'error', '-framerate', '30', '-start_number', '0', '-i', str(work/'frame-%06d.png'), '-an', '-c:v', 'libx264', '-threads', '2', '-preset', 'fast', '-crf', '14', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', '-y', str(master)])
    # Reconstruct the game's own requested cues, never desktop/microphone audio.
    # This is a documented sound mix, not a claim of captured device PCM.
    events = list(csv.DictReader((work / 'audio.tsv').open(encoding='utf-8'), delimiter='\t'))
    assert events and int(events[0]['frame']) == 0
    cache = {}
    audio = np.zeros((90*48000, 2), dtype=np.float32)
    for event in events:
        path = ROOT / 'Resources' / event['path']
        if path not in cache:
            cache[path] = decode(path)
        clip = cache[path]
        offset = int(int(event['frame']) * 48000 / 30)
        count = min(len(clip), len(audio) - offset)
        if count > 0:
            audio[offset:offset+count] += clip[:count] * float(event['gain'])
    peak = float(np.max(np.abs(audio)))
    normalization = min(1.0, .94/max(.0001, peak))
    audio *= normalization
    fade = 12000
    audio[-fade:] *= np.linspace(1, 0, fade, dtype=np.float32)[:, None]
    wav = work / 'audio.wav'
    with wave.open(str(wav), 'wb') as output:
        output.setnchannels(2)
        output.setsampwidth(2)
        output.setframerate(48000)
        output.writeframes((np.clip(audio, -1, 1)*32767).astype('<i2').tobytes())
    command([FFMPEG, '-v', 'error', '-i', str(wav), '-c:a', 'flac', '-y', str(OUT/f'sources/audio-{profile}.flac')])
    shutil.copy2(work/'audio.tsv', OUT/f'sources/audio-{profile}.tsv')
    shutil.copy2(work/'checks.log', OUT/f'sources/native-{profile}-actions.log')
    provenance = dict(profile=profile, source_platform='Windows native Cocos2d-x game', raw_size=[640, height], frames=2700, fps=30, duration_seconds=90, simulation_ticks_per_frame=2, scene_cuts_seconds=[8,10,12,14,16,18,20,22,24,26,28,58,68], audio='Existing game BGM plus actual requested cue log remixed at the recorded frame clock; not device PCM', cue_events=len(events), peak_normalization=normalization, capture_fixture=True, gameplay_balance_evidence=False, native_platform_certification=False, debug_hidden=True, os_chrome=False, work=work.relative_to(ROOT).as_posix(), master_sha256=hashlib.sha256(master.read_bytes()).hexdigest())
    (OUT/f'sources/native-{profile}.json').write_text(json.dumps(provenance, indent=2), encoding='utf-8')
    print('SAVED '+str(master), flush=True)
