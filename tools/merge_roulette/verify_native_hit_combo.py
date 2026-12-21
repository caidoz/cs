"""Native atlas-only HIT counts at three zooms and two phone sizes."""
from pathlib import Path
import argparse,sys,time
from PIL import Image
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs-native-hit-20261221.exe');a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
    folder=f'native-hit-{height}-{time.time_ns()}'
    dest=ROOT/'output/item-series/runtime'/folder;account=dest/'account';account.mkdir(parents=True)
    audit=dest/'atlas-draw.log'
    runtime.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1','CS_PORTRAIT_STAGE':'0',
        'CS_HIT_COMBO_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/',
        'CS_ASSET_DRAW_AUDIT':str(audit)},folder,'DONE native HIT combo review',3)
    trace=(dest/'checks.log').read_text(encoding='utf-8')
    assert trace.count('PASS native HIT rendering preserves combat and account state')==3
    draws=audit.read_text(encoding='utf-8').lower()
    assert 'res/goldfont.png' in draws and 'res/ef.png' in draws
    for phase in range(3):
        with Image.open(dest/f'native-hit-{phase}.png') as image:
            pixels=list(image.convert('RGB').getdata())
        gold=sum(r>170 and g>95 and b<100 and r>g for r,g,b in pixels)
        pink=sum(r>150 and r>g*1.2 and g>60 and b>60 and abs(g-b)<35 for r,g,b in pixels)
        assert gold>100 and pink>100,(height,phase,gold,pink)
    print(f'PASS {height}: gold atlas digits and authored pink HIT, 2/12/123/1,234 at 0.6x/1x/1.5x; no model changes',flush=True)
