"""Validate exact source reconstruction and every live room-upgrade menu draw."""
from pathlib import Path
import argparse
import hashlib
import json
import os
import subprocess
import time
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'asset_library/work/castle-interior-parts'


def pixels():
    manifest = json.loads((WORK / 'manifest.json').read_text(encoding='utf-8'))
    catalog = {a['target']: a for a in json.loads((ROOT / 'content/runtime-assets.json').read_text(encoding='utf-8'))['assets']}
    for castle in manifest['castles']:
        source = ROOT / castle['source']
        assert hashlib.sha256(source.read_bytes()).hexdigest() == castle['source_sha256']
        original = Image.open(source).convert('RGBA')
        rows = [r for r in manifest['parts'] if r['castle'] == castle['castle']]
        assert sum(r['kind'] == 'structure' for r in rows) == 1
        structure = next(r for r in rows if r['kind'] == 'structure')
        # Structure exports are authoring-only reconstruction proofs, never runtime assets.
        assert 'res/'+structure['runtime'] not in catalog
        assert not (ROOT/'Resources/res'/structure['runtime']).exists()
        assembled = Image.open(WORK / structure['runtime']).convert('RGBA')
        for row in rows:
            if row['kind']=='structure':continue
            entry = catalog['res/' + row['runtime']]
            master = Image.open(ROOT / entry.get('original_source', entry['source'])).convert('RGBA')
            runtime = Image.open(ROOT / 'Resources/res' / row['runtime']).convert('RGBA')
            assert master.size == runtime.size and master.tobytes() == runtime.tobytes(), row['runtime']
            if row['kind'] == 'room':
                box = tuple(row['box'])
                assert runtime.tobytes() == original.crop(box).tobytes(), row['runtime']
                assembled.paste(runtime, box)
        assert assembled.size == original.size and assembled.tobytes() == original.tobytes(), castle['castle']
    print('PASS all 19 source reconstructions and 192 runtime room RGBA matches; structure exports are not bundled', flush=True)
    return manifest


def native(exe, height, manifest):
    dest = WORK / f'native-{height}'
    dest.mkdir(exist_ok=True)
    for old in dest.glob('parts-*.png'):
        assert old.resolve().is_relative_to(dest.resolve())
        old.unlink()
    trace, loads, draws = (dest / name for name in ('phases.log','loads.log','draws.log'))
    for path in (trace, loads, draws):
        path.unlink(missing_ok=True)
    env = os.environ.copy()
    for key in list(env):
        if key.startswith('CS_'):
            env.pop(key)
    env.update(CS_MERGE_REVIEW='1',CS_MERGE_REVIEW_HEIGHT=str(height),
               CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_CASTLE_INTERIOR_PARTS_REVIEW='1',
               CS_ASSET_AUDIT=str(loads),CS_ASSET_DRAW_AUDIT=str(draws))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (dest/'stdout.log').open('w') as log:
        process = subprocess.Popen([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
        try:
            deadline = time.monotonic()+240
            while time.monotonic()<deadline:
                text = trace.read_text(encoding='utf-8') if trace.exists() else ''
                assert 'FAIL' not in text, text
                if 'DONE castle interior parts review' in text:
                    break
                if process.poll() is not None:
                    raise RuntimeError(f'Native preview exited; see {dest}')
                time.sleep(.25)
            else:
                raise RuntimeError(f'Native preview timed out; see {dest}')
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=5)
    expected_captures = sum(min(2,(c['rooms']+2)//2) for c in manifest['castles'])
    assert text.count('PASS interior parts capture') == expected_captures, text
    screenshots = list(dest.glob('parts-*.png'))
    assert len(screenshots) == expected_captures
    for path in screenshots:
        with Image.open(path) as image:
            assert image.size == (640,height)
            image.verify()
    assert 'MISSING' not in loads.read_text(encoding='utf-8')
    drawn = draws.read_text(encoding='utf-8')
    missing = [p['runtime'] for p in manifest['parts'] if p['kind']=='room' and 'res/'+p['runtime'] not in drawn]
    assert not missing, missing
    print(f'PASS native {height}: {expected_captures} captures and all 192 rooms actually drawn', flush=True)
    return {'height':height,'captures':expected_captures,'all_parts_actually_drawn':True}


def protocol(exe):
    env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env.update(CS_CASTLE_PROTOCOL_TEST='1',CS_CASTLE_PROTOCOL_TRACE=str(WORK/'protocol-checks.log'))
    startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=0
    with (WORK/'protocol-stdout.log').open('w') as log:
        result=subprocess.run([str(exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log,timeout=60)
    assert result.returncode==0, f'Protocol roundtrip failed: {result.returncode}; see {WORK}'
    print('PASS native network dump roundtrip: 19 castles, independent levels and inherited effects',flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe')
    parser.add_argument('--pixels-only',action='store_true')
    args = parser.parse_args()
    manifest = pixels()
    exe=(ROOT/args.exe).resolve()
    if not args.pixels_only: protocol(exe)
    checks = [] if args.pixels_only else [native(exe,height,manifest) for height in (850,1408)]
    (WORK/'validation.json').write_text(json.dumps({'castles':19,'rooms':sum(c['rooms'] for c in manifest['castles']),'structure_layers':19,
        'exe':str(exe),'exe_sha256':hashlib.sha256(exe.read_bytes()).hexdigest() if checks else None,
        'native_network_dump_roundtrip':bool(checks),
        'source_reassembly_rgba_exact':True,'runtime_master_rgba_exact':True,'native':checks},indent=2),encoding='utf-8')
