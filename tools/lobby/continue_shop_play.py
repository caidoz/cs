"""Continue one existing native QA account until its explicit STOP is requested."""
from pathlib import Path
import argparse, ctypes, datetime, hashlib, json, os, shutil, subprocess, sys, time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT/'tools/balance'))
from run_f2p_native_campaign import snapshot

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--account', type=Path, required=True)
p.add_argument('--output', type=Path, required=True)
p.add_argument('--exe', required=True)
a = p.parse_args()
account, out = a.account.resolve(), a.output.resolve()
assert account.is_relative_to(ROOT/'output') and (account/'serverdb.dat').is_file()
assert out.is_relative_to(ROOT/'output')
out.mkdir(parents=True, exist_ok=True)
binary = ROOT/'proj.win32/Debug.win32'/a.exe
assert binary.is_file()
binary_hash = hashlib.sha256(binary.read_bytes()).hexdigest()
stop = out/'STOP'
status_file = out/'supervisor.json'

def utc():
    return datetime.datetime.now(datetime.timezone.utc).isoformat()

def write(path, value):
    temporary = path.with_suffix(path.suffix+'.tmp')
    temporary.write_text(json.dumps(value, ensure_ascii=False, indent=2), encoding='utf-8')
    temporary.replace(path)

state = dict(status='starting', supervisor_pid=os.getpid(), account=str(account),
             output=str(out), stop_file=str(stop), started_utc=utc(), phases=[],
             exe=a.exe, exe_sha256=binary_hash, reset=False, cash=False, ads=False,
             funding=False, forced_wins=False, clock_changes=False, height=1408)
if status_file.exists():
    old = json.loads(status_file.read_text(encoding='utf-8'))
    assert old['account'] == str(account)
    def alive(pid):
        kernel=ctypes.windll.kernel32
        kernel.OpenProcess.restype=ctypes.c_void_p
        handle=kernel.OpenProcess(0x1000,False,int(pid or 0))
        if not handle:return False
        code=ctypes.c_ulong()
        kernel.GetExitCodeProcess(ctypes.c_void_p(handle),ctypes.byref(code))
        kernel.CloseHandle(ctypes.c_void_p(handle))
        return code.value==259
    assert not alive(old.get('supervisor_pid')) and not alive(old.get('driver_pid')), 'An existing native phase still owns this account'
    state['phases'] = old['phases']
    state['previous_supervisor'] = old.get('supervisor_pid')
    state['first_started_utc'] = old.get('first_started_utc', old['started_utc'])
write(status_file, state)

def report():
    wins = sum(row.get('wins', 0) for row in state['phases'])
    losses = sum(row.get('losses', 0) for row in state['phases'])
    lines = ['# Same-account native continuation', '',
             f"Status: {state['status']}", f'Account: `{account}`',
             f'Actual encounter wins: {wins}; natural losses: {losses}.',
             'No reset, funding, ads, forced victories or economic clock changes.',
             'STOP is honored after the current native phase has saved.', '',
             '| Phase | Kind | Result | Wins | Losses |', '|---|---|---|---:|---:|']
    for row in state['phases'][-30:]:
        lines.append(f"| {row['index']} | {row['kind']} | {row['status']} | {row.get('wins',0)} | {row.get('losses',0)} |")
    (out/'README.md').write_text('\n'.join(lines)+'\n', encoding='utf-8')

try:
    while not stop.exists():
        assert hashlib.sha256(binary.read_bytes()).hexdigest() == binary_hash, 'Frozen binary changed'
        before = snapshot(account)
        story = int(before['flags'].get(14, {}).get(0, 0))
        last_kind = state['phases'][-1]['kind'] if state['phases'] else None
        if story != 18:
            kind = 'pending-guide'
        elif not before['run'] and last_kind != 'owned-loadout':
            kind = 'owned-loadout'
        else:
            kind = 'normal-combat'
        index = len(state['phases'])+1
        label = f'shop-tabs-ongoing-20261225-{index:05d}'
        native = ROOT/'output/rail-story'/(label+'-1408')
        phase = out/'phases'/f'{index:05d}-{kind}'
        phase.mkdir(parents=True, exist_ok=False)
        write(phase/'before.json', before)
        shutil.copy2(account/'serverdb.dat', phase/'save-before.dat')
        command = [sys.executable, str(ROOT/'tools/lobby/verify_rail_story.py'),
                   '--exe', a.exe, '--height', '1408', '--label', label,
                   '--pointer-boot', '--timeout', '3600']
        if kind == 'pending-guide':
            command += ['--resume-opening', str(account)]
        else:
            command += ['--resume-account', str(account)]
            if kind == 'owned-loadout':
                command += ['--loadout']
            else:
                command += ['--normal', '--encounters', '1', '--cannon', '--repeat-cannon']
        row = dict(index=index, kind=kind, started_utc=utc(), status='running',
                   native_output=str(native), evidence=str(phase), command=command)
        state['phases'].append(row)
        state.update(status='running_native', current_phase=index, updated_utc=utc())
        write(status_file, state)
        report()
        with (phase/'driver.log').open('w', encoding='utf-8') as log:
            si = subprocess.STARTUPINFO()
            si.dwFlags |= subprocess.STARTF_USESHOWWINDOW
            si.wShowWindow = 0
            process = subprocess.Popen(command, cwd=ROOT, stdout=log, stderr=log, startupinfo=si)
            state['driver_pid'] = process.pid
            write(status_file, state)
            while process.poll() is None:
                state.update(updated_utc=utc(), stop_requested=stop.exists())
                trace = native/'phases.log'
                if trace.exists():
                    text = trace.read_text(encoding='utf-8', errors='replace')
                    state['latest_native_lines'] = text.splitlines()[-8:]
                write(status_file, state)
                time.sleep(2)
        trace = native/'phases.log'
        text = trace.read_text(encoding='utf-8', errors='replace') if trace.exists() else ''
        row.update(finished_utc=utc(), returncode=process.returncode,
                   wins=text.count('OBS normal victory wave='),
                   losses=text.count('OBS first normal encounter lost '))
        after = snapshot(account)
        write(phase/'after.json', after)
        shutil.copy2(account/'serverdb.dat', phase/'save-after.dat')
        row['status'] = 'complete' if process.returncode == 0 and 'DONE rail story review' in text and 'FAIL' not in text else 'needs_review'
        row['account_sha256'] = after['sha256']
        state.update(updated_utc=utc(), latest=after)
        write(status_file, state)
        report()
        if row['status'] != 'complete':
            state['status'] = 'paused_for_review'
            break
    else:
        state['status'] = 'stopped_at_saved_phase'
except Exception as error:
    state.update(status='paused_for_review', error=str(error), updated_utc=utc())
    raise
finally:
    state['updated_utc'] = utc()
    write(status_file, state)
    report()
