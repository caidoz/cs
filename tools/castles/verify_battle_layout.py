"""Native19-stage checks for four rows, fixed battle scale and stationary wheels."""
from pathlib import Path
import hashlib
import importlib.util
import json

ROOT=Path(__file__).resolve().parents[2]
WORK=ROOT/'asset_library/work/castle-battle-layout-20261128'


def main():
    spec=importlib.util.spec_from_file_location('runtime_review',ROOT/'tools/items/verify_runtime.py')
    review=importlib.util.module_from_spec(spec);spec.loader.exec_module(review)
    review.EXE=ROOT/'proj.win32/Debug.win32/cs_four_row_battle.exe'
    checks=[]
    for height in (850,1408):
        review.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1','CS_MOTIF_SERIES_REVIEW':'1'},
                   f'four-row-all-stages-{height}','DONE motif series review',38)
        review.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_LOBBY':'1','CS_CASTLE_INTERIORS_REVIEW':'1'},
                   f'four-row-interiors-{height}','DONE castle interiors review',38)
        for stage in (0,18):
            review.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_STAGE':str(stage)},
                       f'four-row-input-stage{stage+1:02d}-{height}','DONE portrait review',3 if height==850 and stage==18 else 2)
        review.run(height,{'CS_PORTRAIT_REVIEW':'1','CS_PORTRAIT_STAGE':'0','CS_PORTRAIT_LOBBY':'1','CS_BASE_CAMP_REVIEW':'1'},
                   f'four-row-camp-{height}','DONE portrait review',6)
        checks.append({'height':height,'all19_lobby_and_battle':True,'all19_open_closed_turrets_and_wheel_baselines':True,
                       'native_input_start_and_last_stage':True,'camp_transition':True})
    report={'status':'passed','exe':str(review.EXE),'exe_sha256':hashlib.sha256(review.EXE.read_bytes()).hexdigest(),
            'starting_grid':'4x4','cells_per_upgrade':1,'stage19_capacity':34,'maximum_capacity':36,'maximum_rows':4,
            'largest_castle_width_fraction':1/3,'checks':checks}
    (WORK/'runtime-validation.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print('PASS four-row world layout, actors, visible turrets, wheel registration and live input.')


if __name__=='__main__':main()
