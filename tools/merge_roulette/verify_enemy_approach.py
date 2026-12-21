"""Exercise native one/two/three-monster movement without spending or damage."""
from pathlib import Path
import argparse,importlib.util,time
root=Path(__file__).resolve().parents[2]
spec=importlib.util.spec_from_file_location('runtime',root/'tools/items/verify_runtime.py')
runtime=importlib.util.module_from_spec(spec);spec.loader.exec_module(runtime)
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs-enemy-front-20261221.exe');p.add_argument('--return-view',action='store_true');args=p.parse_args()
runtime.EXE=root/'proj.win32/Debug.win32'/args.exe
for height in (850,1408):
 folder=f'{"monster-return" if args.return_view else "enemy-front"}-{height}-{time.time_ns()}'
 account=root/'output/item-series/runtime'/folder/'account';account.mkdir(parents=True)
 flags={'CS_ENEMY_APPROACH_REVIEW':'1','CS_DEBUG_LOCAL_SAVE':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'}
 if args.return_view:flags['CS_MONSTER_RETURN_REVIEW']='1'
 captures=24 if args.return_view else 12
 runtime.run(height,flags,folder,'DONE enemy approach review',captures)
 log=(account.parent/'checks.log').read_text(encoding='utf-8')
 assert log.count('PASS nearest monster body stays in front of hero')==captures,log
 assert log.count('PASS approach presentation preserves model and account')==captures,log
 assert log.count('PASS native approach and return timing preserved')==captures//3,log
 if args.return_view:assert log.count('PASS returning tree shows native bark back without eyes or mouth')==8,log
 print(f'PASS {height}: approach, attack, return; one/two/three monsters; unchanged accounts')
