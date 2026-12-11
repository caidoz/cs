"""Late real Android taps after bootstrap; restricted to this session's own AVD."""
from pathlib import Path
import argparse, datetime, hashlib, io, json, os, re, subprocess, time
from PIL import Image

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--height',type=int,choices=(850,1408),default=1408)
p.add_argument('--expect-blocked',action='store_true',help='Record the original regression without calling it a pass on the fixed app')
a=p.parse_args()
root=Path(__file__).resolve().parents[2];out=root/'output/qa10h-20261210'
s=json.loads((out/'emulator-state.json').read_text())
assert s['isolated'] and s['serial']=='emulator-5580' and Path(s['avd']).resolve().is_relative_to(out)
install=json.loads((out/'emulator-install.json').read_text());assert install['installed'] and install['serial']==s['serial']
adb=Path(os.environ['LOCALAPPDATA'])/'Android/Sdk/platform-tools/adb.exe';base=[str(adb),'-s',s['serial']]
run=out/('emulator-cold-'+('before' if a.expect_blocked else 'after')+'-'+str(a.height)+'-'+str(time.time_ns()));run.mkdir()

def shell(*args):
    return subprocess.check_output(base+['shell',*args],timeout=30).decode('utf8',errors='replace').strip()
def stamp():
    value=shell('run-as','kr.bigpixel.cs','stat','-c','%Y','files/login-resume.dat')
    return int(value) if value.isdigit() else 0
def key_hash():
    key=subprocess.check_output(base+['exec-out','run-as','kr.bigpixel.cs','cat','files/guestkey.txt'],timeout=20).strip()
    assert re.fullmatch(rb'[a-fA-F0-9-]{36}',key)
    return hashlib.sha256(key).hexdigest()
def screen(name):
    raw=subprocess.check_output(base+['exec-out','screencap','-p'],timeout=30)
    assert raw.startswith(b'\x89PNG\r\n\x1a\n');(run/name).write_bytes(raw)
    image=Image.open(io.BytesIO(raw)).convert('RGB');assert image.size==(640,a.height)
    return image
def button_visible(image):
    y=a.height-max(86,min(150,a.height//9))+22
    pixels=image.crop((180,y-12,460,y+12)).get_flattened_data()
    return sum(g>100 and g>r*1.2 and g>b*1.3 for r,g,b in pixels)>1500

before_key=key_hash();before_stamp=stamp()
shell('am','force-stop','kr.bigpixel.cs');shell('wm','size','640x'+str(a.height))
shell('am','start','-n','kr.bigpixel.cs/org.cocos2dx.cpp.AppActivity')
deadline=time.monotonic()+120
while time.monotonic()<deadline:
    if button_visible(screen('latest.png')):break
    time.sleep(2)
else:raise TimeoutError('No actual settled guest button')
# Bootstrap must finish before the tap; an immediate QA auto-click hides this bug.
time.sleep(8);screen('before-tap.png')
y=a.height-max(86,min(150,a.height//9))+22
shell('input','tap','320',str(y))
deadline=time.monotonic()+(25 if a.expect_blocked else 75)
while time.monotonic()<deadline:
    if stamp()>before_stamp:break
    time.sleep(2)
after_stamp=stamp();image=screen('after-tap.png');after_key=key_hash()
report=dict(utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),height=a.height,
            apk_sha256=install['sha256'],same_own_guest=before_key==after_key,
            before_login_receipt_mtime=before_stamp,after_login_receipt_mtime=after_stamp,
            completed_lobby_handoff=after_stamp>before_stamp,guest_button_still_visible=button_visible(image),
            expected_original_block=a.expect_blocked,physical_phone=False)
(run/'summary.json').write_text(json.dumps(report,indent=2))
assert report['same_own_guest'],'Account identity changed'
if a.expect_blocked:
    assert not report['completed_lobby_handoff'] and report['guest_button_still_visible'],'Original block did not reproduce'
    print('REPRODUCED original late guest input block',run,flush=True)
else:
    assert report['completed_lobby_handoff'] and not report['guest_button_still_visible'],'Real late guest tap did not reach lobby'
    print('PASS real late guest tap reaches lobby with the same account',run,flush=True)
