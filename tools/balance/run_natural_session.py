"""Continuous real Core play on one earned account; no funding or shortened timers.

Explicit consent is a QA fixture. Offline production follows real wall time.
Only actual earned items, currencies and construction receipts may be consumed.
"""
from pathlib import Path
import argparse,hashlib,json,os,shutil,subprocess,sys,time
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',required=True);p.add_argument('--source',type=Path,required=True)
p.add_argument('--seconds',type=int,default=19000);p.add_argument('--height',type=int,default=850)
p.add_argument('--policy',choices=('budget','growth','attack-only'),default='budget')
p.add_argument('--loadout-every',type=int,default=3);p.add_argument('--growth-every',type=int,default=5)
p.add_argument('--continue-defeats',type=int,default=0,help='Retry actual losses, equipping earned gear and constructing affordably; never force a win')
p.add_argument('--free-claims',action='store_true',help='Collect actually claimable free rewards through Core on the same isolated account')
p.add_argument('--build-while-playing',action='store_true',help='Start one real job per visit; complete its unchanged timer while playing combat')
p.add_argument('--merge-every',type=int,default=0,help='Use the actual affordable earned-equipment batch merge every N sorties and after defeats; zero keeps the wear/build-only control')
a=p.parse_args();root=Path(__file__).resolve().parents[2]
assert a.loadout_every>0 and a.growth_every>0 and a.continue_defeats>=0 and a.merge_every>=0
source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
tag=str(time.time_ns());out=root/'output/qa10h-20261208'/f'natural-session-{tag}';out.mkdir()
account=out/'account';shutil.copytree(source,account)
sys.path.insert(0,str(root/'server/tools'));from split_dump import parse
def state():
    _,tables=parse(account/'serverdb.dat');result={};flags={}
    for name,cols,rows in tables:
        if name=='player':result['player']=dict(zip(cols,rows[0].split('\t')))
        if name=='player_flag':
            for row in rows:
                v=dict(zip(cols,row.split('\t')))
                if int(v['flag_kind'])==20:flags[int(v['flag_idx'])]=int(v['value'])
    result['early']={name:sum(flags.get(n*4+b,0)<<(8*b) for b in range(4)) for n,name in enumerate(('version','active_seconds','legacy','region_receipt','last_entry_cost'))}
    return result
initial=state();assert initial['early']['version']==1 and initial['early']['legacy']==0,initial
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env['PYTHONIOENCODING']='utf-8'
began=time.monotonic();rows=[]
def save(status):
    assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
    (out/'summary.json').write_text(json.dumps(dict(status=status,source=str(source.relative_to(root)),source_sha256=digest,account=str(account.relative_to(root)),initial=initial,wall_seconds=time.monotonic()-began,policy=a.policy,loadout_every=a.loadout_every,growth_every=a.growth_every,merge_every=a.merge_every,actual_free_claims=a.free_claims,build_while_playing=a.build_while_playing,funding=False,shortened_timers=False,scope=__doc__,runs=rows),indent=2)+'\n',encoding='utf-8')
def run(kind,index):
    remaining=int(a.seconds-(time.monotonic()-began));assert remaining>30
    timeout=min(2400,remaining);label=f'qa10h-natural-{tag}-{index}-{kind}'
    args=[sys.executable,'tools/lobby/verify_rail_story.py','--exe',a.exe,'--height',str(a.height),'--label',label,'--pointer-boot','--qa-consent','--resume-account',str(account),'--timeout',str(timeout)]
    args+=['--normal','--encounters','15','--play-policy',a.policy,'--difficulty-audit','--region-fragment-audit'] if kind=='combat' else ['--growth','--earned-expansion','--growth-all-affordable'] if kind=='growth' else ['--free-claims','--free-claims-in-place'] if kind=='claims' else ['--menus','--merge'] if kind=='merge' else ['--loadout']
    if kind=='growth' and a.build_while_playing:args+=['--growth-start-only']
    with (out/f'{index}-{kind}.log').open('w',encoding='utf-8') as log:
        proc=subprocess.run(args,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT,timeout=timeout+30)
    trace=root/'output/rail-story'/f'{label}-{a.height}'/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    row=dict(kind=kind,index=index,exit_code=proc.returncode,trace=str(trace.relative_to(root)),state=state(),defeat='OBS first normal encounter lost' in text,failures=[line for line in text.splitlines() if line.startswith('FAIL')]);rows.append(row)
    save('running');print(json.dumps(row),flush=True)
    assert proc.returncode==0 and not row['failures'],row
    return row
save('running')
try:
    run('loadout',0)
    if a.free_claims:
        run('claims',0)
        run('loadout',-1)
    if a.merge_every:
        run('merge',0)
        run('loadout',-2)
    run('growth',0)
    defeats=0
    for index in range(1,501):
        if (out/'stop-requested').exists():save('stopped_requested_at_boundary');break
        if a.seconds-(time.monotonic()-began)<90:break
        result=run('combat',index)
        if result['defeat']:
            defeats+=1
            if defeats>a.continue_defeats:save('stopped_actual_defeat');break
        early=result['state']['early']
        if early['active_seconds']>=14400 and early['last_entry_cost']>0:save('passed_four_hour_paid_boundary');break
        if a.free_claims:run('claims',index)
        merged=a.merge_every and (result['defeat'] or index%a.merge_every==0)
        if merged:run('merge',index)
        if merged or result['defeat'] or index%a.loadout_every==0:run('loadout',index)
        if result['defeat'] or index%a.growth_every==0:run('growth',index)
    else:save('run_limit')
    if json.loads((out/'summary.json').read_text())['status']=='running':save('wall_budget_reached')
except BaseException:
    save('failed_or_interrupted');raise
print(out/'summary.json',flush=True)
