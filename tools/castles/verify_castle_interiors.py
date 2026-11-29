"""Capture all 19 live interior render routes, gestures and camp/battle regressions."""
from pathlib import Path
import argparse
import hashlib
import importlib.util
import json
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
WORK = ROOT / 'asset_library/work/castle-interior-series-20261128'


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--exe', default='proj.win32/Debug.win32/cs_castle_interiors_series.exe')
    parser.add_argument('--exteriors', action='store_true')
    args = parser.parse_args()
    spec = importlib.util.spec_from_file_location('runtime_review', ROOT / 'tools/items/verify_runtime.py')
    review = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(review)
    review.EXE = (ROOT / args.exe).resolve()
    exports = json.loads((WORK / 'runtime-export-report.json').read_text(encoding='utf-8'))
    catalog = {a['target']: a for a in json.loads((ROOT / 'content/runtime-assets.json').read_text())['assets']}
    for row in exports:
        entry = catalog[row['runtime_name']]
        master = ROOT / entry.get('original_source', entry['source'])
        assert hashlib.sha256(master.read_bytes()).hexdigest() == row['master_sha256']
        source = ROOT / row['source']
        assert hashlib.sha256(source.read_bytes()).hexdigest() == row['source_sha256']
        expected = Image.open(source).convert('RGBA').crop(row['alpha_trim']).resize(tuple(row['export_size']), Image.Resampling.LANCZOS)
        runtime = Image.open(ROOT / 'Resources' / row['runtime_name']).convert('RGBA')
        assert expected.size == runtime.size and expected.tobytes() == runtime.tobytes(), row['runtime_name']
    checks = []
    exterior_exports = []
    if args.exteriors:
        exterior_exports = json.loads((ROOT / 'asset_library/work/castle-exterior-runtime-20261128/runtime-export-report.json').read_text())
        for row in exterior_exports:
            master = ROOT / row['master']
            assert hashlib.sha256(master.read_bytes()).hexdigest() == row['master_sha256']
            src = ROOT / row['source']
            assert hashlib.sha256(src.read_bytes()).hexdigest() == row['source_sha256']
            expected = Image.open(src).convert('RGBA').crop(row['alpha_trim']).resize(tuple(row['export_size']),Image.Resampling.LANCZOS)
            runtime = Image.open(ROOT / 'Resources' / row['runtime_name']).convert('RGBA')
            assert expected.size == runtime.size and expected.tobytes() == runtime.tobytes()
    for height in (850, 1408):
        loads = WORK / f'runtime-load-{height}.log'
        draws = WORK / f'runtime-draw-{height}.log'
        loads.unlink(missing_ok=True)
        draws.unlink(missing_ok=True)
        review.run(height, {'CS_PORTRAIT_REVIEW':'1', 'CS_PORTRAIT_LOBBY':'1',
                           'CS_CASTLE_INTERIORS_REVIEW':'1', 'CS_ASSET_AUDIT':str(loads),
                           'CS_ASSET_DRAW_AUDIT':str(draws)},
                   f'interior-series-all-{height}', 'DONE castle interiors review', 38)
        loaded, drawn = loads.read_text(encoding='utf-8'), draws.read_text(encoding='utf-8')
        assert 'MISSING' not in loaded
        assert all(row['runtime_name'] in drawn for row in exports)
        if args.exteriors:
            assert all(row['runtime_name'] in drawn and row['wheel']['runtime_name'] in drawn for row in exterior_exports)
        review.run(height, {'CS_PORTRAIT_REVIEW':'1', 'CS_PORTRAIT_STAGE':'0',
                           'CS_PORTRAIT_LOBBY':'1', 'CS_BASE_CAMP_REVIEW':'1'},
                   f'interior-series-camp-{height}', 'DONE portrait review', 6)
        review.run(height, {'CS_PORTRAIT_REVIEW':'1', 'CS_PORTRAIT_STAGE':'18'},
                   f'interior-series-battle-{height}', 'DONE portrait review', 3 if height==850 else 2)
        checks.append({'height':height, 'closed_open_captures':38, 'all19_actually_drawn':True,
                       'missing_assets':False, 'camp_captures':6, 'battle_captures':3 if height==850 else 2})
    result = {'status':'passed', 'exe':str(review.EXE),
              'paired19_exteriors_and_wooden_wheels_actually_drawn':args.exteriors,
              'exe_sha256':hashlib.sha256(review.EXE.read_bytes()).hexdigest(),
              'selected_art_export_pixel_equivalence':True, 'checks':checks}
    (WORK / 'runtime-validation.json').write_text(json.dumps(result, indent=2), encoding='utf-8')
    if args.exteriors:
        (ROOT / 'asset_library/work/castle-exterior-runtime-20261128/runtime-validation.json').write_text(json.dumps(result,indent=2),encoding='utf-8')
    print('PASS selected artwork/export pixels, all 19 actual draws, reveal gestures, camp and battle.')


if __name__ == '__main__':
    main()
