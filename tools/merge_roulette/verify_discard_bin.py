"""Validate the two-state discard bin asset and native discard interactions."""
import argparse
import importlib.util
import time
from pathlib import Path
from PIL import Image

p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.discard-bin.exe');p.add_argument('--height',type=int,nargs='+',choices=(850,1408),default=[850,1408]);args=p.parse_args()
root=Path(__file__).resolve().parents[2]
with Image.open(root/'Resources/res/roulette-discard-bin.png') as im:
    assert im.mode=='RGBA' and im.getchannel('A').getextrema()==(0,255)
    w,h=im.width//2,im.height
    closed=im.crop((0,0,w,h));opened=im.crop((w,0,2*w,h))
    assert closed.tobytes()!=opened.tobytes()
    assert abs(closed.getbbox()[3]-opened.getbbox()[3])<=h*.03
print('PASS transparent idle/open discard bin frames and aligned baseline',flush=True)
spec=importlib.util.spec_from_file_location('runtime',root/'tools/items/verify_runtime.py')
runtime=importlib.util.module_from_spec(spec);spec.loader.exec_module(runtime)
runtime.EXE=root/'proj.win32/Debug.win32'/args.exe
for height in args.height:
    folder=f'discard-bin-{height}-{time.time_ns()}'
    account=root/'output/item-series/runtime'/folder/'debug-discard-account';account.mkdir(parents=True)
    runtime.run(height,{'CS_ROULETTE_TRASH_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/','CS_DEBUG_LOCAL_SAVE':'1'},folder,'DONE roulette trash review',3)
    log=(root/'output/item-series/runtime'/folder/'checks.log').read_text()
    assert log.count('PASS discard bin opens its lid near dragged item')==3,log
    assert log.count('PASS drag result to trash removes exactly one with no extra charge')==3,log
    assert log.count('PASS held card draws in front of discard bin')==3,log
    assert log.count('PASS enlarged discard target stays inside viewport')==3,log
    assert 'PASS resolving final result starts the normal enemy turn' in log,log
    print(f'PASS {height}: lid proximity, exactly one discard, unchanged cost and normal turn progression',flush=True)
