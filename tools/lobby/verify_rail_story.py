"""Drive the opening story and all real onboarding actions in the native game."""
import argparse, os, subprocess, time, sys, json, shutil, hashlib, re, copy, struct
import urllib.parse
from pathlib import Path
from PIL import Image
from qa_active_clock import now as active_time,wait_active

p = argparse.ArgumentParser()
p.add_argument('--exe', default='cs.opening-cast.exe')
p.add_argument('--height', type=int, default=850)
p.add_argument('--legacy', action='store_true')
p.add_argument('--opening-only', action='store_true')
p.add_argument('--normal', action='store_true')
p.add_argument('--inspect-paid-turret-completion',action='store_true',help='Only with inspect/resume: validate one real elapsed paid turret receipt and permit only its exact level delta; all other ownership remains strict')
p.add_argument('--difficulty-audit',action='store_true',help='Compare actual enemy HP to physical captain-owned crew, excluding merge-only future tiers')
p.add_argument('--region-fragment-audit',action='store_true',help='Record naturally earned regional fragment receipt and actual grant at the real clear boundary')
p.add_argument('--server-url',help='Actual QA Go/MariaDB server bound to loopback; keeps authenticated bootstrap intact')
p.add_argument('--play-policy',choices=('budget','growth','planned-growth','attack-only'),default='budget',help='QA inputs; planned-growth requires its QA overlay. Legacy attack-only skips tactical cannon comparison but retains ordinary supply spins, visible merges and empty-board cannon fallback; it is not literal only-attack.')
p.add_argument('--combat-seed',type=int,help='Repeatable combat RNG for named isolated cannon-comparison forks only; never changes rewards or owned inventory')
p.add_argument('--merge-power-audit',action='store_true',help='Trace-only mergeprobe overlay on an isolated replay; not an approved balance candidate')
p.add_argument('--marathon',action='store_true',help='Isolated endpoint fixture; funded gear/materials and shortened paid construction receipts, never normal pacing evidence')
p.add_argument('--replay-current',action='store_true',help='Replay this castle once through real inputs when resuming an endpoint route after a content fix')
p.add_argument('--party-probe',action='store_true',help='Isolated dummy target: verify actual native projectile contacts and exact damage, never real boss/balance evidence')
p.add_argument('--party-target-npc',type=int,help='Specific native NPC in a labeled region-7 final-wave projectile fixture; requires --party-probe')
p.add_argument('--party-authored-hitbox',action='store_true',help='Compatibility flag: authored rail-boss CMF collision bounds are now the default')
p.add_argument('--raid-party',action='store_true',help='Actual Core raid entry/suspend/resume checks on an isolated fork')
p.add_argument('--raid-auto',action='store_true',help='Toggle real raid auto with Core input and check purchase/off/pause behavior')
p.add_argument('--raid-spacing',action='store_true',help='Check rear spacing and native ranged contacts during real raid combat')
p.add_argument('--raid-victory',action='store_true',help='Actual raid combat and existing proof reward reveal; requires --raid-party')
p.add_argument('--raid-crash-reward',action='store_true',help='Terminate immediately after the actual raid reward grant without suspend or an extra checkpoint')
p.add_argument('--free-claims',action='store_true',help='Collect actually claimable daily/attendance/pass rewards through Core in an isolated fork')
p.add_argument('--free-claims-framed',action='store_true',help='Separate actual pass pointer down/move/release across rendered frames')
p.add_argument('--free-claim-return-probe',action='store_true',help='After a real pass chest, require the very first framed popup-close gesture to work')
p.add_argument('--free-claims-cancel',action='store_true',help='Exercise actual Core cancellation while the claimed pass chest owns input')
p.add_argument('--free-claims-in-place',action='store_true',help='Keep actual free claims in this named natural-session QA account instead of another fork')
p.add_argument('--attack-restart',choices=('prepare','baseline','checkpoint','recheckpoint','resume'),help='Actual Core turn/checkpoint capture on a frozen QA fork')
p.add_argument('--attack-boundary',choices=('first','gunner','boomerang','counter','cannon','spin','spin-overlap','spin-last'),default='gunner')
p.add_argument('--cannon',action='store_true')
p.add_argument('--repeat-cannon',action='store_true',help='QA policy: use the actual cannon on subsequent turns while battle energy permits')
p.add_argument('--resume-account', type=Path)
p.add_argument('--encounters',type=int,default=1)
p.add_argument('--lose',action='store_true')
p.add_argument('--timeout',type=int,default=180)
p.add_argument('--label',default='')
p.add_argument('--menus',action='store_true')
p.add_argument('--settings',action='store_true',help='Real Core settings controls and all locale choices; use an isolated copied account')
p.add_argument('--localization',action='store_true',help='Real Core language selection and four read-only menu pages in all 12 locales')
p.add_argument('--grid-catalog',action='store_true',help='Read-only real Core package scrolling and all four grid stage previews; use a disposable earned account')
p.add_argument('--scroll-probe',action='store_true',help='Actual short Core scroll gesture and measured release inertia; use a disposable earned account')
p.add_argument('--grid-language',type=int,choices=range(12),help='Select this locale through actual Core settings before --grid-catalog')
p.add_argument('--pointer-boot',action='store_true',help='Select guest login through actual Core callbacks on an isolated QA account')
p.add_argument('--qa-consent',action='store_true',help='Explicit consent fixture in the isolated output account; does not test the real consent UI')
p.add_argument('--nickname-flow',action='store_true',help='Actual pre-departure nickname UI against an isolated loopback server; seed TakenHero on a separate QA account')
p.add_argument('--nickname-later',action='store_true',help='Retired: naming is mandatory; this option reports an error')
p.add_argument('--loadout',action='store_true',help='Equip genuinely owned stronger gear in every slot through actual Core details and visible scrolling')
p.add_argument('--inspect',action='store_true')
p.add_argument('--decline-region',action='store_true',help='Discard an already-paid completed-region presentation through real Core input')
p.add_argument('--merge',action='store_true')
p.add_argument('--chest-economy',action='store_true')
p.add_argument('--economic-boundaries',action='store_true')
p.add_argument('--debug-cap-buys',action='store_true',help='Historical pre-fix overflow repro; current builds use --economic-boundaries')
p.add_argument('--verify-reward-quantity',action='store_true',help='Compatibility with older executables; current purchase audits always verify quantity')
p.add_argument('--growth',action='store_true')
p.add_argument('--growth-all-affordable',action='store_true',help='Continue real construction until costs become unaffordable; no funding or timer changes')
p.add_argument('--growth-start-only',action='store_true',help='Start one affordable paid job or preserve its existing real deadline, then continue actual play')
p.add_argument('--expedition',action='store_true',help='Spend actual earned entry energy on one quoted expedition and inspect/scroll its real rewards')
p.add_argument('--earned-expansion',action='store_true',help='Allow an affordable eligible expansion using only existing earned assets and its real timer')
p.add_argument('--debug-expansion',action='store_true')
p.add_argument('--resume-expansion',action='store_true')
p.add_argument('--salvage',action='store_true')
p.add_argument('--equipment-crash',choices=('salvage','enhance'),help='Immediate termination after an actual earned equipment transaction')
p.add_argument('--salvage-preview',action='store_true')
p.add_argument('--checkpoint-start',action='store_true')
p.add_argument('--checkpoint-construction',action='store_true',help='Stop immediately after an actual paid construction checkpoint; requires --growth')
p.add_argument('--checkpoint-combat',action='store_true')
p.add_argument('--checkpoint-wave',type=int,choices=range(15),help='Pause through Core on this actual encounter before another action; requires --checkpoint-combat')
p.add_argument('--checkpoint-reward',action='store_true')
p.add_argument('--reward-boundary',choices=('closed','opening','card','summary'),default='closed',help='Real reward animation boundary before forced termination')
p.add_argument('--crash-checkpoint',action='store_true',help='Terminate immediately at a real pending reward checkpoint, without suspend or save wait')
p.add_argument('--suspend-checkpoint',action='store_true',help='Exercise production suspend hooks at the actual reward boundary before cold restart')
p.add_argument('--resume-reward',type=Path)
p.add_argument('--expect-combat',type=Path)
p.add_argument('--resume-opening',type=Path)
p.add_argument('--fork-account',action='store_true',help='Run an offline normal-combat check on a copy and require the supplied QA profile to remain unchanged')
p.add_argument('--validate-existing',type=Path,help='Read-only validation of a completed fresh native trace, without creating or resetting an account')
args = p.parse_args()

