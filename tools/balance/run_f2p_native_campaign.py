"""Serial real Core campaign, actual loot/defeats and all claimable free rewards.

Only the QA clock advances; no account edits, funded items, shortened receipts,
assumed wins or fixed combat RNG. Windows Debug native, not a device test.
"""
import argparse
import datetime as dt
import hashlib
import itertools
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[2]


class CampaignSliceComplete(Exception):
    """Stop only after a native phase has committed its evidence and save."""

sys.path.insert(0, str(ROOT / 'server/tools'))
from split_dump import parse
sys.path.insert(0, str(ROOT / 'tools/balance'))
from qa_state_io import write_json


def show_native_window(pid, day, kind, paid=False):
    """Bring only this campaign's actual game into view; preserve its viewport."""
    import ctypes
    from ctypes import wintypes
    user = ctypes.windll.user32
    user.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
    callback_type = ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    user.SetWindowPos.argtypes = [wintypes.HWND, wintypes.HWND, ctypes.c_int, ctypes.c_int, ctypes.c_int, ctypes.c_int, wintypes.UINT]
    user.SetWindowTextW.argtypes = [wintypes.HWND, wintypes.LPCWSTR]
    user.ShowWindow.argtypes = [wintypes.HWND, ctypes.c_int]
    user.SetForegroundWindow.argtypes = [wintypes.HWND]
    found = []

    @callback_type
    def visit(hwnd, unused):
        owner = wintypes.DWORD()
        user.GetWindowThreadProcessId(hwnd, ctypes.byref(owner))
        if owner.value == pid and user.IsWindowVisible(hwnd):
            user.ShowWindow(hwnd, 9)
            user.SetWindowPos(hwnd, None, 10, 10, 0, 0, 0x0001 | 0x0004 | 0x0040)
            user.SetWindowTextW(hwnd, f'{"Paid survival" if paid else "F2P"} | {kind} | day {day} - Castle Survivor')
            user.SetForegroundWindow(hwnd)
            found.append(int(hwnd))
        return True

    user.EnumWindows(visit, 0)
    return bool(found)


def snapshot(account):
    if not (account / 'serverdb.dat').exists():
        return dict(player={}, flags={}, inventory=[], heroes=[], run='', sha256=None)
    tables = parse(account / 'serverdb.dat')[1]
    player = {}
    flags = {}
    inventory = []
    heroes = []
    for name, columns, rows in tables:
        values = [dict(zip(columns, row.split('\t'))) for row in rows]
        if name == 'player' and values:
            player = {k: v for k, v in values[0].items() if k not in ('nickname', 'password', 'user_id')}
        elif name == 'player_flag':
            for row in values:
                flags.setdefault(int(row['flag_kind']), {})[int(row['flag_idx'])] = int(row['value'])
        elif name == 'inventory':
            inventory = values
        elif name == 'hero':
            heroes = values
    run = ''.join(chr(v) for k, v in sorted(flags.get(9, {}).items()) if 0 < v < 128 and k < 20000)
    return dict(player=player, flags=flags, inventory=inventory, heroes=heroes,
                run=run, sha256=hashlib.sha256((account / 'serverdb.dat').read_bytes()).hexdigest())


def integers(data, kind, count, offset=0):
    flags = data['flags'].get(kind, data['flags'].get(str(kind), {}))
    return [sum(int(flags.get(offset + n * 4 + b, flags.get(str(offset + n * 4 + b), 0))) << (8 * b)
                for b in range(4)) for n in range(count)]


def receipts(before, after):
    b, e = integers(before, 12, 32), integers(after, 12, 32)
    supply_b, supply_e = integers(before, 11, 3), integers(after, 11, 3)
    return dict(attendance_claims=int(e[20] > b[20]), free_chest_claims=int(e[1] > b[1]),
        supply_claims=int(supply_e[0] > supply_b[0]),
        free_pass_claims=sum((e[9 + p] & ~(b[9 + p] if e[26] == b[26] else 0)).bit_count() for p in range(3)))


