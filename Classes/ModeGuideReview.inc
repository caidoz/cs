// CS_MODE_TUTORIAL_REVIEW=raid|siege : 보스 습격·공성전의 첫 안내를 실제 화면과 입력으로 지난다.
//   tools/raid/verify_mode_tutorial.py
namespace ModeGuideReview {
void tapAt(float x,float y){MergeRouletteTouch(0,973,x,y);MergeRouletteTouch(2,973,x,y);}
void tap(const Box& b){tapAt(b.x+b.w*.5f,b.y-b.h*.5f);}
bool check(int& phase,bool ok,const char* pass,const char* fail){reviewTrace(ok?pass:fail);if(!ok)phase=-1;return ok;}
//---- 보스 습격 ----
void raid(){
    using namespace BossRaidScene;
    static int phase=0,wait=0,shot=-1;
    if(phase<0)return;
    titleLobbyClock=-1;resumePromptOpen=false;
    if(phase==0&&wait==0){robin.railStory=18;EarlyProgressionEnsure();robin.earlyProgression.legacy=1;CastleModeGuideForget(CastleTutorial::HintRaid|CastleTutorial::HintSiege);clearSave();resumeChecked=false;}
    MergeRouletteLobbySceneDraw();
    if(reviewCapturePending)return;
    if(++wait>1500){reviewTrace("FAIL raid tutorial review stalled");phase=-1;return;}
    switch(phase){
    case 0:
        if(wait<40)return;
        start();
        if(!check(phase,open&&guide.running()&&guide.page==0,"PASS the first raid opens with its tutorial","FAIL raid tutorial entry"))return;
        phase=1;wait=0;return;
    case 1:{
        const int page=guide.page;
        if(wait<70)return;
        if(page==GuideBuyPage&&!landed(2))return;
        if(shot!=page){
            shot=page;char name[48];std::snprintf(name,sizeof(name),"guide-raid-%d",page+1);reviewCapture(name);return;}
        if(!check(phase,state.time==0&&state.kills==0,"PASS the battle waits during the tutorial","FAIL raid tutorial pause"))return;
        if(page==GuideBuyPage){
            const int at=guideBuyable();
            tap(goldBox());tap(rerollBox());
            if(!check(phase,at>=0&&guide.page==page&&shop.purchases==0&&shop.rerolls==0,"PASS the buying page only accepts an affordable card","FAIL raid buy gate"))return;
            tap(cardBox(at));
            if(!check(phase,shop.purchases==1&&guide.page==page+1,"PASS buying a card moves the tutorial on","FAIL raid buy step"))return;
        }else{
            tap(cardBox(1));
            if(!check(phase,guide.page==page+1||(page==GuidePages-1&&!guide.running()),"PASS a tap turns the page","FAIL raid page turn"))return;
        }
        wait=0;if(!guide.running()){phase=2;}
        return;}
    case 2:
        if(wait<60)return;
        if(!check(phase,CastleTutorialHintSeen(CastleTutorial::HintRaid)&&state.time>.5f,"PASS the tutorial ends and the battle starts","FAIL raid tutorial end"))return;
        BossRaidScene::close();start();
        if(!check(phase,open&&!guide.running(),"PASS the second raid has no tutorial","FAIL raid tutorial repeat"))return;
        phase=3;wait=0;return;
    case 3:
        if(wait<30)return;
        BossRaidScene::close();
        //건너뛰기로 끝내도 본 것이 된다.
        CastleModeGuideForget(CastleTutorial::HintRaid);start();phase=4;wait=0;return;
    case 4:
        if(wait<70)return;
        tap({guide.skip[0],guide.skip[1],guide.skip[2],guide.skip[3]});
        if(!check(phase,!guide.running()&&CastleTutorialHintSeen(CastleTutorial::HintRaid),"PASS skipping also counts as seen","FAIL raid skip"))return;
        BossRaidScene::close();CastleModeGuideForget(CastleTutorial::HintRaid);start();phase=5;wait=0;return;
    case 5:
        if(wait<40)return;
        //도중에 나가면 다음에 다시 나온다.
        BossRaidScene::close();start();
        if(!check(phase,guide.running()&&guide.page==0,"PASS leaving midway shows the tutorial again","FAIL raid midway"))return;
        BossRaidScene::close();clearSave();reviewTrace("DONE mode tutorial review");phase=-1;return;
    default:return;
    }
}
//---- 공성전 ---- 전투 그리기 앞에서 부른다.
void siege(){
    static int phase=0,wait=0,shot=-1;
    if(phase<0||reviewCapturePending)return;
    if(++wait>2400){reviewTrace("FAIL siege tutorial review stalled");phase=-1;return;}
    ModeGuide::Session& guide=SiegeGuide::session;
    switch(phase){
    case 0:
        if(wait<30)return;
        CastleModeGuideForget(CastleTutorial::HintRaid|CastleTutorial::HintSiege);
        // Explicit unlocked presentation fixture; review mode never saves it.
        robin.railStory=18;EarlyProgressionEnsure();robin.earlyProgression.legacy=1;
        active=false;siegeActive=false;drawHandle=MD_LOBBY;titleLobbyClock=-1;
        AsyncSiegeOpen();if(!check(phase,AsyncSiegeIsOpen(),"PASS first siege guide enters through unified menu","FAIL first guide unified menu entry"))return;phase=1;wait=0;return;
    case 1:
        if(!guide.running())return;
        phase=2;wait=0;return;
    case 2:{
        const int page=guide.page;
        if(wait<70||!SiegeGuide::ready())return;
        if(shot!=page){
            shot=page;char name[48];std::snprintf(name,sizeof(name),"guide-siege-%d",page+1);reviewCapture(name);return;}
        const Layout l=layout();const int turn=Siege::turnNo,energy=run.battleEnergy;
        tap(l.attack);
        if(!check(phase,!run.attacking&&Siege::turnNo==turn&&run.battleEnergy==energy&&(guide.page==page+1||(page==SiegeGuide::Pages-1&&!guide.running())),
            "PASS a tap turns the siege page without acting","FAIL siege page turn"))return;
        wait=0;if(!guide.running())phase=3;
        return;}
    case 3:
        if(wait<30)return;
        if(!check(phase,CastleTutorialHintSeen(CastleTutorial::HintSiege)&&!CastleTutorialHintSeen(CastleTutorial::HintRaid),"PASS the siege tutorial is remembered on its own","FAIL siege remember"))return;
        active=false;siegeActive=false;drawHandle=MD_LOBBY;AsyncSiegeOpen();phase=4;wait=0;return;
    case 4:
        if(!SiegeGuide::ready())return;
        {static int settled=0;if(++settled<20)return;}
        if(!check(phase,!guide.running(),"PASS the second siege has no tutorial","FAIL siege repeat"))return;
        reviewTrace("DONE mode tutorial review");phase=-1;return;
    default:return;
    }
}
}
