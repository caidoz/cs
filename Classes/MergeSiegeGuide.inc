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
        title=u8"공성전";text=u8"상대 성과 번갈아 싸워요\n상대의 성까지 무너뜨리면 승리";break;
    case 1:
        lit[0]=Siege::panelBox;title=u8"상대 판";
        text=topBoardPanel()?u8"위의 붉은 판이 상대의 판이에요\n상대 차례에는 거기서 움직여요":u8"「상대 판 보기」를 누르면\n상대의 판이 펼쳐져요";break;
    case 2:   //내 차례의 단추는 공격과 룰렛 둘이다(대포 단추는 없다).
        lit[0]={l.attack.x,l.attack.y,l.spin.x+l.spin.w-l.attack.x,l.attack.h};
        title=u8"내 차례";text=u8"단추 하나가 한 턴이에요\n룰렛이나 공격 가운데 하나";break;
    case 3:
        lit[0]=l.board;title=u8"합성";text=u8"끌어 합치는 것은 공짜예요\n합친 뒤에 단추를 누르세요";break;
    default:
        lit[0]=sidePlates(l,true);title=u8"승패";text=u8"영웅 체력이 먼저 깎이고\n쓰러지면 성이 맞아요";break;
    }
    session.draw(lit,count,title,text,true);
}
bool touch(int phase,int id,float x,float y){
    if(!siegeActive||!session.running()||!ready())return false;
    return session.touch(phase,id,x,y,true);
}
}
