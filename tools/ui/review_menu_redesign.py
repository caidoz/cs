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
p.add_argument('--output')
p.add_argument('--button-colors', action='store_true')
p.add_argument('--cases', nargs='+', default=['shop', 'details', 'crew'])
a = p.parse_args()
if a.output:OUT=ROOT/a.output
fixtures = {
    'shop': ({'CS_SHOP_STOREFRONT_REVIEW': '1'}, 'DONE unified shop storefront review'),
    'details': ({'CS_MERGE_REVIEW': '1', 'CS_CASTLE_INTERIOR_PARTS_REVIEW': '1',
                 'CS_RETRO_UI_REVIEW': '1', 'CS_DETAIL_SHEET_REVIEW': '1'}, 'DONE retro UI review'),
    'crew': ({'CS_CREW_DETAIL_REVIEW': '1', 'CS_CREW_ROOM_REVIEW': '1',
              'CS_CREW_CARD_REDESIGN_REVIEW': '1'}, 'DONE crew card redesign review'),
    'equipment': ({'CS_EQUIP_STATS_REVIEW': '1'}, 'DONE equipment stats review'),
    'all': ({'CS_ALL_MENU_REVIEW':'1', 'CS_ALL_MENU_ONCE':'1'}, 'DONE all-menu native review'),
    'menus': ({'CS_ALL_MENU_REVIEW':'1', 'CS_ALL_MENU_ONCE':'1', 'CS_MENU_REDESIGN_REVIEW':'1'}, 'DONE bottom-menu native review'),
    'dock-locked': ({'CS_ALL_MENU_REVIEW':'1', 'CS_ALL_MENU_ONCE':'1', 'CS_MENU_REDESIGN_REVIEW':'1', 'CS_MENU_NAV_LOCK_REVIEW':'1'}, 'DONE locked dock native review'),
    'gallery': ({'CS_MENU_DETAIL_GALLERY':'1'}, 'DONE all-companion and gear detail gallery'),
    'cards': ({'CS_MERGE_REVIEW':'1','CS_CARD_FRONT_REVIEW':'1'}, 'DONE shared collectible card review'),
    'reward': ({'CS_MERGE_REVIEW':'1','CS_REWARD_REVEAL_REVIEW':'1'}, 'DONE reward reveal review'),
    'checkpoint': ({'CS_ALL_MENU_REVIEW':'1', 'CS_ALL_MENU_ONCE':'1', 'CS_MENU_REDESIGN_REVIEW':'1'}, 'DONE checkpoint menu native review'),
}
exe = ROOT / 'proj.win32/Debug.win32' / a.exe
results = []
for case in a.cases:
    flags, done = fixtures[case]
    dest = OUT / a.tag / f'{case}-{a.height}'
    account = dest / ('menu-qa-account' if case in ('all','menus','checkpoint','dock-locked') else 'menu-gallery-account' if case=='gallery' else 'card-front-account' if case=='cards' else 'account')
    account.mkdir(parents=True, exist_ok=True)
    trace = dest / ('checks.log' if case in ('cards','reward') else 'phases.log')
    trace.write_text('', encoding='utf-8')
    env = {k: v for k, v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
    env.update(CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_DEBUG_LOCAL_SAVE='1',
               CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/', CS_QA_NET_POINTER_BOOT='1',
               CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT=str(a.height),
               CS_MERGE_REVIEW_HEIGHT=str(a.height), CS_SOCIAL_REVIEW_URL='',
               CS_HIDE_DEBUG='1', ALSOFT_DRIVERS='null', **flags)
    if case in ('cards','reward'):env['CS_MERGE_REVIEW_PATH']=dest.as_posix()+'/'
    if a.button_colors:
        env['CS_BUTTON_COLOR_REVIEW_PATH']=dest.as_posix()+'/'
        env['CS_FREEZE_LOBBY_UI_MOTION']='1'
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest/'native.log').open('w', encoding='utf-8') as log:
        proc = subprocess.Popen([str(exe)], cwd=ROOT/'Resources', env=env,
                                startupinfo=startup, stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+(900 if case in ('all','menus','gallery','checkpoint','cards','reward') else 240)
            while time.monotonic() < deadline:
                text = trace.read_text(encoding='utf-8')
                if 'FAIL' in text:
                    raise RuntimeError(text)
                if done in text and (case!='gallery' or text.count('PASS detail gallery capture')==82):
                    break
                if proc.poll() is not None:
                    raise RuntimeError(f'Native exit {proc.returncode}: {dest}')
                time.sleep(.2)
            else:
                raise TimeoutError(f'{dest}\n{text}')
            shots = sorted(dest.glob('*.png'))
            assert len(shots) >= {'shop':9, 'details':24, 'crew':4, 'equipment':6, 'all':40, 'menus':31, 'gallery':82, 'checkpoint':27, 'dock-locked':1,'cards':171,'reward':12}[case], shots
            for shot in shots:
                with Image.open(shot) as im:
                    assert im.size == ((200,24) if case=='cards' and shot.name.startswith('progress-') else (176,243) if case=='cards' else (640, a.height)), (shot, im.size)
            if case=='cards':
                expected={'progress-1-2.png':98,'progress-0-2.png':0,'progress-2-2.png':196,'progress-1-4.png':49,'progress-3-4.png':147,'progress-3-2.png':196,'progress-1-0.png':196}
                for name,wanted in expected.items():
                    with Image.open(dest/name).convert('RGB') as bar:
                        actual=max(sum(bar.getpixel((x,y)) in ((38,155,200),(101,183,47),(114,217,240),(182,235,113)) for x in range(2,198)) for y in range(2,22))
                        assert actual==wanted,(name,actual,wanted)
                text+='\nPASS native progress fills: 1/2=98 of 196 pixels; zero quarter three-quarter full overflow and MAX verified'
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
