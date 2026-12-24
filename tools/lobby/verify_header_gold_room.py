"""Native before/after header geometry, full gold values and current-only progress."""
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
p.add_argument('--exe',default='cs-header-gold-room-20261223.exe')
p.add_argument('--before-exe',default='cs-header-numbers-fit-20261223.exe')
a=p.parse_args();out=ROOT/'output/header-gold-room-20261223';out.mkdir(parents=True,exist_ok=True)
results={}
gold_values=[140,12345,123456,1000000,9990000,99990000]
for height in (850,1408):
    for before in (True,False):
        name=f'header-gold-room-20261223-{height}-'+('before' if before else 'after')
        folder=ROOT/'output/item-series/runtime'/name
        account=folder/'account';account.mkdir(parents=True,exist_ok=True)
        runtime.EXE=ROOT/'proj.win32/Debug.win32'/(a.before_exe if before else a.exe)
        flags={'CS_ORIGINAL_TOPBAR_REVIEW':'1','CS_HEADER_NUMBER_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
        if not before:flags['CS_HEADER_GOLD_ROOM_REVIEW']='1'
        runtime.run(height,flags,name,'DONE original topbar review',6)
        text=(folder/'checks.log').read_text(encoding='utf-8');assert 'FAIL' not in text
        if not before:
            for check in ('PASS freed level space belongs to gold with unchanged neighboring touch bounds',
                          'PASS current-only experience and shifted star reward destination'):
                assert text.count(check)==6,(height,check)
            gold={int(sample):int(value.replace(',','')) for sample,value,x in
                  re.findall(r'HEADER_FONT sample=(\d+) text=([\d,]+) pixels=[\d.]+ x=([\d.]+)',text)
                  if 138<float(x)<235}
            assert [gold[i] for i in range(6)]==gold_values,(height,gold)
            filled=[]
        for sample in range(6):
            with Image.open(folder/f'original-topbar-{sample}.png').convert('RGB') as image:
                image.crop((0,0,640,160)).save(out/f"{height}-{'before' if before else 'after'}-{sample}.png")
                if not before:
                    colors={(0x29,0x36,0x4A),(0xF2,0xC9,0x5B),(0xFF,0xF1,0x9B)}
                    rows=[y for y in range(150) if all(image.getpixel((x,y)) in colors for x in range(48,90))]
                    assert rows,(height,sample,'missing narrowed 42px experience progress strip')
                    count=sum(image.getpixel((x,rows[0]))!=(0x29,0x36,0x4A) for x in range(48,90))
                    assert count==[0,10,31,42,42,42][sample],(height,sample,count)
                    filled.append(count)
        if not before:results[str(height)]={'full_gold_values':gold_values,'progress_filled_pixels':filled,'level_bounds':[4,92],'gold_bounds':[100,160],'star_center_x':28}
(out/'native-results.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
print('PASS all freed width goes to gold, full gold through maximum, current-only XP, 0/25/75/100% progress and moved touch/reward anchors')