def validate_fresh_trace(result, legacy=False):
    assert 'FAIL' not in result and 'DONE rail story review' in result
    # Warning is the sole captured notice now. Equipment, facility and shop
    # lessons use actual actionable focus; their old notice count is obsolete.
    assert result.count('PASS gameplay guide keeps normal camera without NPC') == 1
    assert 'PASS gameplay guide finishes without conversation camera or NPC' in result
    assert 'PASS first guide starts real preparation through Core pointer' in result
    assert 'PASS real equip room upgrade free chest and story persistence' in result
    assert result.count('PASS synopsis precedes lobby controls') == 3
    assert 'PASS only captain disembarks before gameplay guide' in result
    assert 'PASS actual free chest reminder acknowledgement precedes back practice' in result
    assert 'PASS completed starter receipt cannot recruit twice' in result
    if legacy:
        assert 'PASS existing account starts synopsis on first lobby without losing progress' in result
        assert 'PASS migrated opening persists across account reload' in result
    else:
        assert 'PASS first monster chest contains exactly three entries including gold and glove' in result

if args.validate_existing:
    review_root = Path(__file__).resolve().parents[2]
    folder = args.validate_existing.resolve()
    assert folder.is_relative_to(review_root/'output')
    source = folder/'phases.log'
    native_trace = source.read_text(encoding='utf-8')
    validate_fresh_trace(native_trace, args.legacy)
    for name in ('story-01.png','story-02.png','story-03.png','opening-parked.png','opening-disembark.png'):
        with Image.open(folder/name) as image:
            assert image.size == (640,args.height)
            image.verify()
    (folder/'validation.json').write_text(json.dumps(dict(passed=True,read_only_revalidation=True,
        height=args.height,native_trace_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),
        checks=native_trace.splitlines()),ensure_ascii=False,indent=2),encoding='utf-8')
    print('PASS completed native fresh onboarding trace; no account reset or further actions',flush=True)
    sys.exit(0)
assert args.grid_language is None or args.grid_catalog
assert not args.growth_all_affordable or (args.growth and not args.debug_expansion)
assert not args.growth_start_only or (args.growth and not args.debug_expansion)
assert not args.checkpoint_construction or args.growth
assert not args.free_claims_in_place or (args.free_claims and args.resume_account and args.resume_account.resolve().parent.name.startswith('natural-session-'))
assert not args.free_claims_framed or args.free_claims
assert not args.free_claim_return_probe or args.free_claims_framed
assert not args.free_claims_cancel or args.free_claim_return_probe
if args.nickname_later:p.error('Nickname registration is mandatory; use --nickname-flow without --nickname-later')
assert args.party_target_npc is None or args.party_probe
assert not args.party_authored_hitbox or args.party_probe
assert args.checkpoint_wave is None or args.checkpoint_combat
assert not args.crash_checkpoint or args.checkpoint_reward
assert not args.suspend_checkpoint or (args.checkpoint_reward and not args.crash_checkpoint)
root = Path(__file__).resolve().parents[2]
assert not args.label or all(c.isalnum() or c=='-' for c in args.label)
out = root / 'output/rail-story' / ((args.label+'-' if args.label else 'resume-' if args.resume_account else 'legacy-' if args.legacy else '')+str(args.height))
out.mkdir(parents=True, exist_ok=True)
if args.resume_account or args.resume_opening:
    account=(args.resume_account or args.resume_opening).resolve()
    assert account.is_relative_to(root/'output') and (account/'serverdb.dat').is_file(), 'QA resumes only isolated output accounts'
