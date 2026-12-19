"""Stop the isolated controller only, let its native phase finish, preserve receipts.

Never suspend the game/audio threads or edit the actual account save.
"""
import argparse
import ctypes
from ctypes import wintypes
import json
import shutil
import time
from pathlib import Path
from run_f2p_native_campaign import ROOT, snapshot, receipts, write_json, live_report

p=argparse.ArgumentParser();p.add_argument('--controller',type=int,required=True);p.add_argument('--output',type=Path);a=p.parse_args()
out=(a.output or ROOT/'output/rail-story/f2p-native-full-20261215').resolve();state_path=out/'state.json'
assert out.is_relative_to(ROOT/'output/rail-story') and out.name.startswith('f2p-native-')
kernel=ctypes.WinDLL('kernel32',use_last_error=True);nt=ctypes.WinDLL('ntdll')
kernel.OpenProcess.argtypes=[wintypes.DWORD,wintypes.BOOL,wintypes.DWORD];kernel.OpenProcess.restype=wintypes.HANDLE
kernel.TerminateProcess.argtypes=[wintypes.HANDLE,wintypes.UINT];kernel.CloseHandle.argtypes=[wintypes.HANDLE]
for name in ('NtSuspendProcess','NtResumeProcess'):
 getattr(nt,name).argtypes=[wintypes.HANDLE];getattr(nt,name).restype=ctypes.c_long
controller=kernel.OpenProcess(0x801,False,a.controller)
if not controller:raise ctypes.WinError(ctypes.get_last_error())
terminated=False;began=time.monotonic()
try:
 assert nt.NtSuspendProcess(controller)==0
 state=json.loads(state_path.read_text(encoding='utf-8'));active=state.get('active')
 assert state['status']=='running' and active
 phase=ROOT/active['phase'];assert phase.parent==out
 write_json(phase/'controller-before-handoff.json',state)
 trace=''
 while time.monotonic()-began<180:
  trace=(phase/'phases.log').read_text(encoding='utf-8',errors='replace') if (phase/'phases.log').exists() else ''
  if 'FAIL' in trace:raise RuntimeError(trace[-1000:])
  if 'DONE rail story review' in trace:break
  time.sleep(.25)
 else:raise TimeoutError('Native phase still running; controller resumed without save edits')
 time.sleep(2)
 base,frames,end=map(int,(phase/'clock-progress.txt').read_text().split())
 initial_base,initial_remainder=map(int,(phase/'clock.txt').read_text().split())
 assert base==initial_base and frames>=initial_remainder
 game=kernel.OpenProcess(1,False,active['pid']);assert game
 assert kernel.TerminateProcess(controller,0);terminated=True
 kernel.TerminateProcess(game,0);kernel.CloseHandle(game)
 time.sleep(.5)
 before=json.loads((phase/'before.json').read_text(encoding='utf-8'));after=snapshot(out/'account')
 write_json(phase/'after.json',after);shutil.copy2(out/'account/serverdb.dat',phase/'after.dat')
 seconds=(frames-initial_remainder)/60
 row=dict(kind=active['kind'],day=state['day'],visit=state['visit'],status='complete',
  executable_sha256=state['executable_sha256'],play_policy=state.get('next_policy','growth') if active['kind']=='combat' else None,
  game_clock_before=initial_base+initial_remainder/60,game_clock_after=base+frames/60,path=active['phase'],
  game_seconds=round(seconds,3),wall_seconds=round(active.get('wall_seconds',0)+time.monotonic()-began,3),
  victories=trace.count('OBS normal victory'),defeats=trace.count('OBS first normal encounter lost'),
  challenge_wins=trace.count('OBS actual daily challenge won'),challenge_losses=trace.count('OBS actual daily challenge lost'),
  castle_before=int(before['player']['castle']),castle_after=int(after['player']['castle']),
  gold_before=int(before['player']['gold']),gold_after=int(after['player']['gold']),run_before=before['run'][:120],run_after=after['run'][:120],errors=[])
 row.update(receipts(before,after));row['pointer_log_counts']={key:trace.count(needle) for key,needle in (
  ('attendance_claims','PASS marathon actual attendance claim release'),('free_chest_claims','PASS marathon actual daily free chest claim'),
  ('supply_claims','PASS actual daily free supply claim'),('free_pass_claims','PASS actual free pass reward'))}
 row['handoff_note']='Controller stopped while native game continued to real DONE; no game-thread suspension, account edits, refunds or forced outcome. Wall duration approximate to controller heartbeat.'
 assert not any(r['path']==row['path'] for r in state['phases'])
 state['phases'].append(row);state.update(status='paused_after_native_phase_for_build',active=None,latest=after,clock=row['game_clock_after'])
 state['simulated_active_seconds']+=seconds;state['actual_wall_seconds']+=time.monotonic()-began
 write_json(phase/'completed-handoff.json',row);write_json(state_path,state);live_report(state,out)
 print(json.dumps(row),flush=True)
finally:
 if not terminated:nt.NtResumeProcess(controller)
 kernel.CloseHandle(controller)
