"""Drive the ruler battle (several enemies, row-aimed cannon) in the real game and capture it."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'items'))
import verify_runtime as r  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
name = sys.argv[sys.argv.index('--exe') + 1] if '--exe' in sys.argv else 'cs.tutorial-review.exe'
r.EXE = ROOT / 'proj.win32/Debug.win32' / name

# castle 0: stone (direct, knockback) · castle 4: mortar (area)
for height in (850, 1408):
    for castle in (0, 4):
        r.run(height, {'CS_FIELD_REVIEW': '1', 'CS_FIELD_STAGE': str(castle)},
              f'field/{height}-castle{castle}', 'DONE field review', 11)
