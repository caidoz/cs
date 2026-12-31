"""User-authorized native F2P balance iterations; every tuning change starts anew.

Only authored ordinary HP/attack percentages are adjusted. Original boss 5x,
calendar, rewards, account receipts and actual Core input remain authoritative.
"""
from pathlib import Path
import argparse,datetime,hashlib,json,os,re,shutil,subprocess,sys,time
ROOT=Path(__file__).resolve().parents[2]
CONFIG=ROOT/'content/adventure-encounter-tuning.json'
MSBUILD=r'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe'

def now():return datetime.datetime.now(datetime.timezone.utc).isoformat()
def read(p,default=None):
    try:return json.loads(p.read_text(encoding='utf-8'))
    except (OSError,ValueError):return default
def write(p,value):
    temp=p.with_suffix(p.suffix+'.tmp');temp.write_text(json.dumps(value,ensure_ascii=False,indent=2)+'\n',encoding='utf-8');os.replace(temp,p)
def fields(line):return {k:int(v) for k,v in re.findall(r'(\w+)=(-?\d+)',line)}
def evidence(state):
    stages={};growth=0
    for phase in state.get('phases',[]):
        if phase.get('status')!='complete':continue
        folder=ROOT/phase['path'];before=read(folder/'before.json',{});after=read(folder/'after.json',{})
        try:lines=(folder/'phases.log').read_text(encoding='utf-8',errors='replace').splitlines()
        except OSError:continue
        if phase['kind'] in ('growth','merge'):
            def hero_levels(s):return sum(int(x.get('lv',x.get('level',0))) for x in s.get('heroes',[]))
            growth+=hero_levels(after)>hero_levels(before) or any('PASS earned inventory merge matches quoted costs and complete sequential outputs' in line for line in lines)
        stats=None;plan=None
        for line in lines:
            if line.startswith('BALANCE_ENCOUNTER '):stats=fields(line)
            elif line.startswith('BALANCE_PLAN '):plan=fields(line)
        if not stats or not plan:continue
        stage=plan['campaign']+1;entry=stages.setdefault(stage,dict(wins=0,losses=0,bosses=[],difficulty=plan['difficulty'],growth_at_first=growth))
        entry['wins']+=stats.get('won',0);entry['losses']+=stats.get('lost',0);entry['growth_events']=growth-entry['growth_at_first']
        if plan['boss_mask'] and stats.get('won'):
            victory=next((fields(x) for x in lines if x.startswith('OBS normal victory ')),{})
            actions=sum(victory.get(k,0) for k in ('attacks','cannon'))
            if actions:entry['bosses'].append(dict(wave=plan['wave'],actions=actions,hp=stats['hp'],max_hp=stats['max_hp']))
    return stages

def proposal(stages):
    tuning=read(CONFIG,{})
    for stage,entry in sorted(stages.items()):
        current=tuning.get('stage_overrides',{}).get(str(stage),{'health_pct':100,'attack_pct':100})
        if entry['losses']>=(5 if stage<=5 else 20) and entry.get('growth_events',0)>=3 and (current['health_pct']>35 or current['attack_pct']>35):
            return stage,85,85,'actual repeated defeats despite at least three observed growth events'
        bosses=entry['bosses']
        if stage>5 and (current['health_pct']<500 or current['attack_pct']<400) and entry['difficulty']==1 and len(bosses)>=3 and all(b['actions']<=1 and b['hp']==b['max_hp'] for b in bosses[-3:]):
            return stage,115,108,'three hard-stage bosses defeated in one action without HP loss'
    return None

