"""Exercise native startup with missing, existing and unavailable settings paths.

Only disposable output accounts are touched; no login or production endpoint.
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import time
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe', default='cs.storage-fix.exe')
a = p.parse_args()
out = ROOT / 'output' / ('storage-boot-' + str(time.time_ns()))
out.mkdir(parents=True)
results = []
for case in ('missing-directory', 'existing-distance', 'blocked-then-recovered'):
    account = out / case
    if case == 'existing-distance':
        account.mkdir()
        (account/'UserDefault.xml').write_text('<?xml version="1.0"?><userDefaultRoot><castle_total_travel_seconds_v1>12345.5</castle_total_travel_seconds_v1></userDefaultRoot>', encoding='utf-8')
    if case == 'blocked-then-recovered':
        account.write_text('isolated storage obstruction fixture', encoding='utf-8')
    env = {k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
               CS_DEBUG_LOCAL_SAVE='1', CS_SOCIAL_REVIEW_URL='')
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out/(case+'.log')).open('w', encoding='utf-8') as log:
        proc = subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],
                                cwd=ROOT/'Resources', env=env,
                                startupinfo=startup, stdout=log, stderr=subprocess.STDOUT)
        try:
            time.sleep(5)
            assert proc.poll() is None, (case, 'native startup crashed', proc.returncode)
            if case == 'blocked-then-recovered':
                # Delete only the exact fixture file created above, not a save.
                assert account.is_file() and account.read_text() == 'isolated storage obstruction fixture'
                account.unlink()
                account.mkdir()
                deadline = time.monotonic()+20
                while time.monotonic() < deadline and not (account/'UserDefault.xml').is_file():
                    assert proc.poll() is None, (case, 'native retry crashed')
                    time.sleep(.25)
                assert proc.poll() is None, (case, 'native retry crashed')
            xml = account/'UserDefault.xml'
            assert xml.is_file(), (case, 'settings did not become available')
            tree = ET.parse(xml)
            if case == 'existing-distance':
                assert float(tree.findtext('castle_total_travel_seconds_v1')) >= 12345.5
            results.append({'case':case, 'passed':True, 'xml_created_or_retained':True})
            print('PASS', case, flush=True)
        finally:
            if proc.poll() is None:
                proc.terminate()
            proc.wait(timeout=10)
(out/'result.json').write_text(json.dumps(results, indent=2), encoding='utf-8')
print(out, flush=True)
