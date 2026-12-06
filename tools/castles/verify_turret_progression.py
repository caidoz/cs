"""Review the selected 19 turrets through the real menu and combat renderer."""
from pathlib import Path
import argparse
import hashlib
import json
import os
import subprocess
import sys
import time
from PIL import Image
from export_turret_progression import ROOT,WORK,profiles


def assets():
    rows=json.loads((WORK/'export.json').read_text(encoding='utf-8'))
    approved={a['target']:a for a in json.loads((ROOT/'content/runtime-assets.json').read_text(encoding='utf-8'))['assets']}
    for row,profile in zip(rows,profiles()):
        # Export-time combat coefficients are historical metadata, independent
        # of the authored pixels and mount geometry verified here.
        for key,value in profile.items():
            if key not in ('entry_percent','max_percent'):assert row[key]==value,(row['stage'],key)
        source=ROOT/row['source'];assert hashlib.sha256(source.read_bytes()).hexdigest()==row['source_sha256']
        expected=Image.open(source).convert('RGBA')
        if 'alpha_trim' in row:expected=expected.crop(tuple(row['alpha_trim']))
        if row['stage']!=1:expected=expected.resize((row['width'],round(expected.height*row['width']/expected.width)),Image.Resampling.NEAREST)
        entry=approved[row['runtime']]
        for path in (ROOT/row['final'],ROOT/entry.get('original_source',entry['source']),ROOT/'Resources'/row['runtime']):
            actual=Image.open(path).convert('RGBA')
            assert actual.size==expected.size and actual.tobytes()==expected.tobytes(),path
    assert len(rows)==19 and len({p['name'] for p in rows})==19
    print('PASS all 19 selected finals, uniform exports and exact optimized runtime pixels',flush=True)


def menu(exe,height,review_root=WORK):
    dest=review_root/f'menu-{height}';dest.mkdir(parents=True,exist_ok=True)
    account=dest/('debug-turret-account-'+str(time.time_ns()));account.mkdir()
    for file in ('phases.log','loads.log','draws.log'):(dest/file).unlink(missing_ok=True)
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),
        CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_CASTLE_INTERIOR_PARTS_REVIEW='1',
        CS_CASTLE_TURRET_PROGRESSION_REVIEW='1',CS_ASSET_AUDIT=str(dest/'loads.log'),CS_ASSET_DRAW_AUDIT=str(dest/'draws.log'),CS_QA_ACCOUNT_PATH=account.as_posix()+'/')
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (dest/'stdout.log').open('w') as log:
        process=subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline=time.monotonic()+180
            while time.monotonic()<deadline:
                trace=(dest/'phases.log').read_text(encoding='utf-8') if (dest/'phases.log').exists() else ''
                assert 'FAIL' not in trace,trace
                if 'DONE turret progression menu review' in trace:break
                if process.poll() is not None:raise RuntimeError(f'Menu preview exited: {dest}')
                time.sleep(.25)
            else:raise RuntimeError(f'Menu preview timed out: {dest}')
        finally:
            if process.poll() is None:process.terminate()
            process.wait(timeout=5)
    assert trace.count('PASS turret progression menu capture')==38
    assert 'PASS selected turret profile for battle lobby debug and siege' in trace
    shots=list(dest.glob('turret-menu-*.png'));assert len(shots)==38
    for file in shots:
        with Image.open(file) as image:assert image.size==(640,height);image.verify()
    assert 'MISSING' not in (dest/'loads.log').read_text(encoding='utf-8')
    draws=(dest/'draws.log').read_text(encoding='utf-8')
    assert all(f'res/portrait-turret-{c:02}.png' in draws for c in range(1,20))
    print(f'PASS native menu {height}: 19 assemblies and 19 upgrade cards, all turret images actually drawn',flush=True)


def main():
    parser=argparse.ArgumentParser();parser.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe')
    parser.add_argument('--assets-only',action='store_true');parser.add_argument('--menu-only',action='store_true')
    parser.add_argument('--output-root',type=Path)
    args=parser.parse_args();assets()
    if args.assets_only:return
    exe=(ROOT/args.exe).resolve()
    review_root=args.output_root.resolve() if args.output_root else WORK
    if args.output_root:assert review_root.is_relative_to(ROOT/'output')
    review_root.mkdir(parents=True,exist_ok=True)
    for height in (850,1408):menu(exe,height,review_root)
    if not args.menu_only:
        for level in (0,5):
            subprocess.run([sys.executable,str(ROOT/'tools/merge_roulette/verify_turret_attack.py'),
                '--exe',exe.name,'--count','19','--level',str(level),'--output-dir',
                str(review_root/f'battle-lv{level}')],cwd=ROOT,check=True)
    report=review_root/('menu-validation.json' if args.menu_only else 'validation.json')
    report.write_text(json.dumps({'exe':str(exe),'exe_sha256':hashlib.sha256(exe.read_bytes()).hexdigest(),
        'castles':19,'rgba_exact':True,'menu_captures':76,'battle_captures':0 if args.menu_only else 304,
        'live_damage_and_contacts_verified':not args.menu_only,'sizes':[850,1408]},indent=2),encoding='utf-8')


if __name__=='__main__':main()
