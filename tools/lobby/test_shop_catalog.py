from pathlib import Path
import subprocess
import sys
import argparse
parser=argparse.ArgumentParser()
parser.add_argument('--shop-only',action='store_true',help='Exclude legacy instant-castle-upgrade scenarios; timed construction has its own reviews')
args=parser.parse_args()
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/content'))
import dump_ids
out=ROOT/'output/shop-spec-model'
out.mkdir(parents=True,exist_ok=True)
vcvars=dump_ids.find_vs()
assert vcvars
source=ROOT/'tools/lobby/test_shop_catalog.cpp'
exe=out/'test_shop_catalog.exe'
command=f'call "{vcvars}" >nul 2>&1 && cl /nologo /EHsc /std:c++14 /utf-8 "{source}" /Fe:"{exe}" /Fo:"{out / "test_shop_catalog.obj"}"'
subprocess.run(command,shell=True,cwd=out,check=True)
subprocess.run([str(exe)]+(['--shop-only'] if args.shop_only else []),check=True)
