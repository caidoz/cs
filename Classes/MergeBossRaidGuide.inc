// 보스 습격 첫 안내. Included inside namespace BossRaidScene (MergeBossRaid.inc).
//
//처음 들어오면 일곱 쪽을 넘긴다. 실시간 전투라 안내하는 동안에는 전투를 멈추고(룰렛과 카드만 움직인다),
//넷째 쪽에서는 살 수 있는 카드를 직접 눌러 하나 사 본다.
ModeGuide::Session guide;
enum {GuidePages=7,GuideBuyPage=3};
int guideCard=-1,guideCardFinger=-1;
//지금 살 수 있는 첫 카드. 아직 붙는 중이면 -1.
int guideBuyable(){
    if(!landed(2))return -1;
    for(int i=0;i<3;++i)if(shop.canBuy(i))return i;
    return -1;
}
void drawGuide(){
    if(!guide.running())return;
    const float s=scale();
    const Box bossBar={(int)(24*s),DY-(int)(62*s),DX-(int)(48*s),(int)(50*s)};
    const Box castleBar={(int)(24*s),ground-(int)(42*s),DX/2-(int)(36*s),(int)(48*s)};
    const Box heroBars={DX/2+(int)(4*s),ground-(int)(42*s),DX/2-(int)(18*s),(int)(48*s)};
    const Box first=cardBox(0),last=cardBox(2);
    Box lit[2]={};int count=1;const Box* hand=nullptr;Box target={0,0,0,0};
    const char* title="";const char* text="";bool observe=true;
    switch(guide.page){
    case 0:lit[0]=bossBar;lit[1]=castleBar;count=2;title=u8"보스 습격";text=u8"거대 보스와 졸병 99마리\n모두 잡으면 승리, 성이 무너지면 패배";break;
    case 1:lit[0]=heroBars;title=u8"히어로";text=u8"셋이 알아서 뛰어가 싸워요\n쓰러지면 갑옷을 사 일으켜요";break;
    case 2:lit[0]=goldBox();title=u8"코인";text=u8"때릴 때마다 동전이 모여요\n성도 1초에 1개씩 만들어요";break;
    case GuideBuyPage:{
        lit[0]={first.x,first.y,last.x+last.w-first.x,first.h};title=u8"구입";
        const int at=guideBuyable();
        if(at>=0){target=cardBox(at);hand=&target;observe=false;text=u8"카드를 눌러 하나 사 보세요";}
        else if(!landed(2)){observe=false;text=u8"룰렛이 상품을 골라요";}
        else text=u8"코인이 모이면 카드를 눌러 사요";
        break;}
    case 4:lit[0]=listBox();title=u8"보유 목록";text=u8"산 것은 색이 켜지고 앞에 서요\n위아래로 밀어 볼 수 있어요";break;
    case 5:lit[0]=rerollBox();title=u8"다시 돌리기";text=u8"마음에 안 들면 코인을 내고\n상품을 바꿔요";break;
    default:lit[0]={(int)(8*s),DY-(int)(120*s),DX-(int)(16*s),DY-(int)(120*s)-ground};title=u8"전투 시작";text=u8"이제 전투는 멈추지 않아요\n버티면서 보스를 잡으세요!";break;
    }
    guide.draw(lit,count,title,text,observe,hand);
}
//안내 중의 터치. 넷째 쪽에서는 살 수 있는 카드만 눌리고, 사면 다음 쪽으로 넘어간다.
bool guideTouch(int phase,int id,float x,float y){
    const bool buying=guide.page==GuideBuyPage&&guideBuyable()>=0;
    const bool waiting=guide.page==GuideBuyPage&&!landed(2);
    if(buying){
        const auto over=[&](int i){return cardBox(i).has(x,y)||offerWindow(i).has(x,y);};
        if(phase==0&&!guide.onSkip(x,y)&&guideCardFinger<0){
            for(int i=0;i<3;++i)if(shop.canBuy(i)&&over(i)){guideCard=i;guideCardFinger=id;}
            if(guideCardFinger==id)return true;
        }
        if(id==guideCardFinger){
            if(phase==2||phase==3){
                guideCardFinger=-1;
                if(phase==2&&over(guideCard)&&buyOffer(guideCard))guide.next();
            }
            return true;
        }
    }
    return guide.touch(phase,id,x,y,!buying&&!waiting);
}
