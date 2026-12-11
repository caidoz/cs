"""One-star caller: actual native attack input and full hero skill playback."""
import importlib.util
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('native_review', ROOT/'tools/items/verify_runtime.py')
review = importlib.util.module_from_spec(spec)
spec.loader.exec_module(review)
review.EXE = ROOT/'proj.win32/Debug.win32/cs.exe'
for height in (850, 1408):
    folder = f'starter-hero-skill-{height}'
    review.run(height, {'CS_CREW_SKILL_SAMPLE': 'hero',
                       'CS_CREW_SKILL_SAMPLE_STARTER': '1',
                       'CS_CREW_SKILL_SAMPLE_TEST': '1'},
               folder, 'DONE crew skill sample', 3)
    trace = (ROOT/'output/item-series/runtime'/folder/'checks.log').read_text(encoding='utf-8')
    assert 'recipient=3 ' in trace, trace
    assert 'PASS NPC requests full native hero skill motion' in trace, trace
    assert 'PASS sample resolves each NPC once' in trace, trace
print('PASS one-star native caller through actual attack input at two desktop viewport ratios')
