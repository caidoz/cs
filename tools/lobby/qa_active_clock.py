"""QA watchdog time only: exclude host sleep without changing game/economic clocks.

Windows QueryUnbiasedInterruptTime counts working-state time, not suspend or
hibernation. Real UTC timestamps remain in evidence and production sampling.
"""
import ctypes,os,subprocess,time

if os.name=='nt':
 _kernel=ctypes.WinDLL('kernel32',use_last_error=True)
 _query=_kernel.QueryUnbiasedInterruptTime
 _query.argtypes=[ctypes.POINTER(ctypes.c_ulonglong)];_query.restype=ctypes.c_int
 MODE='Windows QueryUnbiasedInterruptTime (excludes sleep/hibernate)'
 def now():
  ticks=ctypes.c_ulonglong()
  if not _query(ctypes.byref(ticks)):raise ctypes.WinError(ctypes.get_last_error())
  return ticks.value/10_000_000
else:
 MODE='monotonic (platform suspend semantics apply)'
 now=time.monotonic

def wait_active(process,timeout,*,clock=now,pause=time.sleep):
 """Wait with an active-time budget; never delegate to wall-based Popen.wait."""
 deadline=clock()+timeout
 while True:
  result=process.poll()
  if result is not None:return result
  remaining=deadline-clock()
  if remaining<=0:raise subprocess.TimeoutExpired(getattr(process,'args','QA process'),timeout)
  pause(min(.1,remaining))
