"""Build an isolated QA overlay and check native attack growth on owned gear.

Requires an immutable output account and a current Debug build manifest. The
prepared board cases are regression fixtures, never natural acquisition proof.
Production sources and the input account are checked for unchanged hashes.
"""
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/lobby'))
from qa_active_clock import wait_active


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--manifest', type=Path, required=True)
    parser.add_argument('--account', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--boot-health', action='store_true', help='Also verify native worn-health floor and current boot tiers')
    args = parser.parse_args()
    account, output = args.account.resolve(), args.output.resolve()
    assert account.is_relative_to(ROOT / 'output')
    assert output.is_relative_to(ROOT / 'output') and not output.exists()
    source_hash = digest(account / 'serverdb.dat')
    build = json.loads(args.manifest.read_text(encoding='utf8'))
    assert build['passed']

    def unchanged():
        assert all(digest(ROOT / path) == value for path, value in build['sources'].items())
        assert digest(account / 'serverdb.dat') == source_hash

    unchanged()
    output.mkdir(parents=True)
    tag = str(time.time_ns())
    name = 'cs.balance11.attackfloor-' + tag
    source = (ROOT / 'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf8')
    begin = source.index('ITEM blockGearItem(const Block& b){')
    finish = source.index('int costumeEffectTicks=0;', begin)
    fragment = source[begin:finish].replace('MakeItem(', 'qaGearFallbackMake(')
    tracker = ('int qaGearFallbackMakeCalls=0;\n'
               'void qaGearFallbackMake(ITEM* item,int type,int lv,int grade,int detail,int set)'
               '{++qaGearFallbackMakeCalls;::MakeItem(item,type,lv,grade,detail,set);}\n')
    source = source[:begin] + tracker + fragment + source[finish:]
    needle = '    if(siegeActive)return;'
    assert source.count(needle) == 1
    hook = (ROOT / 'tools/balance/native_attack_floor_probe.inc').read_text(encoding='utf8')
    hook += (ROOT / 'tools/balance/native_gear_fallback_probe.inc').read_text(encoding='utf8')
    if args.boot_health:
        hook += (ROOT / 'tools/balance/native_boot_health_probe.inc').read_text(encoding='utf8')
    overlay = output / 'Func_MergeRoulette.probe.cpp'
    overlay.write_text(source.replace(needle, hook + '\n' + needle), encoding='utf8')
    props = output / 'overlay.props'
    props.write_text(
        '<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003">'
        '<ItemGroup><ClCompile Remove="..\\Classes\\Func_MergeRoulette.cpp"/>'
        '<ClCompile Include="' + overlay.as_posix() + '"/></ItemGroup></Project>',
        encoding='utf8')
    command = [
        'C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe',
        'proj.win32/cs.vcxproj', '/p:Configuration=Debug', '/p:Platform=Win32',
        '/p:BuildProjectReferences=false', '/m:2', '/v:minimal',
        '/p:PreviewTargetName=' + name, '/p:IntDir=Debug.win32/attackfloor-' + tag + '/',
        '/p:ForceImportBeforeCppTargets=' + str(props)]
    environment = {key: value for key, value in os.environ.items() if not key.startswith('CS_')}
    environment['PYTHONIOENCODING'] = 'utf8'

    def run(command, log, limit):
        with log.open('w', encoding='utf8') as stream:
            process = subprocess.Popen(command, cwd=ROOT, env=environment,
                                       stdout=stream, stderr=subprocess.STDOUT)
            try:
                code = wait_active(process, limit)
            finally:
                if process.poll() is None:
                    subprocess.run(['taskkill', '/PID', str(process.pid), '/T', '/F'],
                                   capture_output=True)
        unchanged()
        assert code == 0, str(log)

    run(command, output / 'build.log', 1800)
    binary = ROOT / 'proj.win32/Debug.win32' / (name + '.exe')
    frozen = binary.with_name(name + '.frozen.exe')
    assert not frozen.exists()
    shutil.copy2(binary, frozen)
    rows = []
    report = dict(production_candidate=False, approved_sources_unchanged=True,
                  source_sha256=source_hash, overlay_sha256=digest(overlay),
                  exe=frozen.name, exe_sha256=digest(frozen), results=rows,
                  scope='Prepared current-owned gear cases, not natural acquisition or release proof.')
    for height in (850, 1408):
        label = 'attackfloor-' + tag + '-' + str(height)
        fork = ROOT / 'output/rail-story' / ('cannon-comparison-' + label)
        assert not fork.exists()
        shutil.copytree(account, fork)
        command = [sys.executable, 'tools/lobby/verify_rail_story.py', '--exe', frozen.name,
                   '--height', str(height), '--label', label, '--pointer-boot', '--qa-consent',
                   '--resume-account', str(fork), '--normal', '--encounters', '1',
                   '--play-policy', 'growth', '--combat-seed', '17', '--merge-power-audit',
                   '--timeout', '900']
        run(command, output / (str(height) + '.log'), 945)
        trace = ROOT / 'output/rail-story' / (label + '-' + str(height)) / 'merge-power-regression.log'
        text = trace.read_text(encoding='utf8')
        assert text.count('PASS ') == 5 and 'FAIL' not in text, text
        fallback_trace = trace.with_name('gear-fallback-regression.log')
        fallback = fallback_trace.read_text(encoding='utf8')
        assert fallback.count('PASS ') == 3 and 'FAIL' not in fallback, fallback
        assert 'source_loot_factory_calls=0' in fallback, fallback
        rows.append(dict(height=height, passed=True, checks=text.splitlines(), trace=str(trace),
                         fallback_checks=fallback.splitlines(), fallback_trace=str(fallback_trace)))
        if args.boot_health:
            health_trace = trace.with_name('boot-health-regression.log')
            health = health_trace.read_text(encoding='utf8')
            assert health.count('PASS ') == 5 and 'FAIL' not in health, health
            rows[-1].update(health_checks=health.splitlines(), health_trace=str(health_trace))
        (output / 'results.json').write_text(json.dumps(report, indent=2), encoding='utf8')
        print('PASS native attack floor:', height, flush=True)


if __name__ == '__main__':
    main()
