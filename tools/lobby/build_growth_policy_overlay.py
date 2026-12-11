"""Build a QA-input-only overlay while pinning unchanged production sources.

The added planner presses real Core controls earlier in a sortie. It changes no
stats, costs, inventory, energy, draw RNG or release source. Not a release build.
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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--manifest', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--asan', action='store_true')
    parser.add_argument('--tag', default='strategyqa')
    args = parser.parse_args()
    assert args.tag.startswith('strategyqa') and args.tag.replace('-', '').isalnum()
    output = args.output.resolve()
    assert output.is_relative_to(ROOT / 'output') and not output.exists()
    base = json.loads(args.manifest.read_text(encoding='utf8'))
    digest = lambda path: hashlib.sha256(path.read_bytes()).hexdigest()

    def unchanged():
        assert base['passed']
        assert all(digest(ROOT / path) == value for path, value in base['sources'].items())

    unchanged()
    output.mkdir(parents=True)
    planner = ROOT / 'tools/balance/qa_growth_plan.h'
    qa = (ROOT / 'Classes/RailStoryReview.inc').read_text(encoding='utf8')
    include = '#include "QACannonTactics.h"'
    assert qa.count(include) == 1
    qa = qa.replace(include, include + '\n#include "' + planner.as_posix() + '"')
    needle = ' const bool attackOnly=getenv("CS_QA_PLAY_POLICY")'
    assert qa.count(needle) == 1
    qa = qa.replace(needle,
                    ' const bool plannedGrowth=getenv("CS_QA_PLAY_POLICY")&&'
                    'std::string(getenv("CS_QA_PLAY_POLICY"))=="planned-growth";\n' + needle)
    needle = '  const bool needsGrowth=!cannon.lethal'
    assert qa.count(needle) == 1
    early = '''  if(plannedGrowth&&QAGrowthPlan::spinEarly(run,stats,spins,attack,cannon)){
   const int energy=run.battleEnergy,left=run.spins;
   char line[200];snprintf(line,sizeof(line),"OBS planned early growth wave=%d investment=%d energy=%d spins_left=%d",run.wave,QAGrowthPlan::investment(run),energy,left);trace(line);
   tapBox(l.spin);
   if(run.battleEnergy!=energy-1||run.spins!=left-1||animation<=0){trace("FAIL planned growth actual Core spin or energy debit");return true;}
   ++spins;cooldown=30;return false;
  }
'''
    qa = qa.replace(needle, early + needle)
    needle = 'const bool growthPolicy=getenv("CS_QA_PLAY_POLICY")&&std::string(getenv("CS_QA_PLAY_POLICY"))=="growth";'
    assert qa.count(needle) == 1
    qa = qa.replace(needle, 'const bool growthPolicy=plannedGrowth||(getenv("CS_QA_PLAY_POLICY")&&std::string(getenv("CS_QA_PLAY_POLICY"))=="growth");')
    review = output / 'RailStoryReview.planned.inc'
    review.write_text(qa, encoding='utf8')
    source = (ROOT / 'Classes/Func_MergeRoulette.cpp').read_text(encoding='utf8')
    needle = '#include "RailStoryReview.inc"'
    assert source.count(needle) == 1
    overlay = output / 'Func_MergeRoulette.planned.cpp'
    overlay.write_text(source.replace(needle, '#include "' + review.as_posix() + '"'), encoding='utf8')
    props = output / 'overlay.props'
    imported = ('<Import Project="' + (ROOT / 'tools/lobby/native_qa_asan.props').as_posix() + '"/>') if args.asan else ''
    props.write_text('<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003">' + imported +
                     '<ItemGroup><ClCompile Remove="..\\Classes\\Func_MergeRoulette.cpp"/>'
                     '<ClCompile Include="' + overlay.as_posix() + '"/></ItemGroup></Project>', encoding='utf8')
    name = 'cs.balance11.' + args.tag + ('.asan' if args.asan else '')
    command = [
        'C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe',
        'proj.win32/cs.vcxproj', '/p:Configuration=Debug', '/p:Platform=Win32',
        '/p:BuildProjectReferences=false', '/m:2', '/v:minimal',
        '/p:PreviewTargetName=' + name, '/p:IntDir=Debug.win32/strategyqa-' + str(time.time_ns()) + '/',
        '/p:ForceImportBeforeCppTargets=' + str(props)]
    env = {key: value for key, value in os.environ.items() if not key.startswith('CS_')}
    with (output / 'build.log').open('w', encoding='utf8') as log:
        process = subprocess.Popen(command, cwd=ROOT, env=env, stdout=log, stderr=subprocess.STDOUT)
        code = wait_active(process, 1800)
    assert code == 0
    unchanged()
    binary = ROOT / 'proj.win32/Debug.win32' / (name + '.exe')
    frozen = binary.with_name(name + '.frozen.exe')
    assert not frozen.exists()
    shutil.copy2(binary, frozen)
    assert (b'clang_rt.asan' in frozen.read_bytes().lower()) == args.asan
    report = dict(passed=True, production_candidate=False, qa_input_only=True,
                  approved_gameplay_manifest=str(args.manifest), sources=base['sources'],
                  qa_sources={str(planner.relative_to(ROOT)): digest(planner),
                              str(Path(__file__).resolve().relative_to(ROOT)): digest(Path(__file__))},
                  exe=frozen.name, exe_sha256=digest(frozen), game_source_asan=args.asan,
                  overlay_sha256=digest(overlay), review_overlay_sha256=digest(review),
                  scope='Only QA input planning differs: earlier real spins before greedy cannon. No game rule, RNG, ownership, cost or release changes.')
    (output / 'build.json').write_text(json.dumps(report, indent=2), encoding='utf8')
    print('PASS QA input overlay:', frozen.name, flush=True)


if __name__ == '__main__':
    main()
