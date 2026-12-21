"""Targeted native combat feedback checks; never resume the F2P campaign."""
from pathlib import Path
import importlib.util
import argparse
import time
import json

ROOT=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('native',ROOT/'tools/items/verify_runtime.py')
native=importlib.util.module_from_spec(spec);spec.loader.exec_module(native)
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='proj.win32/Debug.win32/cs.exe')
args=parser.parse_args();native.EXE=(ROOT/args.exe).resolve()
run_id=str(time.time_ns());results=[]
for height in (850,1408):
    for case in ('handoff','zero'):
        folder=f'combat-focus-{run_id}-{case}-{height}'
        dest=ROOT/'output/item-series/runtime'/folder
        account=dest/'account';account.mkdir(parents=True)
        flags={'CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
        if case=='handoff':
            flags.update(CS_CREW_SKILL_SAMPLE='hero',CS_CREW_SKILL_SAMPLE_STARTER='1',
                         CS_CREW_SKILL_SAMPLE_TEST='1',CS_SKILL_HANDOFF_REVIEW='1',CS_SKILL_TITLE_REVIEW='1')
            done='DONE crew skill sample';captures=9
        else:
            flags.update(CS_COMBAT_TEXT_REVIEW='1',CS_COMBAT_ZERO_REVIEW='1')
            done='DONE combat text sprite review';captures=7
        native.run(height,flags,folder,done,captures)
        trace=(dest/'checks.log').read_text(encoding='utf-8')
        if case=='handoff':
            assert trace.count('PASS icon handoff precedes native hero action and contacts')==3
            for check in ('skill title enters at actual hero activation','skill title holds briefly',
                          'skill title expires independently of native action'):
                assert 'PASS '+check in trace,check
        else:
            assert 'PASS stat sprite feed preserves combat model and ownership' in trace
        results.append({'height':height,'case':case,'path':str(dest.relative_to(ROOT)),'captures':captures})
summary=ROOT/'output/combat-focus-targeted-20261221.json'
summary.write_text(json.dumps(results,indent=2),encoding='utf-8')
print('PASS targeted native handoff, transient skill titles and zero support at both heights',flush=True)
print(summary,flush=True)
