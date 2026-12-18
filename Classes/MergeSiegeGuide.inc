// 공성전 첫 안내. Included after MergeSiege.inc.
//
//첫 내 차례가 서면 다섯 쪽을 넘긴다. 상대는 내 차례에 움직이지 않으므로 따로 멈출 것이 없다.
//판 입력은 안내가 끝날 때까지 막고, 나가기는 언제나 된다(부르는 쪽이 먼저 받는다).
namespace SiegeGuide {
ModeGuide::Session session;
enum {Pages=5};
bool blocking(){
    return siegeActive&&Siege::phase==0&&!Siege::swapped&&CastleModeGuideAllowed()&&
        (session.running()||!CastleTutorialHintSeen(CastleTutorial::HintSiege));
}
bool ready(){
    return siegeActive&&Siege::phase==0&&!Siege::swapped&&!run.lost&&!run.attacking&&animation==0&&picked<0&&!quitPromptOpen&&
        Siege::bannerAge>=Siege::BannerEnd&&!entering()&&!introActive()&&!spinFlying()&&!deckArriving()&&!automaticMerge.active();
}
//한 편의 영웅·성 칸 두 줄.
Box sidePlates(const Layout& l,bool mine){
    if(AdaptiveUi::wideSiege())return {(int)AdaptiveUi::siegeSideX(!mine)+24,l.arenaBottom+l.plateH+4,592,l.plateH*2+4};
    const float s=l.scale;const int w=DX/2-(int)(32*s),height=l.plateH*2+(int)(8*s);
    return {mine?(int)(24*s):DX/2+(int)(8*s),l.arenaBottom+l.plateH+(int)(6*s),w,height};
}
void draw(){
    if(!siegeActive||Siege::phase==4){session.stop();return;}   //새 판이 시작되면 처음부터
    if(!ready())return;
    session.begin(CastleTutorial::HintSiege,Pages);
    if(!session.running())return;
    const Layout l=layout();
    Box lit[2]={};int count=1;
    const char* title="";const char* text="";
    switch(session.page){
    case 0:
        lit[0]=sidePlates(l,true);lit[1]=sidePlates(l,false);count=2;
        title=u8"공성전";text=u8"경쟁 요새와 번갈아 행동합니다.\n성문을 무너뜨리면 공성전 승리입니다.";break;
    case 1:
        lit[0]=topBoardPanel()?Box{(int)Siege::panelPlan().board.x,(int)Siege::panelPlan().board.y,(int)Siege::panelPlan().board.w,(int)Siege::panelPlan().board.h}:sidePlates(l,false);title=u8"상대 판";
        text=AdaptiveUi::wideSiege()?u8"상대는 오른쪽 붉은 룰렛에서\n그 위의 붉은 판으로 카드를 보냅니다.":u8"상대는 위쪽 붉은 룰렛에서\n바로 아래 붉은 판으로 카드를 보냅니다.";break;
    case 2:
        lit[0]={l.cannon.x,l.cannon.y,l.spin.x+l.spin.w-l.cannon.x,l.cannon.h};
        title=u8"행동 횟수 무제한";text=u8"공성전은 번개를 소비하지 않습니다.\n뽑기·공격·포격 중 하나로 턴을 진행합니다.";break;
    case 3:
        lit[0]=l.board;title=u8"합성";text=u8"합성에는 턴을 쓰지 않습니다.\n합성 후 행동을 선택하십시오.";break;
    default:
        lit[0]=sidePlates(l,true);title=u8"승패";text=u8"상대의 체력을 실제로 모두 깎으면 승리합니다.\n행동 횟수나 남은 체력 비율로 끝나지 않습니다.";break;
    }
    session.draw(lit,count,title,text,true);
}
bool touch(int phase,int id,float x,float y){
    if(!blocking())return false;
    if(!ready())return true;
    session.begin(CastleTutorial::HintSiege,Pages);
    return session.touch(phase,id,x,y,true);
}
}
