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
    case 0:lit[0]=bossBar;lit[1]=castleBar;count=2;title=u8"보복 토벌";text=u8"마왕군의 보복대가 왔습니다.\n보스와 졸병을 모두 처치하십시오.";break;
    case 1:lit[0]=heroBars;title=u8"히어로";text=u8"획득한 영웅들이 함께 싸웁니다.\n갑옷을 사시면 부활합니다.";break;
    case 2:lit[0]=goldBox();title=u8"코인";text=u8"명중할 때마다 동전을 얻습니다.\n성도 매초 동전 하나를 만듭니다.";break;
    case GuideBuyPage:{
        lit[0]={first.x,first.y,last.x+last.w-first.x,first.h};title=u8"구입";
        const int at=guideBuyable();
        if(at>=0){target=cardBox(at);hand=&target;observe=false;text=u8"카드를 눌러 구입해 주십시오.";}
        else if(!landed(2)){observe=false;text=u8"룰렛이 상품을 고르고 있습니다.";}
        else text=u8"동전이 모이면 구입하실 수 있습니다.";
        break;}
    case 4:lit[0]=listBox();title=u8"보유 목록";text=u8"구입한 카드는 밝게 표시됩니다.\n위아래로 밀어 확인하십시오.";break;
    case 5:lit[0]=rerollBox();title=u8"다시 돌리기";text=u8"동전을 내시면\n상품을 바꾸실 수 있습니다.";break;
    default:lit[0]={(int)(8*s),DY-(int)(120*s),DX-(int)(16*s),DY-(int)(120*s)-ground};title=u8"전투 시작";text=u8"이제 전투가 계속 진행됩니다.\n성을 지키며 보스를 처치하십시오.";break;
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
