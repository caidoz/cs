"""Exercise owned hero equipment via Core in a copy of the paused F2P account."""
import json, os, shutil, subprocess, time
from pathlib import Path

root = Path(__file__).resolve().parents[2]
campaign = root / 'output/rail-story/f2p-native-full-20261215'
state = json.loads((campaign / 'state.json').read_text())
assert not state.get('active'), 'Pause the campaign before copying its account'
out = root / 'output/rail-story' / ('f2p-native-all-hero-loadout-' + str(time.time_ns()))
out.mkdir()
account = out / 'account'
shutil.copytree(campaign / 'account', account)
clock = out / 'clock.txt'
base, remainder = divmod(round(state['clock'] * 60), 60)
clock.write_text(f'{base} {remainder}')
build = json.loads((root / 'output/f2p-native-build-20261215/build.json').read_text())
env = {k:v for k,v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
env.update(CS_DEBUG_LOCAL_SAVE='1', CS_SOCIAL_REVIEW_URL='', CS_RAIL_STORY_REVIEW='1',
    CS_TUTORIAL_REVIEW='1', CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT='850',
    CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_QA_RESUME='1', CS_QA_NET_POINTER_BOOT='1',
    CS_QA_EARNED_LOADOUT='1', CS_QA_LOOT_OWNER_AUDIT='1', CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
    CS_QA_NATIVE_CLOCK=str(clock), CS_QA_NATIVE_CLOCK_PROGRESS=str(out/'clock-progress.txt'),
    ALSOFT_DRIVERS='null')
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = 0
with (out/'stdout.log').open('w') as log:
    proc = subprocess.Popen([str(root/build['exe'])], cwd=root/'Resources', env=env,
                            startupinfo=startup, stdout=log, stderr=log)
    try:
        end = time.monotonic()+240
        while time.monotonic()<end:
            trace = (out/'phases.log').read_text(errors='replace') if (out/'phases.log').exists() else ''
            if 'FAIL ' in trace:
                raise RuntimeError(str(out)+'\n'+trace[-3000:])
            if 'DONE rail story review' in trace:
                for hero in range(3):
                    assert f'PASS earned equipment inspected hero={hero} ' in trace, trace
                assert 'PASS all owned heroes inspected with original hero and assets preserved' in trace
                assert 'PASS shop and encounter gear covers every owned hero without grants' in trace
                print('PASS all three naturally owned heroes selected/equipped through Core:',out)
                break
            if proc.poll() is not None:
                raise RuntimeError('Native process exited: '+trace[-1000:])
            time.sleep(.2)
        else:
            raise TimeoutError(str(out))
    finally:
        if proc.poll() is None:
            proc.terminate()
        proc.wait(timeout=10)
