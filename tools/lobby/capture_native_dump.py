"""Read-only dump of this workspace's explicitly named QA native process."""
import argparse,ctypes
from ctypes import wintypes as w
from pathlib import Path
p=argparse.ArgumentParser();p.add_argument('pid',type=int);p.add_argument('--name',required=True);p.add_argument('--output',type=Path);a=p.parse_args()
root=Path(__file__).resolve().parents[2];dest=a.output.resolve() if a.output else root/'output/qa-six-half-hours-20261205/dumps';assert dest.is_relative_to(root/'output');dest.mkdir(exist_ok=True,parents=True)
assert a.name and all(c.isalnum() or c in '-_' for c in a.name)
k=ctypes.WinDLL('kernel32',use_last_error=True)
k.OpenProcess.argtypes=[w.DWORD,w.BOOL,w.DWORD];k.OpenProcess.restype=w.HANDLE
k.QueryFullProcessImageNameW.argtypes=[w.HANDLE,w.DWORD,w.LPWSTR,ctypes.POINTER(w.DWORD)]
k.CloseHandle.argtypes=[w.HANDLE]
handle=k.OpenProcess(0x0400|0x0010|0x0040,False,a.pid);assert handle,ctypes.get_last_error()
try:
 buffer=ctypes.create_unicode_buffer(32768);size=w.DWORD(len(buffer));assert k.QueryFullProcessImageNameW(handle,0,buffer,ctypes.byref(size))
 exe=Path(buffer.value).resolve();assert exe.parent==root/'proj.win32/Debug.win32' and (exe.stem=='cs' or exe.stem.startswith('cs.qa')),exe
 path=dest/(a.name+'.dmp');assert not path.exists()
 k.CreateFileW.argtypes=[w.LPCWSTR,w.DWORD,w.DWORD,w.LPVOID,w.DWORD,w.DWORD,w.HANDLE];k.CreateFileW.restype=w.HANDLE
 file=k.CreateFileW(str(path),0x40000000,0,None,1,0x80,None);assert file not in (None,ctypes.c_void_p(-1).value)
 try:
  dbg=ctypes.WinDLL(r'C:\Program Files (x86)\Windows Kits\10\Debuggers\x64\dbghelp.dll',use_last_error=True)
  dbg.MiniDumpWriteDump.argtypes=[w.HANDLE,w.DWORD,w.HANDLE,w.DWORD,w.LPVOID,w.LPVOID,w.LPVOID];dbg.MiniDumpWriteDump.restype=w.BOOL
  assert dbg.MiniDumpWriteDump(handle,a.pid,file,0x1006,None,None,None),ctypes.get_last_error()
 finally:k.CloseHandle(file)
 print('PASS captured named QA process',a.pid,path,flush=True)
finally:k.CloseHandle(handle)