else:
    account=out/('account-'+str(time.time_ns()))
    account.mkdir()
normal_fork_source=None
normal_fork_digest=None
if args.fork_account:
    assert args.normal and args.resume_account and not args.server_url
    assert not any((args.party_probe,args.raid_party,args.free_claims,args.attack_restart,args.marathon,args.debug_expansion))
    normal_fork_source=account
    normal_fork_digest=hashlib.sha256((account/'serverdb.dat').read_bytes()).hexdigest()
    account=out/('debug-normal-account-'+str(time.time_ns()))
    shutil.copytree(normal_fork_source,account)
    (out/'normal-fork-source.json').write_text(json.dumps(dict(source=str(normal_fork_source),source_sha256=normal_fork_digest,copy=str(account)),indent=2),encoding='utf8')
    print('NORMAL TEST isolated fork: '+str(account),flush=True)
trace = out / 'phases.log'
if args.qa_consent:
    assert account.is_relative_to(root/'output')
    (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
if args.localization:
    shipped=root/'proj.win32/Debug.win32/Resources/locales/game.tsv'
    source=root/'content/locales/game.tsv'
    assert shipped.read_bytes()==source.read_bytes(),'Native executable has a stale game language pack'
    (out/'runtime-catalog.json').write_text(json.dumps(dict(path=str(shipped),sha256=hashlib.sha256(shipped.read_bytes()).hexdigest(),bytes=shipped.stat().st_size),indent=2),encoding='utf-8')
if args.server_url:
    parsed=urllib.parse.urlsplit(args.server_url)
    assert parsed.scheme=='http' and parsed.hostname=='127.0.0.1' and parsed.port and parsed.path in ('','/') and not parsed.username
    args.server_url=args.server_url.rstrip('/')
    assert not any((args.party_probe,args.raid_party,args.attack_restart,args.marathon,args.debug_expansion,args.economic_boundaries,args.debug_cap_buys,args.legacy)), 'Synthetic/forked fixtures must not share a live QA cloud account'
    origin=account/'qa-server-origin.json'
    if args.resume_account or args.resume_opening:
        assert origin.exists() and json.loads(origin.read_text())['url']==args.server_url,'Online resume requires this isolated server account origin'
    else:
        origin.write_text(json.dumps(dict(url=args.server_url)),encoding='utf-8')
        (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
    print('ONLINE QA account: '+str(account),flush=True)
if args.party_probe or args.raid_party or args.free_claims or args.attack_restart:
    assert args.resume_account and not args.marathon
    source_account=account
    if args.free_claims and not args.server_url and not args.free_claims_in_place:
        source_digest=hashlib.sha256((source_account/'serverdb.dat').read_bytes()).hexdigest()
    if args.server_url or args.free_claims_in_place:
        print(('ONLINE CLAIM TEST uses current isolated cloud account: ' if args.server_url else 'LOCAL CLAIM TEST uses current isolated natural-session account: ')+str(account),flush=True)
    else:
        account=out/('debug-party-account-'+str(time.time_ns()))
        shutil.copytree(source_account,account)
        print(('ATTACK RESTART TEST' if args.attack_restart else 'PROJECTILE FIXTURE' if args.party_probe else 'FREE CLAIM TEST' if args.free_claims else 'RAID PARTY TEST')+' fork: '+str(account),flush=True)
if args.marathon:
    assert args.resume_account, 'Marathon requires an earned QA source and always forks it'
    source_account=account
    account=out/('debug-account-marathon-'+str(time.time_ns()))
    shutil.copytree(source_account,account)
    (out/'marathon-source.txt').write_text(str(source_account),encoding='utf-8')
    (out/'marathon-source-sha256.txt').write_text(hashlib.sha256((source_account/'serverdb.dat').read_bytes()).hexdigest(),encoding='utf-8')
    args.normal=True
    args.encounters=15
    print('ENDPOINT FIXTURE fork: '+str(account),flush=True)
if args.debug_expansion:
    assert args.growth and args.resume_account, 'Debug funding requires a fork of an existing QA account'
    source_account=account
    source_digest=hashlib.sha256((source_account/'serverdb.dat').read_bytes()).hexdigest()
    account=out/('debug-account-'+str(time.time_ns()))
    shutil.copytree(source_account,account)
    (out/'debug-source.txt').write_text(str(source_account),encoding='utf-8')
    (out/'debug-source-sha256.txt').write_text(source_digest,encoding='utf-8')
    print('DEBUG funded fork: '+str(account),flush=True)
trace.write_text('')
if args.nickname_flow:(out/'nickname-flow.log').write_text('',encoding='utf-8')

def ownership_snapshot():
    # Reuse the protocol validator; compare real persisted assets, excluding
    # naturally advancing clocks, admission energy and revision metadata.
    sys.path.insert(0,str(root/'server/tools'))
    from split_dump import parse
    _, tables=parse(account/'serverdb.dat')
    result={}
    by_name={name:(cols,rows) for name,cols,rows in tables}
    def account_values(cols,rows):
        # An isolated guest fork may acquire a new transport user ID on boot.
        # Keep every owned value and physical identity; exclude only that binding.
        return sorted('\t'.join(v for col,v in zip(cols,row.split('\t')) if col!='user_id') for row in rows)
    if 'inventory' in by_name:
        cols,rows=by_name['inventory']
        items={row.split('\t')[cols.index('item_uid')]:dict(zip(cols,row.split('\t'))) for row in rows}
        for item in items.values():
            item.pop('item_uid');item.pop('user_id',None)
            item.pop('source_slot',None)  # Server transport binding is not ownership.
            item['options']=[];item['sockets']=[]
        for table,key in (('inventory_option','options'),('inventory_socket','sockets')):
            if table not in by_name:continue
            fields,entries=by_name[table]
            for entry in entries:
                values=dict(zip(fields,entry.split('\t')));uid=values.pop('item_uid')
                assert uid in items, 'Orphan persisted inventory metadata'
                items[uid][key].append(values)
        for item in items.values():
            for key in ('options','sockets'):item[key].sort(key=lambda value:json.dumps(value,sort_keys=True))
        # item_uid is a serialized slot address. Loading compacts empty slots;
        # join metadata first, then compare physical identities and full values.
        result['inventory']=sorted(json.dumps(item,sort_keys=True) for item in items.values())
    for name,cols,rows in tables:
        if name in ('hero_equip','hero_skill','crew_slot'):
            result[name]=account_values(cols,rows)
        elif name=='player':
            fields=dict(zip(cols,rows[0].split('\t')))
            result[name]={k:fields[k] for k in ('lv','exps','gold','medal','star','hammer','coin','castle','stage')}
        elif name=='player_flag':
            kind=cols.index('flag_kind')
            result[name]=account_values(cols,[row for row in rows if int(row.split('\t')[kind]) in (4,5,6,7,10,14,15,17)])
            result['worn_ids']=account_values(cols,[row for row in rows if int(row.split('\t')[kind])==17])
    return result

before_inspection=ownership_snapshot() if args.inspect else None
settings_before=ownership_snapshot() if args.settings or args.localization or args.grid_catalog else None
settings_paid_job=None
if settings_before is not None:
    (out/'settings-ownership-before.json').write_text(json.dumps(settings_before,indent=2),encoding='utf-8')
    from split_dump import parse
    values={int(d['flag_idx']):int(d['value']) for name,cols,rows in parse(account/'serverdb.dat')[1] if name=='player_flag' for raw in rows for d in [dict(zip(cols,raw.split('\t')))] if int(d['flag_kind'])==16}
    job=struct.unpack('<6i2qi',bytes(values.get(i,0) for i in range(44)))
    if job[0]==1 and job[1] in (1,2) and 0<=job[2]<19 and 0<=job[3]<24 and 0<=job[4]<5 and job[5]>0 and job[7]>job[6] and job[8]==0:settings_paid_job=job
party_before=ownership_snapshot() if args.party_probe or args.raid_party or args.attack_restart else None
if args.party_probe or args.raid_party or args.attack_restart:
    (out/'ownership-before.json').write_text(json.dumps(party_before,indent=2),encoding='utf-8')
reward_ownership=ownership_snapshot() if args.resume_reward else None
if args.resume_reward:
    assert reward_ownership==json.loads((args.resume_reward/'ownership-checkpoint.json').read_text(encoding='utf-8')), 'Reward checkpoint assets changed before resume'
if args.inspect:
    (out/'save-before.dat').write_bytes((account/'serverdb.dat').read_bytes())
    (out/'ownership-before.json').write_text(json.dumps(before_inspection,indent=2),encoding='utf-8')
inspection_expected=copy.deepcopy(before_inspection) if args.inspect else None
inspection_completed_receipt=None
if args.inspect_paid_turret_completion:
    assert args.inspect and args.resume_account
    from split_dump import parse
    saved_flags={int(d['flag_idx']):int(d['value']) for name,cols,rows in parse(account/'serverdb.dat')[1] if name=='player_flag' for raw in rows for d in [dict(zip(cols,raw.split('\t')))] if int(d['flag_kind'])==16}
    job=struct.unpack('<6i2qi',bytes(saved_flags.get(i,0) for i in range(44)))
    # Kind 2 is Turret. Legacy castle parts use flag4/castle*5+3;
    # later inherited castle layouts require their own explicit validator.
    assert job[0]==1 and job[1]==2 and 0<=job[2]<10 and 0<=job[4]<5 and job[5]>0 and job[7]>job[6] and job[8]==0
    assert time.time()-(account/'serverdb.dat').stat().st_mtime>=job[7]-job[6], 'Wait for the actual receipt; never shorten a clock'
    index=job[2]*5+3
    expected_flags=inspection_expected['player_flag']
    prior={int(s.split('\t')[1]):int(s.split('\t')[2]) for s in expected_flags if s.split('\t')[0]=='4'}
    assert prior.get(index,0)==job[4]
    expected_flags=[s for s in expected_flags if not (s.split('\t')[0]=='4' and int(s.split('\t')[1])==index)]
    expected_flags.append('4\t'+str(index)+'\t'+str(job[4]+1))
    inspection_expected['player_flag']=sorted(expected_flags)
    inspection_completed_receipt=job
    (out/'ownership-expected-after.json').write_text(json.dumps(inspection_expected,indent=2),encoding='utf8')
env = {k: v for k, v in os.environ.items() if not k.startswith('CS_')}
if args.merge_power_audit:
    historical_probe=args.exe in ('cs.balance11.mergeprobe.frozen.exe','cs.balance11.mergeprobe-fixed.frozen.exe','cs.balance11.power-regression.frozen.exe','cs.balance11.power-regression-v2.frozen.exe','cs.balance11.power-regression-v3.frozen.exe','cs.balance11.power-regression-v4.frozen.exe','cs.balance11.fallback-before.frozen.exe','cs.balance11.fallback-after.frozen.exe')
    current_probe=args.exe.startswith('cs.balance11.attackfloor-') and args.exe.endswith('.frozen.exe')
    assert (historical_probe or current_probe) and args.normal and args.resume_account and not args.server_url
    env['CS_QA_MERGE_POWER_AUDIT']='1'
    if current_probe or args.exe.startswith('cs.balance11.power-regression'):env['CS_QA_MERGE_POWER_REGRESSION']='1'
    if current_probe or args.exe.startswith('cs.balance11.fallback-'):env['CS_QA_GEAR_FALLBACK_REGRESSION']='1'
for setting in ('CS_QA_NORMAL_PAUSE_SECONDS','CS_QA_NORMAL_DEFEAT_SECONDS'):
    if os.environ.get(setting):
        assert args.normal and args.lose,'Frozen-scene checks require the deliberate normal-loss driver'
        seconds=int(os.environ[setting]);assert 10<=seconds<=600
        env[setting]=str(seconds)
if args.combat_seed is not None:
    assert 'cannon-comparison-' in account.as_posix(), 'Fixed combat RNG requires an isolated cannon-comparison fork'
    env['CS_QA_COMBAT_SEED']=str(args.combat_seed)
env.update(CS_RAIL_STORY_REVIEW='1', CS_TUTORIAL_REVIEW='1',
           CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
           CS_CASTLE_REVIEW_PATH=out.as_posix()+'/', CS_BATTLE_MENU_REVIEW='1',
           CS_BATTLE_MENU_HEIGHT=str(args.height))
if args.decline_region:
    assert args.resume_account and not args.normal
    env['CS_QA_DECLINE_PENDING_REGION']='1'
if args.server_url:env.update(CS_QA_NET_POINTER_BOOT='1',CS_SOCIAL_REVIEW_URL=args.server_url)
else:env['CS_SOCIAL_REVIEW_URL']='' # Copied/offline QA profiles never contact the configured production service.
if args.pointer_boot:env['CS_QA_NET_POINTER_BOOT']='1'
if args.nickname_flow:
    assert args.server_url and args.label.startswith('nickname-')
    env['CS_QA_NICKNAME_FLOW']='1'
if args.legacy:
    env['CS_RAIL_STORY_LEGACY'] = '1'
if args.normal:
    if args.play_policy=='planned-growth':
        assert args.exe.startswith('cs.balance11.strategyqa') and args.exe.endswith('.frozen.exe') and not args.server_url
    env['CS_QA_NORMAL_ENCOUNTER']='1'
    env['CS_QA_PLAY_POLICY']=args.play_policy
if args.difficulty_audit:
    assert args.normal
    env['CS_QA_DIFFICULTY_AUDIT']='1'
if args.region_fragment_audit:
    assert args.normal
    env['CS_QA_REGION_FRAGMENT_AUDIT']='1'
if args.cannon:
    assert args.normal
    env['CS_QA_CANNON_ONCE']='1'
if args.repeat_cannon:
    assert args.cannon and args.normal
    env['CS_QA_CANNON_REPEAT']='1'
if args.checkpoint_combat:
    if args.checkpoint_wave is not None:env['CS_QA_CHECKPOINT_WAVE']=str(args.checkpoint_wave)
    assert args.normal and args.resume_account
    env['CS_QA_COMBAT_CHECKPOINT']='1'
if args.checkpoint_reward:
    assert args.normal and args.resume_account
    env['CS_QA_REWARD_CHECKPOINT']='1'
if args.crash_checkpoint:env['CS_QA_CRASH_CHECKPOINT']='1'
if args.suspend_checkpoint:env['CS_QA_SUSPEND_REWARD']='1'
if args.checkpoint_reward:env['CS_QA_REWARD_BOUNDARY']=args.reward_boundary
env['CS_QA_ENCOUNTERS']=str(args.encounters)
if args.marathon:
    env.update(CS_QA_MARATHON='1',CS_QA_DEBUG_EXPANSION='1',CS_QA_DEBUG_FUNDED_RESUME='1')
if args.replay_current:
    assert args.marathon
    env['CS_QA_REPLAY_CURRENT']='1'
if args.party_probe:
    env['CS_QA_PARTY_PROJECTILES']='1'
    if args.party_target_npc is not None:env['CS_QA_PARTY_TARGET_NPC']=str(args.party_target_npc)
if args.raid_party:
    env['CS_QA_RAID_PARTY']='1'
if args.raid_auto:
    assert args.raid_party and not args.raid_victory
    env['CS_QA_RAID_AUTO']='1'
if args.raid_spacing:
    assert args.raid_party and not args.raid_victory and not args.raid_auto
    env['CS_QA_RAID_SPACING']='1'
if args.free_claims:
    env['CS_QA_FREE_CLAIMS']='1'
    if args.free_claims_framed:env['CS_QA_PASS_FRAMED_POINTER']='1'
    if args.free_claim_return_probe:env['CS_QA_PASS_RETURN_PROBE']='1'
    if args.free_claims_cancel:env['CS_QA_PASS_CANCEL_POINTER']='1'
if args.attack_restart:
    env['CS_QA_ATTACK_RESTART']=args.attack_restart
    env['CS_QA_ATTACK_BOUNDARY']=args.attack_boundary
if args.raid_victory:
    assert args.raid_party
    env['CS_QA_RAID_VICTORY']='1'
if args.raid_crash_reward:
    assert args.raid_party and args.raid_victory
    env['CS_QA_RAID_REWARD_CHECKPOINT']='1'
if args.lose:env['CS_QA_LOSE']='1'
if args.menus:
    assert args.resume_account, 'menu QA uses actual earned progress'
    env['CS_QA_MENUS']='1'
if args.settings:
    assert args.resume_account
    env['CS_QA_SETTINGS']='1'
if args.localization:
    assert args.resume_account
    env['CS_QA_LOCALIZATION']='1'
    env['CS_QA_NET_POINTER_BOOT']='1'
if args.grid_catalog:
    assert args.resume_account
    env['CS_QA_GRID_CATALOG']='1'
    if args.grid_language is not None:env['CS_QA_GRID_LANGUAGE']=str(args.grid_language)
if args.scroll_probe:
    assert args.resume_account
    env['CS_QA_SCROLL_PROBE']='1'
if args.loadout:
    assert args.resume_account
    env['CS_QA_EARNED_LOADOUT']='1'
if args.chest_economy:
    assert args.resume_account
    env['CS_QA_CHEST_ECONOMY']='1'
if args.debug_cap_buys:
    assert args.chest_economy and account.name.startswith('debug-boundary-account-')
    env['CS_QA_DEBUG_CAP_BUYS']='1'
if args.verify_reward_quantity:
    assert args.chest_economy
    env['CS_QA_VERIFY_REWARD_QUANTITY']='1'
if args.economic_boundaries:
    assert args.resume_account and account.name.startswith('debug-boundary-account-')
    env['CS_QA_ECONOMIC_BOUNDARIES']='1'
if args.merge:
    assert args.menus, 'actual merge follows the equipment tour'
    env['CS_QA_EXECUTE_MERGE']='1'
if args.growth:
    assert args.resume_account, 'growth QA uses an existing earned account'
    env['CS_QA_GROWTH']='1'
    if args.growth_all_affordable:env['CS_QA_GROWTH_ALL_AFFORDABLE']='1'
    if args.growth_start_only:env['CS_QA_GROWTH_START_ONLY']='1'
if args.expedition:
    assert args.resume_account
    env['CS_QA_EARNED_EXPEDITION']='1'
if args.earned_expansion:
    assert args.growth and args.resume_account and not args.debug_expansion
    env['CS_QA_EARNED_EXPANSION']='1'
if args.debug_expansion:env['CS_QA_DEBUG_EXPANSION']='1'
if args.resume_expansion:
    assert args.growth and args.resume_account and 'debug-account-' in account.name
    env['CS_QA_DEBUG_EXPANSION']='1'
    env['CS_QA_DEBUG_FUNDED_RESUME']='1'
if args.salvage:
    assert args.resume_account, 'salvage uses real earned equipment'
    env['CS_QA_SALVAGE']='1'
if args.equipment_crash:
    assert args.salvage
    env['CS_QA_EQUIPMENT_CRASH']=args.equipment_crash
if args.salvage_preview:
    assert args.salvage, 'preview uses the actual salvage tour'
    env['CS_QA_SALVAGE_PREVIEW']='1'
if args.resume_account:
    env['CS_QA_RESUME']='1'
if args.inspect:
    assert args.resume_account, 'inspection requires an existing isolated account'
    env['CS_QA_INSPECT']='1'
if args.checkpoint_start:env['CS_QA_STARTUP_CHECKPOINT']='1'
if args.resume_opening:env['CS_QA_RESUME_OPENING']='1'
startup = subprocess.STARTUPINFO()
startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
startup.wShowWindow = 0
expected_checked=False
with (out / 'stdout.log').open('w') as log:
    command=[str(root / 'proj.win32/Debug.win32' / args.exe)]
    if os.environ.get('CS_QA_CDB'):
        debugger=Path(os.environ['CS_QA_CDB']);assert debugger.is_file()
        script=out/'capture-crash.txt'
        capture='kv; .exr -1; !analyze -v; .dump /ma '+(out/'native-crash.dmp').as_posix()+'; q'
        script.write_text('sxd -c2 "'+capture+'" av\nsxd -c2 "'+capture+'" eh\ng\n',encoding='utf-8')
        command=[str(debugger),'-G','-o','-y',str(root/'proj.win32/Debug.win32'),'-logo',str(out/'debugger.log'),'-cf',str(script)]+command
    proc = subprocess.Popen(command,
                            cwd=root/'Resources', env=env, startupinfo=startup,
                            stdout=log, stderr=log)
    try:
        end = active_time()+args.timeout
        while active_time() < end:
            result = trace.read_text()
            if args.nickname_flow:
                nickname_trace=out/'nickname-flow.log'
                if nickname_trace.exists():
                    nickname_result=nickname_trace.read_text(encoding='utf-8')
                    assert 'FAIL' not in nickname_result,nickname_result
            if 'FAIL' in result:
                raise RuntimeError(result)
            if args.scroll_probe and 'DONE rail story review' in result:
                assert 'PASS short native Core drag keeps proportional inertia' in result,result
                print(result,flush=True)
                break
            if args.checkpoint_construction and 'OBS real construction part=' in result:
                assert 'PASS construction atomically spends exact quoted gold and materials' in result,result
                print('PASS actual paid construction checkpoint\n'+result,flush=True)
                break
            if args.decline_region and 'DONE rail story review' in result:
                assert 'PASS decline paid regional presentation preserves all owned assets and clears only the run' in result
                print(result,flush=True)
                break
            if args.settings and 'DONE rail story review' in result:
                assert 'PASS title and lobby settings actions and all locales' in result
                print(result,flush=True)
                break
            if args.grid_catalog and 'DONE rail story review' in result:
                assert 'DONE grid catalog QA' in result,result
                print(result,flush=True)
                break
            if args.localization and 'DONE rail story review' in result:
                assert result.count('PASS localized Core menu tour language=')==12
                assert 'PASS localized menus through real Core' in result
                print(result,flush=True)
                break
            if args.party_probe:
                checked=set()
                for match in re.finditer(r'OBS native contacts wave=\d+ npc=\d+ hero=([12]) skill=-1 contacts=(\d+) spawned=(\d+)',result):
                    hero,contacts,spawned=map(int,match.groups())
                    assert contacts>0 and spawned>0, f'Hero {hero} lacks a real projectile hit: {match.group(0)}'
                    checked.add(hero)
                if 'DONE rail story review' in result:
                    assert len(checked)==2 and 'PASS actual party projectile exchange delivers exact model damage' in result,result
                    print('PASS both automatic heroes produce authored projectile objects and exact actual damage\n'+result,flush=True)
                    break
            if args.expect_combat and not expected_checked and 'OBS ready run ' in result:
                state=next(line.removeprefix('OBS ready run ') for line in result.splitlines() if line.startswith('OBS ready run '))
                assert state==args.expect_combat.read_text(encoding='utf-8'), 'Restored combat state differs from actual checkpoint'
                expected_checked=True
                print('PASS restart restores the complete actual combat state',flush=True)
            if args.checkpoint_start and 'DONE startup checkpoint' in result:
                assert 'PASS startup inventory remains one identified club' in result
                assert (account/'serverdb.dat').exists()
                print(str(account)+'\n'+result,flush=True)
                break
            if args.opening_only and 'INFO story step 7' in result:
                assert result.count('PASS synopsis precedes lobby controls') == 3
                assert 'PASS only captain disembarks before gameplay guide' in result
                for name in ('story-03.png', 'opening-parked.png', 'opening-disembark.png'):
                    with Image.open(out/name) as image:
                        assert len(image.convert('RGB').getcolors(image.width*image.height))>128, name+' is blank'
                print(result, flush=True)
                break
            if 'DONE rail story review' in result:
                if args.expedition:
                    assert 'PASS actual earned expedition settles exact quote' in result or 'PASS actual earned expedition unavailable without spending' in result,result
                    print(result,flush=True)
                    break
                if args.attack_restart:
                    expected='OBS prepared attack ' if args.attack_restart=='prepare' else 'OBS interrupted attack ' if args.attack_restart in ('checkpoint','recheckpoint') else 'OBS settled attack '
                    assert expected in result,result
                    print(result,flush=True)
                    break
                if args.free_claims:
                    expected='PASS very first actual post-chest Core gesture closes pass without changing settled assets' if args.free_claim_return_probe else 'PASS actual free reward collection through Core leaves no claimable'
                    assert expected in result,result
                    print(result,flush=True)
                    break
                if args.raid_party:
                    assert 'PASS actual raid uses owned heroes only' in result,result
                    assert ('PASS raid ranged heroes retain spacing with physical native contacts' if args.raid_spacing else 'PASS raid auto Core toggle purchase and pause verified' if args.raid_auto else 'PASS actual raid reward granted before immediate termination' if args.raid_crash_reward else 'PASS actual raid victory proof is revealed once without hero fragments' if args.raid_victory else 'PASS actual BR7 raid suspension') in result,result
                    print(result,flush=True)
                    break
                if args.marathon:
                    assert 'PASS maximum castle and current final boss verified' in result
                    assert hashlib.sha256((source_account/'serverdb.dat').read_bytes()).hexdigest()==(out/'marathon-source-sha256.txt').read_text()
                    print(result,flush=True)
                    break
                if args.economic_boundaries:
                    assert 'PASS actual economic boundary tour completes' in result
                    print(result,flush=True)
                    break
                if args.chest_economy:
                    assert 'PASS actual chest purchase and sale tour completes' in result
                    print(result,flush=True)
                    break
                if args.debug_expansion or args.resume_expansion:
                    assert 'PASS debug funded castle expansion completes through real timers and Core input' in result
                if args.checkpoint_combat or args.checkpoint_reward:
                    assert ('PASS actual committed reward checkpoint before opening chest' if args.checkpoint_reward else 'PASS actual combat checkpoint without further actions') in result
                    state=next(line.removeprefix('OBS checkpoint run ') for line in result.splitlines() if line.startswith('OBS checkpoint run '))
                    (out/'combat-checkpoint.txt').write_text(state,encoding='utf-8')
                    print(result,flush=True)
                    break
                if args.expect_combat:
                    assert expected_checked, 'No stable resumed combat boundary observed'
                # Let normal debounced persistence finish before terminating the
                # process; the native review stops taking actions after DONE.
                if args.resume_account:
                    assert 'OBS resumed actual saved account' in result
                    assert ('PASS actual Core equipment transaction before immediate termination' in result if args.equipment_crash else 'PASS actual earned full loadout completes' in result if args.loadout else 'PASS actual salvage and enhancement tour completes' in result if args.salvage else 'PASS actual castle growth tour completes' in result if args.growth else 'PASS actual account inspection' in result if args.inspect else 'PASS real earned equipment tour completes' in result if args.menus else 'PASS first normal encounter completes' in result or 'OBS first normal encounter lost' in result)
                    print(result,flush=True)
                    break
                if args.resume_opening:
                    assert 'PASS real equip room upgrade free chest and story persistence' in result
                    print(result,flush=True)
                    break
                validate_fresh_trace(result,args.legacy)
                print(result, flush=True)
                break
            if proc.poll() is not None:
                raise RuntimeError('Review exited '+str(proc.returncode))
            time.sleep(.15)
        else:
            raise RuntimeError('Timeout '+trace.read_text())
    finally:
        if proc.poll() is None:
            if not args.crash_checkpoint and not args.raid_crash_reward and not args.equipment_crash and not args.checkpoint_construction:time.sleep(3)
            proc.terminate()
        try:wait_active(proc,5)
        except subprocess.TimeoutExpired:
            proc.kill();wait_active(proc,10)
        if normal_fork_source is not None:
            assert hashlib.sha256((normal_fork_source/'serverdb.dat').read_bytes()).hexdigest()==normal_fork_digest,'Normal QA changed the supplied source profile'
            print('PASS normal combat fork preserves supplied source bytes',flush=True)
if args.debug_expansion:
    assert hashlib.sha256((source_account/'serverdb.dat').read_bytes()).hexdigest()==source_digest, 'Debug QA modified the source account'
    print('PASS debug funding leaves the original QA account byte-for-byte unchanged',flush=True)
if args.free_claims and not args.server_url and not args.free_claims_in_place:
    assert hashlib.sha256((source_account/'serverdb.dat').read_bytes()).hexdigest()==source_digest,'Free claims changed their source account'
    print('PASS actual free claims preserve the frozen source account',flush=True)
if args.checkpoint_combat or args.checkpoint_reward or args.checkpoint_construction:
    (out/'save-checkpoint.dat').write_bytes((account/'serverdb.dat').read_bytes())
    (out/'ownership-checkpoint.json').write_text(json.dumps(ownership_snapshot(),indent=2),encoding='utf-8')
if args.resume_reward:
    reward_after=ownership_snapshot()
    (out/'ownership-after-reward.json').write_text(json.dumps(reward_after,indent=2),encoding='utf-8')
    assert reward_after==reward_ownership, 'Resumed chest presentation changed already committed assets'
    print('PASS interrupted chest resumes and confirms without another grant or asset loss',flush=True)
if args.nickname_flow:
    nickname_result=(out/'nickname-flow.log').read_text(encoding='utf-8')
    assert ('cold restart restores the exact mixed nickname' in nickname_result if args.resume_account or args.resume_opening else 'DONE nickname flow' in nickname_result),nickname_result
    print(nickname_result,flush=True)
if args.inspect:
    after_inspection=ownership_snapshot()
    (out/'save-after.dat').write_bytes((account/'serverdb.dat').read_bytes())
    (out/'ownership-after.json').write_text(json.dumps(after_inspection,indent=2),encoding='utf-8')
    changed=[key for key in inspection_expected if inspection_expected[key]!=after_inspection.get(key)]
    assert not changed, 'Reopening changed persisted assets: '+', '.join(changed)
    if inspection_completed_receipt:
        from split_dump import parse
        flags={int(d['flag_idx']):int(d['value']) for name,cols,rows in parse(account/'serverdb.dat')[1] if name=='player_flag' for raw in rows for d in [dict(zip(cols,raw.split('\t')))] if int(d['flag_kind'])==16}
        assert struct.unpack('<6i2qi',bytes(flags.get(i,0) for i in range(44)))[0]==0, 'Completed paid receipt must be cleared'
        print('PASS actual paid turret completes with only its exact expected level flag; every other captured asset remains unchanged',flush=True)
    print('PASS real process restart preserves currency, inventory and worn identities with the validated paid turret completion' if inspection_completed_receipt else 'PASS real process restart preserves persisted currency, inventory, worn identities and progression',flush=True)
if args.settings or args.localization or args.grid_catalog:
    settings_after=ownership_snapshot()
    expected=copy.deepcopy(settings_before)
    # The settings driver can acknowledge a genuinely elapsed, already-paid
    # room/turret receipt. Allow only its exact one-level change, never a wallet,
    # inventory, equipment, or unrelated progression difference.
    if expected!=settings_after and settings_paid_job and 'OBS settings acknowledged actual elapsed construction through Core input' in result:
        job=settings_paid_job
        kind=4 if job[1]==1 or job[2]<10 else 5
        idx=(job[3]//4*5+(0,1,2,4)[job[3]%4]) if job[1]==1 else (job[2]*5+3 if job[2]<10 else (job[2]-10)*5+4)
        prior={int(v.split('\t')[1]):int(v.split('\t')[2]) for v in expected['player_flag'] if v.split('\t')[0]==str(kind)}
        assert prior.get(idx,0)==job[4], 'Paid construction baseline does not match its saved receipt'
        expected['player_flag']=[v for v in expected['player_flag'] if not (v.split('\t')[0]==str(kind) and int(v.split('\t')[1])==idx)]
        expected['player_flag'].append(f'{kind}\t{idx}\t{job[4]+1}')
        expected['player_flag'].sort()
    (out/'settings-ownership.json').write_text(json.dumps(dict(before=settings_before,expected=expected,after=settings_after,paid_job=settings_paid_job),indent=2),encoding='utf-8')
    assert expected==settings_after,'Settings controls changed assets beyond any acknowledged already-paid construction'
    print('PASS settings controls preserve inventory, currency, worn identities and progression',flush=True)
if args.party_probe or args.raid_party or args.attack_restart:
    party_after=ownership_snapshot()
    (out/'ownership-after.json').write_text(json.dumps(party_after,indent=2),encoding='utf-8')
    for key in (('hero_equip','worn_ids','hero_skill','crew_slot') if args.raid_victory else ('inventory','hero_equip','worn_ids','hero_skill','crew_slot')):
        assert party_before.get(key)==party_after.get(key), 'Native projectile presentation changes account ownership/loadout: '+key
    if args.raid_victory:
        def split_proof(snapshot):
            other,proof=[],0
            for encoded in snapshot['inventory']:
                item=json.loads(encoded)
                # Stable save IDs: ITEM_ESSENCE/26, existing raid proof detail 18.
                if item['item_type']=='26' and item['detail']=='18':proof+=int(item['cnt'])
                else:other.append(encoded)
            return other,proof
        old_items,old_proof=split_proof(party_before)
        new_items,new_proof=split_proof(party_after)
        assert old_items==new_items and new_proof==old_proof+1,'Raid trial/shop/result changes permanent items beyond its one proof reward'
        print('PASS actual raid grants exactly one existing proof and preserves every other inventory item',flush=True)
    print('PASS native party presentation preserves all owned equipment, options, quantities and worn identities',flush=True)
