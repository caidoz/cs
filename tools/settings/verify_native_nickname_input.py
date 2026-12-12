"""Inspect this QA process's real Win32 EDIT font after Cocos requests editing.

Cocos captureScreen omits native child controls. These metrics verify the actual
editing control, not merely the unfocused Cocos label. No external windows read.
"""
from pathlib import Path
import argparse,ctypes,json,os,subprocess,time
from ctypes import wintypes as w
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--exe',required=True);p.add_argument('--heights',type=int,nargs='+',default=[850,1408]);p.add_argument('--modes',nargs='+',choices=('mixed','max','latin','thai'),default=['mixed','max','latin','thai']);a=p.parse_args()
root=Path(__file__).resolve().parents[2];u=ctypes.WinDLL('user32',use_last_error=True);g=ctypes.WinDLL('gdi32',use_last_error=True)
u.SetThreadDpiAwarenessContext.argtypes=[w.HANDLE];u.SetThreadDpiAwarenessContext.restype=w.HANDLE
assert u.SetThreadDpiAwarenessContext(ctypes.c_void_p(-4)),('per-monitor DPI context',ctypes.get_last_error())
u.GetParent.argtypes=[w.HWND];u.GetParent.restype=w.HWND
u.GetDpiForWindow.argtypes=[w.HWND];u.GetDpiForWindow.restype=w.UINT
cb=ctypes.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
u.EnumWindows.argtypes=[cb,w.LPARAM];u.EnumChildWindows.argtypes=[w.HWND,cb,w.LPARAM]
u.GetWindowThreadProcessId.argtypes=[w.HWND,ctypes.POINTER(w.DWORD)]
u.GetClassNameW.argtypes=[w.HWND,w.LPWSTR,ctypes.c_int]
u.GetClientRect.argtypes=[w.HWND,ctypes.POINTER(w.RECT)]
u.GetWindowLongW.argtypes=[w.HWND,ctypes.c_int];u.GetWindowLongW.restype=w.LONG
u.SendMessageTimeoutW.argtypes=[w.HWND,w.UINT,w.WPARAM,w.LPARAM,w.UINT,w.UINT,ctypes.POINTER(ctypes.c_size_t)];u.SendMessageTimeoutW.restype=w.LPARAM
u.GetDC.argtypes=[w.HWND];u.GetDC.restype=w.HDC;u.ReleaseDC.argtypes=[w.HWND,w.HDC]
g.GetObjectW.argtypes=[w.HANDLE,ctypes.c_int,w.LPVOID]
g.SelectObject.argtypes=[w.HDC,w.HANDLE];g.SelectObject.restype=w.HANDLE
class LOGFONT(ctypes.Structure):
 _fields_=[('height',w.LONG),('width',w.LONG),('escapement',w.LONG),('orientation',w.LONG),('weight',w.LONG),('italic',w.BYTE),('underline',w.BYTE),('strike',w.BYTE),('charset',w.BYTE),('out',w.BYTE),('clip',w.BYTE),('quality',w.BYTE),('pitch',w.BYTE),('face',w.WCHAR*32)]
class SIZE(ctypes.Structure):_fields_=[('cx',w.LONG),('cy',w.LONG)]
g.CreateFontIndirectW.argtypes=[ctypes.POINTER(LOGFONT)];g.CreateFontIndirectW.restype=w.HANDLE
g.DeleteObject.argtypes=[w.HANDLE]
g.GetTextExtentPoint32W.argtypes=[w.HDC,w.LPCWSTR,ctypes.c_int,ctypes.POINTER(SIZE)]
def message(hwnd,kind,wparam=0,lparam=0):
 result=ctypes.c_size_t()
 if not u.SendMessageTimeoutW(hwnd,kind,wparam,lparam,2,5000,ctypes.byref(result)):return None
 return result.value
