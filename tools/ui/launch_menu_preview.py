"""Open the actual native menu build on an isolated, visibly labelled review profile."""
from pathlib import Path
import argparse, ctypes, os, shutil, subprocess, time
from ctypes import wintypes

ROOT=Path(__file__).resolve().parents[2]
p=argparse.ArgumentParser()
p.add_argument('--exe',default='cs-shared-cards-r9-20261224.exe')
p.add_argument('--tour',action='store_true')
p.add_argument('--record',type=int,default=0)
p.add_argument('--tour-output',default='recorded-main-menu')
p.add_argument('--review-root',default='output/main-menu-restored-20261224')
a=p.parse_args()
dest=ROOT/a.review_root/(a.tour_output if a.tour else 'interactive')
account=dest/('menu-qa-account' if a.tour else 'menu-preview-account')
account.mkdir(parents=True,exist_ok=True)
(dest/'phases.log').write_text('',encoding='utf-8')
env={k:v for k,v in os.environ.items() if not k.startswith(('CS_','INSAM_'))}
env.update(CS_DEBUG_LOCAL_SAVE='1',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',
 CS_CASTLE_REVIEW_PATH=dest.as_posix()+'/',CS_QA_NET_POINTER_BOOT='1',
 CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT='1408',CS_HIDE_DEBUG='1',
 CS_SOCIAL_REVIEW_URL='',ALSOFT_DRIVERS='null')
if a.tour:env.update(CS_ALL_MENU_REVIEW='1',CS_ALL_MENU_ONCE='1',CS_MENU_REDESIGN_REVIEW='1')
else:env['CS_MENU_PREVIEW_INTERACTIVE']='1'
startup=subprocess.STARTUPINFO();startup.dwFlags|=subprocess.STARTF_USESHOWWINDOW;startup.wShowWindow=1
with (dest/'native.log').open('w',encoding='utf-8') as log:
 game=subprocess.Popen([str(ROOT/'proj.win32/Debug.win32'/a.exe)],cwd=ROOT/'Resources',env=env,startupinfo=startup,stdout=log,stderr=log)
 u=ctypes.windll.user32;u.SetProcessDPIAware();window=0;deadline=time.monotonic()+45
 while not window and time.monotonic()<deadline:
  found=[]
  @ctypes.WINFUNCTYPE(wintypes.BOOL,wintypes.HWND,wintypes.LPARAM)
  def enum(handle,_):
   pid=wintypes.DWORD();u.GetWindowThreadProcessId(handle,ctypes.byref(pid))
   if pid.value==game.pid and u.IsWindowVisible(handle):found.append(handle)
   return True
  u.EnumWindows(enum,0)
  if found:window=found[0]
  if game.poll() is not None:raise RuntimeError('Native preview exited before recording')
  time.sleep(.1)
 if not window:game.terminate();raise RuntimeError('Native window missing')
 # Distinguish this visible walkthrough from any concurrent hidden QA window.
 u.SetWindowTextW(window,'CS UI REVIEW - native menu walkthrough' if a.record else 'Castle Survivor | RESTORED MENUS')
 if not a.record:
  print('Native 640x1408 main-menu preview. Isolated UI REVIEW profile; close the game to exit.',flush=True)
  raise SystemExit(game.wait())
 title=ctypes.create_unicode_buffer(256);u.GetWindowTextW(window,title,256)
 recorder=None
 try:
  with (dest/'record.log').open('w') as ff:
   recorder=subprocess.Popen([shutil.which('ffmpeg'),'-hide_banner','-loglevel','warning',
    '-f','gdigrab','-framerate','20','-i','title='+title.value,'-an','-c:v','libx264',
    '-preset','ultrafast','-crf','20','-pix_fmt','yuv420p','-y',str(dest/'native-playback.mp4')],
    stdin=subprocess.PIPE,stdout=ff,stderr=ff,creationflags=subprocess.CREATE_NO_WINDOW)
   end=time.monotonic()+a.record
   while time.monotonic()<end and game.poll() is None:
    trace=(dest/'phases.log').read_text(encoding='utf-8')
    if 'FAIL' in trace:raise RuntimeError(trace)
    if a.tour and 'DONE bottom-menu native review' in trace:break
    time.sleep(.2)
   recorder.communicate(b'q\n',timeout=20)
   if recorder.returncode:raise RuntimeError('See '+str(dest/'record.log'))
   print(dest/'native-playback.mp4',flush=True)
 finally:
  if recorder and recorder.poll() is None:recorder.communicate(b'q\n',timeout=10)
  if game.poll() is None:game.terminate()
  game.wait(timeout=20)
