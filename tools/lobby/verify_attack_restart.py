"""Compare real Core turns with cold restarts after the production suspend hook."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

root=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',default='cs.qa-attack-restart.exe')
p.add_argument('--account',type=Path,required=True)
p.add_argument('--height',type=int,default=850)
p.add_argument('--label',default='qa-attack-restart')
p.add_argument('--all-boundaries',action='store_true')
p.add_argument('--boundary',choices=('first','gunner','boomerang','counter','cannon','spin','spin-overlap','spin-last'),default='gunner')
p.add_argument('--repeat-suspend',action='store_true',help='Suspend again during the resumed physical attack, then cold restart a second time')
p.add_argument('--audit-existing',action='store_true',help='Validate and summarize already-completed native captures without replaying them')
p.add_argument('--legacy-evidence-layout',action='store_true',help='Only with --audit-existing: read the older shared-label evidence folders')
args=p.parse_args()
assert not args.legacy_evidence_layout or args.audit_existing
case_label=args.label if args.legacy_evidence_layout else args.label+('-all-boundaries' if args.all_boundaries else '-'+args.boundary)+('-repeat-suspend' if args.repeat_suspend else '')
assert not args.repeat_suspend or (not args.all_boundaries and args.boundary in ('gunner','boomerang','cannon'))
assert not args.all_boundaries or args.boundary not in ('cannon','spin','spin-overlap','spin-last')
if args.boundary in ('gunner','boomerang'):
    sys.path.insert(0,str(root/'server/tools'))
    from split_dump import parse
    flags={int(row['flag_idx']):int(row['value']) for table,cols,rows in parse(args.account/'serverdb.dat')[1] if table=='player_flag' for raw in rows for row in [dict(zip(cols,raw.split('\t')))] if int(row['flag_kind'])==15}
    hero=1 if args.boundary=='gunner' else 2
    fragments=sum((flags.get(1+hero*4+i,0)&255)<<(i*8) for i in range(4))
    if flags.get(0)==1 and fragments<100:
        raise SystemExit('INCONCLUSIVE FIXTURE: requested automatic-hero checkpoint requires that hero already acquired in the selected account')
results={}
original_digest=hashlib.sha256((args.account/'serverdb.dat').read_bytes()).hexdigest()
results['_evidence']=dict(exe=args.exe,exe_sha256=hashlib.sha256((root/'proj.win32/Debug.win32'/args.exe).read_bytes()).hexdigest(),source_sha256=original_digest,case_label=case_label,height=args.height,boundary=args.boundary)
def run(mode,source,boundary=None):
    key=mode+('-'+boundary if boundary else '')
    label=case_label+'-'+key
    command=[sys.executable,str(root/'tools/lobby/verify_rail_story.py'),'--exe',args.exe,'--resume-account',str(source),'--attack-restart',mode,'--height',str(args.height),'--label',label,'--timeout','300']
    if boundary:command+=['--attack-boundary',boundary]
    out=root/'output/rail-story'/f'{label}-{args.height}'
    if args.audit_existing:
        output=(out/'driver.log').read_text(encoding='utf-8')
        assert 'Traceback' not in output and 'FAIL' not in output and 'PASS native party presentation preserves' in output,output
    else:
        result=subprocess.run(command,cwd=root,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,encoding='utf-8',errors='replace')
        output=result.stdout
        (out/'driver.log').write_text(output,encoding='utf-8')
        assert result.returncode==0,output
    account=Path(next(line.split('fork: ',1)[1] for line in output.splitlines() if line.startswith('ATTACK RESTART TEST fork: ')))
    trace=(out/'phases.log').read_text(encoding='utf-8')
    records={}
    for record_key in ('prepared','quoted','interrupted','settled'):
        prefix='OBS '+record_key+' attack '
        for line in trace.splitlines():
            if line.startswith(prefix):records[record_key]=line[len(prefix):]
    assert 'OBS attack restart called production NetSuspend hook' in trace,'No production lifecycle checkpoint'
    sys.path.insert(0,str(root/'server/tools'))
    from split_dump import parse
    _,tables=parse(account/'serverdb.dat')
    saved={}
    for table,columns,rows in tables:
        if table!='player_flag':continue
        for row in rows:
            values=dict(zip(columns,row.split('\t')))
            if int(values['flag_kind'])==9:saved[int(values['flag_idx'])]=int(values['value'])
    encoded=[]
    while len(encoded) in saved:encoded.append(chr(saved[len(encoded)]))
    expected=records.get('interrupted',records.get('settled',records.get('prepared')))
    assert ''.join(encoded)==expected,'Persisted attack state differs from the paused Core boundary: '+str(out)
    results[key]=dict(account=str(account),records=records,trace=str(out/'phases.log'))
    if boundary=='cannon':results[key]['single_shell_flight']='OBS cannon restart uses single-shell flight' in trace
    print('PASS actual Core '+key+': '+str(out),flush=True)
    return account,records

prepared,_=run('prepare',args.account)
_,baseline=run('baseline',prepared,args.boundary if args.boundary in ('cannon','spin','spin-overlap','spin-last') else None)
destination=root/'output/rail-story'/f'{case_label}-{args.height}-summary.json'
for boundary in (('first','gunner','boomerang','counter') if args.all_boundaries else (args.boundary,)):
    interrupted,checkpoint=run('checkpoint',prepared,boundary)
    if args.repeat_suspend:interrupted,_=run('recheckpoint',interrupted,boundary)
    _,resumed=run('resume',interrupted,boundary)
    destination.write_text(json.dumps(results,indent=2),encoding='utf-8')
    assert hashlib.sha256((args.account/'serverdb.dat').read_bytes()).hexdigest()==original_digest,'Attack restart QA changes its frozen source'
    assert baseline['quoted']==checkpoint['quoted'],'The two real attacks did not quote the same board/energy/shots'
    assert baseline['settled']==resumed['settled'],'Actual '+boundary+' restart changes settled combat: '+str(destination)
    print('PASS actual '+boundary+' restart preserves full damage, guard, energy, queued allies and one enemy counter',flush=True)