def edits(pid):
 found=[]
 @cb
 def child(hwnd,_):
  owner=w.DWORD();u.GetWindowThreadProcessId(hwnd,ctypes.byref(owner));name=ctypes.create_unicode_buffer(64);u.GetClassNameW(hwnd,name,64)
  if owner.value==pid and name.value.lower()=='edit':found.append(hwnd)
  return True
 @cb
 def parent(hwnd,_):
  owner=w.DWORD();u.GetWindowThreadProcessId(hwnd,ctypes.byref(owner))
  if owner.value==pid:u.EnumChildWindows(hwnd,child,0)
  return True
 u.EnumWindows(parent,0);return found
for height in a.heights:
 for mode in a.modes:
  tag=f'qa10h-focused-{height}-{mode}-{time.time_ns()}';out=root/'output/nickname'/tag;out.mkdir(parents=True)
  account=root/'output/rail-story'/tag/'account';account.mkdir(parents=True)
  (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8')
  env={k:v for k,v in os.environ.items() if not k.startswith('CS_')};env.update(CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_NICKNAME_REVIEW=mode,CS_NICKNAME_REVIEW_EDITING='1',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height),CS_SOCIAL_REVIEW_URL='')
  si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
  with (out/'native.log').open('w',encoding='utf-8') as log:
   proc=subprocess.Popen([str(root/'proj.win32/Debug.win32'/a.exe)],cwd=root/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
   try:
    end=time.monotonic()+60;report=None
    while time.monotonic()<end:
     assert proc.poll() is None,proc.returncode
     handles=edits(proc.pid)
     if not handles:time.sleep(.2);continue
     hwnd=handles[0]
     # Creation also makes a hidden, not-yet-laid-out EDIT. Inspect only after
     # openKeyboard sets WS_VISIBLE and the fixture text reaches that control.
     if not u.GetWindowLongW(hwnd,-16)&0x10000000:time.sleep(.2);continue
     rect=w.RECT();u.GetClientRect(hwnd,ctypes.byref(rect));font=message(hwnd,0x31)
     if not font or rect.right<100 or rect.bottom<24:time.sleep(.2);continue
     info=LOGFONT();assert g.GetObjectW(font,ctypes.sizeof(info),ctypes.byref(info))
     buf=ctypes.create_unicode_buffer(128);message(hwnd,0xD,128,ctypes.cast(buf,ctypes.c_void_p).value)
     if not buf.value:time.sleep(.2);continue
     # HFONT ownership is process-local. Read its LOGFONT, then measure an
     # equivalent inspector-owned font rather than selecting a foreign handle.
     local_font=g.CreateFontIndirectW(ctypes.byref(info));assert local_font
     dc=u.GetDC(hwnd);old=g.SelectObject(dc,local_font);extent=SIZE();assert old not in (None,ctypes.c_void_p(-1).value)
     try:assert g.GetTextExtentPoint32W(dc,buf.value,len(buf.value.encode('utf-16-le'))//2,ctypes.byref(extent))
     finally:g.SelectObject(dc,old);u.ReleaseDC(hwnd,dc);g.DeleteObject(local_font)
     top=u.GetParent(hwnd);outer=w.RECT();u.GetClientRect(top,ctypes.byref(outer));expected_font=40*outer.right/640
     report=dict(height=height,mode=mode,text=buf.value,font_height=abs(info.height),font_face=info.face,control_width=rect.right,control_height=rect.bottom,text_width=extent.cx,text_height=extent.cy,root_client_width=outer.right,dpi=u.GetDpiForWindow(hwnd),units='physical pixels; inspector per-monitor V2',scope='Own native EDIT geometry and LOGFONT after editing request; equivalent inspector-owned font extent. Not physical IME composition or Android/iOS certification.')
     report['horizontal_scroll']=bool(u.GetWindowLongW(hwnd,-16)&0x80)
     report['passed']=abs(info.height)>=expected_font*.8 and extent.cy>=rect.bottom*.5 and extent.cy<=rect.bottom and (mode!='max' or (len(buf.value)==15 and (extent.cx<=rect.right-4 or report['horizontal_scroll'])))
     (out/'metrics.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n',encoding='utf-8')
     assert report['passed'],(out,report)
     print(json.dumps(report,ensure_ascii=True),out,flush=True);break
    else:raise TimeoutError(out)
   finally:
    if proc.poll() is None:proc.terminate()
    proc.wait(timeout=15)
