"""Validate published source pixels/geometry, then use the actual native renderer."""
from pathlib import Path
import argparse
import hashlib
import json
import re
import sys
import time
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'content/swords/growth-v2-20261219'


def verify_assets():
    records=json.loads((WORK/'manifest.json').read_text())
    assert len(records)==35 and [r['id'] for r in records]==list(range(1,36))
    catalog={a['target']:a for a in json.loads((ROOT/'content/runtime-assets.json').read_text())['assets']}
    previous=0
    for r in records:
        n=r['id'];native=Image.open(WORK/'native'/f'w0_{n}.png').convert('RGBA')
        assert native.size==(r['width'],r['height'])==(r['cols']*32,r['rows']*32)
        grid=Image.open(ROOT/'Resources/res'/f'grid_items-grid{n-1}.png').convert('RGBA')
        expected=(Image.open(WORK/'preserved-tree-grid.png').convert('RGBA') if n==21 else
                  native.resize((native.width*4,native.height*4),Image.Resampling.NEAREST))
        assert grid.size==expected.size and grid.tobytes()==expected.tobytes(),n
        assert native.getpixel((int(r['pivotX']),int(r['pivotY'])))[3]>96,n
        a=catalog[f'res/grid_items-grid{n-1}.png']
        assert (ROOT/a['source']).read_bytes()==(ROOT/'Resources'/a['target']).read_bytes()
        if n not in (18,21,26):
            assert r['authored_height']==44+(n-1)*2 and r['authored_height']>previous,n
            previous=r['authored_height']
        if n in (18,26):assert (r['cols'],r['rows'],r['authored_height'])==(1,4,112)
        if n==21:
            assert (r['cols'],r['rows'],r['cells'])==(3,3,0x722)
            old_tree=json.loads((WORK/'preserved-tree.json').read_text())
            assert (r['pivotX'],r['pivotY'])==(old_tree['sprite']['pivotX'],old_tree['sprite']['pivotY'])
            assert catalog['res/grid_items-grid20.png']==old_tree['runtime_entry']
    assert (records[0]['cols'],records[0]['rows'])==(1,2)
    assert (records[-1]['cols'],records[-1]['rows'])==(2,4)
    assert records[14]['authored_height']==72
    old=(ROOT/'output/sword-growth-20261219/before/Classes/Data/SwordSprites.h').read_text(encoding='utf-8-sig')
    body=old.split('swordTileSize[35 * 2] = {')[1].split('};')[0]
    sizes=list(map(int,re.findall(r'\d+',re.sub(r'//[^\n]*','',body))))
    assert [r['legacy_cooldown_rows'] for r in records]==sizes[1::2]
    battle=(ROOT/'Classes/Func_Battle.cpp').read_text(encoding='utf-8-sig')
    assert 'swordLegacyCooldownRows[detail] * STAGE_SWORD_COOL_PER_ROW' in battle
    print('PASS shared grid/held art, gradual sizes, exact original tree, compact 1x4 spear art and preserved cooldowns',flush=True)


def main():
    p=argparse.ArgumentParser();p.add_argument('--assets-only',action='store_true');p.add_argument('--height',type=int,default=850);a=p.parse_args()
    if 'GetSwordGrowthDetail' in (ROOT/'Classes/Data/SwordSprites.h').read_text(encoding='utf-8-sig'):
        from verify_sword_grandeur import verify
        verify(True)
    else:
        verify_assets()
    if a.assets_only:return
    sys.path.insert(0,str(ROOT/'tools/items'));import verify_runtime as runtime
    runtime.EXE=ROOT/'proj.win32/Debug.win32/cs.exe'
    folder=f'sword-growth-{a.height}-{time.time_ns()}'
    account=ROOT/'output/item-series/runtime'/folder/'isolated-account';account.mkdir(parents=True)
    runtime.run(a.height,{'CS_SWORD_GROWTH_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE sword growth native review',18)
    print('PASS native 35 sword grid/held review:',folder,flush=True)


if __name__=='__main__':main()
