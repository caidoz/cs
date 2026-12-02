"""Reject obsolete hero names in displayed C++ strings, ignoring comments and IDs."""
from pathlib import Path
import re

root = Path(__file__).resolve().parents[2]
tokens = re.compile(r'//[^\n]*|/\*[\s\S]*?\*/|"(?:[^"\\]|\\.)*"')
errors = []
for path in (root / 'Classes').rglob('*'):
    if path.suffix not in ('.h', '.cpp', '.inc'):
        continue
    source = path.read_text(encoding='utf-8-sig')
    for token in tokens.finditer(source):
        if not token[0].startswith('"'):
            continue
        if any(name in token[0] for name in ('로빈', '디아나', '다이애나', '맥스')):
            errors.append(f'{path.relative_to(root)}:{source[:token.start()].count(chr(10))+1}: {token[0]}')
assert not errors, '\n'.join(errors)
for file in ('EquipmentMenuV2.inc', 'GameDetailSheet.inc', 'ProgressionRuntime.inc',
             'ShopRuntime.inc', 'MergeBossRaid.inc', 'MergeBossRaidShop.inc'):
    assert 'HeroDisplayName(' in (root / 'Classes' / file).read_text(encoding='utf-8-sig'), file
print('PASS canonical hero display names across menus, products, tooltips and text tables')
