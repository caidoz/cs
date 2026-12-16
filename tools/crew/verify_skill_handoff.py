"""Actual native one-star skill caller; isolated prepared visual fixture."""
from pathlib import Path
import importlib.util,re
ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('native',ROOT/'tools/items/verify_runtime.py')
native=importlib.util.module_from_spec(spec);spec.loader.exec_module(native)
native.EXE=ROOT/'proj.win32/Debug.win32/cs.handoff-preview.exe'
for height in (850,1408):
    folder=f'skill-handoff-{height}'
    dest=ROOT/'output/item-series/runtime'/folder
    account=dest/'debug-handoff-account';account.mkdir(parents=True,exist_ok=True)
    native.run(height,{'CS_CREW_SKILL_SAMPLE':'hero','CS_CREW_SKILL_SAMPLE_STARTER':'1',
        'CS_CREW_SKILL_SAMPLE_TEST':'1','CS_SKILL_HANDOFF_REVIEW':'1',
        'CS_QA_ACCOUNT_PATH':account.as_posix()+'/','CS_DEBUG_LOCAL_SAVE':'1'},
        folder,'DONE crew skill sample',6)
    trace=(dest/'checks.log').read_text(encoding='utf-8')
    assert trace.count('PASS icon handoff precedes native hero action and contacts')==3
    assert 'PASS NPC requests full native hero skill motion' in trace
    rows=re.findall(r'HANDOFF stage=(\d+) age=(\d+) hero_start=(\d+)',trace)
    assert [int(r[0]) for r in rows]==[0,1,2] and all(int(r[1])<int(r[2]) for r in rows)
print('PASS native rise, curved transfer, arrival flash and complete skill action at two viewports')
