"""Compare ARM64 engine layouts after native and packed model include orders.

--commands is the output of the release NDK build command with -n -B V=1.
The probes only compile assembly: no installed app or save is modified.
"""
import argparse
from pathlib import Path
import re
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--commands', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    line = next(line for line in args.commands.read_text().splitlines()
                if 'clang++' in line and 'Func_MergeRoulette.cpp' in line)
    # NDK V=1 shell output uses quoted paths only when necessary.
    flags = [quoted or plain for quoted, plain in re.findall(r'"([^"]*)"|(\S+)', line)]
    flags = flags[:flags.index('-c')]
    index = flags.index('-MF')
    del flags[index:index + 2]
    flags = [flag for flag in flags if flag not in ('-MMD', '-MP')]
    args.output.mkdir(parents=True, exist_ok=True)
    layouts = {}
    for name, prefix in {
        'engine': '',
        'model_first': '#include "MergeRouletteModel.h"\n',
        'packed_model': '#pragma pack(push,1)\n#include "MergeRouletteModel.h"\n'
                        'struct PackedAfter { char c; void* p; };\n'
                        'static_assert(alignof(PackedAfter)==1,"caller packing lost");\n'
                        '#pragma pack(pop)\n',
    }.items():
        source = args.output / (name + '.cpp')
        assembly = args.output / (name + '.s')
        source.write_text(prefix + '#include <cocos2d.h>\n'
                          'int abi_sizes[]={sizeof(std::function<void()>),'
                          'alignof(std::function<void()>),sizeof(cocos2d::Node),'
                          'sizeof(cocos2d::RenderTexture)};\n', encoding='utf-8')
        subprocess.run(flags + ['-S', str(source), '-o', str(assembly)], check=True)
        block = assembly.read_text().split('abi_sizes:', 1)[1].split('.size', 1)[0]
        layouts[name] = [int(value) for value in re.findall(r'\.word\s+(\d+)', block)]
        assert len(layouts[name]) == 4, layouts[name]
    assert all(value == layouts['engine'] for value in layouts.values()), layouts
    print('PASS ARM64 std::function/Node/RenderTexture ABI and caller packing:', layouts)


if __name__ == '__main__':
    main()
