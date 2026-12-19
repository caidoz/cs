"""Replay the actual merge-stall checkpoint through Core, on an isolated account copy."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/balance'))
from run_f2p_native_campaign import snapshot

source = ROOT / 'output/rail-story/f2p-native-paid-survival-20261219-r2'
phase = source / '00422-day001-combat'
original = source / 'account/serverdb.dat'
source_hash = hashlib.sha256(original.read_bytes()).hexdigest()
out = ROOT / 'output/rail-story' / ('f2p-native-paid-merge-target-replay-' + str(time.time_ns()))
out.mkdir()
shutil.copytree(source / 'account', out / 'account', ignore=shutil.ignore_patterns('content', 'content.next', 'merge-diag.txt'))
shutil.copy2(phase / 'before.dat', out / 'account/serverdb.dat')
shutil.copy2(phase / 'clock.txt', out / 'clock.txt')
before = snapshot(out / 'account')
(out / 'before.json').write_text(json.dumps(before, indent=2))
build = json.loads((ROOT / 'output/paid-survival-build-20261219/build.json').read_text())
assert build['passed'] and build['exe'].endswith('cs.paid-survival-20261219-merge-target.exe')
assert all(hashlib.sha256((ROOT / name).read_bytes()).hexdigest() == digest for name, digest in build['sources'].items())
env = {k:v for k,v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
env.update(CS_DEBUG_LOCAL_SAVE='1', CS_SOCIAL_REVIEW_URL='', CS_RAIL_STORY_REVIEW='1',
           CS_TUTORIAL_REVIEW='1', CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT='850',
           CS_QA_ACCOUNT_PATH=(out / 'account').as_posix()+'/', CS_QA_RESUME='1', CS_QA_NET_POINTER_BOOT='1',
           ALSOFT_DRIVERS='null', CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
           CS_QA_NATIVE_CLOCK=(out / 'clock.txt').as_posix(),
           CS_QA_NATIVE_CLOCK_PROGRESS=(out / 'clock-progress.txt').as_posix(),
           CS_QA_NORMAL_ENCOUNTER='1', CS_QA_ENCOUNTERS='1', CS_QA_PLAY_POLICY='growth')
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = 0
print(out, flush=True)
with (out / 'stdout.log').open('w', encoding='utf-8') as log:
    process = subprocess.Popen([str(ROOT / build['exe'])], cwd=ROOT / 'Resources', env=env,
                               startupinfo=startup, stdout=log, stderr=subprocess.STDOUT,
                               creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
    try:
        deadline = time.monotonic()+480
        while time.monotonic() < deadline:
            trace_path = out / 'phases.log'
            trace = trace_path.read_text(encoding='utf-8', errors='replace') if trace_path.exists() else ''
            assert 'FAIL' not in trace, trace[-2000:]
            if 'DONE rail story review' in trace:
                assert 'PASS actual Core battle gear merge family=4 star=3 inventory_unchanged=1' in trace, trace[-3000:]
                assert 'OBS native contacts wave=' in trace and 'OBS normal confirmed wave=7' in trace, trace[-3000:]
                assert 'OBS planned merge touch rejected' not in trace, trace[-3000:]
                time.sleep(2)
                after = snapshot(out / 'account')
                (out / 'after.json').write_text(json.dumps(after, indent=2))
                result = dict(passed=True, scope='Same frozen paid checkpoint; growth policy; real Core merge, physical contacts and acknowledged wave7 victory; no funding or forced result',
                              executable=build['exe'], sha256=build['exe_sha256'], original_account_unchanged=hashlib.sha256(original.read_bytes()).hexdigest()==source_hash,
                              source_checkpoint=str(phase.relative_to(ROOT)), trace=str(trace_path.relative_to(ROOT)))
                assert result['original_account_unchanged']
                (out / 'summary.json').write_text(json.dumps(result, indent=2))
                (ROOT / 'output/merge-stall-analysis/native-replay.json').write_text(json.dumps(result, indent=2))
                print('PASS actual stalled checkpoint merges through Core and wins with growth policy; source account unchanged', flush=True)
                break
            assert process.poll() is None, process.returncode
            time.sleep(.25)
        else:
            raise TimeoutError(out)
    finally:
        if process.poll() is None:
            process.terminate()
        process.wait(timeout=10)
