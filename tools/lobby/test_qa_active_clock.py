import os,subprocess,time,unittest
from unittest.mock import patch
from qa_active_clock import MODE,now,wait_active

class ActiveClockTests(unittest.TestCase):
 def test_actual_working_clock_advances(self):
  before=now();time.sleep(.04);elapsed=now()-before
  self.assertGreaterEqual(elapsed,.005);self.assertLess(elapsed,2)
  if os.name=='nt':self.assertIn('QueryUnbiasedInterruptTime',MODE)
 def test_wait_uses_active_time_despite_large_wall_jump(self):
  class Process:
   args='fake paused host';polls=0
   def poll(self):
    self.polls+=1
    wall[0]+=7200
    return 7 if self.polls>=4 else None
   def wait(self,*args,**kwargs):raise AssertionError('Wall-clock wait is forbidden')
  active=iter((100,100,100.01,100.02));wall=[100]
  with patch('time.time',side_effect=lambda:wall[0]):
   self.assertEqual(wait_active(Process(),1,clock=lambda:next(active),pause=lambda _:None),7)
 def test_awake_timeout_still_fails(self):
  class Process:
   args='stalled awake process'
   def poll(self):return None
  active=iter((100,101.1))
  with self.assertRaises(subprocess.TimeoutExpired):wait_active(Process(),1,clock=lambda:next(active),pause=lambda _:None)
 def test_actual_child_exit_is_collected(self):
  import sys
  process=subprocess.Popen([sys.executable,'-c','raise SystemExit(3)'])
  try:self.assertEqual(wait_active(process,5),3)
  finally:
   if process.poll() is None:process.kill()
   process.wait()

if __name__=='__main__':unittest.main()
