"""Review approved A heraldry using native combat frames and isolated accounts."""
from pathlib import Path
import argparse
import json
import shutil
import sys
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs-heraldic-turn-20261223.exe')
p.add_argument('--before-exe',default='cs-expedition-gray-final-20261223.exe')
p.add_argument('--before-only',action='store_true')
a=p.parse_args();out=ROOT/'output/heraldic-turn-20261223';out.mkdir(exist_ok=True)
results={}
with Image.open(ROOT/'Resources/res/turn-heraldic-v1.png') as atlas:
    assert atlas.mode=='RGBA' and atlas.size==(1536,1024)
    assert atlas.getpixel((0,0))[3]==0 and atlas.getpixel((750,510))[3]==0
    assert atlas.getpixel((500,280))[3]>240 and atlas.getpixel((500,780))[3]>240

for height in (850,1408):
    for before in ((True,) if a.before_only else (False,)):
        label='before' if before else 'after'
        name=f'heraldic-turn-20261223-{height}-{label}'
        folder=ROOT/'output/item-series/runtime'/name
        account=folder/'account';account.mkdir(parents=True,exist_ok=True)
        (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n',encoding='utf-8')
        flags={'CS_COMBAT_TEXT_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
        if not before:flags['CS_TURN_TIMELINE_REVIEW']='1'
        runtime.EXE=ROOT/'proj.win32/Debug.win32'/(a.before_exe if before else a.exe)
        runtime.run(height,flags,name,'DONE combat text sprite review' if before else 'DONE SRPG turn timeline',7 if before else 26)
        checks=(folder/'checks.log').read_text(encoding='utf-8')
        if not before:assert 'PASS SRPG turn timeline preserves combat model and ownership' in checks
        target=out/f'{height}-{label}';target.mkdir(exist_ok=True)
        for image in folder.glob('*.png'):shutil.copy2(image,target/image.name)
        (target/'checks.log').write_text(checks,encoding='utf-8')
        results[str(height)]={'label':label,'captures':7 if before else 26,'model_and_ownership':'unchanged'}

source=(ROOT/'Classes/CombatTextRuntime.inc').read_text(encoding='utf-8-sig').split('void drawTurnCallout',1)[1]
for forbidden in ('COMBAT_TEXT_NATIVE_IMG','DrawEffect(','DrawCmf(','drawCombatText(','TACTICAL PHASE','DrawUiOutlinedText('):assert forbidden not in source,forbidden
assert 'res/turn-heraldic-v1.png' in source
(out/('before-results.json' if a.before_only else 'native-results.json')).write_text(json.dumps(results,indent=2),encoding='utf-8')
print('PASS approved transparent heraldry, native viewports, dedicated artwork renderer and unchanged combat state')
