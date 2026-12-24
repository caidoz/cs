"""Consolidate completed native presentation audits, including cross-height invariants."""
from pathlib import Path
import argparse
import json

parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('root',type=Path)
args=parser.parse_args()
root=args.root.resolve()
reports={height:json.loads((root/f'complete-{height}/results.json').read_text(encoding='utf-8')) for height in (850,1408)}
for height,report in reports.items():
    assert report['presentation'] and report['height']==height
    assert report['cases']==341 and report['actions']==347 and not report['issues'],(height,report['issues'])
    assert all(row[key]=='1' for row in report['rows'] for key in ('display_ok','timing_ok','camera_ok'))
    assert len({row['direct'] for row in report['rows'] if int(row['direct'])>=0 and row['copy_count']=='1'})==41
    assert len({(row['crew'],row['band']) for row in report['rows'] if int(row['direct'])<0 and row['mixed']=='0' and row['copy_count']=='1'})==192
    assert len({row['crew'] for row in report['rows'] if int(row['direct'])<0 and row['mixed']=='0' and row['copy_count']=='2'})==64
assert reports[850]['exe_sha256']==reports[1408]['exe_sha256']
indexed={height:{(row['captain'],row['case'],row['shot']):row for row in report['rows']} for height,report in reports.items()}
assert indexed[850].keys()==indexed[1408].keys()
differences=[]
for case,short in indexed[850].items():
    tall=indexed[1408][case]
    changed={key:[short[key],tall[key]] for key in ('contacts','damage','rendered_hits','rendered_damage','healing','buff_after','summons_after') if short[key]!=tall[key]}
    if changed:differences.append({'case':case,'values':changed})
result={
    'passed':not differences,
    'exe':reports[850]['exe'],'exe_sha256':reports[850]['exe_sha256'],
    'viewports':[850,1408],'scenarios_per_viewport':341,'actions_per_viewport':347,
    'total_scenarios':682,'total_actions':694,
    'hero_active_skills':41,'companions':64,'companion_star_bands':192,
    'cross_height_actions_compared':len(indexed[850]),'cross_height_differences':differences,
    'target_scope':'Fixed diagnostic target and native normal-combat rendering. Viewport invariance compares the same scenario, not different enemy hitboxes.',
    'timing_scope':'60Hz action timeline, one simulated tick per rendered audit frame; not physical-device frame-rate certification.',
}
(root/'summary.json').write_text(json.dumps(result,ensure_ascii=False,indent=2),encoding='utf-8')
print(json.dumps({key:value for key,value in result.items() if key not in ('exe','exe_sha256')},ensure_ascii=False,indent=2))
assert not differences,'Viewport changed physical contacts or delivered effect; see summary.json'
