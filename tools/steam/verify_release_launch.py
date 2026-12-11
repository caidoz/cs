"""Boot the actual opt-in Release depot from another CWD without logging in.

Uses only its own window and a unique executable-derived storage directory. No Steam upload, saved
player account, developer boot bypass or real-user account is involved.
"""
from pathlib import Path
import argparse,ctypes,datetime,hashlib,json,os,shutil,subprocess,time
from ctypes import wintypes as w
from PIL import ImageGrab,ImageStat
from package import ROOT,verify

p=argparse.ArgumentParser(description=__doc__);p.add_argument('package',type=Path);a=p.parse_args()
package=a.package.resolve();verify(package)
assert package.is_relative_to(ROOT/'output/steam/packages')
stamp=str(time.time_ns())
dest=ROOT/'output/steam/native-smoke'/('qa10h-release-'+stamp);dest.mkdir(parents=True)
# Release deliberately ignores the debug-only CS_QA_ACCOUNT_PATH. Cocos Win32
# derives its real writable directory from the executable basename. Launch an
# exact byte copy with a unique basename, rather than trusting a review path
# that only redirects screenshots/login presentation receipts.
depot=dest/'isolated-depot';shutil.copytree(package,depot)
stem='CastleSurvivor-Qa10h-'+stamp
launch=depot/(stem+'.exe');(depot/'CastleSurvivor.exe').rename(launch)
exe_sha256=hashlib.sha256((package/'CastleSurvivor.exe').read_bytes()).hexdigest()
assert hashlib.sha256(launch.read_bytes()).hexdigest()==exe_sha256
shell=ctypes.WinDLL('shell32',use_last_error=True)
shell.SHGetFolderPathW.argtypes=[w.HWND,ctypes.c_int,w.HANDLE,w.DWORD,w.LPWSTR]
folder=ctypes.create_unicode_buffer(32768);assert shell.SHGetFolderPathW(None,0x001c,None,0,folder)==0
local_appdata=Path(folder.value).resolve();account=(local_appdata/stem).resolve()
assert account.parent==local_appdata and not account.exists(),'Refuse any existing storage namespace'
env={k:v for k,v in os.environ.items() if not k.startswith('CS_')}
u=ctypes.WinDLL('user32',use_last_error=True)
u.SetThreadDpiAwarenessContext.argtypes=[w.HANDLE];u.SetThreadDpiAwarenessContext.restype=w.HANDLE
assert u.SetThreadDpiAwarenessContext(ctypes.c_void_p(-4))
cb=ctypes.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
u.EnumWindows.argtypes=[cb,w.LPARAM];u.GetWindowThreadProcessId.argtypes=[w.HWND,ctypes.POINTER(w.DWORD)]
u.GetClientRect.argtypes=[w.HWND,ctypes.POINTER(w.RECT)];u.ClientToScreen.argtypes=[w.HWND,ctypes.POINTER(w.POINT)]
u.ShowWindow.argtypes=[w.HWND,ctypes.c_int]
u.SetWindowPos.argtypes=[w.HWND,w.HWND,ctypes.c_int,ctypes.c_int,ctypes.c_int,ctypes.c_int,w.UINT]
u.IsHungAppWindow.argtypes=[w.HWND];u.IsHungAppWindow.restype=w.BOOL
u.GetWindowLongW.argtypes=[w.HWND,ctypes.c_int];u.GetWindowLongW.restype=w.LONG
u.GetDpiForWindow.argtypes=[w.HWND];u.GetDpiForWindow.restype=w.UINT
u.AdjustWindowRectExForDpi.argtypes=[ctypes.POINTER(w.RECT),w.DWORD,w.BOOL,w.DWORD,w.UINT];u.AdjustWindowRectExForDpi.restype=w.BOOL
u.IsWindowVisible.argtypes=[w.HWND];u.IsWindowVisible.restype=w.BOOL
u.IsIconic.argtypes=[w.HWND];u.IsIconic.restype=w.BOOL
u.WindowFromPoint.argtypes=[w.POINT];u.WindowFromPoint.restype=w.HWND
def assert_capture_owned(hwnd,origin,width,height):
 assert u.IsWindowVisible(hwnd) and not u.IsIconic(hwnd),'Own Release window is hidden/minimized'
 for x,y in ((width//2,height//2),(8,8),(width-9,8),(8,height-9),(width-9,height-9)):
  front=u.WindowFromPoint(w.POINT(origin.x+x,origin.y+y));owner=w.DWORD()
  assert front and u.GetWindowThreadProcessId(front,ctypes.byref(owner)) and owner.value==proc.pid,('Capture point belongs to another window',x,y,owner.value,proc.pid)
windows=[]
@cb
def collect(hwnd,_):
 owner=w.DWORD();u.GetWindowThreadProcessId(hwnd,ctypes.byref(owner))
 if owner.value==proc.pid:
  rect=w.RECT();u.GetClientRect(hwnd,ctypes.byref(rect))
  if rect.right>=600 and rect.bottom>=400:windows.append(hwnd)
 return True
with (dest/'native.log').open('w') as log:
 proc=subprocess.Popen([str(launch)],cwd=dest,env=env,stdout=log,stderr=subprocess.STDOUT)
 try:
  end=time.monotonic()+75
  while time.monotonic()<end:
   assert proc.poll() is None,('Release exited before boot',proc.returncode)
   windows.clear();u.EnumWindows(collect,0)
   if windows:break
   time.sleep(.2)
  else:raise TimeoutError('No own Release game window')
  hwnd=windows[0];assert u.GetWindowLongW(hwnd,-16)&0x00040000,'PC preview must expose a resizable native frame'
  # A first ShowWindow can honor inherited SW_HIDE instead of its argument.
  # Explicitly show our own window above desktop applications, without typing
  # into or changing them. Pixel variation alone cannot prove GPU rendering.
  u.ShowWindow(hwnd,8);u.ShowWindow(hwnd,8)
  assert u.SetWindowPos(hwnd,w.HWND(-1),20,20,0,0,0x0001|0x0010|0x0040)
  time.sleep(15)
  assert proc.poll() is None and not u.IsHungAppWindow(hwnd)
  rect=w.RECT();u.GetClientRect(hwnd,ctypes.byref(rect));point=w.POINT();u.ClientToScreen(hwnd,ctypes.byref(point))
  assert (rect.right,rect.bottom)==(1280,720),('Opt-in PC preview viewport changed',rect.right,rect.bottom)
  assert_capture_owned(hwnd,point,rect.right,rect.bottom)
  image=ImageGrab.grab(bbox=(point.x,point.y,point.x+rect.right,point.y+rect.bottom)).convert('RGB')
  image.save(dest/'release-boot.png')
  pixels=image.get_flattened_data();visible=sum(max(rgb)>40 for rgb in pixels)
  assert visible>1280*720*.05 and max(ImageStat.Stat(image).stddev)>15,'No rendered Release content'
  resize_checks=[]
  for width,height in ((960,640),(1120,560)):
   outer=w.RECT(0,0,width,height)
   assert u.AdjustWindowRectExForDpi(ctypes.byref(outer),u.GetWindowLongW(hwnd,-16)&0xffffffff,False,u.GetWindowLongW(hwnd,-20)&0xffffffff,u.GetDpiForWindow(hwnd))
   assert u.SetWindowPos(hwnd,None,0,0,outer.right-outer.left,outer.bottom-outer.top,0x0002|0x0004|0x0010)
   time.sleep(4)
   assert proc.poll() is None and not u.IsHungAppWindow(hwnd)
   resized=w.RECT();origin=w.POINT();u.GetClientRect(hwnd,ctypes.byref(resized));u.ClientToScreen(hwnd,ctypes.byref(origin))
   assert (resized.right,resized.bottom)==(width,height),('Native resize client mismatch',width,height,resized.right,resized.bottom)
   assert_capture_owned(hwnd,origin,width,height)
   picture=ImageGrab.grab(bbox=(origin.x,origin.y,origin.x+width,origin.y+height)).convert('RGB')
   nonblack=sum(max(rgb)>40 for rgb in picture.get_flattened_data())
   assert nonblack>width*height*.05 and max(ImageStat.Stat(picture).stddev)>15,'No rendered content after native resize'
   name=f'release-resized-{width}-{height}.png';picture.save(dest/name)
   resize_checks.append(dict(client=[width,height],rendered_nonblack_pixels=nonblack,screenshot=str((dest/name).relative_to(ROOT))))
  assert account.is_dir(),'Actual executable-derived writable directory was not created'
  assert not (account/'guestkey.txt').exists() and not (account/'serverdb.dat').exists(),'Boot-only check must never create a live guest account'
  assert hashlib.sha256(launch.read_bytes()).hexdigest()==exe_sha256
  report=dict(passed=True,utc=datetime.datetime.now(datetime.timezone.utc).isoformat(),package=str(package.relative_to(ROOT)),exe_sha256=exe_sha256,unique_launch_basename=stem,window_client=[rect.right,rect.bottom],native_resizable_frame=True,capture_ownership_verified=True,resize_checks=resize_checks,unrelated_cwd=True,isolated_storage=True,actual_storage=str(account),debug_or_review_environment_used=False,real_release_window_responding=True,rendered_nonblack_pixels=visible,live_account_created=False,steam_uploaded=False,screenshot=str((dest/'release-boot.png').relative_to(ROOT)),scope='Exact packaged x86 Release bytes under a unique basename and copied depot. Actual launch/resize/render only; landscape mockup, Steam integration and physical-device certification are separate')
  (dest/'result.json').write_text(json.dumps(report,indent=2));print(json.dumps(report))
 finally:
  if proc.poll() is None:proc.terminate()
  proc.wait(timeout=10)
  if account.exists():
   assert account.resolve().parent==local_appdata and account.name==stem and stem.startswith('CastleSurvivor-Qa10h-')
   assert not account.is_symlink()
   shutil.copytree(account,dest/'isolated-account',dirs_exist_ok=True)
   shutil.rmtree(account) # Only this previously absent, exact QA namespace.
   (dest/'storage-cleanup.json').write_text(json.dumps(dict(actual_storage=str(account),existed_before_launch=False,removed_after_process_exit=not account.exists(),copied_evidence='isolated-account'),indent=2))
