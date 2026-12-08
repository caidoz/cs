"""Native desktop layout/font fixtures; does not certify phone IMEs or insets."""
import json
import argparse
import os
from pathlib import Path
import subprocess
import time

root = Path(__file__).resolve().parents[2]
parser=argparse.ArgumentParser()
parser.add_argument('--exe',default='cs_nickname.exe')
parser.add_argument('--editing',action='store_true',help='Also inspect the live Win32 EDIT font and capture actual editing')
args=parser.parse_args()
out = root / 'output/nickname' / str(time.time_ns())
results = []
for height, sample in ((850, 'mixed'), (1069, 'latin'), (1408, 'thai'), (850, 'max')):
    folder = out / f'{height}-{sample}'
    folder.mkdir(parents=True)
    account=folder/'account';account.mkdir()
    env = os.environ.copy()
    env.update(CS_CASTLE_REVIEW_PATH=folder.as_posix() + '/',
               CS_NICKNAME_REVIEW=sample, CS_WINDOW_HEIGHT=str(height),
               CS_SOCIAL_REVIEW_URL='',CS_QA_ACCOUNT_PATH=account.as_posix()+'/')
    if args.editing:env['CS_NICKNAME_REVIEW_EDITING']='1'
    startup = subprocess.STARTUPINFO()
    startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
    startup.wShowWindow = 0
    with (folder / 'stdout.log').open('w', encoding='utf-8') as log:
        proc = subprocess.Popen([str(root / 'proj.win32/Debug.win32' / args.exe)],
                                cwd=root / 'Resources', env=env, startupinfo=startup,
                                stdout=log, stderr=log)
        try:
            deadline = time.monotonic() + 40
            screenshot = folder / 'nickname.png'
            while not screenshot.exists() and time.monotonic() < deadline:
                assert proc.poll() is None, f'Native process exited: {proc.returncode}'
                time.sleep(.2)
            assert screenshot.exists(), f'No capture: {folder}'
            from PIL import Image, UnidentifiedImageError
            while True:
                try:
                    with Image.open(screenshot) as capture:
                        capture.load()
                        assert capture.size == (640, height), capture.size
                    break
                except (OSError, UnidentifiedImageError):
                    assert time.monotonic()<deadline, f'Incomplete capture: {screenshot}'
                    time.sleep(.1)
            assert not (folder / 'startup-crt.log').read_text().strip()
            result={'viewport': [640, height], 'sample': sample,
                    'capture': str(screenshot), 'evidence': 'native desktop fixture'}
            if args.editing:
                import ctypes
                from ctypes import wintypes as w
                from PIL import ImageGrab
                user=ctypes.windll.user32;gdi=ctypes.windll.gdi32
                windows=[]
                callback=ctypes.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
                @callback
                def collect(hwnd,param):
                    owner=w.DWORD();user.GetWindowThreadProcessId(hwnd,ctypes.byref(owner))
                    if owner.value==proc.pid:windows.append(hwnd)
                    return True
                user.EnumWindows(collect,0)
                user.FindWindowExW.argtypes=[w.HWND,w.HWND,w.LPCWSTR,w.LPCWSTR];user.FindWindowExW.restype=w.HWND
                parent=next(h for h in windows if user.FindWindowExW(h,None,'EDIT',None))
                edit=user.FindWindowExW(parent,None,'EDIT',None)
                deadline=time.monotonic()+5
                while not user.IsWindowVisible(edit) and time.monotonic()<deadline:time.sleep(.1)
                assert user.IsWindowVisible(edit),'Native editing control did not open'
                user.SendMessageW.argtypes=[w.HWND,w.UINT,w.WPARAM,w.LPARAM];user.SendMessageW.restype=w.LPARAM
                font=user.SendMessageW(edit,0x31,0,0)
                class LogFont(ctypes.Structure):
                    _fields_=[('height',w.LONG),('width',w.LONG),('escape',w.LONG),('orientation',w.LONG),('weight',w.LONG),('italic',w.BYTE),('underline',w.BYTE),('strike',w.BYTE),('charset',w.BYTE),('precision',w.BYTE),('clip',w.BYTE),('quality',w.BYTE),('pitch',w.BYTE),('face',w.WCHAR*32)]
                actual=LogFont();gdi.GetObjectW.argtypes=[w.HANDLE,ctypes.c_int,w.LPVOID]
                assert gdi.GetObjectW(font,ctypes.sizeof(actual),ctypes.byref(actual))
                assert abs(actual.height)==40,actual.height  # Dedicated input role in the 64px edit area.
                shot=folder/'nickname-editing.png';ImageGrab.grab(window=parent).save(shot)
                result.update(editing_capture=str(shot),native_font_height=actual.height)
            results.append(result)
        finally:
            if proc.poll() is None:
                proc.terminate()
                proc.wait(10)
(out / 'summary.json').write_text(json.dumps(results, ensure_ascii=False, indent=2), encoding='utf-8')
print(out / 'summary.json')
