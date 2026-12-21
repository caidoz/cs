"""Keep combat HIT art on its original atlases, outside ordinary UI font adapters."""
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]

def check(graphics,combat,demo):
    block=graphics.split('namespace NativeHitCombo {',1)[1].split('void DrawHitCount(',1)[0]
    for token in ('HitX=430','HitY=358','HitW=48','HitH=22','goldNumData[','sprite[GOLDFONT_IMG]','sprite[EFFECT_IMG]'):
        assert token in block,'Missing authored HIT asset path: '+token
    for token in ('DrawReadableLegacy','DrawGoldNum(','DrawGoldAlpha(','GetGoldNumDx(','GetGoldAlphaWidth('):
        assert token not in block,'HIT routes back into an ordinary UI adapter: '+token
    assert 'GetHitComboNumberWidth(number.hits,comboZoom)' in combat
    assert 'GetHitComboCaptionWidth(comboZoom)' in combat
    assert 'DrawHitCombo(ao[i].hitCount' in demo and 'ALPHA_HIT' not in demo

if __name__=='__main__':
    check(*[(ROOT/'Classes'/p).read_text(encoding='utf-8-sig') for p in ('Func_Graphics.cpp','Func_MergeRoulette.cpp','Func_Demo.cpp')])
    print('PASS native gold digit and authored HIT atlas paths; no ordinary font adapter in combat combo')
