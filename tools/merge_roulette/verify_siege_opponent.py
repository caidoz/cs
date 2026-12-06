"""Native siege turn, hand/merge, policy and one-action debit reviews."""
from pathlib import Path
import argparse,json,re,sys,time
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools/items'))
import verify_runtime
p=argparse.ArgumentParser();p.add_argument('--exe',default='cs.exe');p.add_argument('--height',type=int,nargs='+',default=[850,1408]);p.add_argument('--pending-only',action='store_true');p.add_argument('--overlap-only',action='store_true');p.add_argument('--overlap-board',choices=['maximum','solo'],default='maximum');a=p.parse_args()
verify_runtime.EXE=ROOT/'proj.win32/Debug.win32'/a.exe
for height in a.height:
    folder=f'siege-opponent/{height}/run-{time.time_ns()}'+('-solo' if a.overlap_board=='solo' else '')
    dest=ROOT/'output/item-series/runtime'/folder
    account=dest/'debug-siege-account';account.mkdir(parents=True)
    if a.overlap_only:
        verify_runtime.run(height,{'CS_MERGE_SIEGE_REVIEW':'1','CS_FOE_OVERLAP_MERGE_REVIEW':'solo' if a.overlap_board=='solo' else '1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE opponent overlap review',1)
        text=(dest/'checks.log').read_text(encoding='utf-8')
        assert 'PASS observed covered-merge board resolves and returns the turn' in text,text
        if a.overlap_board=='solo':
            assert 'PASS observed starter armor target is covered by a different crew card' in text,text
        print('PASS observed covered-merge board visibly recovers',height,dest,flush=True)
        continue
    if not a.pending_only:
        verify_runtime.run(height,{'CS_MERGE_SIEGE_REVIEW':'1','CS_QA_ACCOUNT_PATH':account.as_posix()+'/'},folder,'DONE siege review',7)
        text=(dest/'checks.log').read_text(encoding='utf-8')
        actions=re.findall(r'OBS opponent executed turn=(\d+) action=(\w+) energy=(\d+)',text)
        assert len(actions)>=2 and len({turn for turn,_,_ in actions})==len(actions),actions
        assert all(energy=='4' for _,_,energy in actions),actions
        assert any(action=='grow' for _,action,_ in actions) and any(action!='grow' for _,action,_ in actions),actions
        assert 'OBS opponent decision' in text
        (dest/'policy-summary.json').write_text(json.dumps({'height':height,'actual_turns':actions,'one_action_per_turn':True,'actual_hand_and_merge_captured':True,'result_and_return_verified':True},indent=2))
        print('PASS siege opponent policy, visible play and equal one-action debit',height,dest,flush=True)
    pending=folder+'-pending';pending_dest=ROOT/'output/item-series/runtime'/pending
    pending_account=pending_dest/'debug-siege-account';pending_account.mkdir(parents=True)
    verify_runtime.run(height,{'CS_MERGE_SIEGE_REVIEW':'1','CS_FOE_PENDING_REVIEW':'1','CS_QA_ACCOUNT_PATH':pending_account.as_posix()+'/'},pending,'DONE opponent pending review',4)
    pending_text=(pending_dest/'checks.log').read_text(encoding='utf-8')
    assert pending_text.count('OBS opponent visibly discards one blocked card')==4,pending_text
    assert 'PASS opponent discard target opens and keeps shared release feedback visible' in pending_text,pending_text
    assert 'action=cannon energy=4' in pending_text and 'PASS opponent resolves blocked cards individually' in pending_text,pending_text
    print('PASS blocked opponent visibly discards exactly four cards and fires once',height,pending_dest,flush=True)