def live_report(state, out):
    from summarize_close_wins import write_report
    write_report(out)
    if state.get('comparison_session'):
        from native_session_report import write_lane
        return write_lane(state,out)
    if state.get('paid_survival'):
        from paid_survival_report import live_report as paid_report
        return paid_report(state, out)
    rows = state['phases']
    latest = state.get('latest', state['initial'])
    wallet = latest['player']
    wins = sum(r['victories'] for r in rows)
    losses = sum(r['defeats'] for r in rows)
    challenge_wins = sum(r['challenge_wins'] for r in rows)
    failed = [r for r in rows if r['status'] != 'complete']
    fragments = integers(latest, 15, 3, 1)
    progression = integers(latest, 12, 32)
    journey = integers(latest, 21, 12)
    warmup = 'warmup-' if state['source'] != 'fresh native NewGame; explicit isolated QA consent' else ''
    target = ROOT / ('docs/qa-f2p-native-' + warmup + '20261215.md')
    lines = ['# 실제 게임 무과금 진행 검증 — 2026-12-15', '',
        '**현재 상태: ' + state['status'] + '**', '',
        '승리를 가정한 기존 228일 경제 계산과 분리한 실제 Windows Debug 게임 실행이다. 그 계산은 실제 완주 결과로 사용하지 않는다.', '',
        f"- 실제 일반 전투 승리 {wins}개 / 패배 {losses}개. 실제 일일 도전 승리 {challenge_wins}개.",
        f"- 현재 성 {int(wallet.get('castle', 0)) + 1}, 골드 {int(wallet.get('gold', 0)):,}, 다이아 {int(wallet.get('coin', 0)):,}, 에너지 {wallet.get('heart', '?')}.",
        f"- 실제 조각: 주장 {fragments[0]}, 거너 {fragments[1]}, 헌터 {fragments[2]}. 진형 {16 + 4 * min(3, progression[0])}칸. 활동일 {journey[1]}일.",
        f"- 가속 실행 중 실제 게임 시간 {state['simulated_active_seconds'] / 60:.2f}분. 실행 도구를 포함한 실제 벽시계 {state['actual_wall_seconds'] / 60:.2f}분.",
        f"- 게임 시계의 달력 경과 {(state['clock'] - state['base_epoch']) / 86400:.3f}일. 진행 일괄 번호 {state['day']} / 접속 {state['visit'] + 1}.", '',
        '## 무료 보상 수령', '',
        '아래 횟수는 버튼을 눌렀다는 로그가 아니라 저장된 일일 게이트·수령 비트의 전후 차이로 센다. 같은 출석 버튼을 다시 눌러도 두 번 집계하지 않는다.', '',
        '| 종류 | 실제 수령 영수증 |', '|---|---:|']
    for key, label in (('attendance_claims', '출석'), ('free_chest_claims', '일일 무료 상자'),
                       ('supply_claims', '무료 일일 공급'), ('free_pass_claims', '무료 패스 단계')):
        lines.append(f"| {label} | {sum(r[key] for r in rows)} |")
    lines += ['', '튜토리얼에서 받은 무료 상자와 전투 상자·지역 조각·생산·성장 여정 보상은 같은 실제 계정에 보존한다. 열린 일일 도전은 실제로 싸워 이긴 경우에만 수령한다. 현금 구매·광고 보상 대역·장비/재화 지급 픽스처는 사용하지 않는다.', '',
        '## 막힘과 시간', '',
        '패배·수령 실패·검사 도구 오류를 구분해 보존한다. 아직 관찰하지 않은 후반 적, 영웅 획득일, 최종 완주 기간은 예측값으로 채우지 않는다. 보고서는 각 실제 단계가 끝날 때 갱신한다.', '',
        '| 최근 단계 | 결과 | 게임 시간 | 실제 승/패 | 골드 변화 |', '|---|---|---:|---:|---:|']
    for r in rows[-18:]:
        lines.append(f"| {r['day']}일-{r['visit'] + 1}회 {r['kind']} | {r['status']} | {r['game_seconds']:.1f}초 | {r['victories']}/{r['defeats']} | {r['gold_before']:,} → {r['gold_after']:,} |")
    if state.get('timing_gaps'):
        lines += ['', '시간 기록 유실 단계는 소요 시간 합산에서 제외했다. 누적 플레이 시간은 하한값이다. 실제 저장 및 완료 로그는 보존했다.', '']
    if failed:
        lines += ['', '남겨 둔 검사 실패 기록:', '']
        for r in failed:
            lines.append('- ' + r['path'] + ': ' + '; '.join(r['errors']))
    lines += ['', '## 재현 조건과 범위', '',
        '- 신규 계정은 실제 NewGame의 장착 몽둥이 1개·동료 0명에서 출발하며 튜토리얼 보상을 직접 받는다. 동의는 별도로 명시한 격리 QA 준비다.',
        '- 정상 물리 업데이트를 1/60초 단위로 실행한다. 전투·방어·NativeSkillReplay·접촉·적 HP·드롭·지출·보상 영수증은 실제 게임 코드다. 공사 영수증의 길이와 적 능력치·체력을 변경하지 않는다.',
        '- 가속용 실행 파일은 별도 빌드다. 수령·합성·장착·강화·공사·전투는 Core 포인터 입력으로 진행한다. 다음 접속까지의 시간만 QA 게임 시계에서 건너뛰고 생산/자연 회복은 게임이 정산한다.',
        '- 기준은 하루 30분·2회 접속이다. 한 실제 전투가 접속 예산 경계를 넘으면 그 전투 완료 시점까지의 초과분도 실제 시간으로 남긴다. 중단 출정은 저장해서 다음 접속에 잇는다.',
        '- 테스트를 위해 프로세스를 다시 여는 준비 시간은 게임 예산에서 제외하고 벽시계 시간에 남긴다. 자동 조작의 빠른 읽기·입력은 사람의 평균 플레이 시간과 같다고 주장하지 않는다.',
        '- 로컬 격리 계정이며 운영 서버·기기 시계·실제 사용자 계정은 바꾸지 않는다. Windows에서 실제 광고를 볼 수 없으므로 광고 보상을 성공 대역으로 지급하지 않는다.', '',
        '원장: `' + str((out / 'state.json').relative_to(ROOT)) + '`. 각 단계 폴더의 `phases.log`, `before.json`, `after.json`, 게임 시계 진행 파일에서 확인할 수 있다.', '']
    target.write_text('\n'.join(lines), encoding='utf-8')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--source', type=Path)
    p.add_argument('--fresh', action='store_true')
    p.add_argument('--output', type=Path)
    p.add_argument('--source-trace', type=Path)
    p.add_argument('--days', type=int, default=60)
    p.add_argument('--minutes', type=int, default=30)
    p.add_argument('--visits', type=int, default=2)
    p.add_argument('--resume', action='store_true')
    p.add_argument('--continuous', action='store_true', help='Continue this account until the explicit stop file, including after the final castle')
    p.add_argument('--stop-file', type=Path, help='Stop between completed native phases; never abandon an in-flight paid action')
    p.add_argument('--visible', action='store_true', help='Show the actual native game window during each serial campaign phase.')
    p.add_argument('--capture-running-dust', action='store_true', help='Capture the first two real combat phases for foot-dust diagnosis; never changes the account or battle.')
    p.add_argument('--phase-timeout', type=int, default=1200)
    p.add_argument('--height', type=int, default=850)
    p.add_argument('--paid-survival', action='store_true', help='Explicit isolated assumed purchases and incoming destruction; never label as natural F2P.')
    p.add_argument('--frozen-build',action='store_true',help='Resume the same comparison binary by immutable executable hash after presentation-only source work')
    p.add_argument('--build-manifest',type=Path,help='Isolated build evidence for this new comparison only')
    p.add_argument('--session-minutes',type=float,help='Continuous same-day observation horizon; includes separately recorded resource waits')
    p.add_argument('--epoch',type=int,help='Common QA calendar origin for matched new accounts')
    p.add_argument('--wall-start-unix',type=float,help='Shared real-time observation start; game calendar follows real time')
    p.add_argument('--purchase-set',choices=('full','starter-growth'),default='full')
    p.add_argument('--phase-limit',type=int,help='Stop at a safe completed phase so paired lanes can alternate')
    p.add_argument('--native-phases',nargs='+',choices=('claims','extras','merge','loadout','growth','combat','inspect'),help='Resume an existing account for explicitly named native phases')
    p.add_argument('--adventure-only',action='store_true',help='Ordinary campaign plus real claims/equipment growth; skip separate challenge/PvP extras')
    a = p.parse_args()
    if a.native_phases:
        assert a.resume, 'Named native phases require an existing account; never reset it'
    out = (a.output or ROOT / 'output/rail-story/f2p-native-campaign-20261215').resolve()
    assert out.is_relative_to(ROOT / 'output/rail-story') and out.name.startswith('f2p-native-')
    if a.paid_survival:
        assert a.fresh and out.name.startswith('f2p-native-paid-')
    out.mkdir(exist_ok=True)
    state_file = out / 'state.json'
    state = json.loads(state_file.read_text()) if a.resume else None
    if state_file.exists() and not a.resume:
        raise RuntimeError('Campaign exists. Use --resume; never replace evidence.')
    assert a.fresh or a.source
    source = a.source.resolve() if a.source else None
    assert source is None or source.is_relative_to(ROOT / 'output')
    if a.source_trace and not a.resume:
        while 'DONE rail story review' not in a.source_trace.read_text(encoding='utf-8'):
            if 'FAIL' in a.source_trace.read_text(encoding='utf-8'):
                raise RuntimeError('Fresh native source failed')
            time.sleep(2)
        time.sleep(5)
    account = out / 'account'
    if not a.resume:
        if a.fresh:
            # A prelaunch assertion can leave only consent, before NewGame or
            # any account exists. Retain it and retry without resetting saves.
            if account.exists():
                assert all(p.name == 'terms.txt' for p in account.iterdir()), 'Untracked account must never be reset'
            else:
                account.mkdir(exist_ok=False)
            (account / 'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n', encoding='utf-8')
        elif account.exists():
            assert hashlib.sha256((account / 'serverdb.dat').read_bytes()).hexdigest() == hashlib.sha256((source / 'serverdb.dat').read_bytes()).hexdigest(), 'Untracked existing account differs from the fresh source'
        else:
            shutil.copytree(source, account)
    build = json.loads((a.build_manifest or ROOT / ('output/paid-survival-build-20261219/build.json' if a.paid_survival else 'output/f2p-native-build-20261215/build.json')).read_text())
    assert bool(build.get('paid_survival')) == a.paid_survival
    binary = ROOT / build['exe']
    assert build['passed'] and hashlib.sha256(binary.read_bytes()).hexdigest() == build['exe_sha256']
    assert all(hashlib.sha256((ROOT/name).read_bytes()).hexdigest()==digest for name,digest in build.get('runtime_dependencies',{}).items())
    if a.continuous:
        assert build.get('render_fps')==60 and build.get('native_updates_per_frame')==1, 'Continuous native QA requires a reviewed 60 FPS, one-update-per-frame build'
    if a.frozen_build:
        assert a.resume and a.wall_start_unix and a.build_manifest
        assert (a.session_minutes and 'comparison-' in out.name) or (a.continuous and out.name.startswith('f2p-native-reset-'))
    else:
        assert all(hashlib.sha256((ROOT / name).read_bytes()).hexdigest() == digest for name, digest in build['sources'].items())
    assert all(hashlib.sha256((ROOT / name).read_bytes()).hexdigest() == digest for name,digest in build.get('qa_sources',{}).items())
    kst = dt.timezone(dt.timedelta(hours=9), 'KST')
    epoch = a.epoch or int((dt.datetime.now(kst).replace(tzinfo=None) - dt.datetime(2000, 1, 1)).total_seconds())
    state = state or dict(status='running', started_utc=dt.datetime.now(dt.timezone.utc).isoformat(),
        base_epoch=epoch, clock=epoch, day=1, visit=0, phases=[], days=[],
        source=str(source.relative_to(ROOT)) if source else 'fresh native NewGame; explicit isolated QA consent', source_sha256=hashlib.sha256((source / 'serverdb.dat').read_bytes()).hexdigest() if source else None,
        initial=snapshot(account), executable=build['exe'], executable_sha256=build['exe_sha256'],
        simulated_active_seconds=0., actual_wall_seconds=0., initial_normal_source_trace=str(a.source_trace),
        cash=False, ads=False, funding=False, assumed_victories=False,
        clock_scope='60 rendered frames/virtual second, one actual 1/60 native physics update per frame; only offline gaps skipped. Test-process bootstrap excluded.',
        requested=dict(days=a.days, minutes_per_day=a.minutes, visits_per_day=a.visits))
    if a.session_minutes is not None:
        assert a.session_minutes>0 and 'comparison-' in out.name, 'Use new named comparison accounts'
        state['comparison_session']=dict(target_minutes=a.session_minutes,forced_incoming=False,
            clock_scope='real-time shared calendar with native active-frame evidence' if a.wall_start_unix else 'same native game calendar horizon; native active frames plus separately identified resource wait',wall_start_unix=a.wall_start_unix)
        state.setdefault('comparison_idle_seconds',0.)
    assert bool(state.get('paid_survival', False)) == a.paid_survival or (a.paid_survival and not a.resume)
    if a.paid_survival:
        state.update(paid_survival=True, cash='assumed catalog purchases, no real payment', funding=True,
            purchase_assumptions=dict(passes=['adventure','collection','boss'], starter=True, captain_growth=True,
                grid_cells=20 if a.purchase_set=='starter-growth' else 36, prerequisite_gems=0 if a.purchase_set=='starter-growth' else 26000, renew_passes=False),
            incoming_scope='Assumed attacker wins; server100% room damage and10% capped loot; no real network opponent. Daily rate tracks native outgoing departures x15%; separate worst-case audit.')
    if a.session_minutes is not None and a.paid_survival:state['incoming_scope']='No forced or modeled incoming attacks in matched package comparison'
    if a.paid_survival and a.purchase_set=='starter-growth':
        state['purchase_assumptions']['passes']=[]
    if a.resume:
        requested = dict(days=a.days, minutes_per_day=a.minutes, visits_per_day=a.visits)
        if state['requested'] != requested:
            state.setdefault('play_schedule_history', []).append(dict(day=state['day'], visit=state['visit'], previous=state['requested'], replacement=requested,
                reason='Explicit user request to continue playing all day; keep the same account and receipts.'))
            state['requested'] = requested
        # Preserve the original evidence and distinguish input/clock revisions.
        for row in state['phases']:
            row.setdefault('executable_sha256', state['executable_sha256'])
            # Existing receipt migrations are immutable phase evidence. Avoid
            # rereading thousands of before/after files on every cold resume.
            receipt_fields = ('attendance_claims', 'free_chest_claims', 'supply_claims', 'free_pass_claims')
            if 'pointer_log_counts' in row and all(key in row for key in receipt_fields):
                continue
            phase = ROOT / row['path']
            before, after = json.loads((phase / 'before.json').read_text()), json.loads((phase / 'after.json').read_text())
            row.setdefault('pointer_log_counts', {k: row[k] for k in ('attendance_claims', 'free_chest_claims', 'supply_claims', 'free_pass_claims')})
            row.update(receipts(before, after))
        state.setdefault('build_history', []).append(dict(executable=state['executable'], sha256=state['executable_sha256']))
        state['executable'] = build['exe']
        state['executable_sha256'] = build['exe_sha256']
    if state.get('native_render_fps')!=build.get('render_fps'):
        state.setdefault('frame_policy_history',[]).append(dict(phase_start=len(state['phases']),
            render_fps=build.get('render_fps'),native_updates_per_frame=build.get('native_updates_per_frame'),
            previous_clock_scope=state.get('clock_scope')))
    state['native_render_fps']=build.get('render_fps')
    state['native_updates_per_frame']=build.get('native_updates_per_frame')
    start_wall = time.monotonic()
    initial_phase_count = len(state['phases'])
    prior_wall = state['actual_wall_seconds']
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 5 if a.visible else 0
    env_base = {k: v for k, v in os.environ.items() if not k.startswith(('CS_', 'INSAM_'))}
    env_base.update(PYTHONIOENCODING='utf-8', CS_DEBUG_LOCAL_SAVE='1', CS_SOCIAL_REVIEW_URL='',
        CS_RAIL_STORY_REVIEW='1', CS_TUTORIAL_REVIEW='1', CS_BATTLE_MENU_REVIEW='1',
        CS_BATTLE_MENU_HEIGHT=str(a.height), CS_QA_ACCOUNT_PATH=account.as_posix() + '/',
        CS_QA_RESUME='1', CS_QA_NET_POINTER_BOOT='1', ALSOFT_DRIVERS='null')

    def calendar_now():
        return state['base_epoch']+max(0.,time.time()-a.wall_start_unix) if a.wall_start_unix else state['clock']

    def save(**changes):
        state.update(changes)
        state['actual_wall_seconds'] = prior_wall + time.monotonic() - start_wall
        state['updated_utc'] = dt.datetime.now(dt.timezone.utc).isoformat()
        write_json(state_file, state)

    dust_capture_phases = 0
    def run(kind):
        nonlocal dust_capture_phases
        if a.stop_file and a.stop_file.exists():
            raise CampaignSliceComplete()
        number = len(state['phases'])
        phase = out / f'{number:05d}-day{state["day"]:03d}-{kind}'
        # Keep interrupted phase evidence when an external supervisor resumes.
        while phase.exists():
            skipped=state.setdefault('interrupted_phase_directories',[])
            if str(phase.relative_to(ROOT)) not in skipped:skipped.append(str(phase.relative_to(ROOT)))
            number+=1
            phase=out / f'{number:05d}-day{state["day"]:03d}-{kind}'
        phase.mkdir(exist_ok=False)
        clock_input, clock_output = phase / 'clock.txt', phase / 'clock-progress.txt'
        if a.wall_start_unix:state['clock']=calendar_now()
        initial_base, initial_remainder = divmod(round(state['clock'] * 60), 60)
        clock_input.write_text(f'{initial_base} {initial_remainder}', encoding='ascii')
        before = snapshot(account)
        write_json(phase / 'before.json', before)
        if (account / 'serverdb.dat').exists():
            shutil.copy2(account / 'serverdb.dat', phase / 'before.dat')
        env = env_base.copy()
        env.update(CS_CASTLE_REVIEW_PATH=phase.as_posix() + '/',
            CS_QA_NATIVE_CLOCK=clock_input.as_posix(), CS_QA_NATIVE_CLOCK_PROGRESS=clock_output.as_posix(),
            CS_QA_FRAME_PROFILE=(phase / 'frame-profile.json').as_posix())
        if kind == 'opening':
            env.pop('CS_QA_RESUME', None)
            if before.get('sha256'):
                env['CS_QA_RESUME_OPENING'] = '1' # Resume an interrupted first lesson; never reset again.
        elif kind in ('paid-setup', 'paid'):
            env['CS_QA_PAID_SURVIVAL'] = '1'
            if kind == 'paid-setup':
                env.update(CS_QA_PAID_SETUP='1', CS_QA_PAID_STARTER='1', CS_QA_PAID_GROWTH='1')
                if a.purchase_set=='starter-growth':env['CS_QA_PAID_STARTER_GROWTH_ONLY']='1'
            elif state.get('paid_exposure_pending'):
                env['CS_QA_PAID_DAMAGE_COUNT'] = str(state['paid_exposure_pending']['damaging_losses'])
        elif kind == 'inspect':
            env['CS_QA_INSPECT']='1'
        elif kind == 'claims':
            env['CS_QA_FREE_CLAIMS'] = '1'
        elif kind == 'extras':
            env['CS_QA_NATIVE_EXTRAS'] = '1'
        elif kind == 'growth':
            env.update(CS_QA_GROWTH='1', CS_QA_GROWTH_START_ONLY='1', CS_QA_EARNED_EXPANSION='1')
        elif kind == 'loadout':
            env['CS_QA_EARNED_LOADOUT'] = '1'
        elif kind == 'merge':
            env.update(CS_QA_MENUS='1', CS_QA_EXECUTE_MERGE='1')
        elif kind == 'combat':
            env.update(CS_QA_NORMAL_ENCOUNTER='1', CS_QA_ENCOUNTERS='1', CS_QA_PLAY_POLICY=state.get('next_policy', 'growth'),
                       CS_QA_DIFFICULTY_AUDIT='1', CS_QA_REGION_FRAGMENT_AUDIT='1')
            if a.capture_running_dust and dust_capture_phases < 2:
                env['CS_QA_RUNNING_DUST_CAPTURE'] = '1'
                dust_capture_phases += 1
        else:
            raise ValueError(kind)
        if a.wall_start_unix:
            env.update(CS_QA_NATIVE_REALTIME_START_UNIX=str(a.wall_start_unix),CS_QA_NATIVE_REALTIME_EPOCH=str(state['base_epoch']),CS_QA_NO_CAPTURE='1')
        began = time.monotonic()
        trace = phase / 'phases.log'
        status = 'running'
        with (phase / 'stdout.log').open('w', encoding='utf-8') as log:
            process = subprocess.Popen([str(binary)], cwd=ROOT / 'Resources', env=env,
                startupinfo=startup, stdout=log, stderr=subprocess.STDOUT,
                creationflags=subprocess.BELOW_NORMAL_PRIORITY_CLASS)
            save(active=dict(kind=kind, phase=str(phase.relative_to(ROOT)), pid=process.pid))
            text = ''
            window_shown = False
            try:
                while time.monotonic() - began < a.phase_timeout:
                    if a.visible and not window_shown:
                        window_shown = show_native_window(process.pid, state['day'], kind, a.paid_survival)
                    text = trace.read_text(encoding='utf-8', errors='replace') if trace.exists() else ''
                    if 'FAIL' in text:
                        status = 'harness_or_game_failure'
                        break
                    if 'DONE rail story review' in text:
                        status = 'complete'
                        time.sleep(2)
                        break
                    if process.poll() is not None:
                        status = 'process_exited'
                        break
                    save(active=dict(kind=kind, phase=str(phase.relative_to(ROOT)), pid=process.pid,
                                     wall_seconds=round(time.monotonic() - began, 2), last_lines=text.splitlines()[-4:]))
                    time.sleep(1)
                else:
                    status = 'harness_timeout'
            finally:
                if process.poll() is None:
                    process.terminate()
                try:
                    process.wait(timeout=10)
                except subprocess.TimeoutExpired:
                    process.kill()
                    process.wait(timeout=10)
        clock_fields = clock_output.read_text().split() if clock_output.exists() else []
        if len(clock_fields) == 3:
            base, frames, end = map(int, clock_fields)
            seconds = (frames - initial_remainder) / 60
            state['clock'] = calendar_now() if a.wall_start_unix else base + frames / 60
            state['simulated_active_seconds'] += seconds
        else:
            seconds = 0
            status = 'missing_clock_evidence'
        after = snapshot(account)
        write_json(phase / 'after.json', after)
        shutil.copy2(account / 'serverdb.dat', phase / 'after.dat')
        setup_error = None
        if kind == 'paid-setup':
            wallet = after['player']
            expected_grid=0 if a.purchase_set=='starter-growth' else 3
            expected_entitlement='0' if a.purchase_set=='starter-growth' else '1'
            expected_passes=a.purchase_set!='starter-growth'
            if not (integers(after,12,1)[0]==expected_grid and wallet.get('own_grid32','0')==expected_entitlement
                    and wallet.get('own_robin')=='1'
                    and all((int(wallet.get('own_'+p,0))>0)==expected_passes for p in ('adventure','collection','boss'))
                    and 'FIXTURE assumed ' in text):
                status = 'paid_setup_receipt_mismatch'
                setup_error = 'Assumed purchase setup did not persist all selected entitlements.'
        row = dict(kind=kind, day=state['day'], visit=state['visit'], status=status,
            executable_sha256=build['exe_sha256'],
            render_fps=build.get('render_fps'),native_updates_per_frame=build.get('native_updates_per_frame'),
            frame_profile=json.loads((phase/'frame-profile.json').read_text()) if (phase/'frame-profile.json').exists() else None,
            play_policy=env.get('CS_QA_PLAY_POLICY'), game_clock_before=initial_base + initial_remainder / 60, game_clock_after=state['clock'],
            path=str(phase.relative_to(ROOT)), game_seconds=round(seconds, 3),
            wall_seconds=round(time.monotonic() - began, 3),
            victories=text.count('OBS normal victory'), defeats=text.count('OBS first normal encounter lost'),
            pvp_matches=text.count('OBS actual PVP match='),
            pvp_scope='Native surprise practice on isolated local campaign; no real registered opponent or economic rewards' if 'OBS campaign sudden PVP' in text else None,
            challenge_wins=text.count('OBS actual daily challenge won'), challenge_losses=text.count('OBS actual daily challenge lost'),
            free_pass_claims=text.count('PASS actual free pass reward'),
            free_chest_claims=text.count('PASS marathon actual daily free chest claim'),
            attendance_claims=text.count('PASS marathon actual attendance claim release'),
            supply_claims=text.count('PASS actual daily free supply claim'),
            castle_before=int(before['player'].get('castle', 0)), castle_after=int(after['player'].get('castle', 0)),
            gold_before=int(before['player'].get('gold', 0)), gold_after=int(after['player'].get('gold', 0)),
            run_before=before['run'][:120], run_after=after['run'][:120],
            errors=[line for line in text.splitlines() if line.startswith('FAIL')],
            won_waves=[int(line.split('wave=',1)[1].split()[0]) for line in text.splitlines() if line.startswith('OBS normal victory wave=')])
        if setup_error:
            row['errors'].append(setup_error)
        row['pointer_log_counts'] = {k: row[k] for k in ('attendance_claims', 'free_chest_claims', 'supply_claims', 'free_pass_claims')}
        row.update(receipts(before, after))
        # A confirmed terminal tutorial reward intentionally retires its run
        # before the equipment/castle guides finish. This is not abandonment.
        terminal_tutorial = (kind == 'opening'
            and ('PASS third enemy commits boss reward without region clear' in text or 'PASS third enemy commits one boss reward and the authored stage receipt' in text)
            and after['flags'].get(14, {}).get(0) == 18)
        row['settled_tutorial_receipt'] = terminal_tutorial
        discarded = kind != 'combat' and before['run'] and not after['run'] and not terminal_tutorial
        if discarded:
            row['status'] = 'harness_discarded_pending_run'
            row['errors'].append('Maintenance input discarded an unfinished paid sortie; not a battle defeat.')
        state['phases'].append(row)
        save(active=None, latest=after)
        live_report(state, out)
        print(json.dumps(row), flush=True)
        if kind == 'merge' and not a.paid_survival and not a.session_minutes:
            with (out / 'equipment-audit.stdout.log').open('a', encoding='utf-8') as audit_log:
                audit = subprocess.run([sys.executable, str(ROOT / 'tools/balance/audit_f2p_equipment_inventory.py'), '--output', str(out)],
                    cwd=ROOT, stdout=audit_log, stderr=subprocess.STDOUT)
            if audit.returncode:
                raise RuntimeError('Inventory evidence report failed; see equipment-audit.stdout.log')
        if status != 'complete':
            raise RuntimeError('Native phase did not complete: ' + str(phase))
        if discarded:
            raise RuntimeError('A maintenance input discarded an unfinished paid sortie')
        if a.phase_limit and not a.session_minutes and len(state['phases'])-initial_phase_count>=a.phase_limit:
            raise CampaignSliceComplete()
        return row

    state['continuous_until_user_stop']=a.continuous
    state['stop_file']=str(a.stop_file) if a.stop_file else None
    save(status='running', active=None)
    if a.native_phases:
        try:
            for kind in a.native_phases:
                if kind!='combat' and state.get('latest',state['initial'])['run']:
                    raise RuntimeError('Finish the saved paid sortie before maintenance phases')
                run(kind)
            save(status='requested_native_phases_completed',active=None)
            live_report(state,out)
            return
        except CampaignSliceComplete:
            save(status='requested_phase_slice_completed',active=None)
            live_report(state,out)
            return
        except BaseException:
            save(status='stopped_for_actual_failure_or_harness_review',active=None)
            live_report(state,out)
            raise
    # A later native unlock can reopen a real guide after an earlier opening
    # phase completed. Resume its actual saved UI before maintenance inputs.
    story = snapshot(account)['flags'].get(14, {}).get(0, 0)
    if a.fresh and (not a.resume or story < 18 or not any(row['kind']=='opening' and row['status']=='complete' for row in state['phases'])):
        run('opening')
    if a.paid_survival and not state.get('paid_setup_complete'):
        run('paid-setup')
        save(paid_setup_complete=True)
    if a.session_minutes is not None or (a.continuous and a.wall_start_unix):
        # Continuous real-time play never enters the accelerated daily schedule.
        # No daily resets, visit jumps, forced incoming defeats or unearned grants.
        deadline=state['base_epoch']+a.session_minutes*60 if a.session_minutes is not None else float('inf')
        state.setdefault('comparison_idle_seconds',0.)
        start_phases=len(state['phases'])
        def maintenance():
            kinds=['claims','merge','loadout','growth'] if a.adventure_only else ['claims','extras','claims','merge','loadout','growth']
            if a.paid_survival:kinds.append('paid')
            for kind in kinds:
                if state['clock']>=deadline:return
                run(kind)
        try:
            if not state['latest']['run']:maintenance()
            while state['clock']<deadline:
                if a.wall_start_unix:state['clock']=calendar_now()
                if state['clock']>=deadline:break
                if a.phase_limit and len(state['phases'])-start_phases>=a.phase_limit:
                    save(status='comparison_slice_complete');live_report(state,out);return
                if not state['latest']['run'] and int(state['latest']['player'].get('heart',0))<5:
                    wallet=state['latest']['player'];heart=int(wallet.get('heart',0))
                    # The ordinary recovery interval is ten minutes; no amount is granted here.
                    # Reopen the native account at the next tick to let its own recovery settle.
                    anchor=int(wallet.get('heart_ts',state['clock']))
                    next_tick=max(state['clock']+1,anchor+600)
                    wait=min(deadline-state['clock'],next_tick-state['clock'])
                    state.setdefault('observed_gates',[]).append(dict(type='actual admission energy',
                        heart=heart,game_clock=state['clock'],waiting_seconds=wait))
                    if a.wall_start_unix:
                        began_wait=time.time()
                        while time.time()-began_wait<wait and calendar_now()<deadline:
                            time.sleep(min(10,max(.1,wait-(time.time()-began_wait))))
                            save(clock=calendar_now(),waiting_for_energy=True)
                            if a.stop_file and a.stop_file.exists():
                                raise CampaignSliceComplete()
                        wait=time.time()-began_wait
                    state['comparison_idle_seconds']+=wait
                    save(clock=calendar_now() if a.wall_start_unix else state['clock']+wait,waiting_for_energy=False)
                    if state['clock']>=deadline:break
                    maintenance();continue
                fight=run('combat')
                if fight['defeats']:
                    policies=('growth','budget','attack-only')
                    state['next_policy']=policies[(policies.index(state.get('next_policy','growth'))+1)%3]
                if not state['latest']['run']:maintenance()
            if a.wall_start_unix:run('inspect')
            save(status='comparison_session_horizon_completed')
            live_report(state,out);return
        except BaseException:
            save(status='stopped_for_actual_failure_or_harness_review',active=None)
            live_report(state,out);raise
    resume_day, resume_visit = state['day'], state['visit']
    try:
        calendar=itertools.count(state['day']) if a.continuous else range(state['day'], a.days + 1)
        for day in calendar:
            state['day'] = day
            day_prior = sum(row['game_seconds'] for row in state['phases'] if row['day'] == day)
            day_start_active = state['simulated_active_seconds'] - day_prior
            first_visit = resume_visit if a.resume and day == resume_day else 0
            for visit in range(first_visit, a.visits):
                state['visit'] = visit
                scheduled = state['base_epoch'] + (day - 1) * 86400 + visit * 86400 / a.visits
                if scheduled > state['clock']:
                    save(clock=scheduled)  # only calendar jump; game settles production itself
                visit_prior = sum(row['game_seconds'] for row in state['phases'] if row['day'] == day and row['visit'] == visit)
                visit_start = state['simulated_active_seconds'] - visit_prior
                # The product's resume modal requires resume or abandonment.
                # Finish the already paid sortie before opening reward menus;
                # never use a QA helper's discard shortcut to expose the lobby.
                while state.get('latest', state['initial'])['run']:
                    resumed = run('combat')
                    if resumed['defeats']:
                        break
                if a.paid_survival:
                    from paid_survival_report import exposure
                    pending = exposure(state) if visit == 0 and state.get('paid_exposed_day',0) < day else None
                    save(paid_exposure_pending=pending)
                    run('paid')
                    if pending:
                        state.setdefault('paid_exposures', []).append(pending)
                        save(paid_exposed_day=day, paid_exposure_pending=None)
                for kind in ('claims', 'extras', 'claims', 'merge', 'loadout', 'growth'):
                    run(kind)
                if a.paid_survival:
                    run('paid')
                while state['simulated_active_seconds'] - visit_start < a.minutes * 60 / a.visits:
                    if not state['latest']['run'] and int(state['latest']['player'].get('heart', 0)) < 5:
                        state.setdefault('observed_gates', []).append(dict(day=day, visit=visit, type='actual admission energy', heart=state['latest']['player'].get('heart')))
                        break
                    fight = run('combat')
                    if not state['latest']['run'] or fight['defeats']:
                        for kind in ('claims', 'extras', 'claims', 'merge', 'loadout', 'growth'):
                            run(kind)
                        if a.paid_survival:
                            run('paid')
                    if fight['defeats']:
                        policies = ('growth', 'budget', 'attack-only')
                        state['next_policy'] = policies[(policies.index(state.get('next_policy', 'growth')) + 1) % len(policies)]
                        break  # keep the actual loss; use next visit's real free growth
                    if not a.continuous and state['latest']['player'].get('castle') == '18' and any('OBS normal confirmed wave=14' in (ROOT / row['path'] / 'phases.log').read_text(encoding='utf-8', errors='replace') for row in state['phases'][-8:] if row['kind'] == 'combat' and row['castle_before'] == 18):
                        save(status='actual_final_castle_boss_defeated')
                        return
                save(last_visit_actual_game_seconds=state['simulated_active_seconds'] - visit_start)
            state['days'].append(dict(day=day, game_seconds=state['simulated_active_seconds'] - day_start_active,
                castle=state['latest']['player'].get('castle'), gold=state['latest']['player'].get('gold'),
                clock=state['clock']))
            save()
            live_report(state, out)
        save(status='requested_calendar_days_completed')
        live_report(state, out)
    except CampaignSliceComplete:
        save(status='requested_phase_slice_completed',active=None)
        live_report(state,out)
        return
    except BaseException:
        save(status='stopped_for_actual_failure_or_harness_review', active=None)
        live_report(state, out)
        raise


if __name__ == '__main__':
    main()
