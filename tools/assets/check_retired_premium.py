"""Prevent the retired rainbow currency artwork and UI paths from returning."""
from pathlib import Path
import json
from PIL import Image

root=Path(__file__).resolve().parents[2]
catalog=json.loads((root/'content/runtime-assets.json').read_text(encoding='utf-8'))
retired=('shop_cash_coin','shop_cash_icon','shop_cash_piles','shop_banner_cash')
for asset in catalog['assets']:
    assert not any(name in asset['target'] for name in retired),asset['target']
for source in (root/'Classes').rglob('*'):
    if source.suffix not in ('.cpp','.h','.inc'):continue
    text=source.read_text(encoding='utf-8')
    for token in ('SHOP_CASH_', 'SHOP_BANNER_CASH', 'GOTO_RAINBOW_IAP', 'rainbowName'):
        assert token not in text,(source,token)
for path in (root/'asset_library/reference/Resources/res/i7.png',root/'Resources/res/i7.png'):
    with Image.open(path) as source:
        atlas=source.convert('RGBA')
        assert atlas.crop((0,198,atlas.width,398)).getchannel('A').getbbox() is None,path
        assert atlas.crop((0,0,33,33)).getchannel('A').getbbox() is not None,path
        assert atlas.crop((0,398,atlas.width,atlas.height)).getchannel('A').getbbox() is not None,path
for name in retired:
    assert not (root/'Resources/res'/f'{name}.png').exists(),name
print('PASS retired currency assets and draw paths absent; diamond and weapon atlas preserved')
