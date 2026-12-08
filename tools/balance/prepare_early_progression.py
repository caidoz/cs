"""Prepare/review the runtime patch; --apply requires every source to be writable.

Preparation never changes runtime sources. Applying validates every input hash
and probes all files first. Applied source trees are detected before editing.
"""
from pathlib import Path
import argparse
import difflib
import json
import hashlib
ROOT=Path(__file__).resolve().parents[2]
OUT=ROOT/'content/onboarding/first-four-hours'
if '#include "EarlyProgression.h"' in (ROOT/'Classes/Core.h').read_text(encoding='utf-8-sig'):
 print('Runtime already applied. Use test_early_progression.cmd and verify_early_progression.py to validate; no files changed.')
 raise SystemExit(0)
edits={}
originals={}
def edit(file,old,new):
 p=ROOT/file
 if file not in edits:
  originals[file]=p.read_bytes();edits[file]=originals[file].decode('utf-8').replace('\r\n','\n')
 assert edits[file].count(old)==1,(file,old[:100],edits[file].count(old))
 edits[file]=edits[file].replace(old,new)

edit('Classes/Core.h','#include "CastleConstructionModel.h"','#include "CastleConstructionModel.h"\n#include "EarlyProgression.h"')
edit('Classes/Core.h','    long long castleGoldCarry=0; // Earned bank balance retained across production-rate changes.','    long long castleGoldCarry=0; // Earned bank balance retained across production-rate changes.\n    EarlyProgression::State earlyProgression; // Append-only; player_flag kind 20.')
edit('Classes/Core.h','            castleGoldCarry\n','            castleGoldCarry,\n            earlyProgression.version,earlyProgression.seconds,earlyProgression.legacy,\n            earlyProgression.regionClears,earlyProgression.lastEntryCost\n')
runtime='''#include "ProgressionEconomy.h"
#include "GameBgm.h"
namespace {double earlyFraction=0,earlyIdle=0;}
void EarlyProgressionEnsure(){
 const bool existing=robin.castle>0||robin.railStory>=18||robin.progression[Progression::WaveWins]>0||robin.mergeStageCleared>0;
 EarlyProgression::initialize(robin.earlyProgression,existing);
}
void EarlyProgressionActivity(){earlyIdle=0;}
int EarlyBattleEntryCost(){EarlyProgressionEnsure();return EarlyProgression::entryCost(robin.earlyProgression);}
bool EarlyModeUnlocked(EarlyProgression::Mode mode){
 EarlyProgressionEnsure();return EarlyProgression::unlocked(robin.earlyProgression,mode,robin.railStory>=18,robin.progression[Progression::WaveWins]);
}
const char* EarlyModeRequirement(EarlyProgression::Mode mode){
 return mode==EarlyProgression::Expedition?u8"기본 안내 완료 후 20분 플레이 또는 15전투 승리":mode==EarlyProgression::Raid?u8"기본 안내 완료 후 45분 플레이 또는 30전투 승리":u8"기본 안내 완료 후 90분 플레이 또는 45전투 승리";
}
void EarlyProgressionUpdate(float delta){
 // Core calls this after boot. Level zero is a valid loaded fresh account.
 if(drawHandle==MD_TITLE||!running||!GameSaveAllowed())return;
 EarlyProgressionEnsure();
 if(!std::isfinite(delta)||delta<=0||delta>1)return;
 earlyIdle+=delta;
 if(earlyIdle>120&&MergeRouletteMusicScene()!=GameBgm::Raid)return;
 const int before=robin.earlyProgression.seconds;
 EarlyProgression::advance(robin.earlyProgression,delta,earlyFraction);
 if(robin.earlyProgression.seconds/60!=before/60)SaveGame();
}
'''
edit('Classes/Func_System.cpp','// Initialize and Setting\n','// Initialize and Setting\n'+runtime)
edit('Classes/Func_System.cpp','\tnew (&robin) ROBINDATA();','\tnew (&robin) ROBINDATA();\n EarlyProgression::initialize(robin.earlyProgression,false);earlyFraction=earlyIdle=0;')
edit('Classes/Core.cpp','bool Core::onTouchBegan(Touch* touch, Event* unused_event)\n{','bool Core::onTouchBegan(Touch* touch, Event* unused_event)\n{\n EarlyProgressionActivity();')
edit('Classes/Core.cpp','\t\tRefreshQuestTime();','\t\tRefreshQuestTime();\n        EarlyProgressionUpdate(delta);')
edit('Classes/Func_Input.cpp','void KeyCore(void)\n{','void KeyCore(void)\n{\n EarlyProgressionActivity();')
edit('Classes/Func_Net.cpp','\tTableBegin("player_flag", "user_id\\tflag_kind\\tflag_idx\\tvalue");','''\tTableBegin("player_flag", "user_id\\tflag_kind\\tflag_idx\\tvalue");
 EarlyProgressionEnsure();
 {const int values[]={robin.earlyProgression.version,robin.earlyProgression.seconds,robin.earlyProgression.legacy,robin.earlyProgression.regionClears,robin.earlyProgression.lastEntryCost};for(int n=0;n<20;++n){PutNum(gNetUserId);PutNum(20);PutNum(n);PutNum(((unsigned int)values[n/4]>>(8*(n%4)))&255);RowEnd();}}''')
