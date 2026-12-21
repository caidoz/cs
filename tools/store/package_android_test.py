"""Validate a self-contained release APK and prepare USB/messenger delivery."""
import argparse
import hashlib
import json
from pathlib import Path
import shutil
import zipfile
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--apk', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--scope-baseline',type=Path,help='Require an exact match to the validated release source manifest')
    args = parser.parse_args()
    subprocess.run([sys.executable,str(ROOT/'tools/merge_roulette/check_outdoor_companion_scale.py')],check=True)
    subprocess.run([sys.executable,str(ROOT/'tools/merge_roulette/check_native_hit_combo.py')],check=True)
    if args.scope_baseline:
        subprocess.run([sys.executable,str(ROOT/'tools/build/check_release_scope.py'),'--baseline',str(args.scope_baseline)],check=True)
    catalog = json.loads((ROOT / 'content/runtime-assets.json').read_text(encoding='utf-8'))
    with zipfile.ZipFile(args.apk) as archive:
        names = set(archive.namelist())
        expected = {'assets/' + item['target'] for item in catalog['assets']}
        actual = {name for name in names if name.startswith('assets/') and not name.endswith('/')}
        assert expected <= actual, sorted(expected - actual)
        assert actual - expected <= {'assets/manifest.tsv'}, sorted(actual - expected)
        # Verify original catalog bytes, including fonts, artwork and sound.
        for item in catalog['assets']:
            assert archive.read('assets/' + item['target']) == (ROOT / item['source']).read_bytes(), item['target']
        libs = [name for name in names if name.startswith('lib/') and name.endswith('.so')]
        assert libs and all(name.startswith('lib/arm64-v8a/') for name in libs), libs
        assert not any(name.endswith('/libgdbserver.so') for name in names)
        # Native symbol tables are excluded from release delivery.
        native = archive.read('lib/arm64-v8a/libMyGame.so')
        assert b'.debug_info\x00' not in native
        native_entry = archive.getinfo('lib/arm64-v8a/libMyGame.so')
        totals = dict(uncompressed_bytes=sum(i.file_size for i in archive.infolist()),
                      compressed_bytes=sum(i.compress_size for i in archive.infolist()),
                      native_bytes=native_entry.file_size,
                      native_delivery_bytes=native_entry.compress_size,
                      additional_packaging_assets=sorted(actual - expected))
    args.output.mkdir(parents=True, exist_ok=True)
    apk = args.output / 'castle-galaxy-arm64.apk'
    shutil.copy2(args.apk, apk)
    with zipfile.ZipFile(args.output / 'castle-galaxy-arm64.zip', 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
        archive.write(apk, apk.name)
    report = dict(apk=apk.name, bytes=apk.stat().st_size,
                  decimal_mb=round(apk.stat().st_size / 1_000_000, 2),
                  sha256=hashlib.sha256(apk.read_bytes()).hexdigest(),
                  approved_assets_verified=len(expected), abi='arm64-v8a',
                  zip_bytes=(args.output / 'castle-galaxy-arm64.zip').stat().st_size,
                  below_kakao_standard_300mb=apk.stat().st_size < 300_000_000,
                  device_test='not performed', **totals)
    (args.output / 'package-report.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
    (args.output / 'install-usb.cmd').write_text(r'''@echo off
setlocal
set "ADB=%LOCALAPPDATA%\Android\Sdk\platform-tools\adb.exe"
if not exist "%ADB%" set "ADB=adb"
echo Connect one Galaxy phone, enable USB debugging, and accept the authorization prompt.
"%ADB%" devices -l
"%ADB%" install -r "%~dp0castle-galaxy-arm64.apk"
if errorlevel 1 goto failed
"%ADB%" shell monkey -p kr.bigpixel.cs -c android.intent.category.LAUNCHER 1
pause
exit /b 0
:failed
echo Installation failed. Existing app data has NOT been removed.
pause
exit /b 1
''', encoding='ascii')
    print(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
