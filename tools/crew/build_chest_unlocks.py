"""Generate the authored castle unlock requirement for each companion identity."""
import csv
from pathlib import Path

root = Path(__file__).resolve().parents[2]
rows = list(csv.DictReader((root / 'content/crew-chest-unlocks.tsv').open(encoding='utf-8'), delimiter='\t'))
assert [int(r['crew']) for r in rows] == list(range(64))
stages = [int(r['castle_index']) for r in rows]
assert all(0 <= n <= 18 for n in stages)
assert set(stages) == set(range(19))
text = ('#pragma once\n// Generated from content/crew-chest-unlocks.tsv by tools/crew/build_chest_unlocks.py.\n'
        'namespace CrewChestUnlock {\nstatic const unsigned char RequiredCastle[64]={'
        + ','.join(map(str, stages)) + '};\n}\n')
(root / 'Classes/Data/CrewChestUnlocks.h').write_text(text, encoding='utf-8')
print('PASS 64 companion identities / 19 castle stages')
