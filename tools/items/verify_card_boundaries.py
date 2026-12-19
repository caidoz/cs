"""One fixed non-weapon scale, no per-item fitting; verify real rotated card bounds."""
from pathlib import Path
import argparse,json,re,time
from PIL import Image
import verify_runtime as runtime

ROOT=Path(__file__).resolve().parents[2]


def main():
    p=argparse.ArgumentParser();p.add_argument('--native',action='store_true');a=p.parse_args()
    text=(ROOT/'Classes/Data/NativeArtworkScaleReference.h').read_text(encoding='utf-8-sig')
    density=[float(x.replace('f','')) for x in re.search(r'GearDensity\[225\]=\{(.*?)\}',text,re.S)[1].split(',')]
    zoom=float(re.search(r'GearZoom=([\d.]+)',text)[1]);nonweapon=float(re.search(r'NonWeaponZoom=([\d.]+)',text)[1])
    report=[]
    for identity in range(105,225):
        image=Image.open(ROOT/f'Resources/res/grid_items-grid{identity}.png').convert('RGBA')
        x0,y0,x1,y1=image.getchannel('A').getbbox()
        sx=2*max(image.width/2-x0,x1-image.width/2)*density[identity]*zoom*nonweapon
        sy=2*max(image.height/2-y0,y1-image.height/2)*density[identity]*zoom*nonweapon
        assert sx<=62 and sy<=126,(identity,sx,sy)
        report.append(dict(id=identity,occupied_width=sx,occupied_height=sy))
    out=ROOT/'output/sword-growth-20261219';out.mkdir(exist_ok=True)
    (out/'nonweapon-boundaries.json').write_text(json.dumps(dict(passed=True,fixed_nonweapon_scale=nonweapon,items=report),indent=2))
    print('PASS all120 non-weapon alpha bounds inside1x2 with one common scale',flush=True)
    if not a.native:return
    runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
    folders=[]
    for half in (False,True):
        folder=f'card-boundaries-{int(half)}-{time.time_ns()}';folders.append(folder)
        account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
        flags={'CS_IRREGULAR_ART_REVIEW':'1','CS_CARD_BOUND_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
        if half:flags['CS_IRREGULAR_ART_HALF']='1'
        runtime.run(850,flags,folder,'DONE irregular native artwork review',113)
    (out/'card-native-boundaries.json').write_text(json.dumps(dict(passed=True,folders=folders,identities=225,rotations=4,captures=226),indent=2))


if __name__=='__main__':main()
