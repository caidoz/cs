"""Check all six original chest openings at compact and tall portrait sizes."""
import argparse
import os
from pathlib import Path
import subprocess
import time
import re
from PIL import Image

root = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser()
parser.add_argument('--exe', default='cs.gacha-chest-size.exe')
args = parser.parse_args()
seams = re.findall(r'case (\d+):return (\d+)', (root/'Classes/Data/ChestAtlasFrames.h').read_text())
for index, seam in seams:
    with Image.open(root/f'asset_library/production/box{index}.png') as image:
        alpha=image.convert('RGBA').getchannel('A');seam=int(seam)
        assert alpha.crop((seam-2,0,seam+2,512)).getextrema()[1]<24, (index, 'seam cuts artwork')
        assert alpha.crop((seam,0,512,512)).getextrema()[1]>24, (index, 'missing lid overlap fixture')
print(f'PASS {len(seams)} authored atlas seams separate closed fronts from open-lid fragments',flush=True)
for height in (850, 1408):
    out = root / 'output/gacha-chest-size' / str(height)
    out.mkdir(parents=True, exist_ok=True)
    trace = out / 'phases.log'
    trace.write_text('')
    (out/'account').mkdir(exist_ok=True)
    clean={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
    env = dict(clean, CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=(out/'account').as_posix()+'/',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',
               CS_GACHA_CHEST_SIZE_REVIEW='1', CS_BATTLE_MENU_REVIEW='1',
               CS_BATTLE_MENU_HEIGHT=str(height))
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (out / 'run.log').open('w') as log:
        process = subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],
                                   cwd=root/'Resources', env=env, startupinfo=startup,
                                   stdout=log, stderr=log)
        try:
            deadline = time.monotonic()+120
            while time.monotonic()<deadline:
                result = trace.read_text(encoding='utf-8')
                assert 'FAIL' not in result, result
                if 'DONE gacha chest size review' in result:
                    assert result.count('PASS opened chest stays below half')==6, result
                    assert result.count('PASS chest reveal and close preserve')==6, result
                    assert result.count('PASS chest capture')==18, result
                    print(f'PASS {height}: six chest sizes, card reveals and no duplicate grants', flush=True)
                    break
                assert process.poll() is None, 'Native review exited'
                time.sleep(.2)
            else:
                raise RuntimeError(result+'\nNative review timeout')
        finally:
            if process.poll() is None:
                process.terminate()
            process.wait(timeout=30)
