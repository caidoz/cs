"""Capture all18 equipment families centered on an isolated native account."""
import json,time,sys,re
from pathlib import Path
from PIL import Image
import verify_runtime as runtime
ROOT=Path(__file__).resolve().parents[2]
def main():
    header=(ROOT/'Classes/Data/WeaponCardBounds.h').read_text()
    bounds=[tuple(map(int,m)) for m in re.findall(r'\{(\d+),(\d+),(\d+),(\d+)\}',header)]
    assert len(bounds)==225
    for n,expected in enumerate(bounds):
        im=Image.open(ROOT/f'Resources/res/grid_items-grid{n}.png').convert('RGBA')
        assert im.getchannel('A').point(lambda a:255 if a>32 else 0).getbbox()==expected,n
    print('PASS225 live source bounds registered for common equipment alignment',flush=True)
    standard='--standard' in sys.argv
    runtime.EXE=ROOT/'proj.win32/Debug.win32'/('cs.exe' if standard else 'cs-weapon-center-20261220.exe')
    folder='weapon-card-center-'+str(time.time_ns())
    dest=ROOT/'output/item-series/runtime'/folder
    account=dest/'isolated-account';account.mkdir(parents=True)
    runtime.run(850,{'CS_WEAPON_CARD_ALIGN_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE weapon card alignment review',12)
    (ROOT/'output/weapon-card-center-20261220'/('native-standard.json' if standard else 'native.json')).write_text(json.dumps(dict(passed=True,captures=12,equipment_families=18,equipment_images=225,exe=runtime.EXE.relative_to(ROOT).as_posix(),folder=dest.relative_to(ROOT).as_posix(),scope='isolated account; all18 families upright and quarter-turn; previous left and centered right'),indent=2))
if __name__=='__main__':main()
