"""Native SRPG phase pennants, before/after frames, and a timed animated preview."""
from pathlib import Path
import argparse
import json
import sys
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime

p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs-srpg-turn-20261223.exe')
p.add_argument('--before-exe',default='cs-three-tutorial-final-20261223.exe')
a=p.parse_args()
out=ROOT/'output/srpg-turn-20261223'
times=[.02,.06,.10,.14,.20,.34,.64,1.04,1.29,1.36,1.44,1.52,1.57]
durations=[round((b-a)*1000) for a,b in zip(times,times[1:])]+[50]
results={}
for height in (850,1408):
    for before in (True,False):
        folder=f'srpg-turn-20261223-{height}-'+('before' if before else 'after')
        dest=ROOT/'output/item-series/runtime'/folder
        account=dest/'account';account.mkdir(parents=True,exist_ok=True)
        runtime.EXE=ROOT/'proj.win32/Debug.win32'/(a.before_exe if before else a.exe)
        flags={'CS_COMBAT_TEXT_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
        if not before:flags['CS_TURN_TIMELINE_REVIEW']='1'
        runtime.run(height,flags,folder,'DONE combat text sprite review' if before else 'DONE SRPG turn timeline',7 if before else len(times)*2)
        text=(dest/'checks.log').read_text(encoding='utf-8')
        assert 'FAIL' not in text
        if not before:
            assert 'PASS SRPG turn timeline preserves combat model and ownership' in text
            images=[Image.open(dest/f'srpg-{side}-{i:02d}.png').convert('RGB') for side in ('hero','enemy') for i in range(len(times))]
            images[0].save(out/f'srpg-turn-{height}.gif',save_all=True,append_images=images[1:],duration=durations*2,loop=0,optimize=False,disposal=2)
            results[str(height)]={'captures':len(images),'model_and_ownership':'unchanged','animation':f'srpg-turn-{height}.gif'}
source=(ROOT/'Classes/CombatTextRuntime.inc').read_text(encoding='utf-8-sig').split('void drawTurnCallout',1)[1]
for forbidden in ('COMBAT_TEXT_NATIVE_IMG','DrawEffect(','DrawCmf(','drawCombatText('):assert forbidden not in source,forbidden
(out/'native-results.json').write_text(json.dumps(results,indent=2),encoding='utf-8')
print('PASS dedicated turn renderer uses no combat effect atlas or skill effects; all native timelines preserve simulation and ownership')
