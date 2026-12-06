"""Read-only Windows memory and GUI-handle counters for a named QA process."""
import ctypes
from ctypes import wintypes
import time


class _Counters(ctypes.Structure):
    _fields_ = [('cb', wintypes.DWORD), ('PageFaultCount', wintypes.DWORD)] + [
        (name, ctypes.c_size_t) for name in (
            'PeakWorkingSetSize', 'WorkingSetSize', 'QuotaPeakPagedPoolUsage',
            'QuotaPagedPoolUsage', 'QuotaPeakNonPagedPoolUsage',
            'QuotaNonPagedPoolUsage', 'PagefileUsage', 'PeakPagefileUsage',
            'PrivateUsage')]


def sample(pid):
    kernel = ctypes.WinDLL('kernel32', use_last_error=True)
    kernel.OpenProcess.argtypes = [wintypes.DWORD, wintypes.BOOL, wintypes.DWORD]
    kernel.OpenProcess.restype = wintypes.HANDLE
    kernel.CloseHandle.argtypes = [wintypes.HANDLE]
    handle = kernel.OpenProcess(0x0400 | 0x0010, False, pid)
    result = dict(pid=pid, utc_seconds=time.time())
    if not handle:
        return dict(result, error=ctypes.get_last_error())
    try:
        psapi = ctypes.WinDLL('psapi', use_last_error=True)
        psapi.GetProcessMemoryInfo.argtypes = [wintypes.HANDLE, ctypes.POINTER(_Counters), wintypes.DWORD]
        psapi.GetProcessMemoryInfo.restype = wintypes.BOOL
        counters = _Counters()
        counters.cb = ctypes.sizeof(counters)
        if not psapi.GetProcessMemoryInfo(handle, ctypes.byref(counters), counters.cb):
            return dict(result, error=ctypes.get_last_error())
        result.update(private_bytes=counters.PrivateUsage,
                      working_set_bytes=counters.WorkingSetSize,
                      peak_working_set_bytes=counters.PeakWorkingSetSize,
                      pagefile_bytes=counters.PagefileUsage)
        user = ctypes.WinDLL('user32', use_last_error=True)
        user.GetGuiResources.argtypes = [wintypes.HANDLE, wintypes.DWORD]
        user.GetGuiResources.restype = wintypes.DWORD
        result.update(gdi_handles=user.GetGuiResources(handle, 0),
                      user_handles=user.GetGuiResources(handle, 1))
        return result
    finally:
        kernel.CloseHandle(handle)