edit('Classes/Func_Net.cpp','\tmemset(robin.progression,0,sizeof(robin.progression));memset(robin.progressionOwned,0,sizeof(robin.progressionOwned));','\tmemset(robin.progression,0,sizeof(robin.progression));memset(robin.progressionOwned,0,sizeof(robin.progressionOwned));\n robin.earlyProgression=EarlyProgression::State();')
edit('Classes/Func_Net.cpp','\t\tunsigned long long incomeClock=0,incomeCarry=0;unsigned incomeClockBytes=0,incomeCarryBytes=0;','\t\tunsigned long long incomeClock=0,incomeCarry=0;unsigned incomeClockBytes=0,incomeCarryBytes=0;\n unsigned earlyBytes=0;int earlyValues[5]={};')
edit('Classes/Func_Net.cpp','\t\t\tswitch (kind) {','''\t\t\tswitch (kind) {
            case 20: if(idx<20&&val>=0&&val<=255){earlyValues[idx/4]|=(unsigned int)val<<(8*(idx%4));earlyBytes|=1u<<idx;}break;''')
edit('Classes/Func_Net.cpp','\t\tCastleTutorialLoadSaved(tutorial[0], tutorial[1], tutorial[2]);','''        if(earlyBytes==((1u<<20)-1)&&earlyValues[0]==EarlyProgression::Version&&earlyValues[1]>=0&&earlyValues[1]<=EarlyProgression::FreeSeconds&&earlyValues[2]>=0&&earlyValues[2]<=1&&earlyValues[3]>=0&&(earlyValues[4]==0||earlyValues[4]==5)){
         auto& early=robin.earlyProgression;early.version=earlyValues[0];early.seconds=earlyValues[1];early.legacy=earlyValues[2];early.regionClears=earlyValues[3];early.lastEntryCost=earlyValues[4];
        }
\t\tCastleTutorialLoadSaved(tutorial[0], tutorial[1], tutorial[2]);''')

file='Classes/Func_MergeRoulette.cpp'
edit(file,'bool lobbyDepartureCommit=false,lobbySkipDeparture=false,lobbyDepartureCharge=false;','bool lobbyDepartureCommit=false,lobbySkipDeparture=false,lobbyDepartureCharge=false;int lobbyEntryQuote=0;')
edit(file,'const int cost=lobbyExpeditionMode?MergeExpedition::Cost:MergeExpedition::BattleCost;','const int cost=lobbyExpeditionMode?MergeExpedition::Cost:EarlyBattleEntryCost();')
edit(file,'char amount[16];std::snprintf(amount,sizeof(amount),"%d",cost);','char amount[16];if(cost)std::snprintf(amount,sizeof(amount),"%d",cost);else std::snprintf(amount,sizeof(amount),u8"무료");')
edit(file,'    else mode(1,u8"전투 시작",ICON_EVENT_2SWORD,RaisedButton::Green);', '''    else mode(1,u8"전투 시작",ICON_EVENT_2SWORD,RaisedButton::Green);
    if(!lobbyExpeditionMode){const int left=EarlyProgression::remaining(robin.earlyProgression);if(left>0){char support[96];std::snprintf(support,sizeof(support),u8"초보 원정 지원 · 입장 무료 %d분 남음",(left+59)/60);label(support,DX/2,yy(548),.48f,0xC4D0D4);}}''')
