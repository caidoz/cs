"""Prevent restoration of the retired chest-to-bottom-menu animation."""
from pathlib import Path

root=Path(__file__).resolve().parents[2]
retired=('GACHA_DEPTH_FLYTOBAR','GACHA_REWARD_CARD_ANIM','gachaRewardCardAnim',
         'flyToBarFrame','movingToBar','arrivedBar','barTargetZoom','GachaBackdropDraw')
errors=[]
for path in (root/'Classes').rglob('*'):
    if path.suffix not in ('.cpp','.h','.inc'):continue
    text=path.read_text(encoding='utf-8')
    for name in retired:
        if name in text:errors.append(f'{path.relative_to(root)}: retired {name}')
if errors:raise SystemExit('\n'.join(errors))
print('PASS no retired chest/menu flight states or renderers in Classes')
