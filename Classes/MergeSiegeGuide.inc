// 공성전 첫 안내. Included after MergeSiege.inc.
//
//첫 내 차례가 서면 다섯 쪽을 넘긴다. 상대는 내 차례에 움직이지 않으므로 따로 멈출 것이 없다.
//판 입력은 안내가 끝날 때까지 막고, 나가기는 언제나 된다(부르는 쪽이 먼저 받는다).
namespace SiegeGuide {
ModeGuide::Session session;
enum {Pages=5};
bool ready(){
    return siegeActive&&Siege::phase==0&&!Siege::swapped&&!run.lost&&!run.attacking&&animation==0&&picked<0&&!quitPromptOpen&&
        Siege::bannerAge>=Siege::BannerEnd&&!entering()&&!introActive()&&!spinFlying()&&!deckArriving()&&!automaticMerge.active();
}
//한 편의 영웅·성 칸 두 줄.
Box sidePlates(const Layout& l,bool mine){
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
        title=u8"공성 약탈";text=u8"경쟁 요새와 번갈아 행동합니다.\n성문을 무너뜨리면 약탈 성공입니다.";break;
    case 1:
        lit[0]=Siege::panelBox;title=u8"상대 판";
        text=topBoardPanel()?u8"붉은 판이 상대의 판입니다.\n상대는 그곳에서 행동합니다.":u8"「상대 판 보기」를 누르시면\n상대의 판을 확인하실 수 있습니다.";break;
    case 2:   //내 차례의 단추는 공격과 룰렛 둘이다(대포 단추는 없다).
        lit[0]={l.attack.x,l.attack.y,l.spin.x+l.spin.w-l.attack.x,l.attack.h};
        title=u8"내 차례";text=u8"한 행동이 한 턴입니다.\n룰렛이나 공격을 선택하십시오.";break;
    case 3:
        lit[0]=l.board;title=u8"합성";text=u8"합성에는 턴을 쓰지 않습니다.\n합성 후 행동을 선택하십시오.";break;
    default:
        lit[0]=sidePlates(l,true);title=u8"승패";text=u8"영웅이 먼저 피해를 받습니다.\n쓰러지면 성이 공격받습니다.";break;
    }
    session.draw(lit,count,title,text,true);
}
bool touch(int phase,int id,float x,float y){
    if(!siegeActive||!session.running()||!ready())return false;
    return session.touch(phase,id,x,y,true);
}
}