edit(file,'if(robin.heart<MergeExpedition::BattleCost){starterInteriorReveal=1;','if(robin.heart<lobbyEntryQuote){starterInteriorReveal=1;')
edit(file,'GetItem(ITEM_HEART,false,false,false,-MergeExpedition::BattleCost,false);AddBar(&bar[BAR_HEART],-MergeExpedition::BattleCost,BARFRAME);\n            }','GetItem(ITEM_HEART,false,false,false,-lobbyEntryQuote,false);AddBar(&bar[BAR_HEART],-lobbyEntryQuote,BARFRAME);\n            }')
edit(file,'const bool paid=robin.heart>=MergeExpedition::BattleCost;','const int quote=EarlyBattleEntryCost();const bool paid=robin.heart>=quote;')
edit(file,'if(cinematic)lobbyDepartureCharge=paid;\n                            else if(paid){GetItem(ITEM_HEART,false,false,false,-MergeExpedition::BattleCost,false);AddBar(&bar[BAR_HEART],-MergeExpedition::BattleCost,BARFRAME);SaveGame();}',
'''robin.earlyProgression.lastEntryCost=paid?quote:0;lobbyEntryQuote=quote;
                            if(cinematic)lobbyDepartureCharge=paid&&quote>0;
                            else if(paid&&quote>0){GetItem(ITEM_HEART,false,false,false,-quote,false);AddBar(&bar[BAR_HEART],-quote,BARFRAME);}
                            SaveGame();''')
edit(file,'if(!defenseOn()&&LobbyCastleDebugCastle()<0){GetItem(ITEM_HEART,0,0,0,BalancePacing::StageClearEnergy,false);RewardPopup::Entry energy;energy.type=ITEM_HEART;energy.count=BalancePacing::StageClearEnergy;rewards.push_back(energy);}',
'''if(!defenseOn()&&LobbyCastleDebugCastle()<0){const int refund=EarlyProgression::refund(robin.earlyProgression,BalancePacing::StageClearEnergy);if(refund>0){GetItem(ITEM_HEART,0,0,0,refund,false);RewardPopup::Entry energy;energy.type=ITEM_HEART;energy.count=refund;rewards.push_back(energy);}}''')
edit(file,'if(RewardPopup::open())return false;\n    const auto reject=','if(RewardPopup::open())return false;\n    if(!EarlyModeUnlocked(EarlyProgression::Expedition)){message=EarlyModeRequirement(EarlyProgression::Expedition);messageTime=3;PlayMusic(M_ERROR);return false;}\n    const auto reject=')
edit(file,'void MergeRouletteBeginSiege() {lobbySkipDeparture=true;','void MergeRouletteBeginSiege() {if(!EarlyModeUnlocked(EarlyProgression::Siege)){message=EarlyModeRequirement(EarlyProgression::Siege);messageTime=3;PlayMusic(M_ERROR);return;}lobbySkipDeparture=true;')
edit('Classes/MergeBossRaid.inc','void start(bool resume=false){\n','void start(bool resume=false){\n    if(!resume&&!EarlyModeUnlocked(EarlyProgression::Raid)){message=EarlyModeRequirement(EarlyProgression::Raid);messageTime=3;PlayMusic(M_ERROR);return;}\n')

def main():
 parser=argparse.ArgumentParser();parser.add_argument('--apply',action='store_true');args=parser.parse_args()
 OUT.mkdir(parents=True,exist_ok=True);patch=[];records=[]
 for file,new in edits.items():
  original=originals[file];old=original.decode('utf8').replace('\r\n','\n')
  patch.extend(difflib.unified_diff(old.splitlines(True),new.splitlines(True),fromfile='a/'+file,tofile='b/'+file))
  records.append({'file':file,'sha256':hashlib.sha256(original).hexdigest()})
 (OUT/'runtime.patch').write_text(''.join(patch),encoding='utf8')
 (OUT/'patch-inputs.json').write_text(json.dumps(records,indent=2),encoding='utf8')
 if args.apply:
  # No truncation and no writes until all existing sources can be opened.
  opened=[]
  try:
   for file in edits:
    p=ROOT/file;assert p.read_bytes()==originals[file],file
    opened.append(p.open('r+b'))
   for handle,(file,new) in zip(opened,edits.items()):
    newline='\r\n' if b'\r\n' in originals[file] else '\n'
    handle.seek(0);handle.write(new.replace('\n',newline).encode('utf8'));handle.truncate()
  finally:
   for handle in opened:handle.close()
  print('APPLIED runtime patch; native build and save/restart QA still required')
 else: print('PREPARED runtime patch for',len(edits),'source files; not applied')
if __name__=='__main__':main()
