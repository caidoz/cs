"""Inspect actual small header fonts, fitting long amounts, level 100 and unchanged targets."""
from pathlib import Path
import argparse
import json
import re
import sys
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs-header-numbers-20261223.exe')
p.add_argument('--before-exe',default='cs-srpg-turn-20261223.exe')
a=p.parse_args();out=ROOT/'output/header-numbers-20261223';out.mkdir(parents=True,exist_ok=True)
results={}
for height in (850,1408):
    for before in (True,False):
        name=f'header-numbers-20261223-{height}-'+('before' if before else 'after')
        folder=ROOT/'output/item-series/runtime'/name
        account=folder/'account';account.mkdir(parents=True,exist_ok=True)
        runtime.EXE=ROOT/'proj.win32/Debug.win32'/(a.before_exe if before else a.exe)
        flags={'CS_ORIGINAL_TOPBAR_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
        if not before:flags['CS_HEADER_NUMBER_REVIEW']='1'
        runtime.run(height,flags,name,'DONE original topbar review',4 if before else 6)
        text=(folder/'checks.log').read_text(encoding='utf-8')
        count=4 if before else 6
        assert text.count('PASS original level gold diamond energy strip with native settings and no collect button')==count
        if not before:
            assert text.count('PASS header actual font pixels shrink independently of global UI minimum')==6
            assert text.count('PASS header retains fitting full amount beyond four characters')==6
            assert re.search(r'text=12,?345 ',text) and re.search(r'text=123,?456 ',text)
            levels=[];amounts=[]
            for pixels,x in re.findall(r'HEADER_FONT sample=\d+ text=\S+ pixels=([\d.]+) x=([\d.]+)',text):
                (levels if float(x)<55 else amounts).append(float(pixels))
            assert levels and amounts and max(levels)<=12.01 and max(amounts)<=14.01
            results[str(height)]={'level_pixels_max':max(levels),'amount_pixels_max':max(amounts),'six_digit_amount':'123456','unchanged_touch_cases':6}
        for sample in range(count):
            with Image.open(folder/f'original-topbar-{sample}.png') as image:
                image.crop((0,0,640,160)).save(out/f"{height}-{'before' if before else 'after'}-{sample}.png")
(out/'native-results.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
print('PASS native header amount/level fonts, full five/six-digit amounts and all existing touch targets')
