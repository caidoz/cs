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
reference=root/'asset_library/reference/Resources/res/i7.png'
with Image.open(reference) as source:
    atlas=source.convert('RGBA');reference_width=atlas.width
    assert atlas.crop((0,198,atlas.width,398)).getchannel('A').getbbox() is None,reference
    assert atlas.crop((0,0,33,33)).getchannel('A').getbbox() is not None,reference
    assert atlas.crop((0,398,atlas.width,atlas.height)).getchannel('A').getbbox() is not None,reference
# Production is the approved 8x diamond-only page, cropped before the old
# equipment rows. Unscaled legacy coordinates intersect its live blue diamond.
# Inspect both the staged runtime image and its actual approved encoded source.
approved=next(a for a in catalog['assets'] if a['target']=='res/i7.png')
for path in (root/approved['source'],root/'asset_library/production/i7.png',root/'Resources/res/i7.png'):
    with Image.open(path) as source:
        atlas=source.convert('RGBA')
        scale=atlas.width//reference_width
        assert scale>=1 and atlas.width==reference_width*scale and atlas.height==397*scale,(path,atlas.size)
        alpha=atlas.getchannel('A')
        assert alpha.crop((0,0,33*scale,33*scale)).getbbox() is not None,path
        assert alpha.crop((0,33*scale,atlas.width,atlas.height)).getbbox() is None,path
        assert alpha.crop((33*scale,0,atlas.width,33*scale)).getbbox() is None,path
for name in retired:
    assert not (root/'Resources/res'/f'{name}.png').exists(),name
print('PASS retired currency absent in reference and scaled/cropped production atlas; blue diamond and archived weapon rows preserved')
