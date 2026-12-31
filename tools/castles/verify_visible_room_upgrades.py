"""Build and replay isolated native room previews with real Core input."""
from pathlib import Path
import argparse
import hashlib
import json
import os
import subprocess
import time

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / 'output/castle-room-facilities-20261227'
OLD = ROOT / 'output/castle-room-levels-20261224'
EXE = ROOT / 'proj.win32/Debug.win32/cs-room-facilities-20261227.exe'


def build():
    OUT.mkdir(parents=True, exist_ok=True)
    menu = (ROOT / 'Classes/CastleMenuReview.inc').read_text(encoding='utf-8-sig')
    menu = menu.replace('static void CastleMenuReviewStep()', (OLD / 'menu-probe.inc').read_text(encoding='utf8') + '\nstatic void CastleMenuReviewStep()', 1)
    needle = '    if(getenv("CS_QA_CASTLE_EFFECTS"))return;'
    assert needle in menu
    menu = menu.replace(needle, '    if(RoomLevelMenuProbe())return;\n' + needle, 1)
    (OUT / 'CastleMenuReview.probe.inc').write_text(menu, encoding='utf8')
    rail = (ROOT / 'Classes/RailStoryReview.inc').read_text(encoding='utf-8-sig')
    needle = ' if(getenv("CS_QA_SHOP_TOUR")){'
    assert needle in rail
    rail = rail.replace(needle, (OLD / 'lobby-probe.inc').read_text(encoding='utf8') + '\n' + needle, 1)
    (OUT / 'RailStoryReview.probe.inc').write_text(rail, encoding='utf8')
    overlays = []
    for stem, inc in [('Core', 'CastleMenuReview'), ('Func_MergeRoulette', 'RailStoryReview')]:
        source = (ROOT / f'Classes/{stem}.cpp').read_text(encoding='utf-8-sig')
        needle = f'#include "{inc}.inc"'
        assert needle in source
        source = source.replace(needle, '#include "' + (OUT / f'{inc}.probe.inc').as_posix() + '"')
        path = OUT / f'{stem}.probe.cpp'
        path.write_text(source, encoding='utf8')
        overlays.append((stem, path))
    source = (ROOT / 'Classes/Func_Menu.cpp').read_text(encoding='utf-8-sig')
    source += '\nvoid RoomLevelFixtureSetup(int c,int r){castleModal=0;CastleMenuInteriorPartsReviewPosition(c,0);CastleMenuFocusRoom(r);}\nbool RoomLevelFixtureMatches(int c,int r,int lv){return castleModal==4&&castleUpgradeCastle==c&&castleUpgradePart==r&&castleUpgradeLevel==lv;}\n'
    path = OUT / 'Func_Menu.probe.cpp'
    path.write_text(source, encoding='utf8')
    overlays.append(('Func_Menu', path))
    props = OUT / 'overlay.props'
    props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup>' + ''.join('<ClCompile Remove="..\\Classes\\' + stem + '.cpp"/><ClCompile Include="' + path.as_posix() + '"/>' for stem, path in overlays) + '</ItemGroup></Project>')
    args = ['C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe', 'proj.win32/cs.vcxproj', '/p:Configuration=Debug', '/p:Platform=Win32', '/p:BuildProjectReferences=false', '/p:PreviewTargetName=cs-room-facilities-20261227', '/p:PreviewIntDir=Debug.room-facilities-20261227/', '/p:ForceImportBeforeCppTargets=' + str(props), '/m:2', '/v:minimal', '/nologo']
    with (OUT / 'build.log').open('w', encoding='utf8') as log:
        subprocess.run(args, cwd=ROOT, stdout=log, stderr=subprocess.STDOUT, check=True)
    print('PASS isolated native build')


def replay(mode, castle, folder=None):
    dest = OUT / (folder or mode)
    assert dest.resolve().is_relative_to(OUT.resolve())
    account = dest / 'account'
    account.mkdir(parents=True, exist_ok=True)
    assert not (dest / 'phases.log').exists(), 'Use a fresh capture folder; do not count old captures.'
    (account / 'terms.txt').write_text('#terms\t1\n#age_ok\t1\n')
    env = {k: v for k, v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
    env.update(CS_TUTORIAL_REVIEW='1', CS_DEBUG_LOCAL_SAVE='1', CS_QA_ACCOUNT_PATH=account.as_posix()+'/', CS_SOCIAL_REVIEW_URL='', CS_QA_NET_POINTER_BOOT='1', CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/', CS_BATTLE_MENU_REVIEW='1', CS_BATTLE_MENU_HEIGHT='1408', ALSOFT_DRIVERS='null')
    if mode == 'comparisons':
        env['CS_QA_ROOM_LEVELS'] = '1'
        expected = 'DONE all 960 native room comparisons'
        if castle:
            contract = json.loads((ROOT / 'content/castles/room-upgrade-interiors-20261224/contract.json').read_text(encoding='utf8'))
            rooms = contract['castles'][castle-1]['rooms']
            env['CS_QA_ROOM_RECHECK'] = ''.join(f';{castle}:{r["room"]};' for r in rooms)
            expected = 'DONE targeted native room comparisons'
    else:
        env.update(CS_RAIL_STORY_REVIEW='1', CS_QA_ROOM_LOBBY='1')
        expected = 'DONE 57 native lobby level scenes'
        if castle:
            expected = f'PASS actual ordinary lobby castle={castle} state=2 saved-first-room=5'
    catalog = json.loads((ROOT / 'content/runtime-assets.json').read_text(encoding='utf8'))
    hashes = {a['target']: hashlib.sha256((ROOT / 'Resources' / a['target']).read_bytes()).hexdigest()
              for a in catalog['assets'] if a['target'].startswith('res/castle-room-levels-')}
    (dest / 'resource-hashes.json').write_text(json.dumps({'exe_sha256': hashlib.sha256(EXE.read_bytes()).hexdigest(), 'atlases': hashes}, indent=2))
    with (dest / 'stdout.log').open('w') as log:
        process = subprocess.Popen([str(EXE)], cwd=ROOT / 'Resources', env=env, stdout=log, stderr=log)
        try:
            deadline = time.monotonic() + 3600
            report = 0
            while time.monotonic() < deadline:
                path = dest / 'phases.log'
                trace = path.read_text(encoding='utf8') if path.exists() else ''
                if 'FAIL' in trace:
                    raise RuntimeError(trace[-2000:])
                if expected in trace:
                    time.sleep(1)  # Allow the final asynchronous PNG capture to flush.
                    print(trace[-700:])
                    break
                if process.poll() is not None:
                    raise RuntimeError(f'Native simulator exited: {process.returncode}')
                if time.monotonic() - report > 40:
                    print(f'{mode}: {len(list(dest.glob("*.png")))} native captures', flush=True)
                    report = time.monotonic()
                time.sleep(.25)
            else:
                raise TimeoutError(trace[-2000:])
        finally:
            process.terminate()
            process.wait()


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['build', 'comparisons', 'lobby'])
    parser.add_argument('--castle', type=int)
    parser.add_argument('--folder')
    args = parser.parse_args()
    if args.mode == 'build':
        build()
    else:
        replay(args.mode, args.castle, args.folder)
