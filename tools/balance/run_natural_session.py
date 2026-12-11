"""Continuous real Core play on one earned account; no funding or shortened timers.

Explicit consent is a QA fixture. Offline production follows real wall time.
Only actual earned items, currencies and construction receipts may be consumed.
"""
from pathlib import Path
import argparse,hashlib,json,os,shutil,subprocess,sys,time
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--exe',required=True);p.add_argument('--source',type=Path,required=True)
p.add_argument('--seconds',type=int,default=19000);p.add_argument('--height',type=int,default=850)
p.add_argument('--policy',choices=('budget','growth','planned-growth','attack-only'),default='budget',help='Legacy attack-only means formation-first without tactical cannon comparison; ordinary spin/merge fallback remains enabled.')
p.add_argument('--snapshot-combats',action='store_true',help='Preserve the exact owned account before each actual sortie for reproducible policy comparisons')
p.add_argument('--loadout-every',type=int,default=3);p.add_argument('--growth-every',type=int,default=5)
p.add_argument('--continue-defeats',type=int,default=0,help='Retry actual losses, equipping earned gear and constructing affordably; never force a win')
p.add_argument('--free-claims',action='store_true',help='Collect actually claimable free rewards through Core on the same isolated account')
p.add_argument('--build-while-playing',action='store_true',help='Start one real job per visit; complete its unchanged timer while playing combat')
p.add_argument('--merge-every',type=int,default=0,help='Use the actual affordable earned-equipment batch merge every N sorties and after defeats; zero keeps the wear/build-only control')
p.add_argument('--output-root',type=Path,help='Isolated output directory for this QA run')
a=p.parse_args();root=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(root/'tools/lobby'))
from qa_active_clock import now as active_time,wait_active,MODE
assert a.loadout_every>0 and a.growth_every>0 and a.continue_defeats>=0 and a.merge_every>=0
source=a.source.resolve();assert source.is_relative_to(root/'output')
digest=hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()
target=(a.output_root or root/'output/qa10h-20261208').resolve();assert target.is_relative_to(root/'output');target.mkdir(parents=True,exist_ok=True)
exe_path=root/'proj.win32/Debug.win32'/a.exe;exe_sha256=hashlib.sha256(exe_path.read_bytes()).hexdigest()
# An explicitly placed campaign guard pins the candidate between long phases.
# Refuse stale inputs instead of silently switching the requested executable.
guard=target/'required-build.json'
if guard.exists():
    required=json.loads(guard.read_text(encoding='utf8'))
    assert a.exe==required['exe'],'Campaign requested a stale candidate executable; hand off at this safe boundary'
    manifest=json.loads((root/required['manifest']).read_text(encoding='utf8'))
    assert manifest['passed'] and manifest['exe_sha256']==exe_sha256
    assert all(hashlib.sha256((root/p).read_bytes()).hexdigest()==h for p,h in manifest['sources'].items()),'Candidate game sources changed after build'
tag=str(time.time_ns());out=target/f'natural-session-{tag}';out.mkdir()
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
began=active_time();wall_began=time.time();rows=[]
def save(status):
    assert hashlib.sha256((source/'serverdb.dat').read_bytes()).hexdigest()==digest
    (out/'summary.json').write_text(json.dumps(dict(status=status,source=str(source.relative_to(root)),source_sha256=digest,account=str(account.relative_to(root)),initial=initial,exe=a.exe,exe_sha256=exe_sha256,active_seconds=active_time()-began,watchdog_clock=MODE,wall_seconds=time.time()-wall_began,policy=a.policy,loadout_every=a.loadout_every,growth_every=a.growth_every,merge_every=a.merge_every,actual_free_claims=a.free_claims,build_while_playing=a.build_while_playing,snapshot_combats=a.snapshot_combats,funding=False,shortened_timers=False,scope=__doc__,runs=rows),indent=2)+'\n',encoding='utf-8')
def run(kind,index):
    remaining=int(a.seconds-(active_time()-began));assert remaining>30
    timeout=min(2400,remaining);label=f'qa10h-natural-{tag}-{index}-{kind}'
    args=[sys.executable,'tools/lobby/verify_rail_story.py','--exe',a.exe,'--height',str(a.height),'--label',label,'--pointer-boot','--qa-consent','--resume-account',str(account),'--timeout',str(timeout)]
    args+=['--normal','--encounters','15','--play-policy',a.policy,'--difficulty-audit','--region-fragment-audit'] if kind=='combat' else ['--growth','--earned-expansion','--growth-all-affordable'] if kind=='growth' else ['--free-claims','--free-claims-in-place'] if kind=='claims' else ['--menus','--merge'] if kind=='merge' else ['--loadout']
    if kind=='growth' and a.build_while_playing:args+=['--growth-start-only']
    before_account=None
    if kind=='combat' and a.snapshot_combats:
        before_account=out/f'before-{index}-combat'
        assert not before_account.exists()
        shutil.copytree(account,before_account)
    with (out/f'{index}-{kind}.log').open('w',encoding='utf-8') as log:
        proc=subprocess.Popen(args,cwd=root,env=env,stdout=log,stderr=subprocess.STDOUT)
        try:code=wait_active(proc,timeout+30)
        finally:
            if proc.poll() is None:subprocess.run(['taskkill','/PID',str(proc.pid),'/T','/F'],capture_output=True)
    trace=root/'output/rail-story'/f'{label}-{a.height}'/'phases.log';text=trace.read_text(encoding='utf-8') if trace.exists() else ''
    row=dict(kind=kind,index=index,exit_code=code,trace=str(trace.relative_to(root)),state=state(),defeat='OBS first normal encounter lost' in text,failures=[line for line in text.splitlines() if line.startswith('FAIL')]);rows.append(row)
    if before_account:
        row['before_account']=str(before_account.relative_to(root))
        row['before_sha256']=hashlib.sha256((before_account/'serverdb.dat').read_bytes()).hexdigest()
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
        if a.seconds-(active_time()-began)<90:break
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
