"""Visible 1x native boss/three-hero gameplay inspection, isolated from F2P saves."""
from pathlib import Path
import argparse, ctypes, hashlib, json, os, re, subprocess, time
from PIL import ImageGrab

ROOT = Path(__file__).resolve().parents[2]
p = argparse.ArgumentParser()
p.add_argument('--exe', required=True)
p.add_argument('--output', type=Path, required=True)
p.add_argument('--begin',type=int,default=0,choices=range(19),help='Resume at a boss index; preceding logs remain separate and preserved')
a = p.parse_args()
out = (ROOT/a.output).resolve()
assert out.is_relative_to((ROOT/'output').resolve()) and not out.exists()
account = out/'isolated-account'
account.mkdir(parents=True)
exe = (ROOT/a.exe).resolve()
env = {k:v for k,v in os.environ.items() if not k.startswith('CS_')}
env.update(CS_DEBUG_LOCAL_SAVE='1', CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
           CS_SOCIAL_REVIEW_URL='', CS_MERGE_REVIEW='1', CS_CREW_SKILL_MATRIX='1',
           CS_BOSS_REALTIME_REVIEW='1', CS_MERGE_REVIEW_HEIGHT='1408',
           CS_MERGE_REVIEW_PATH=out.as_posix()+'/', CS_SFX_TRACE='1')
env['CS_BOSS_REALTIME_BEGIN']=str(a.begin)
if os.environ.get('CS_HIT_TRACE'): env['CS_HIT_TRACE']='1'   # 맞은 히어로 목록을 stdout.log 에 남긴다
user = ctypes.windll.user32
user.SetProcessDPIAware()
from ctypes import wintypes
user.SetWindowPos.argtypes = [wintypes.HWND,wintypes.HWND,ctypes.c_int,ctypes.c_int,ctypes.c_int,ctypes.c_int,wintypes.UINT]
user.SetWindowTextW.argtypes = [wintypes.HWND,wintypes.LPCWSTR]
user.SetForegroundWindow.argtypes = [wintypes.HWND]
user.ShowWindow.argtypes = [wintypes.HWND,ctypes.c_int]
user.GetWindowRect.argtypes = [wintypes.HWND,ctypes.POINTER(wintypes.RECT)]
callback = ctypes.WINFUNCTYPE(ctypes.c_bool, wintypes.HWND, wintypes.LPARAM)
hwnd = 0

def find_window(pid):
    found = []
    @callback
    def visit(window, _):
        owner = wintypes.DWORD()
        user.GetWindowThreadProcessId(window, ctypes.byref(owner))
        if owner.value == pid and user.IsWindowVisible(window):
            found.append(window)
        return True
    user.EnumWindows(visit, 0)
    return found[0] if found else 0

def capture(name):
    if not hwnd or user.IsIconic(hwnd): return
    rect = wintypes.RECT()
    user.GetWindowRect(hwnd, ctypes.byref(rect))
    if rect.right > rect.left and rect.bottom > rect.top:
        ImageGrab.grab(bbox=(rect.left,rect.top,rect.right,rect.bottom)).save(out/(name+'.png'))

started = time.monotonic()
with (out/'stdout.log').open('w', encoding='utf-8') as log:
    proc = subprocess.Popen([str(exe)], cwd=ROOT/'Resources', env=env, stdout=log, stderr=log)
    metadata = dict(executable=str(exe), sha256=hashlib.sha256(exe.read_bytes()).hexdigest(),
                    pid=proc.pid, realtime=True, viewport=[640,1408],begin_boss=a.begin,
                    account=str(account), original_account_modified=False,
                    order='Frog through Elkein (19 native bosses); Robin, Diana, Maxx; 9 offensive skills each')
    (out/'session.json').write_text(json.dumps(metadata,indent=2), encoding='utf-8')
    seen = 0; rows = []; captures = set(); status = 'running'
    while proc.poll() is None:
        if not hwnd:
            hwnd = find_window(proc.pid)
            if hwnd:
                user.ShowWindow(hwnd, 9)
                user.SetWindowTextW(hwnd, 'Castle Survivor | REALTIME BOSS REVIEW')
                # Keep this requested inspection visible above background F2P phases.
                user.SetWindowPos(hwnd, -1, 1110, 30, 0, 0, 0x0001|0x0040)
                user.SetForegroundWindow(hwnd)
        lines = (out/'checks.log').read_text(encoding='utf-8',errors='replace').splitlines() if (out/'checks.log').exists() else []
        for line in lines[seen:]:
            if not line.startswith('BOSS_REALTIME '): continue
            row = dict(re.findall(r'(\w+)=([^ ]+)',line)); rows.append(row)
            event = row.get('event','')
            if event in ('TURN_BEGIN','BOSS_END','DEFEAT','CLEAR') or event.startswith('FAIL'):
                print(line, flush=True)
            key = (row.get('boss'),row.get('round'),event)
            wanted = event.startswith('FAIL') or event in ('BOSS_END','CLEAR','DEFEAT','HERO_CONTACT') or (event=='BOSS_CONTACT' and int(row.get('round',99))<3)
            if wanted and key not in captures:
                captures.add(key);capture(f"boss-{row.get('boss')}-round-{row.get('round')}-{event.lower()}")
        seen = len(lines)
        state = dict(metadata,status=status,wall_seconds=round(time.monotonic()-started,2),
                     latest=rows[-1] if rows else {}, events=len(rows),
                     issues=[r for r in rows if r.get('event','').startswith('FAIL')])
        (out/'state.json').write_text(json.dumps(state,indent=2), encoding='utf-8')
        if 'DONE realtime boss gameplay review' in lines:
            status='completed';break
        if (out/'STOP').exists():
            status='stopped';user.PostMessageW(hwnd,0x0010,0,0);break
        if time.monotonic()-started>4*3600:
            status='timeout';capture('timeout');break
        time.sleep(.3)
    if proc.poll() is not None and status=='running':status='unexpected_exit'
    state.update(status=status,wall_seconds=round(time.monotonic()-started,2),events=rows,exit_code=proc.poll())
    (out/'state.json').write_text(json.dumps({**state,'events':len(rows)},indent=2),encoding='utf-8')
    (out/'results.json').write_text(json.dumps(state,indent=2),encoding='utf-8')
    if status=='completed':
        capture('completed')
        if hwnd:user.PostMessageW(hwnd,0x0010,0,0)
    print(json.dumps(dict(status=status,issues=len(state['issues']),output=str(out))),flush=True)