def main():
    p=argparse.ArgumentParser();p.add_argument('--output',type=Path,required=True);p.add_argument('--initial-manifest',type=Path);p.add_argument('--skip-normal-build',action='store_true');p.add_argument('--resume-campaign',type=Path,help='Same-account QA-only repair; requires an internal review STOP, never a user STOP');a=p.parse_args()
    out=a.output.resolve();assert out.is_relative_to(ROOT/'output/balance');out.mkdir(parents=True,exist_ok=True)
    stop=out/'STOP';status=out/'supervisor.json';assert not stop.exists(),'Preserve an explicit STOP; new authorization is required'
    session=out.name;iteration=1;initial=a.initial_manifest;previous=read(status,{})
    assert not previous,'Existing balance sessions are never silently reset'
    meta=dict(pid=os.getpid(),session=session,started_utc=now(),cash=False,ads=False,funding=False,realtime=True,reset_on_balance_change=True)
    own='OWNED BALANCE REVISION: '
    child=None;campaign=None;reference=None
    def report(mode,**extra):write(status,{**meta,'status':mode,'iteration':iteration,'campaign':str(campaign) if campaign else None,'updated_utc':now(),**extra})
    def stopped():return stop.exists() or (campaign is not None and (campaign/'STOP').exists() and not (campaign/'STOP').read_text(encoding='utf-8').startswith(own))
    def command(args,log,env=None):
        report('building_or_validating',command=args[0],log=str(log))
        si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
        with log.open('w',encoding='utf-8') as f:
            proc=subprocess.Popen(args,cwd=ROOT,env=env,stdout=f,stderr=subprocess.STDOUT,startupinfo=si)
            while proc.poll() is None:
                if stopped():report('stop_requested_during_build',log=str(log))
                time.sleep(1)
        if proc.returncode:raise RuntimeError('Validation/build failed; retained '+str(log))
    while not stopped():
        revision=out/f'revision-{iteration:03d}';revision.mkdir(exist_ok=False)
        shutil.copy2(CONFIG,revision/'tuning.json');shutil.copy2(ROOT/'content/adventure-encounters.json',revision/'encounters.json')
        if initial:
            manifest=initial.resolve();initial=None
        else:
            env=os.environ.copy();env.update(F2P_QA_TARGET=f'cs.variable-{session}-r{iteration:03d}',F2P_QA_BUILD_DIR=str((revision/'qa-build').relative_to(ROOT)),F2P_QA_OBJECT_DIR=str((out/'qa-obj').relative_to(ROOT)))
            command([sys.executable,'tools/balance/build_f2p_native.py'],revision/'qa-build.stdout.log',env)
            manifest=revision/'qa-build/build.json'
        build=read(manifest);assert build and build['passed']
        for n,h in {**build['sources'],**build['qa_sources'],**build['runtime_dependencies'],build['exe']:build['exe_sha256']}.items():assert hashlib.sha256((ROOT/n).read_bytes()).hexdigest()==h,n
        reference={**build['sources'],**build['qa_sources']}
        shutil.copy2(manifest,revision/'reviewed-build.json')
        if not a.skip_normal_build or iteration>1:
            normal=f'cs.variable-normal-{session}-r{iteration:03d}'
            command([MSBUILD,'proj.win32/cs.vcxproj','/p:Configuration=Release','/p:Platform=Win32','/p:NativeQaBuild=true','/p:BuildProjectReferences=false','/p:PreBuildEventUseInBuild=false','/p:PreviewTargetName='+normal,'/m:2','/v:minimal'],revision/'normal-build.log')
            binary=ROOT/'proj.win32/Release.win32'/(normal+'.exe')
            target=binary.with_name('cs.exe')
            if not (revision/'previous-normal.exe').exists() and target.exists():shutil.copy2(target,revision/'previous-normal.exe')
            try:shutil.copy2(binary,target);installed=True
            except PermissionError:installed=False
            write(revision/'normal-build.json',dict(exe=str(binary.relative_to(ROOT)),sha256=hashlib.sha256(binary.read_bytes()).hexdigest(),installed=installed))
        if stopped():break
        if iteration==1 and a.resume_campaign:
            campaign=a.resume_campaign.resolve();assert campaign.is_relative_to(ROOT/'output/rail-story') and (campaign/'state.json').exists()
            halt=campaign/'STOP';assert halt.exists() and halt.read_text(encoding='utf-8-sig').startswith('INTERNAL QA REVIEW:'),'Never clear a user STOP'
            halt.rename(revision/'resumed-internal-qa-stop.txt')
        else:
            campaign=ROOT/'output/rail-story'/f'f2p-native-reset-{session}-r{iteration:03d}'
            assert not campaign.exists(),'Never overwrite a previous account'
        report('starting_fresh_native_account',build_manifest=str(manifest))
        si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
        with (revision/'native-supervisor.log').open('w',encoding='utf-8') as f:
            child=subprocess.Popen([sys.executable,'tools/balance/run_continuous_f2p.py','--output',str(campaign),'--build-manifest',str(manifest),'--height','1408','--realtime','--adventure-only','--verified-only'],cwd=ROOT,stdout=f,stderr=subprocess.STDOUT,startupinfo=si)
        decision=None
        while child.poll() is None and not stopped():
            state=read(campaign/'state.json',{});stages=evidence(state);write(out/'scenario.json',dict(iteration=iteration,campaign=str(campaign),stages=stages,observed_utc=now()))
            report('running_visible_native',build_manifest=str(manifest),supervisor_pid=child.pid,stage_evidence=stages)
            decision=proposal(stages)
            if decision:
                (campaign/'STOP').write_text(own+str(decision)+'\n',encoding='utf-8');break
            time.sleep(5)
        if stopped():
            if campaign and not (campaign/'STOP').exists():(campaign/'STOP').write_text('USER STOP propagated from balance supervisor\n',encoding='utf-8')
            while child.poll() is None:time.sleep(1)
            break
        if not decision:
            report('native_supervisor_exited_without_tuning',exit_code=child.poll());return
        report('waiting_for_safe_phase_stop',decision=decision)
        while child.poll() is None and not stopped():time.sleep(1)
        if stopped():break
        allowed={'Classes\\Data\\AdventureEncounters.h','content/adventure-encounter-tuning.json','content/adventure-encounters.json'}
        unexpected=[n for n,h in reference.items() if n not in allowed and hashlib.sha256((ROOT/n).read_bytes()).hexdigest()!=h]
        if unexpected:raise RuntimeError('External source edits require review: '+str(unexpected))
        stage,hp,attack,reason=decision;cfg=read(CONFIG);old=cfg['stage_overrides'].get(str(stage),{'health_pct':100,'attack_pct':100})
        new={'health_pct':max(35,min(500,round(old['health_pct']*hp/100))),'attack_pct':max(35,min(400,round(old['attack_pct']*attack/100)))}
        if old==new:report('tuning_bounds_reached',decision=decision);return
        cfg['stage_overrides'][str(stage)]=new;cfg['revision']+=1;write(CONFIG,cfg)
        write(revision/'adjustment.json',dict(stage=stage,reason=reason,before=old,after=new,previous_account_retained=str(campaign),restart_from_beginning=True))
        command([sys.executable,'tools/balance/build_adventure_encounters.py'],revision/'regenerate.log')
        test_command=revision/'model-tests.cmd'
        test_command.write_text('@echo off\ncall "C:\\Program Files\\Microsoft Visual Studio\\2022\\Community\\VC\\Auxiliary\\Build\\vcvars32.bat" >nul\nif errorlevel 1 exit /b %errorlevel%\ncl /nologo /utf-8 /O2 /EHsc /std:c++17 tools\\balance\\variable_encounter_tests.cpp /Fe:output\\variable_encounter_tests.exe /Fo:output\\variable_encounter_tests.obj\nif errorlevel 1 exit /b %errorlevel%\noutput\\variable_encounter_tests.exe\n',encoding='utf-8')
        command(['cmd','/d','/c',str(test_command)],revision/'model-tests.log')
        iteration+=1;campaign=None
    report('stopped_by_user')
if __name__=='__main__':
    try:main()
    except Exception as exc:
        try:
            root=Path(sys.argv[sys.argv.index('--output')+1]).resolve();status=root/'supervisor.json';meta=read(status,{})
            if meta.get('campaign'):
                halt=Path(meta['campaign'])/'STOP'
                if halt.parent.exists() and not halt.exists():halt.write_text('REVIEW REQUIRED: '+str(exc)+'\n',encoding='utf-8')
            if root.exists():write(status,{**meta,'status':'blocked_for_review','error':str(exc),'updated_utc':now()})
        except Exception:pass
        print('STOPPED: '+str(exc),file=sys.stderr,flush=True);raise
