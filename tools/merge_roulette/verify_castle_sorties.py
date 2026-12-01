"""Native boarding UI handoff, first weapon and individual castle-door deployments."""
import argparse
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime as runtime
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs_castle_sorties.exe');a=p.parse_args()
runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in (850,1408):
    folder=f'castle-sorties-{height}'
    runtime.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1','CS_PORTRAIT_STAGE':'0','CS_SORTIE_FLOW_REVIEW':'1'},folder,'DONE castle sortie flow review',11)
    trace=(ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf-8')
    assert 'PASS boarding never previews the completed grid' in trace,trace
    for check in ('sortie starts through actual lobby confirmation without early charge','boarding hands off once before grid assembly','grid tiles fly from roulette before opening spin','all grid cells land before opening reels advance','opening reel guarantees hero weapon while hands remain empty','landed companion opens native castle door and exits toward formation','weapon appears only after its opening card lands','duplicate crew gets a separate doorway exit while prior resident stays deployed','both companion instances settle without another entry charge'):
        assert 'PASS '+check in trace,trace
    print(f'PASS {height}: staged UI, guaranteed weapon, native door exits and duplicate companions',flush=True)
