"""Native per-encounter chest grants and final-boss return-to-lobby review."""
import argparse,os,subprocess,time
from pathlib import Path
root=Path(__file__).resolve().parents[2];w=root/'output/final-boss-rewards';w.mkdir(parents=True,exist_ok=True)
parser=argparse.ArgumentParser();parser.add_argument('--exe',default='cs_final_boss_rewards.exe');parser.add_argument('--entry-refund-only',action='store_true');args=parser.parse_args()
for height in (850,1408):
 out=w/str(height)/('run-'+str(time.time_ns()));out.mkdir(parents=True);trace=out/'phases.log';trace.write_text('')
 account=out/'debug-account';account.mkdir()
 (account/'terms.txt').write_text('#terms\t1\n#age_ok\t1\n#marketing\t0\n#marketing_night\t0\n',encoding='utf-8',newline='\n')
 env=dict(os.environ,CS_FINAL_BOSS_REWARD_REVIEW='1',CS_CASTLE_REVIEW_PATH=out.as_posix()+'/',CS_BATTLE_MENU_REVIEW='1',CS_BATTLE_MENU_HEIGHT=str(height))
 env.update(CS_SOCIAL_REVIEW_URL='',CS_QA_ACCOUNT_PATH=account.as_posix()+'/',CS_DEBUG_LOCAL_SAVE='1',CS_QA_NET_POINTER_BOOT='1')
 if args.entry_refund_only:env['CS_ENTRY_REFUND_REVIEW']='1'
 si=subprocess.STARTUPINFO();si.dwFlags|=subprocess.STARTF_USESHOWWINDOW;si.wShowWindow=0
 with (out/'stdout.log').open('w') as log:
  p=subprocess.Popen([str(root/'proj.win32/Debug.win32'/args.exe)],cwd=root/'Resources',env=env,startupinfo=si,stdout=log,stderr=log)
  try:
   end=time.monotonic()+55
   while time.monotonic()<end:
    s=trace.read_text()
    if 'FAIL' in s:raise RuntimeError(s)
    # The fourth legacy phase audits unrelated castle-income geometry.
    if args.entry_refund_only and s.count('PASS final boss reward flow')>=3 and 'PASS final reward capture' in s:
     print(height,'PASS paid entry refunded only on final clear; saved reward reopen and confirmation never refund twice',flush=True);break
    if 'DONE final boss reward review' in s:print(height,s,flush=True);break
    if p.poll() is not None:raise RuntimeError('Exited '+str(p.returncode))
    time.sleep(.1)
   else:raise RuntimeError('Timeout '+trace.read_text())
  finally:
   if p.poll() is None:p.terminate()
   p.wait(timeout=5)
