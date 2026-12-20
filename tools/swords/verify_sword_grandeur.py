"""Sword-only acceptance: growth, visible bulk, card bounds, original tree and IDs."""
from pathlib import Path
import argparse,json,re,statistics,sys,time
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/swords/grandeur-v3-20261219'
OUT=ROOT/'output/sword-grandeur-20261219'


def verify(published=False):
    from verify_weapon_cell_stages import verify as seven_stage_verify
    seven_stage_verify(published)


def main():
    p=argparse.ArgumentParser();p.add_argument('--published',action='store_true');p.add_argument('--native',action='store_true');a=p.parse_args()
    verify(a.published)
    if a.native:
        sys.path.insert(0,str(ROOT/'tools/items'));import verify_runtime as runtime
        runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
        folder='sword-grandeur-'+str(time.time_ns())
        account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
        runtime.run(850,{'CS_SWORD_GROWTH_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE sword growth native review',18)
        (OUT/'native-review.json').write_text(json.dumps(dict(passed=True,folder=folder,captures=18,scope='Isolated native sword grid/idle/attack, not natural progression'),indent=2))


if __name__=='__main__':main()
